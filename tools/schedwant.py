"""The inverse of the instruction scheduler (VC6 SP5 C2.DLL 8966): from retail's order in a region, which input of
the scheduler must differ, and which source changes move that input. docs/c2-backend.md, "Scheduling"; the classes
and their levers: docs/levers/walls.md, "A schedule-only function: schedwant's class".

    python tools/schedwant.py 0x4E75B0                # every region whose order differs from retail's
    python tools/schedwant.py 0x4E75B0 --region 3     # one region, with the replay's picks
    python tools/schedwant.py 0x4E75B0 --trial a.cpp  # also trace a variant of the definition (tools/trial.py's
                                                      # input) and say whether it gives retail's order there
    python tools/schedwant.py 0x4E75B0 --edges --region 3  # the region's nodes, edges and latencies, the picks
    python tools/schedwant.py --selftest

It is a report: it never edits src/. For one function it

1. traces our source once (c2trace's scheduler hooks, tools/c2sched.py): each region's dependence graph (nodes,
   edges with their latency, kind and soft bits, heights, priorities, the opcode table's issue cost and pairing
   class) and the real scheduler's picks;
2. replays every region with a model of the scheduler (`replay`: sub_1073AF90 / sub_1073B176, read from the DLL:
   the ready list by priority then sequence number, the U/V pairing check, unit busy counts, the soft edges an
   address fold may break) and checks the replay against the traced picks: a region the model doesn't reproduce is
   reported as such and not reasoned about;
3. places each region's instructions in our listing and retail's (the same instruction multiset at the same
   offsets), and for a region whose order differs searches the smallest change of the graph that makes the replay
   give retail's order:
   - `seq` the input order (sequence numbers only: the ties). Class **tie**;
   - `seq+graph` the input order with the graph rebuilt as that order would build it (register dependences follow
     the order) is not modelled: a region no graph change explains is class **input** (the code generator emitted
     another order, a statement or evaluation order, or the allocator's head loads);
   - `unalias:X/Y` a memory edge removed, `alias:X>Y` one added (class **memory**: the disambiguation's answer);
   - `height:X+k` a node's height raised (or a rival's lowered) by k levels without any other change (class
     **height**: a longer dependence chain in retail, a use of the value later in the region, an anti-dependence
     another register choice makes);
   - `drop:X` a node that emits nothing removed from its chain (class **nocode**: an op 0x162 float held in a
     register or another empty tuple taking an issue slot: docs/c2-backend.md);
   - `lat:X>Y-1` an edge one cycle shorter (class **latency**: an x87 chain retail issues a cycle earlier, a
     memory-source ALU op against a register one);
   and a region whose instructions sit in another region of retail's is class **cut** (a region boundary: the
   source's statement order across a label, or the 81-tuple cut).
4. prints, per class, the source levers for it and which of them are a programmer's spelling (MATCH) and which a
   carrier (MATCH-PENDING) under docs/rulings.md, "Invented helpers and invented text".
"""
import argparse
import itertools
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

ROOT = Path(__file__).resolve().parent.parent
CACHE = ROOT / "build" / "schedwant"

FLOAT_TYPE = 0x4000      # an operand type's class (type & 0xF000): a float
OP_FMUL = 0x46           # fmul: blocks the next fmul for a cycle (sub_1073B695 sets 0x107AC2D8 = 2; 0x1073B3E0)
OP_FXCH = 0x5F
NO_CODE_OP = 0x162
REGION_CAP = 81          # sub_10737A43: a region ends after 81 tuples (0x51), the ones that emit nothing included


# --- the graph ------------------------------------------------------------------------------------------------------
class Graph:
    """One region's dependence graph as c2sched logged it, in a form the replay and the search can change."""

    def __init__(self, nodes, entry, exit_, issue=2, units=(1, 1, 1, 1), shifts=None):
        self.node = {n["addr"]: n for n in nodes}
        self.nodes = [n["addr"] for n in nodes]
        self.entry, self.exit = entry, exit_
        self.issue = issue
        self.units = list(units) or [1, 1, 1, 1]
        self.shifts = shifts or [-1, 13, -5, -1, -2, 16, 16, 0]
        # edges: (pred, succ, i) -> [latency, kind, soft]; two nodes may have several edges (a register anti
        # dependence beside a soft true one: sub_1073A21A merges only into an edge of the same pair it finds)
        self.edges = {}
        for n in nodes:
            for i, e in enumerate(n.get("edges") or [(p, lat, 1, 0) for p, lat in n.get("preds", [])]):
                p, lat, kind, soft = e
                self.edges[(p, n["addr"], i)] = [lat, kind, soft]
        self.seq = {a: self.node[a]["seq"] for a in self.nodes}
        # what a node's priority holds beyond its height term: the memory-read, float-store, fold, successor terms
        unit = self.height_unit()
        self.bonus = {a: self.node[a]["prio"] - self.node[a]["height"] * unit for a in self.nodes}

    @classmethod
    def from_log(cls, reg):
        nodes = []
        for n in reg["nodes"]:
            n = dict(n)
            n["addr"] = int(n["addr"])
            if "edges" in n:
                n["edges"] = [tuple(int(v) for v in e) for e in n["edges"]]
            nodes.append(n)
        return cls(nodes, int(reg.get("entry", nodes[0]["addr"])), int(reg.get("exit", nodes[-1]["addr"])),
                   reg.get("issue", 2), reg.get("units") or [1, 1, 1, 1], reg.get("shifts"))

    def copy(self):
        g = Graph.__new__(Graph)
        g.node, g.nodes, g.entry, g.exit = self.node, list(self.nodes), self.entry, self.exit
        g.issue, g.units, g.shifts = self.issue, self.units, self.shifts
        g.edges = {k: list(v) for k, v in self.edges.items()}
        g.seq, g.bonus = dict(self.seq), dict(self.bonus)
        return g

    def height_unit(self):
        s = self.shifts[1]
        return 1 << s if s >= 0 else 1

    def preds(self, a):
        return [(p, v) for (p, s, _), v in self.edges.items() if s == a]

    def succs(self, a):
        return [(s, v) for (p, s, _), v in self.edges.items() if p == a]

    def heights(self):
        """height = 1 + the largest successor height plus edge latency; the exit node 0 (sub_1073A684)."""
        succ = {a: [] for a in self.nodes}
        for (p, s, _), (lat, _, _) in self.edges.items():
            if p in succ:
                succ[p].append((s, lat))
        memo = {self.exit: 0}

        def h(a):
            if a in memo:
                return memo[a]
            memo[a] = 0
            v = 1 + max((h(s) + lat for s, lat in succ[a]), default=-1)
            memo[a] = v
            return v

        sys.setrecursionlimit(10000)
        return {a: h(a) for a in self.nodes}

    def priorities(self, hs=None):
        hs = hs or self.heights()
        unit = self.height_unit()
        return {a: hs[a] * unit + self.bonus[a] for a in self.nodes}

    def label(self, a):
        n = self.node.get(a)
        if n is None:
            return "?"
        return "#%d %s" % (n.get("orig", n["seq"]), n["text"][:34])

    def real(self, a):
        return bool(self.node[a].get("real"))


# --- the replay (pure) ----------------------------------------------------------------------------------------------
def pairs(g, u, v):
    """sub_1073B597(U, V): whether V may issue in the V slot beside U."""
    nu, nv = g.node[u], g.node[v]
    if not nv.get("real"):
        return False
    cu = nu.get("pcls", 0)
    cv = nv.get("pcls", 0)
    if (nu.get("type", 0) & 0xF000) == FLOAT_TYPE:
        return cu == 0x102 and nv.get("op") == OP_FXCH
    return cu in (0, 0x100) and cv in (0, 0x200)


def replay(g, prio=None):
    """The picks [(node, cycle)] sub_1073AF90 makes on the graph: the ready list sorted by priority (largest first)
    then sequence number (smallest first); per cycle up to `issue` picks, each the first node in list order that
    the pairing check accepts (0x1073B3E0), that no soft predecessor about to become ready holds back
    (sub_1073B4A8) and whose earliest cycle has come (earliest <= cycle + the unit's busy count when positive)."""
    prio = prio if prio is not None else g.priorities()
    nunits = len(g.units)
    preds_left, soft_left, earliest, issued = {}, {}, {}, set()
    succ = {a: [] for a in g.nodes}
    soft_preds = {a: [] for a in g.nodes}
    for (p, s, _), (lat, kind, soft) in g.edges.items():
        if p in succ and s in g.node:
            succ[p].append((s, lat, soft))
            if soft:
                soft_preds[s].append((p, soft))
            preds_left[s] = preds_left.get(s, 0) + 1
            if soft:
                soft_left[s] = soft_left.get(s, 0) + 1
    for a in g.nodes:
        preds_left.setdefault(a, 0)
        soft_left.setdefault(a, 0)
        earliest[a] = 0
    ready = []

    def key(a):
        return (-prio[a], g.seq[a])

    def add(a):
        ready.append(a)
        ready.sort(key=key)

    issued.add(g.entry)
    for s, lat, soft in succ[g.entry]:
        preds_left[s] -= 1
        if preds_left[s] == soft_left[s]:
            add(s)
    busy = [0] * nunits
    fmul = 0
    emitted = []
    cycle = 0
    out = []
    guard = 0
    while ready and ready[0] != g.exit and guard < 5000:
        guard += 1
        picked = []
        for slot in range(g.issue):
            chosen = None
            for a in ready:
                if a == g.exit:
                    break
                pipe = unit_for(g, a, slot, picked, busy, fmul)
                if pipe < 0 or held_back(soft_preds[a], preds_left[a], cycle, issued, preds_left, soft_left,
                                         earliest):
                    continue
                if after_fxch(g, emitted, a, ready, busy, earliest, cycle):
                    continue
                allow = busy[pipe] if busy[pipe] >= 1 else 0
                if earliest[a] <= cycle + allow:
                    chosen = (a, pipe, allow)
                    break
            if chosen is None:
                break
            a, pipe, allow = chosen
            ready.remove(a)
            issued.add(a)
            picked.append((a, pipe))
            out.append((a, cycle))
            if preds_left[a]:
                # issued past soft predecessors (their displacements are adjusted, sub_10751EA0): each one left
                # keeps the region's final branch behind it (measured: TGMatrix3::QLAlgorithm's loop keeps its
                # jcc last, behind the fstp the pointer's add moved past)
                br = final_branch(g)
                for p, _ in soft_preds[a]:
                    if p not in issued and br is not None and br not in issued:
                        succ[p].append((br, 0, 0))
                        preds_left[br] += 1
            for s, lat, soft in succ[a]:
                earliest[s] = max(earliest[s], lat + allow + cycle)
                old_p, old_s = preds_left[s], soft_left[s]
                if soft:
                    soft_left[s] -= 1
                preds_left[s] -= 1
                if old_p != old_s and preds_left[s] == soft_left[s] and s not in issued:
                    add(s)
            if len(picked) >= g.issue:
                break
        emitted.extend(a for a, _ in picked)
        for a, pipe in picked:
            if busy[pipe] < 0:
                busy[pipe] = 0
            busy[pipe] += g.node[a].get("cost", 1) if g.node[a].get("real") else 0
            if g.node[a].get("op") == OP_FMUL:
                fmul = 2
        cycle += 1
        busy = [b - 1 for b in busy]
        fmul -= 1
    return out


def after_fxch(g, emitted, a, ready, busy, earliest, cycle):
    """sub_1073B500 (under /Ot, 0x107AC0B4): while the last tuple emitted, in an earlier cycle, is an fxch (or an
    op 0x162 right after one), an integer instruction waits when a float instruction on the ready list is due by
    the next cycle and the FPU's unit is at most one cycle busy: the fxch stays paired with the FPU's stream."""
    if not emitted:
        return False
    last = g.node[emitted[-1]]
    if last.get("op") == NO_CODE_OP and len(emitted) > 1:
        last = g.node[emitted[-2]]
    if last.get("op") != OP_FXCH:
        return False
    t = g.node[a].get("type", 0) >> 12
    if not (1 << t) & 0xE:
        return False
    fpu_busy = busy[2] if len(busy) > 2 else 0
    for r in ready:
        n = g.node[r]
        if n.get("real") and (n.get("type", 0) & 0xF000) == FLOAT_TYPE and fpu_busy <= 1 and \
                earliest[r] <= cycle + 1:
            return True
    return False


def final_branch(g):
    """The region's closing jump (the exit node's predecessor that is a branch), or None."""
    for (p, s, _), v in g.edges.items():
        if s == g.exit and p in g.node and g.node[p]["text"].split(" ", 1)[0] in ("_jcc", "jmp", "_jmp"):
            return p
    return None


def unit_for(g, a, slot, picked, busy, fmul):
    """0x1073B3E0: the unit a node issues on in this slot, or -1."""
    n = g.node[a]
    cls = (n.get("pcls", 0) & 0xFF) if n.get("real") else n.get("pipe", 0)
    if not n.get("real"):
        cls = 0
    if n.get("op") == OP_FMUL and fmul > 0:
        return -1
    nunits = len(g.units)
    if cls < nunits:
        if slot == 0:
            if busy[cls] < g.units[cls] and cls + 1 < nunits and busy[cls + 1] < g.units[cls + 1]:
                return cls
            return -1
        if picked and pairs(g, picked[0][0], a):
            return cls + 1
        return -1
    if all(busy[u] < g.units[u] for u in range(nunits)):
        return 0
    return -1


def held_back(soft_preds, left, cycle, issued, preds_left, soft_left, earliest):
    """sub_1073B4A8: a node with predecessors left waits for a soft predecessor (edge bits above 0xF) that is
    ready and due by the next cycle."""
    if left == 0:
        return False
    for p, soft in soft_preds:
        if soft <= 0xF or p in issued:
            continue
        if preds_left.get(p, 0) == soft_left.get(p, 0) and earliest.get(p, 0) <= cycle + 1:
            return True
    return False


def no_code(g, a):
    """A real node whose tuple emits no instruction (op 0x162 and the other `opNNN` / parenthesis tuples)."""
    t = g.node[a]["text"]
    m = t.split(" ", 1)[0]
    return g.real(a) and (m.startswith("op") or m.startswith("("))


# --- graph changes (pure) -------------------------------------------------------------------------------------------
def with_seq(g, order):
    """The graph with sequence numbers giving `order` (every node) its positions: the input order changed, the
    graph kept."""
    h = g.copy()
    h.seq = {a: i for i, a in enumerate(order)}
    return h


def seq_for(g, want_nodes):
    """An input order with the coded nodes of `want_nodes` in that order at the places ours holds coded nodes, the
    other nodes (entry, no-code tuples) where they are (c2order's probe)."""
    inorder = sorted(g.nodes, key=lambda a: g.seq[a])
    wanted = set(want_nodes)
    slots = [i for i, a in enumerate(inorder) if a in wanted]
    out = list(inorder)
    for s, a in zip(slots, want_nodes):
        out[s] = a
    return out


def path_between(g, a, b):
    """Whether b is reachable from a along edges."""
    succ = {}
    for (p, s, _) in g.edges:
        succ.setdefault(p, []).append(s)
    seen, todo = set(), [a]
    while todo:
        x = todo.pop()
        for s in succ.get(x, []):
            if s == b:
                return True
            if s not in seen:
                seen.add(s)
                todo.append(s)
    return False


MEM_KINDS = 0x20 | 0x40 | 0x80


def edits(g, ours_order, want_order, moved, max_height=48):
    """The candidate single changes of the graph, as (name, class, function graph -> graph)."""
    out = []
    pos_o = {a: i for i, a in enumerate(ours_order)}
    pos_w = {a: i for i, a in enumerate(want_order)}
    # memory: an edge the disambiguation made that retail didn't have
    for (p, s, i), (lat, kind, soft) in sorted(g.edges.items(), key=lambda kv: (g.seq.get(kv[0][0], 0),
                                                                                g.seq.get(kv[0][1], 0))):
        if kind & MEM_KINDS and not kind & ~MEM_KINDS and p in g.node and s in g.node:
            def drop_edge(h, k=(p, s, i)):
                del h.edges[k]
                return h
            out.append(("unalias:%s/%s" % (tag(g, p), tag(g, s)), "memory", drop_edge))
    # memory: an edge retail had that ours lacks (a pair of memory operations, one a store, in retail's order x, y)
    mem = [a for a in want_order if g.node[a].get("reads") or g.node[a].get("writes")]
    for x, y in itertools.combinations(mem, 2):
        if pos_w[x] > pos_w[y]:
            x, y = y, x
        if pos_o.get(x, 0) < pos_o.get(y, 0):
            continue
        if not (g.node[x].get("writes") or g.node[y].get("writes")):
            continue
        if path_between(g, x, y) or path_between(g, y, x):
            continue

        def add_edge(h, k=(x, y, "alias")):
            h.edges[k] = [0, 0x20, 0]
            return h
        out.append(("alias:%s>%s" % (tag(g, x), tag(g, y)), "memory", add_edge))
    # nocode: a tuple that emits nothing taken out of its chain
    for a in g.nodes:
        if no_code(g, a):
            out.append(("drop:%s" % tag(g, a), "nocode", lambda h, a=a: drop_node(h, a)))
    # latency: an edge into a moved node (or one of its predecessors) a cycle shorter
    near = set(moved)
    for a in list(moved):
        for p, _ in g.preds(a):
            near.add(p)
    for (p, s, i), (lat, kind, soft) in sorted(g.edges.items(), key=lambda kv: g.seq.get(kv[0][1], 0)):
        if s in near and lat > 0 and p in g.node and g.real(p):
            for d in range(1, lat + 1):
                def shorter(h, k=(p, s, i), d=d):
                    h.edges[k][0] -= d
                    return h
                out.append(("lat:%s>%s-%d" % (tag(g, p), tag(g, s), d), "latency", shorter))
    # height: a moved node with a longer path to the region's end
    hs = g.heights()
    for a in moved:
        for k in range(1, max_height + 1):
            def taller(h, a=a, k=k):
                h.edges[(a, h.exit, "height")] = [hs[a] + k - 1, 0x80000, 0]
                return h
            out.append(("height:%s+%d" % (tag(g, a), k), "height", taller))
    return out


def memory_lifts(g, a, hs=None):
    """The memory edges out of node a that its height comes through: [(edge keys, height without them, change)].
    An edge is a memory one when its kind has only the memory bits (MEM_KINDS). Several edges often lift a node
    together (a store aliasing six stores of the locals passed later), so the edges are tried in groups: each
    edge alone, the edges of one kind together, and every memory edge of the node; a group is kept when removing it
    lowers a's height."""
    hs = hs or g.heights()
    mem = [k for k, (lat, kind, soft) in g.edges.items()
           if k[0] == a and kind & MEM_KINDS and not kind & ~MEM_KINDS and k[1] in g.node]
    groups = [[k] for k in mem]
    kinds = sorted({g.edges[k][1] for k in mem})
    groups += [[k for k in mem if g.edges[k][1] == kd] for kd in kinds if sum(g.edges[k][1] == kd for k in mem) > 1]
    if len(mem) > 1 and len(kinds) > 1:
        groups.append(list(mem))
    out = []
    for grp in groups:
        def drop_edges(h, grp=tuple(grp)):
            for k in grp:
                del h.edges[k]
            return h
        lower = drop_edges(g.copy()).heights()[a]
        if lower < hs[a]:
            out.append((tuple(grp), drop_edges, lower))
    return out


def drop_node(h, a):
    preds = [(p, v[0]) for (p, s, _), v in h.edges.items() if s == a]
    succs = [(s, v[0]) for (p, s, _), v in h.edges.items() if p == a]
    for k in [k for k in h.edges if a in k[:2]]:
        del h.edges[k]
    for p, l1 in preds:
        for s, l2 in succs:
            cur = h.edges.get((p, s, "drop"))
            if cur is None:
                h.edges[(p, s, "drop")] = [l1 + l2, 1, 0]
            elif cur[0] < l1 + l2:
                cur[0] = l1 + l2
    h.nodes = [x for x in h.nodes if x != a]
    return h


def tag(g, a):
    n = g.node[a]
    return "#%d" % n.get("orig", n["seq"])


def run_with(g, base_prio, base_h, change=None, order=None):
    """Replay the graph after a change (heights recomputed: the priority moves by the height difference)."""
    h = g.copy()
    if order is not None:
        h.seq = {a: i for i, a in enumerate(order)}
    if change is not None:
        try:
            h = change(h)
        except KeyError:        # a pair whose first change took away what the second changes
            return []
    hs = h.heights()
    unit = h.height_unit()
    prio = {a: base_prio[a] + (hs[a] - base_h[a]) * unit for a in h.nodes}
    return replay(h, prio)


# --- one region against retail --------------------------------------------------------------------------------------
def region_texts(picks, text_of):
    return [text_of[a] for a, _ in picks if a in text_of]


def analyse_region(g, traced, text_of, retail_texts, want_nodes, max_pairs=400):
    """The first diverging pick and the smallest change that gives retail's order. traced: [(node, cycle)] the
    real scheduler's picks; text_of: our instruction text per coded node; retail_texts: retail's order of the
    region's instructions; want_nodes: our nodes in retail's order."""
    res = {}
    base_prio = {a: g.node[a]["prio"] for a in g.nodes}
    base_h = g.heights()
    got = replay(g, base_prio)
    res["replay_exact"] = got == traced
    ours_order = [a for a, _ in traced]
    ours_coded = [a for a in ours_order if a in text_of]
    # the first diverging pick
    for j, (a, w) in enumerate(zip(ours_coded, want_nodes)):
        if text_of[a] != text_of[w]:
            res["first"] = (j, a, w)
            break
    if not res["replay_exact"]:
        res["class"] = "unmodelled"
        return res

    def ok(picks):
        return region_texts(picks, text_of) == retail_texts

    moved = [w for w, a in zip(want_nodes, ours_coded) if w != a]
    retail_seq = seq_for(g, want_nodes)
    found = []
    if ok(run_with(g, base_prio, base_h, order=retail_seq)):
        found.append(("seq", "tie"))
        res["class"] = "tie"
        # a tie can be a memory edge in disguise: a tied node lifted into the tie by a memory edge on its longest
        # path (a store that WAW/RAW-aliases a later one). Removing such an edge without the input order changed
        # gives retail's order: the disambiguation, not the order, is the input that differs.
        if "first" in res:
            _, a, w = res["first"]
            for x in (a, w):
                for grp, fn, lower in memory_lifts(g, x, base_h):
                    if ok(run_with(g, base_prio, base_h, fn)):
                        found.append(("unalias:%s/%s" % (tag(g, x), ",".join(tag(g, k[1]) for k in grp)), "memory"))
                        res.setdefault("memory_edges", []).append((x, grp, lower))
                        break
            if res.get("memory_edges"):
                res["class"] = "tie-memory"
        res["found"] = found
        return res
    cands = edits(g, ours_order, want_nodes, moved)
    best_height = {}
    for name, cls, fn in cands:
        if cls == "height":
            node = name.rsplit("+", 1)[0]
            if node in best_height:
                continue
        for order, how in ((None, ""), (retail_seq, " with seq")):
            if ok(run_with(g, base_prio, base_h, fn, order)):
                found.append((name + how, cls))
                if cls == "height":
                    best_height[name.rsplit("+", 1)[0]] = name
                break
    if not found:
        # pairs of the non-height changes
        small = [c for c in cands if c[1] != "height"][:40]
        n = 0
        for (n1, c1, f1), (n2, c2, f2) in itertools.combinations(small, 2):
            n += 1
            if n > max_pairs:
                break
            both = (lambda h, f1=f1, f2=f2: f2(f1(h)))
            for order, how in ((None, ""), (retail_seq, " with seq")):
                if ok(run_with(g, base_prio, base_h, both, order)):
                    found.append(("%s + %s%s" % (n1, n2, how), c1 if c1 == c2 else "%s+%s" % (c1, c2)))
                    break
    res["found"] = found
    if found:
        name = found[0][0]
        fn = next((f for n, c, f in cands if name.startswith(n)), None)
        if fn is not None:
            alt = run_with(g, base_prio, base_h, fn, retail_seq if name.endswith(" with seq") else None)
            k = next((i for i, (x, y) in enumerate(zip(alt, traced)) if x != y), None)
            if k is not None:
                res["deciding"] = "pick %d: ours %s at cycle %d, with %s %s at cycle %d" % (
                    k, g.label(traced[k][0]), traced[k][1], name, g.label(alt[k][0]), alt[k][1])
    if not found:
        res["class"] = "input"
    else:
        order = ["memory", "nocode", "latency", "height"]
        classes = [c for _, c in found]
        res["class"] = next((c for c in order if c in classes), classes[0])
    return res


def explain_first(g, traced_log, first, text_of):
    """One line on the first diverging pick from the real scheduler's log: what was ready, and why ours won."""
    j, a, w = first
    picks = traced_log
    idx = next(i for i, p in enumerate(picks) if p["addr"] == a)
    p = picks[idx]
    na, nw = g.node[a], g.node[w]
    ready = [int(x) for x in p["ready"]]
    dyn = {int(k): v for k, v in p["dyn"].items()}
    earl = {int(k): v for k, v in p["earliest"].items()}
    head = "pick %d (cycle %d, %s slot): ours %s (prio %#x, h %d), retail %s" % (
        j, p["cycle"], "UV"[min(p.get("slot", 0), 1)], g.label(a), na["prio"], na["height"], g.label(w))
    if w not in ready:
        left = [g.label(q) for q, _ in g.preds(w) if q in g.node and not issued_before(picks, idx, q)]
        return head + ": not on the ready list; waiting on %s" % (", ".join(left) or "?")
    if earl.get(w, 0) > p["cycle"]:
        return head + ": ready from cycle %d only (an edge's latency or a unit's busy count)" % earl[w]
    if dyn[w] == dyn[a]:
        return head + ": a tie on %#x, ours first in the input (#%d before #%d)" % (dyn[a], g.seq[a], g.seq[w])
    gap = dyn[a] - dyn[w]
    if gap > 0:
        return head + ": priority %#x against %#x, %d height levels short%s" % (
            dyn[w], dyn[a], -(-gap // g.height_unit()),
            (" (memory-read bonus %s)" % ("ours" if na.get("reads") and not nw.get("reads") else "retail's"))
            if na.get("reads") != nw.get("reads") else "")
    return head + ": retail's has the higher priority (%#x against %#x) but wasn't taken: the pairing check or a " \
                  "soft predecessor held it back" % (dyn[w], dyn[a])


def issued_before(picks, idx, q):
    return any(p["addr"] == q for p in picks[:idx])


LEVERS = {
    "tie-loads": ("A tie between loads the register allocator inserts (a block's head loads, reloads after a "
                  "call): emitted in ascending variable or piece id, not in statement order.",
                  ["the ids follow each variable's first reference in the front end's IL (docs/c2-backend.md, "
                   "\"Loads at a block's head\"): a statement that references the variable earlier",
                   "the ids move with the declarations the unit sees (ctxscan, c2imm): such a function is "
                   "declaration-sensitive, never held by a dummy declaration"]),
    "tie": ("The two instructions tie on priority and our input order puts ours first: retail's code generator "
            "emitted them the other way round.",
            ["the statement order (MATCH when retail has another statement order elsewhere in the evidence, or the "
             "instructions sit on either side of a branch or join in a sibling)",
             "the evaluation order inside one statement: the operands of a call (pushed right to left), the sides of "
             "an assignment, a member read before or after the call it feeds",
             "head loads after a label or a call: the allocator emits them in ascending variable id, which follows "
             "each variable's first reference in the IL (docs/c2-backend.md, \"Loads at a block's head\")",
             "a value named in a local before the statement (a carrier, MATCH-PENDING, unless the original's text "
             "shows the local)"]),
    "tie-memory": ("A tie that a memory edge makes: one of the tied nodes is lifted into the tie by a memory edge "
                   "on its longest path (a store aliasing a later store or load), and without that edge the replay "
                   "gives retail's order with our input order. The disambiguation differs, not the statement order.",
                   ["class memory's levers: the store's pointer (a refined class against an unrefined one), an "
                    "address-taken local whose block encloses a call that reaches it (docs/levers/walls.md, "
                    "ViewScreenObject::MenuEventHandler)",
                    "a block that ends a local's scope before the aliasing access: MATCH only with evidence for the "
                    "braces (an EH state, a sibling), else MATCH-PENDING"]),
    "memory": ("A memory dependence differs: retail's disambiguation kept a pair in order that ours calls "
               "independent, or the reverse.",
               ["an access through the same pointer instead of a second pointer to the object (refined class), or "
                "the reverse: an inline helper's `this` bound to a pointer variable leaves the class unrefined",
                "a local's address taken (`&local` passed to a call) or not: an address-taken local joins the "
                "memory lists",
                "the local's block: a call reaches every address-taken local whose block encloses it",
                "the member's type or offset (parts of a refined class overlap by byte range)"]),
    "nocode": ("A tuple that emits nothing takes an issue slot on the chain: ours has one retail didn't (or the "
               "reverse).",
               ["a member read directly instead of through an inline accessor (or the reverse): the accessor leaves "
                "an op 0x162 node (docs/c2-backend.md, \"A tuple that emits nothing\")",
                "a single-use named float local, or redundant float parentheses (op 0x59)",
                "c2float --il shows which statement makes the node"]),
    "latency": ("An edge on the chain is longer in ours: the producer's latency or the unit's busy count.",
                ["a memory-source operation against a register one (fadd [m] vs fadd st), i.e. a value loaded "
                 "earlier or kept in a register",
                 "an x87 chain through another producer (the float held in a register vs reloaded)",
                 "a no-code node on the chain (try class nocode's levers first)"]),
    "height": ("Retail's instruction had a longer path to the region's end (or ours' rival a shorter one): the "
               "graph has another dependence chain.",
               ["the value used again later in the region (a second read of a local or member vs a reload)",
                "an anti-dependence another register choice makes (c2trace --regs): the register wall, not the "
                "schedule",
                "a store that depends on it (a memory edge: see class memory) or a push chain it feeds",
                "the instruction's statement moved: the graph is rebuilt from the input order, so a move changes "
                "edges, not only ties"]),
    "input": ("No change of the graph in the search gives retail's order: the input order differs in a way that "
              "rebuilds the graph (register dependences follow the order), or several inputs differ.",
              ["move the statement that emits the moved instruction (try both sides of its neighbours) and trace "
               "again with --trial",
               "the evaluation order inside the statement"]),
    "cut81": ("A region next to this one holds 81 tuples: retail's cut fell elsewhere, so an instruction sits in "
              "another region (and the region's first picks differ).",
              ["a tuple that emits nothing more or less before the cut: an op 0x162 float held in a register (an "
               "accessor through a pointer, a single-use float local), op 0x59 float parentheses, op 0x1a0 after a "
               "constructor call (docs/levers/locals.md, \"A one-instruction schedule shift right after a region at "
               "its 81-tuple cap\")",
               "the class's own accessor where retail reads a member through it elsewhere (a matched twin decides)"]),
    "cut": ("The region's instructions don't sit in one region of retail's at the same offsets: a region boundary "
            "differs.",
            ["the source's statement order across a branch or join (MATCH: docs/rulings-cases.md, 2026-11-24)",
             "the 81-tuple cut: a tuple more or less before it moves the boundary (docs/levers/locals.md)"]),
    "registers": ("The instructions match only with registers masked: the registers rotate with the order or the "
                  "allocation differs (c2trace --regs).",
                  ["the register wall's levers (docs/c2-backend.md, \"Registers\"); swapping two statements swaps "
                   "their scratch registers too (\"Expression temporaries rotate\")"]),
    "unmodelled": ("The replay doesn't reproduce our traced picks for this region: no inverse is computed.",
                   ["read `c2trace --sched` by hand"]),
}


# --- placing regions in the two listings ----------------------------------------------------------------------------
def place(mapping, nregions):
    """Per region index: (first, last, {listing index: node}) of our listing, or None when the region's
    instructions aren't contiguous in our listing (a mapping miss)."""
    by = {}
    for i, (ri, a) in mapping.items():
        by.setdefault(ri, []).append((i, a))
    out = {}
    for ri in range(nregions):
        lst = sorted(by.get(ri, []))
        if not lst:
            continue
        idx = [i for i, _ in lst]
        out[ri] = (idx[0], idx[-1], dict(lst)) if idx == list(range(idx[0], idx[-1] + 1)) else None
    return out


def retail_nodes(ours_texts, retail_texts, nodes):
    """Our nodes (one per instruction of the window, in our order) put in retail's order by instruction text
    (equal texts taken in our order), or None when the windows hold other instructions."""
    used = set()
    out = []
    for t in retail_texts:
        i = next((i for i, o in enumerate(ours_texts) if i not in used and o == t), None)
        if i is None:
            return None
        used.add(i)
        out.append(nodes[i])
    return out


def load_trace(addr, fresh=False):
    """The scheduler log of our compile (cached in build/schedwant, keyed by the source's time)."""
    import c2order
    import c2trace
    unit, fname = c2trace.find_address(addr)
    if unit is None:
        raise SystemExit("no FUNCTION annotation for 0x%X" % addr)
    CACHE.mkdir(parents=True, exist_ok=True)
    f = CACHE / ("0x%X.json" % addr)
    stamp = Path(c2trace.unit_source(unit)).stat().st_mtime
    if f.exists() and not fresh:
        d = json.loads(f.read_text(encoding="utf-8"))
        if d.get("stamp") == stamp and d.get("regions") and "edges" in d["regions"][0]["nodes"][0]:
            return d["regions"], unit, fname
    regions, _, unit, fname = c2order.trace(addr, None, unit, fname)
    f.write_text(json.dumps({"unit": unit, "fn": fname, "stamp": stamp, "regions": regions}), encoding="utf-8")
    return regions, unit, fname


def describe(target, listings, region=None, verbose=False, out=print, fresh=False, probe=False):
    import c2order
    entry, ours, retail = listings.get(target)
    addr = entry.addr
    regions, unit, fname = load_trace(addr, fresh)
    text = c2order.text
    mapping = c2order.map_picks(ours, regions)
    placed = place(mapping, len(regions))
    result = {"addr": "0x%X" % addr, "name": entry.name, "regions": []}
    out("%s 0x%X: %d regions traced" % (entry.name, addr, len(regions)))
    exact = 0
    differing = 0
    for ri, reg in enumerate(regions):
        g = Graph.from_log(reg)
        traced = [(int(p["addr"]), p["cycle"]) for p in reg["picks"]]
        rep = replay(g, {a: g.node[a]["prio"] for a in g.nodes})
        exact += rep == traced
        if region is not None and reg["region"] != region:
            continue
        pl = placed.get(ri)
        if pl is None:
            continue
        i0, i1, at = pl
        if i1 >= len(retail):
            continue
        ot = [text(ours[i]) for i in range(i0, i1 + 1)]
        rt = [text(retail[i]) for i in range(i0, i1 + 1)]
        if ot == rt:
            continue
        differing += 1
        nodes = [at[i] for i in range(i0, i1 + 1)]
        text_of = dict(zip(nodes, ot))
        row = {"region": reg["region"], "first": i0, "n": len(ot)}
        out("")
        out("  region %d (%d instructions at %08X): differs from retail" % (reg["region"], len(ot), ours[i0][0]))
        want = retail_nodes(ot, rt, nodes)
        capped = [r for r in (regions[ri - 1] if ri else None, reg) if r and len(r["nodes"]) - 2 >= REGION_CAP]
        if want is None:
            masked = lambda s: c2order.REG.sub("R", s)
            row["class"] = "registers" if sorted(map(masked, ot)) == sorted(map(masked, rt)) else "cut"
            k = next(i for i in range(len(ot)) if ot[i] != rt[i])
            out("    at %08X ours %s | retail %s" % (ours[i0 + k][0], ot[k], rt[k]))
            if row["class"] == "cut" and capped:
                row["class"] = "cut81"
                say_cap(capped, out)
            say_class(row["class"], out)
            result["regions"].append(row)
            continue
        res = analyse_region(g, traced, text_of, rt, want)
        row.update({k: v for k, v in res.items() if k in ("class", "replay_exact")})
        row["found"] = [n for n, _ in res.get("found", [])]
        if "first" in res:
            line = explain_first(g, reg["picks"], res["first"], text_of)
            row["first_pick"] = line
            out("    first diverging " + line)
        if verbose:
            out("    ours:   " + " ".join(tag(g, a) for a, _ in traced if a in text_of))
            out("    retail: " + " ".join(tag(g, a) for a in want))
        if "first" in res and res["first"][0] <= 2 and ri and regions[ri - 1] in capped:
            row["class"] = "cut81"
            say_cap([regions[ri - 1]], out)
        if "first" in res and res.get("class") in ("height", "latency", "input", "memory"):
            _, pa, pw = res["first"]
            for who, a in (("ours", pa), ("retail's", pw)):
                out("    %s %s's longest path: %s" % (who, tag(g, a), " ".join(critical_path(g, a))))
        if res.get("class") == "tie" and allocator_loads(g, want, [a for a, _ in traced if a in text_of]):
            row["class"] = "tie-loads"
        if probe and res.get("class") == "tie":
            row["probe"] = probe_tie(addr, unit, fname, reg, g, want, text_of, rt)
            out("    the real scheduler with that input order: %s" % ("retail's order" if row["probe"] else
                                                                     "NOT retail's order (the model is wrong here)"))
        for x, grp, lower in res.get("memory_edges", []):
            out("    the tie is a memory edge: %s's height %d comes through its memory edge%s to %s (kind %s); "
                "without %s %d, and the replay gives retail's order with the input order unchanged" % (
                    g.label(x), g.heights()[x], "s" if len(grp) > 1 else "", ", ".join(tag(g, k[1]) for k in grp),
                    "/".join(sorted({"%#x" % g.edges[k][1] for k in grp})), "them" if len(grp) > 1 else "it",
                    lower))
        if "deciding" in res:
            out("    the change first moves " + res["deciding"])
        for name, cls in res.get("found", [])[:8]:
            out("    gives retail's order: %-44s (%s)" % (name, cls))
        if len(res.get("found", [])) > 8:
            out("    ... %d more" % (len(res["found"]) - 8))
        say_class(row["class"], out)
        result["regions"].append(row)
    out("")
    out("  the replay reproduces %d of %d traced regions; %d differ from retail" % (exact, len(regions), differing))
    result["replay_exact"] = exact
    result["traced"] = len(regions)
    return result


def critical_path(g, a, hs=None, limit=12):
    """The chain that gives a node its height: [text] of `#n -lat->` steps down to the region's exit."""
    hs = hs or g.heights()
    out = []
    cur = a
    for _ in range(limit):
        succ = [(s, v[0]) for (p, s, _), v in g.edges.items() if p == cur and s in g.node]
        if not succ or cur == g.exit:
            break
        s, lat = max(succ, key=lambda t: (hs[t[0]] + t[1], -g.seq[t[0]]))
        out.append("%s(h%d) -%d->" % (tag(g, cur), hs[cur], lat))
        cur = s
        if cur == g.exit:
            out.append("exit")
            break
    else:
        out.append("...")
    return out


def allocator_loads(g, want, ours):
    """Whether the nodes that change places are loads of variables into registers with no predecessor in the
    region but its entry: the allocator's loads at a block's head or after a call, emitted in its own order (by
    variable or piece id), not a statement's."""
    moved = [w for w, a in zip(want, ours) if w != a]
    if not moved:
        return False
    for a in moved:
        t = g.node[a]["text"]
        if not re.match(r"mov \w+, \[(temp|param|local|var)#\d+\]$", t):
            return False
        if any(g.real(p) for p, _ in g.preds(a) if p in g.node):
            return False
    return True


def probe_tie(addr, unit, fname, reg, g, want, text_of, retail_texts):
    """Rerun the real scheduler with the region's sequence numbers rewritten to `seq_for`'s order (c2sched's
    override) and say whether it gives retail's order."""
    import c2order
    order = seq_for(g, want)
    override = {g.node[a].get("orig", g.node[a]["seq"]): i for i, a in enumerate(order)}
    regions, _, _, _ = c2order.trace(addr, {(reg["fn"], reg["region"]): override}, unit, fname)
    pr = next((r for r in regions if r["region"] == reg["region"] and r["fn"] == reg["fn"]), None)
    if pr is None:
        return False
    by_orig = {g.node[a].get("orig"): a for a in g.nodes}
    texts = []
    nodes = {n["addr"]: n for n in pr["nodes"]}
    for p in pr["picks"]:
        a = by_orig.get(nodes[p["addr"]]["orig"])
        if a in text_of:
            texts.append(text_of[a])
    return texts == retail_texts


def say_cap(capped, out):
    for r in capped:
        g = Graph.from_log(r)
        nc = [tag(g, a) + " " + g.node[a]["text"][:12] for a in g.nodes if no_code(g, a)]
        out("    region %d holds %d tuples, the cap (sub_10737A43 cuts at 81): the cut moves with one tuple more or "
            "less before it; its tuples that emit nothing: %s" % (r["region"], len(r["nodes"]) - 2,
                                                                 ", ".join(nc) or "none"))


def say_class(cls, out):
    what, levers = LEVERS[cls]
    out("    class %s: %s" % (cls, what))
    for l in levers:
        out("      - " + l)


# --- a traced variant (--trial) -------------------------------------------------------------------------------------
def trial_trace(addr, variant_path):
    """The scheduler log of a variant: the definition replaced in the unit's preprocessed text (tools/trial.py's
    input), compiled under the tracer with the unit's flags."""
    import io
    import c2dbg
    import c2sched
    import c2trace
    import trial
    import vc6
    _, fname = c2trace.find_address(addr)
    unit, path, entry = trial.find_entry(addr)
    path = Path(path)
    lines = path.read_text(encoding="latin-1").split("\n")
    first, last = trial.definition_span(lines, entry)
    pre = trial.preprocess(unit, path)
    span = trial.preprocessed_span(pre, path, first, last)
    if not span:
        raise SystemExit("the definition isn't in the preprocessed text (a header's function): use trial.py")
    text = trial.substitute(pre, span, Path(variant_path).read_text(encoding="latin-1"))
    d = CACHE / "trial"
    d.mkdir(parents=True, exist_ok=True)
    src = d / ("v_0x%X.cpp" % addr)
    src.write_text(text, encoding="latin-1")
    cmd = c2trace.build_command(str(src), extra=trial.i_flags(unit, path))
    buf = io.StringIO()
    tracer = c2trace.InlineTracer(lambda raw, name: fname in name or fname in (raw or ""), {"sched"}, out=buf)
    tracer = c2sched.extend(tracer, {"sched"})
    tracer.sched_log = []
    tracer.sched_seq = {}
    dbg = c2dbg.Debugger(cmd, env=vc6.env(), cwd=str(c2trace.OUT))
    dbg.on_module("c2.dll", lambda base: tracer.install(dbg, base))
    dbg.run()
    tracer.close()
    return [r for r in tracer.sched_log if not r["fp"]]


def trial_report(rows, regions, variant_regions, out=print):
    """For each differing region of ours: whether the variant's region holding the first diverging pair (by node
    text) now issues it in retail's order."""
    for row in rows:
        m = re.search(r"ours (#\d+) .*?, retail (#\d+)", row.get("first_pick", ""))
        if not m:
            continue
        reg = next(r for r in regions if r["region"] == row["region"])
        g = Graph.from_log(reg)
        by_tag = {tag(g, a): g.node[a]["text"] for a in g.nodes}
        ta, tw = by_tag.get(m.group(1)), by_tag.get(m.group(2))
        verdict = "pair not found in the variant"
        for vr in variant_regions:
            texts = {n["addr"]: n["text"] for n in vr["nodes"]}
            order = [texts[p["addr"]] for p in vr["picks"]]
            if ta in order and tw in order:
                verdict = "retail's order" if order.index(tw) < order.index(ta) else "still ours"
                break
        out("  region %d, %s ahead of %s: %s" % (row["region"], m.group(2), m.group(1), verdict))


# --- self test ------------------------------------------------------------------------------------------------------
def _node(addr, seq, text, prio, height, preds=(), op=1, pcls=0, cost=1, real=True, typ=0x1004, reads=0, writes=0):
    return {"addr": addr, "seq": seq, "orig": seq, "text": text, "prio": prio, "dyn": prio, "height": height,
            "edges": [tuple(e) for e in preds], "op": op, "pcls": pcls, "cost": cost, "real": real, "type": typ,
            "reads": reads, "writes": writes}


def _selftest():
    u = 1 << 13
    # entry -> two independent loads -> exit; equal priorities: the tie goes to the lower sequence number
    nodes = [_node(1, 0, "(region entry/exit)", 2 * u, 2, real=False),
             _node(2, 1, "mov eax, [x]", u + (1 << 16), 1, [(1, 0, 0x80000, 0)], reads=1),
             _node(3, 2, "mov ecx, [y]", u + (1 << 16), 1, [(1, 0, 0x80000, 0)], reads=1),
             _node(4, 3, "(region entry/exit)", 0, 0, [(2, 0, 0x80000, 0), (3, 0, 0x80000, 0)], real=False)]
    g = Graph(nodes, 1, 4)
    assert g.heights()[2] == 1 and g.heights()[1] == 2, g.heights()
    assert replay(g) == [(2, 0), (3, 0)], replay(g)
    assert replay(with_seq(g, [1, 3, 2, 4])) == [(3, 0), (2, 0)]
    text_of = {2: "mov eax, [x]", 3: "mov ecx, [y]"}
    res = analyse_region(g, replay(g), text_of, ["mov ecx, [y]", "mov eax, [x]"], [3, 2])
    assert res["class"] == "tie", res
    # a chain load -> add (latency 2) and an independent mov: the mov fills cycle 0's V slot
    nodes = [_node(1, 0, "(region entry/exit)", 4 * u, 4, real=False),
             _node(2, 1, "mov eax, [x]", 3 * u, 3, [(1, 0, 0x80000, 0)], reads=1),
             _node(3, 2, "add eax, 1", 1 * u, 1, [(2, 2, 1, 0)]),
             _node(4, 3, "mov ecx, 2", 1 * u, 1, [(1, 0, 0x80000, 0)]),
             _node(5, 4, "(region entry/exit)", 0, 0, [(3, 0, 0x80000, 0), (4, 0, 0x80000, 0)], real=False)]
    g = Graph(nodes, 1, 5)
    assert replay(g) == [(2, 0), (4, 0), (3, 2)], replay(g)
    text_of = {2: "mov eax, [x]", 3: "add eax, 1", 4: "mov ecx, 2"}
    res = analyse_region(g, replay(g), text_of, ["mov ecx, 2", "mov eax, [x]", "add eax, 1"], [4, 2, 3])
    assert res["class"] == "height" and res["found"][0][0] == "height:#3+2 with seq", res
    # the add beside the load in cycle 0: the latency gone (the model lets a successor issue in the same cycle)
    res = analyse_region(g, replay(g), text_of, ["mov eax, [x]", "add eax, 1", "mov ecx, 2"], [2, 3, 4])
    assert res["class"] == "latency" and res["found"][0][0] == "lat:#1>#2-2", res
    # pairing: an integer instruction pairs as U with a V-capable one; a float U only with fxch
    nodes = [_node(1, 0, "(e)", 0, 2, real=False),
             _node(2, 1, "fld [a]", u, 1, [(1, 0, 0x80000, 0)], typ=0x4004, pcls=0x102),
             _node(3, 2, "mov eax, 1", u, 1, [(1, 0, 0x80000, 0)]),
             _node(6, 4, "mov ecx, 1", u, 1, [(1, 0, 0x80000, 0)], pcls=0x100),
             _node(4, 3, "(e)", 0, 0, [(2, 0, 0x80000, 0), (3, 0, 0x80000, 0)], real=False)]
    g = Graph(nodes, 1, 4)
    assert not pairs(g, 2, 3) and not pairs(g, 3, 2) and not pairs(g, 3, 6) and pairs(g, 6, 3)
    # drop_node joins the chain around a node
    nodes = [_node(1, 0, "(e)", 0, 3, real=False), _node(2, 1, "fld [a]", 0, 2, [(1, 0, 0, 0)]),
             _node(3, 2, "op162", 0, 1, [(2, 1, 1, 0)]), _node(4, 3, "fmul [b]", 0, 1, [(3, 1, 1, 0)]),
             _node(5, 4, "(e)", 0, 0, [(4, 1, 0x80000, 0)], real=False)]
    g = Graph(nodes, 1, 5)
    assert no_code(g, 3) and not no_code(g, 2)
    h = drop_node(g.copy(), 3)
    assert h.edges[(2, 4, "drop")][0] == 2 and 3 not in h.nodes
    assert seq_for(g, [4, 2]) == [1, 4, 3, 2, 5]
    assert retail_nodes(["a", "b", "a"], ["a", "a", "b"], [10, 11, 12]) == [10, 12, 11]
    assert retail_nodes(["a"], ["c"], [1]) is None
    assert place({0: (0, 7), 2: (0, 8), 3: (1, 9)}, 2) == {0: None, 1: (3, 3, {3: 9})}
    return True


def dump_edges(regions, region=None, out=print):
    """Each region's nodes in input order with their incoming edges: `#pred:latency/kind` (kind hex: 1 a register
    true dependence, 0x20/0x40/0x80 the memory kinds, 0x80000 an edge to the exit; `s` after the kind marks a soft
    edge), and each node's opcode, latency, issue cost, height and priority; then the real scheduler's picks as
    `#node@cycle`. The entry and exit nodes and edges from the entry are left out."""
    for reg in regions:
        if region is not None and reg["region"] != region:
            continue
        g = Graph.from_log(reg)
        hs = g.heights()
        out("region %d (%d nodes%s)" % (reg["region"], len(g.nodes) - 2, ", x87" if reg.get("fp") else ""))
        for a in sorted(g.nodes, key=lambda x: g.seq[x]):
            n = g.node[a]
            if a in (g.entry, g.exit):
                continue
            ed = ["%s:%d/%x%s" % (tag(g, p), v[0], v[1], "s" if v[2] else "") for p, v in g.preds(a)
                  if p in g.node and p != g.entry]
            out("  %-4s op%-4x lat%d cost%d h%-3d prio %#-8x %s%-36s %s" % (
                tag(g, a), n.get("op", 0), n.get("lat", 0), n.get("cost", 0), hs[a], n.get("prio", 0),
                "" if n.get("real") else "(no code) ", n["text"][:36], " ".join(ed)))
        out("  picks: " + " ".join("%s@%d" % (tag(g, int(p["addr"])), p.get("cycle", -1)) for p in reg["picks"]
                                   if int(p["addr"]) in g.node))


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("targets", nargs="*", help="function addresses (or names)")
    ap.add_argument("--region", type=int, help="only this region (c2trace --sched's numbering)")
    ap.add_argument("--verbose", action="store_true", help="print each differing region's order on both sides")
    ap.add_argument("--fresh", action="store_true", help="trace again even when build/schedwant has the log")
    ap.add_argument("--trial", help="a variant of the definition (tools/trial.py's input): trace it and say "
                                    "whether each first diverging pair now goes in retail's order")
    ap.add_argument("--probe", action="store_true", help="check a tie with the real scheduler (one compile more)")
    ap.add_argument("--json", help="write the results to this file")
    ap.add_argument("--edges", action="store_true", help="dump each region's nodes and incoming edges (latency, "
                                                         "kind) and the traced picks, instead of the analysis")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args(argv)
    if a.selftest:
        print(_selftest())
        return 0
    if not a.targets:
        ap.error("name a function")
    if a.edges:
        for t in a.targets:
            addr = int(t, 16)
            regions, _, fname = load_trace(addr, a.fresh)
            print("%s 0x%X" % (fname, addr))
            dump_edges(regions, a.region)
        return 0
    import c2order
    listings = c2order.Listings(a.targets)
    results = []
    for t in a.targets:
        r = describe(t, listings, a.region, a.verbose, fresh=a.fresh, probe=a.probe)
        results.append(r)
        if a.trial:
            addr = int(r["addr"], 16)
            regions, _, _ = load_trace(addr)
            print("")
            print("  trial %s:" % a.trial)
            trial_report(r["regions"], regions, trial_trace(addr, a.trial))
    if a.json:
        Path(a.json).write_text(json.dumps(results, indent=1), encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
