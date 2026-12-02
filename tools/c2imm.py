"""c2imm: the global allocator's immediate table, and the declaration counts at which a function's candidate ids move.

    python tools/c2imm.py 0x59D5B0                  # the table at k = 0 and the predicted edges for k = 0..63
    python tools/c2imm.py 0x59D5B0 --k 9 --top      # with 9 dummy declarations at the top of the unit's file
    python tools/c2imm.py 0x59D5B0 --measure        # also compile every k and compare the measured edges
    python tools/c2imm.py C:/scratch/dial.cpp dial --flags "/O2" --measure

VC6 SP5's C2.DLL (8966) numbers the register candidates of a function (+0x1C, the id the worklist ties on) in three
steps (docs/c2-backend.md, "Candidate ids and the declaration count"):

1. sub_1072795A walks the tuples; each integer constant, address `&x` or code address that can be held in a register
   goes through sub_10727F41, which hashes it into one of 64 buckets (0x1079D750): a constant by `value % 64`, an
   address by the front end's symbol number of x (the c1 record's +0x28) `% 64`. A new one is pushed at the head of
   its bucket and gets a candidate at once (sub_10723758: the next id, 0x1079D74C).
2. sub_1072F55D walks buckets 0..63, each chain from its head, and frees every immediate referenced fewer than once
   (its info's +0x14) through sub_10724A85, which keeps the id and pushes the record on the free list (0x107AE038).
3. The variables' webs then get their candidates in the symbol pool's order (sub_1072F55D's second loop), and
   sub_10723758 takes the free list first, last freed first: the freed ids go to the first webs in the reverse of the
   walk's order.

The worklist (sub_1072158F) inserts the candidates in increasing id and puts a new one before its equals
(sub_10731D21), so of two candidates equal in priority and last write the larger id pops first. A declaration added
before the function moves the symbol number of every symbol the front end creates after it, so an address
immediate's bucket moves with the count, and the walk's order changes when one crosses another: predicted here from
the table at k and k + 1 (an immediate whose number grew by one moves; the others stay).

4. After colouring, the split rounds and the frame walk turn the ids into code in two places (replay_ids and
   predict_state below): the reloads of one edge stand in ascending piece id (sub_10724689), and the frame list
   (sub_1073C7E4) orders two locals equal in size and references by the tuple at which each reached its count, which
   for two locals reloaded at the same edges is the order of their pieces' ids.

The output: the table (bucket, chain position, kind, name, symbol number, id, references, freed or kept, moving or
not), the free order and the ids each web took, the tied pops, the frame list as the packer gets it, whether the
replay of the traced allocator reproduces the traced ids and frame list, the reloads at one edge, and the predicted
byte edges: the k at which the frame list or a reload group changes order, with what swaps there. For an annotated
function the exact window follows from one compile per predicted state (two or three in all). --pair A/B prints the
k at which local A precedes B in the frame list (or A's reload precedes B's; for other names, A's first web's id is
below B's). --measure compiles every k and prints where the walk, the web ids, the pops, the frame list and the
function's bytes really change, the exact k, and whether the predicted byte edges and window are the measured ones.
--save writes the trace as test data (tools/tests/data/c2imm_*.json).

A report only: scratch copies live under build/c2imm/ and are deleted; src/ is never edited. A dummy declaration
that lands a window is a clue to the original's declarations, never a fix (AGENTS.md, "Declaration-count walls").
"""
import argparse
import concurrent.futures
import os
import shutil
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import c2dbg  # noqa: E402
import vc6  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build" / "c2imm"
C2_BASE = 0x10700000

IMM_BUCKETS = 0x1079D750    # 64 chain heads (sub_10727F41), cleared per function in sub_10726D75
IMM_WALK = 0x1072F55D       # sub_1072F55D(ecx): the walk over the buckets, then the variables' candidates
IMM_FREE = 0x1072F5E0       # call sub_10724A85: esi = immediate record, edi = its candidate (freed, id kept)
WEB_NEW = 0x1072F60A        # after sub_10723758 in the second loop: eax = new candidate, ebx = the variable's symbol
RA_POP = 0x1072FDFF         # the global allocator's pop: esi = candidate
PACK_FRAME = 0x1074B617     # the frame packer (docs/c2-backend.md, "Frame layout"): its list of locals in memory
FRAME_LOCALS = 0x1079F220   # first local, chained at +0x2C (an operand record: +0x38 its frame id)
GRG_NEW = 0x10723758         # GrgNewGlobreg: the free list's head (0x107AE038, chained at +0x2C), else the counter
GRG_FREE = 0x10724A85        # ColRemoveGlobregFromHashTable: ecx = the record retired (its id kept, pushed on the list)
FREE_HEAD = 0x107AE038
RSG_PIECES = (0x10721465, 0x10721530)   # RewriteSplitGlobregs after sub_10723758: eax = new piece, ebp = parent
SPLIT_ROUND = 0x107204D6     # ColProcessSplitGlobregs(fn, edx = the split set, class)
ENTER_GROUP = 0x10724718     # GrgAirlockEnterloads: the first sub_1070260e over one edge's set of reloads
CMD_ENTER = 0x107249B8       # CmdInsertEnter(ecx = home, edx = piece, [esp+4] = insertion point): eax = the tuple
ENTER_GROUP_RETS = (0x10724946, 0x1072498A)   # its two calls in GrgAirlockEnterloads (an immediate's, a piece's)
FRAME_COUNT = 0x1073C7E4     # the frame list's insertion: ecx = local, edx = references to add; ebx = sub_10733E75's tuple
LEAF_KIND = {7: "const", 3: "addr", 4: "code"}
PROBES = {"extern": "extern int ctxScanProbe%d;", "typedef": "typedef int ctxScanProbe%d;"}
PROBE = PROBES["extern"]


# --- the pure part (tools/tests/test_c2imm.py) -----------------------------------------------------------------------

def walk_order(imms, shift=0):
    """The ids the bucket walk frees, in its order, with every movable immediate's number moved by `shift`.

    imms: [{id, bucket, number (None for a constant), movable, freed}]. A bucket's chain is walked from its head, the
    immediate made last (the larger id) first."""
    def bucket(m):
        return (m["number"] + shift) % 64 if m["movable"] else m["bucket"]
    freed = [m for m in imms if m["freed"]]
    return [m["id"] for m in sorted(freed, key=lambda m: (bucket(m), -m["id"]))]


def predicted_edges(imms, lo=0, hi=63):
    """The k in lo+1..hi at which the walk's order differs from k-1's (k counted from the table's own k = lo)."""
    edges, prev = [], walk_order(imms, 0)
    for k in range(lo + 1, hi + 1):
        cur = walk_order(imms, k - lo)
        if cur != prev:
            edges.append(k)
        prev = cur
    return edges


def web_ids(imms, webs, shift=0):
    """The ids the variables' webs get with the movable numbers moved by `shift`: the first len(freed) webs take the
    free list last freed first, the others keep their fresh ids. webs: [(id, name)] in creation order at shift 0."""
    order = list(reversed(walk_order(imms, shift)))
    return [(order[i] if i < len(order) else wid, name) for i, (wid, name) in enumerate(webs)]


def swapped_pairs(before, after):
    """Pairs of webs (by position) whose id order differs between two assignments: [(name_a, name_b)]."""
    out = []
    for i in range(len(before)):
        for j in range(i + 1, len(before)):
            if (before[i][0] < before[j][0]) != (after[i][0] < after[j][0]):
                out.append((before[i][1], before[j][1]))
    return out


def mark_movable(base, plus_one):
    """Mark each immediate of `base` (a table at k) movable when its number at k + 1 is one more. Immediates are paired
    by kind, name and id (the ids are their creation order, the same in both)."""
    nxt = {(m["kind"], m["name"], m["id"]): m for m in plus_one}
    for m in base:
        o = nxt.get((m["kind"], m["name"], m["id"]))
        m["movable"] = bool(o is not None and m["number"] is not None and o["number"] == m["number"] + 1)
    return base


def ranges(ks):
    out = []
    for k in ks:
        if out and k == out[-1][1] + 1:
            out[-1][1] = k
        else:
            out.append([k, k])
    return ",".join("%d" % a if a == b else "%d-%d" % (a, b) for a, b in out) or "none"


# --- the allocator's records, replayed at another count ------------------------------------------------------------
#
# The trace of one compile (AllocTrace) is a stream of events: "new" (sub_10723758 made a record: its pointer, id,
# return address and, for a split piece, its parent), "free" (sub_10724A85 retired one), "round" (a split round,
# sub_107204D6, begins), "group" (sub_10724689 starts the reloads of one edge), "enter" (sub_107249B8 made a reload
# tuple for a piece) and "frame" (sub_1073C7E4 counted a reference of a local in memory, with the tuple holding it).
# Nothing the allocator decides there reads an id except three orders, so the same stream with those three orders
# redone gives every record's id, every reload group's order and the frame list at another count:
#   1. the bucket walk's frees (walk_order);
#   2. a split round's pieces: sub_107204D6 hands the parents to NewLiveRanges (sub_10720BC8) in ascending id, each
#      parent's pieces made in a row, and retires the parents in ascending id after RewriteSplitGlobregs
#      (sub_107211B8);
#   3. the reloads of one edge: sub_10724689 walks the set of pieces live into the block and not out of the
#      predecessor in ascending id and inserts each reload at the same point, before the ones made after it, so they
#      stand in the tuples (and in the frame walk, sub_10733E75) in ascending id.
# The ids come from a counter (0x1079D74C) and a free list (0x107AE038, last freed first): replay_ids.

WALK_FREE_RET = 0x1072F5E5      # sub_1072F55D's call of sub_10724A85 (the bucket walk)
ROUND_FREE_RET = 0x10720628     # sub_107204D6's call of sub_10724A85 (a split round's parents)
NLR_PIECE_RET = 0x10720D43      # NewLiveRanges' call of sub_10723758 (one piece per connected region)


def index_records(events):
    """Give every record made in the stream a logical index (its creation rank) and resolve the pointers of the
    other events to it: new["idx"], free["idx"], new["pidx"] (a piece's parent), enter["pidx"] (the piece)."""
    live, by_id, n = {}, {}, 0
    for e in events:
        if e["t"] == "new":
            e["pidx"] = live.get(e.get("parent"))
            e["idx"] = n
            live[e["ptr"]] = by_id[e["id"]] = n
            n += 1
        elif e["t"] == "free":
            e["idx"] = live.get(e["ptr"])
        elif e["t"] == "enter":
            e["pidx"] = live.get(e["piece"]) if e.get("piece") else by_id.get(e.get("cand_id"))
    return n


def replay_ids(events, walk_free_ids=None):
    """{idx: id} for every record of an indexed stream, with the bucket walk's frees in the order of the ids
    `walk_free_ids` (their ids at the traced count; None keeps the traced order). The immediates are made first, from
    an empty free list, so their ids are the same at every count."""
    ids, free, counter = {}, [], [1]
    by_id = {}

    def make(e):
        if free:
            ids[e["idx"]] = free.pop()
        else:
            ids[e["idx"]] = counter[0]
            counter[0] += 1

    i = 0
    while i < len(events):
        e = events[i]
        if e["t"] == "new" and e.get("ret") != NLR_PIECE_RET:
            make(e)
            by_id.setdefault(e["id"], e["idx"])
        elif e["t"] == "free" and e.get("ret") == WALK_FREE_RET:
            j = i
            while j < len(events) and events[j]["t"] == "free" and events[j].get("ret") == WALK_FREE_RET:
                j += 1
            block = [x["idx"] for x in events[i:j]]
            if walk_free_ids is not None:
                block = [by_id[x] for x in walk_free_ids]
            free.extend(ids[x] for x in block)
            i = j
            continue
        elif e["t"] == "new":
            # a split round's pieces: every NewLiveRanges piece of the round, parents in ascending id
            j, pieces = i, []
            while j < len(events) and events[j]["t"] == "new" and events[j].get("ret") == NLR_PIECE_RET:
                pieces.append(events[j])
                j += 1
            order = sorted({p["pidx"] for p in pieces}, key=lambda x: ids[x])
            for parent in order:
                for p in pieces:
                    if p["pidx"] == parent:
                        make(p)
            i = j
            continue
        elif e["t"] == "free" and e.get("ret") == ROUND_FREE_RET:
            j = i
            while j < len(events) and events[j]["t"] == "free" and events[j].get("ret") == ROUND_FREE_RET:
                j += 1
            free.extend(sorted(ids[x["idx"]] for x in events[i:j]))
            i = j
            continue
        elif e["t"] == "free":
            free.append(ids[e["idx"]])
        i += 1
    return ids


def frame_units(events):
    """The frame walk's references grouped by tuple: [(tuple, [frame events])] in walk order."""
    units = []
    for e in events:
        if e["t"] == "frame":
            if units and units[-1][0] == e["tuple"]:
                units[-1][1].append(e)
            else:
                units.append((e["tuple"], [e]))
    return units


def reload_groups(events):
    """{group: [(tuple, piece idx)]} for the reloads sub_10724689 made, one group per edge, in creation order. A
    tuple's memory is reused once it is deleted, so a tuple belongs to the last reload made at its address, and the
    frame walk's reference belongs to it only when the tuple is still a reload there."""
    out, g, last = {}, None, {}
    for e in events:
        if e["t"] == "group":
            g = len(out)
            out[g] = []
        elif e["t"] == "enter":
            last[e["tuple"]] = (g if e.get("group") else None, e["pidx"], e.get("home"))
    for t, (grp, p, home) in last.items():
        if grp is not None:
            out[grp].append((t, p, home))
    return out


def reload_tuples(events):
    """{tuple: (group, piece idx, home)} for the grouped reloads."""
    return {t: (g, p, home) for g, members in reload_groups(events).items() for t, p, home in members}


def is_reload(member, evs):
    """A frame walk unit is the reload made at its address when it reads that reload's home (the address may since
    hold another tuple)."""
    home = member[2]
    return home is None or any(e["local"] == home for e in evs)


def permuted_units(events, ids):
    """The frame walk's units with the units of every reload group placed in ascending id (rule 3 above)."""
    units = frame_units(events)
    where = reload_tuples(events)
    slots = {}
    for n, (t, evs) in enumerate(units):
        if t in where and is_reload(where[t], evs):
            slots.setdefault(where[t][0], []).append(n)
    out = list(units)
    for g, ns in slots.items():
        members = sorted((units[n] for n in ns), key=lambda u: ids.get(where[u[0]][1], 0))
        for n, u in zip(ns, members):
            out[n] = u
    return out


def frame_list(units):
    """sub_1073C7E4 over the counted references: sorted by size ascending; within a size a new local goes last, and
    one whose count grows moves ahead of the locals with fewer references. [local pointer] in list order."""
    lst = []          # [ptr, size, refs]
    for _, evs in units:
        for e in evs:
            p, size, c = e["local"], e["size"], e.get("count", 1)
            for i, x in enumerate(lst):
                if x[0] == p:
                    x[2] += c
                    j = i
                    while j > 0 and lst[j - 1][1] == size and lst[j - 1][2] < x[2]:
                        j -= 1
                    lst.insert(j, lst.pop(i))
                    break
            else:
                at = next((i for i, x in enumerate(lst) if x[1] > size), len(lst))
                lst.insert(at, [p, size, c])
    return [x[0] for x in lst]


def group_orders(events, ids, counted):
    """The order of every reload group's tuples that the frame walk counts, by piece idx, ascending id."""
    out = []
    for g, members in sorted(reload_groups(events).items()):
        kept = [p for t, p, _ in members if t in counted]
        if len(kept) > 1:
            out.append(tuple(sorted(kept, key=lambda p: ids.get(p, 0))))
    return tuple(out)


def predict_state(events, ids, keep):
    """(frame list, reload orders) at the ids `ids`: what the count changes in the function's code."""
    units = permuted_units(events, ids)
    where = reload_tuples(events)
    counted = {t for t, evs in units if t in where and is_reload(where[t], evs)}
    order = tuple(p for p in frame_list(units) if p in keep)
    return order, group_orders(events, ids, counted)


def predicted_states(events, imms, keep, lo, hi):
    """{k: (frame list, reload orders)} for k in lo..hi, from the stream traced at lo and its immediate table."""
    index_records(events)
    return {k: predict_state(events, replay_ids(events, walk_order(imms, k - lo)), keep) for k in range(lo, hi + 1)}


def state_edges(states):
    ks = sorted(states)
    return [k for p, k in zip(ks, ks[1:]) if states[k] != states[p]]


def state_changes(before, after, local_name, piece_name):
    """What differs between two states, by name: frame-list pairs that swap and reload pairs that swap."""
    out = []
    pos = {p: i for i, p in enumerate(after[0])}
    for i, x in enumerate(before[0]):
        for y in before[0][i + 1:]:
            if x in pos and y in pos and pos[x] > pos[y]:
                out.append("frame %s/%s" % (local_name(x), local_name(y)))
    for g0, g1 in zip(before[1], after[1]):
        if g0 != g1:
            out.append("reloads %s -> %s" % (" ".join(map(piece_name, g0)), " ".join(map(piece_name, g1))))
    return out


def exact_window(states, verdict):
    """The k whose state is a state `verdict(k)` found exact, compiling one k per distinct state: (exact ks, the k
    compiled)."""
    first = {}
    for k in sorted(states):
        first.setdefault(states[k], k)
    exact_states = {st for st, k in first.items() if verdict(k)}
    return [k for k in sorted(states) if states[k] in exact_states], sorted(first.values())


# --- tracing -------------------------------------------------------------------------------------------------------

class Trace:
    """Per compiled function (decorated name): the immediate table, the walk's frees, the webs' ids, the pops."""

    def __init__(self):
        self.funcs = {}
        self.base = None

    def rel(self, a):
        return a - C2_BASE + self.base

    def fn(self, ctx):
        name = c2dbg.current_function(ctx)
        return self.funcs.setdefault(name, {"imms": [], "freed": [], "webs": [], "pops": [], "frame": [],
                                            "frame_ptrs": [], "events": []})

    def name_of_ssr(self, ctx, ssr):
        try:
            return ctx.cstr(ctx.u32(ssr + 0x18)) if ssr else None
        except OSError:
            return None

    def imm_label(self, ctx, rec):
        """An immediate record (kind 0xD) by what it holds: `#value`, `&name` or `code name`."""
        try:
            leaf = ctx.u32(rec + 0x28)
            kind = ctx.u8(leaf + 8)
            if kind == 7:
                return "#%d" % ctx.s32(leaf + 0x18)
            sym = ctx.u32(leaf + 0x14)
            ssr = ctx.u32(ctx.u32(sym + 8)) if kind == 3 else sym
            return ("&" if kind == 3 else "code ") + (self.name_of_ssr(ctx, ssr) or "?")
        except OSError:
            return "const"

    def on_walk(self, dbg, ctx):
        f = self.fn(ctx)
        f["imms"] = []
        for b in range(64):
            rec, pos = ctx.u32(self.rel(IMM_BUCKETS) + 4 * b), 0
            while rec and pos < 10000:
                info, leaf = ctx.u32(rec + 0x30), ctx.u32(rec + 0x28)
                kind = ctx.u8(leaf + 8)
                cand = ctx.u32(info + 0xC)
                m = {"bucket": b, "pos": pos, "kind": LEAF_KIND.get(kind, "kind%d" % kind),
                     "refs": ctx.s32(info + 0x14), "id": ctx.u32(cand + 0x1C) if cand else None,
                     "number": None, "name": None, "value": None, "movable": False}
                if kind == 7:
                    m["value"] = ctx.s32(leaf + 0x18)
                    m["name"] = str(m["value"])
                else:
                    sym = ctx.u32(leaf + 0x14)
                    ssr = ctx.u32(ctx.u32(sym + 8)) if kind == 3 else sym
                    m["number"] = ctx.u32(ssr + 0x28)
                    m["name"] = self.name_of_ssr(ctx, ssr)
                m["freed"] = m["refs"] < 1
                f["imms"].append(m)
                rec, pos = ctx.u32(rec + 0x2C), pos + 1

    def on_free(self, dbg, ctx):
        self.fn(ctx)["freed"].append(ctx.u32(ctx.edi + 0x1C))

    def on_web(self, dbg, ctx):
        ssr = ctx.u32(ctx.ebx)
        self.fn(ctx)["webs"].append((ctx.u32(ctx.eax + 0x1C), self.name_of_ssr(ctx, ssr) or "temp"))

    def on_pop(self, dbg, ctx):
        c = ctx.esi
        op = ctx.u32(c)
        kind = ctx.u8(op + 4) if op else 0
        name = self.imm_label(ctx, op) if kind == 0xD else (self.name_of_ssr(ctx, ctx.u32(op)) if op else None) or "temp"
        self.fn(ctx)["pops"].append((ctx.u32(c + 0x1C), name, ctx.s32(c + 0xC), ctx.u32(c + 0x40)))

    def on_frame(self, dbg, ctx):
        f, a, n = self.fn(ctx), ctx.u32(self.rel(FRAME_LOCALS)), 0
        f["frame"], f["frame_ptrs"] = [], []
        while a and n < 4096:
            f["frame_ptrs"].append(a)
            rec = ctx.u32(a)
            f["frame"].append(((self.name_of_ssr(ctx, rec) if rec else None) or "temp", ctx.u32(a + 0x38),
                               ctx.s32(a + 0x20), ctx.s32(a + 0x34)))
            a, n = ctx.u32(a + 0x2C), n + 1

    # the allocator's records (replay_ids) and the frame walk's references (frame_list)
    def va(self, a):
        return a - self.base + C2_BASE

    def on_new(self, dbg, ctx):
        e = {"t": "new", "ret": self.va(ctx.u32(ctx.esp)), "free": ctx.u32(self.rel(FREE_HEAD)) != 0, "ptr": None}
        self.fn(ctx)["events"].append(e)
        ctx.on_return(lambda d, c: self.fill(e, c))

    def fill(self, e, ctx):
        if e["ptr"] is None:
            e["ptr"], e["id"] = ctx.eax, ctx.u32(ctx.eax + 0x1C)
            try:
                op = ctx.u32(ctx.eax)
                kind = ctx.u8(op + 4) if op else 0
                e["name"] = (self.imm_label(ctx, op) if kind == 0xD else
                             (self.name_of_ssr(ctx, ctx.u32(op)) if op else None)) or "temp"
            except OSError:
                e["name"] = "?"

    def on_piece(self, parent_reg):
        def h(dbg, ctx):
            ev = [e for e in self.fn(ctx)["events"] if e["t"] == "new"]
            if ev:
                self.fill(ev[-1], ctx)
                ev[-1]["parent"] = getattr(ctx, parent_reg)
        return h

    def on_release(self, dbg, ctx):
        self.fn(ctx)["events"].append({"t": "free", "ptr": ctx.ecx, "id": ctx.u32(ctx.ecx + 0x1C),
                                       "ret": self.va(ctx.u32(ctx.esp))})

    def on_round(self, dbg, ctx):
        self.fn(ctx)["events"].append({"t": "round"})

    def on_group(self, dbg, ctx):
        self.fn(ctx)["events"].append({"t": "group"})

    def on_enter(self, dbg, ctx):
        ret = self.va(ctx.u32(ctx.esp))
        # the call before colouring (Enterloads) names the candidate by its id (esi), the one after by the piece
        e = {"t": "enter", "piece": ctx.edx if ret == ENTER_GROUP_RETS[1] else None, "ret": ret,
             "group": ret in ENTER_GROUP_RETS, "tuple": None, "cand_id": ctx.esi if ret == ENTER_GROUP_RETS[0] else None,
             "home": ctx.u32(ctx.ecx + 0x34) or ctx.ecx}
        self.fn(ctx)["events"].append(e)

        def done(d, c):
            e["tuple"] = c.eax
        ctx.on_return(done)

    def on_count(self, dbg, ctx):
        loc = ctx.ecx
        rec = ctx.u32(loc)
        self.fn(ctx)["events"].append({
            "t": "frame", "local": loc, "tuple": ctx.ebx, "size": ctx.s32(loc + 0x20), "count": ctx.edx,
            "name": (self.name_of_ssr(ctx, rec) if rec else None) or "temp", "ret": self.va(ctx.u32(ctx.esp)),
            })

    def install(self, dbg, base):
        self.base = base
        for addr, h in ((IMM_WALK, self.on_walk), (IMM_FREE, self.on_free), (WEB_NEW, self.on_web),
                        (RA_POP, self.on_pop), (PACK_FRAME, self.on_frame),
                        (GRG_NEW, self.on_new), (NLR_PIECE_RET, self.on_piece("ebx")),
                        (RSG_PIECES[0], self.on_piece("ebp")), (RSG_PIECES[1], self.on_piece("ebp")),
                        (GRG_FREE, self.on_release), (SPLIT_ROUND, self.on_round), (ENTER_GROUP, self.on_group),
                        (CMD_ENTER, self.on_enter), (FRAME_COUNT, self.on_count)):
            dbg.add(self.rel(addr), h)


def scratch_command(target, k, top, flags, workdir):
    """(argv, obj, entry) compiling the target with k dummy declarations, from a scratch copy under workdir."""
    import ctxscan
    import decomp
    d = workdir / ("k%d" % k)
    d.mkdir(parents=True, exist_ok=True)
    obj = d / "probe.obj"
    if os.path.isfile(target):
        path = Path(target).resolve()
        lines = path.read_text(encoding="latin-1").split("\n")
        src = d / path.name
        with open(src, "w", encoding="latin-1", newline="") as f:
            f.write("\n".join([PROBE % j for j in range(k)] + lines))
        lang = "/Tp" if path.suffix.lower() == ".cpp" else "/Tc"
        args = ["/nologo", "/c", *flags, "/I", str(path.parent), lang, str(src), "/Fo" + str(obj)]
        return [str(vc6.COMPILERS[None] / "CL.EXE"), *args], obj, None
    addr = int(target, 16)
    unit, path, entry = ctxscan.find_entry(addr)
    if entry is None:
        raise SystemExit("0x%X: no annotated function at this address" % addr)
    if decomp.compiler_of(path) is not None:
        raise SystemExit("unit %s is not built with SP5: c2imm reads SP5's C2.DLL only" % unit)
    lines = decomp.source_text(path).split("\n")
    at = ctxscan.insertion_line(lines, entry, top or Path(entry.path) != path)
    src = d / path.name
    with open(src, "w", encoding="latin-1", newline="") as f:
        f.write("\n".join(lines[:at] + [PROBE % j for j in range(k)] + lines[at:]))
    args = decomp.cl_args(unit, path, pch=d / "probe.pch")
    args = args[:1] + ["/I", str(path.parent)] + args[1:-1] + [str(src)]
    decomp.fresh_pch(args)
    return [str(vc6.COMPILERS[None] / "CL.EXE"), "/c", *args, "/Fo" + str(obj)], obj, entry


def decorated_of(obj, entry, fname, trace):
    """The traced function's decorated name: the annotation's symbol in the object, else a substring match."""
    if entry is not None and obj.exists():
        import coff
        import decomp
        s, _ = decomp.find_symbol(coff.Coff(obj.read_bytes()), entry)
        if s is not None:
            return s.name
    hits = [n for n in trace.funcs if n and fname and fname in (c2dbg.undecorate(n) or "")]
    return hits[0] if hits else None


def run_one(target, k, top, flags, fname, workdir):
    argv, obj, entry = scratch_command(target, k, top, flags, workdir)
    trace = Trace()
    dbg = c2dbg.Debugger(argv, env=vc6.env(), cwd=str(obj.parent))
    dbg.on_module("c2.dll", lambda base: trace.install(dbg, base))
    rc = dbg.run()
    name = decorated_of(obj, entry, fname, trace)
    code = None
    if entry is not None and obj.exists():
        import ctxscan
        if ctxscan.IMG is None:
            import decomp
            import pe
            ctxscan.IMG = pe.Image(decomp.target_image())
        pair, _ = ctxscan.masked_code(obj, entry)
        code = pair
    elif obj.exists() and name:
        # a scratch file: the function's own bytes, to tell where they change (no retail to be exact against)
        import coff
        c = coff.Coff(obj.read_bytes())
        for s in c.symbols.values():
            if s.name == name and s.defined:
                lo_, hi_ = c.function_extent(s)
                code = (c.section(s.section).data[lo_:hi_], None)
                break
    return rc, name, trace.funcs.get(name), code


def show_table(say, f):
    say("  immediates (bucket walk order; refs < 1 freed):")
    say("    %-6s %-3s %-5s %-32s %6s %4s %5s  %s" % ("bucket", "pos", "kind", "name", "number", "id", "refs", ""))
    for m in f["imms"]:
        say("    %-6d %-3d %-5s %-32s %6s %4s %5d  %s%s" % (
            m["bucket"], m["pos"], m["kind"], (m["name"] or "?")[:32],
            "-" if m["number"] is None else m["number"], m["id"], m["refs"],
            "freed" if m["freed"] else "kept", ", moves" if m["movable"] else ""))
    say("  freed in order: %s  (free list, popped first: %s)" % (
        " ".join(map(str, f["freed"])) or "-", " ".join(map(str, reversed(f["freed"]))) or "-"))
    reused = set(f["freed"])
    say("  webs: %s" % " ".join("%s=%d%s" % (n, i, "*" if i in reused else "") for i, n in f["webs"]))


def pair_lines(x, y, f0, states, lo, hi, local_name, piece_name):
    """--pair X/Y: the k at which local X precedes Y in the frame list, X's reload precedes Y's, and (for names that
    are neither) X's first web's id is below Y's."""
    out = []
    locs = {local_name(p): p for p in f0["frame_ptrs"]}
    if x in locs and y in locs:
        ks = [k for k in range(lo, hi + 1) if states[k][0].index(locs[x]) < states[k][0].index(locs[y])]
        out.append("%s before %s in the frame list at k = %s" % (x, y, ranges(ks)))
    ks, found = [], False
    for k in range(lo, hi + 1):
        for g in states[k][1]:
            names = [piece_name(i) for i in g]
            if x in names and y in names:
                found = True
                if names.index(x) < names.index(y):
                    ks.append(k)
                break
    if found:
        out.append("%s's reload before %s's at k = %s" % (x, y, ranges(ks)))
    if out:
        return out
    names = [n.lstrip("_") for _, n in f0["webs"]]
    if x not in names or y not in names:
        return ["no local, reload or web named %s" % (x if x not in names else y)]
    i, j = names.index(x), names.index(y)
    ks = [k for k in range(lo, hi + 1) if (lambda w: w[i][0] < w[j][0])(web_ids(f0["imms"], f0["webs"], k - lo))]
    return ["id(%s) < id(%s) (first webs) at k = %s" % (x, y, ranges(ks))]


def tie_pairs(pops):
    """Adjacent pops equal in priority and last write: the pairs the id decides."""
    return [(a, b) for a, b in zip(pops, pops[1:]) if a[2] == b[2] and a[3] == b[3]]


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("target", help="an annotated address (0x59D5B0) or a scratch .c/.cpp file")
    ap.add_argument("function", nargs="?", help="for a scratch file: a substring of the undecorated name")
    ap.add_argument("--k", type=int, default=0, help="dummy declarations at the table's compile (0)")
    ap.add_argument("--top", action="store_true", help="insert them at the top of the unit's file")
    ap.add_argument("--flags", default="/O2 /GX", help="flags for a scratch file")
    ap.add_argument("--measure", action="store_true", help="compile every k of the range and compare")
    ap.add_argument("--range", nargs=2, type=int, default=None, metavar=("LO", "HI"), help="k range (k .. k+63)")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 4) // 2))
    ap.add_argument("--probe", choices=sorted(PROBES), default="extern", help="the dummy declaration (extern)")
    ap.add_argument("--pops", action="store_true", help="print the allocator's pops at k")
    ap.add_argument("--save", metavar="JSON", help="write the traced table, event stream and frame list (test data)")
    ap.add_argument("--pair", action="append", metavar="A/B",
                    help="print the k at which web A's id is below web B's (the first web of each name)")
    a = ap.parse_args(argv)
    global PROBE
    PROBE = PROBES[a.probe]
    target = a.target if not os.path.isfile(a.target) else str(Path(a.target).resolve())
    flags = a.flags.split()
    lo, hi = a.range or (a.k, a.k + 63)
    workdir = OUT / ("%s_%d" % (Path(target).stem if os.path.isfile(target) else target, os.getpid()))
    say = print
    try:
        rc, name, f0, code0 = run_one(target, lo, a.top, flags, a.function, workdir)
        if f0 is None:
            raise SystemExit("the traced function was not found (cl exited %d)" % rc)
        _, _, f1, _ = run_one(target, lo + 1, a.top, flags, a.function, workdir)
        mark_movable(f0["imms"], f1["imms"] if f1 else [])
        say("%s  k=%d%s" % (c2dbg.undecorate(name), lo, " (top of file)" if a.top else ""))
        show_table(say, f0)
        ties = tie_pairs(f0["pops"])
        say("  tied pops (equal priority and last write; the larger id pops first): %s" % (
            "; ".join("%s#%d/%s#%d prio %d" % (x[1], x[0], y[1], y[0], x[2]) for x, y in ties) or "none"))
        say("  frame list (packing order; size/refs): %s" % " ".join("%s#%d(%d/%d)" % x for x in f0["frame"]))
        events, keep = f0["events"], set(f0["frame_ptrs"])
        index_records(events)
        if a.save:
            import json
            with open(a.save, "w", encoding="utf-8", newline="") as fh:
                json.dump({"function": name, "k": lo, "top": a.top, "imms": f0["imms"], "frame": f0["frame"],
                           "frame_ptrs": f0["frame_ptrs"], "events": events}, fh, separators=(",", ":"))
        traced = {e["idx"]: e["id"] for e in events if e["t"] == "new"}
        base_ids = replay_ids(events)
        base_state = predict_state(events, base_ids, keep)
        replay_ok = base_ids == traced and list(base_state[0]) == list(f0["frame_ptrs"])
        say("  replay at k=%d: %s" % (lo, "the traced ids and frame list reproduced" if replay_ok else
                                      "DIFFERS from the trace (the prediction below is not reliable)"))
        states = predicted_states(events, f0["imms"], keep, lo, hi)
        fpos = {p: i for i, p in enumerate(f0["frame_ptrs"])}
        fname = dict(zip(f0["frame_ptrs"], (x[0] for x in f0["frame"])))
        pname = {e["idx"]: e.get("name", "?") for e in events if e["t"] == "new"}

        def local_name(ptr):
            n = fname.get(ptr, "?").lstrip("_")
            return "%s@%d" % (n, fpos[ptr]) if n == "temp" else n

        def piece_name(idx):
            return (pname.get(idx) or "?").lstrip("_")
        say("  reloads at one edge, in ascending id (the frame walk's order): %s" % (
            "; ".join(" ".join("%s#%d" % (piece_name(i), base_ids[i]) for i in g) for g in base_state[1]) or "none"))
        bedges = state_edges(states)
        say("  predicted byte edges (frame list, reload order): %s" % (" ".join(map(str, bedges)) or "none"))
        for k in bedges:
            say("    k=%-3d %s" % (k, "; ".join(state_changes(states[k - 1], states[k], local_name, piece_name))))
        if a.pops:
            for p in f0["pops"]:
                say("    pop %-24s id %4d prio %6d last-def %5d" % (p[1], p[0], p[2], p[3]))
        pred = predicted_edges(f0["imms"], lo, hi)
        say("  predicted edges of the walk's order (k = %d..%d): %s" % (lo, hi, " ".join(map(str, pred)) or "none"))
        for k in pred:
            pairs = swapped_pairs(web_ids(f0["imms"], f0["webs"], k - 1 - lo), web_ids(f0["imms"], f0["webs"], k - lo))
            say("    k=%-3d webs whose id order swaps: %s" % (k, ", ".join("%s/%s" % p for p in pairs) or "none"))
        for spec in a.pair or ():
            x, _, y = spec.partition("/")
            for line in pair_lines(x, y, f0, states, lo, hi, local_name, piece_name):
                say("  predicted: " + line)
        window = None
        retail = code0 is not None and code0[1] is not None
        if retail and not a.measure:
            reps = sorted({k for k in (min(k_ for k_ in states if states[k_] == st) for st in set(states.values()))})
            verdicts = {lo: code0[0] == code0[1]}
            with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
                futs = {ex.submit(run_one, target, k, a.top, flags, a.function, workdir): k for k in reps if k != lo}
                for fu in concurrent.futures.as_completed(futs):
                    c = fu.result()[3]
                    verdicts[futs[fu]] = c is not None and c[0] == c[1]
            window, used = exact_window(states, lambda k: verdicts[k])
            say("  predicted exact at k: %s  (%d compiles, one per predicted state: k = %s)" % (
                ranges(window), len(used), " ".join(map(str, used))))
        if not a.measure:
            return 0
        results = {}
        with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
            futs = {ex.submit(run_one, target, k, a.top, flags, a.function, workdir): k for k in range(lo, hi + 1)}
            for fu in concurrent.futures.as_completed(futs):
                results[futs[fu]] = fu.result()
        walk_e, id_e, pop_e, code_e, frame_e = [], [], [], [], []
        exact = []
        for k in range(lo, hi + 1):
            _, _, f, code = results[k]
            if code is not None and code[0] == code[1]:
                exact.append(k)
            if k == lo or f is None:
                continue
            _, _, p, pcode = results[k - 1]
            if p is None:
                continue
            if f["freed"] != p["freed"]:
                walk_e.append(k)
            if f["webs"] != p["webs"]:
                id_e.append(k)
            if [(x[1], x[2]) for x in f["pops"]] != [(x[1], x[2]) for x in p["pops"]]:
                pop_e.append(k)
            if [x[0] for x in f["frame"]] != [x[0] for x in p["frame"]]:
                frame_e.append(k)
            if code is not None and pcode is not None and code[0] != pcode[0]:
                code_e.append(k)
        say("  measured edges: walk %s | web ids %s | pop order %s | frame list %s | bytes %s" % (
            " ".join(map(str, walk_e)) or "none", " ".join(map(str, id_e)) or "none",
            " ".join(map(str, pop_e)) or "none", " ".join(map(str, frame_e)) or "none",
            " ".join(map(str, code_e)) or "none"))
        if retail:
            say("  exact at k: %s" % ranges(exact))
        say("  prediction %s the measured walk edges" % ("matches" if pred == walk_e else "DIFFERS from"))
        say("  predicted byte edges %s the measured ones" % ("match" if bedges == code_e else "DIFFER from"))
        if retail:
            first = {}
            for k in range(lo, hi + 1):
                first.setdefault(states[k], k)
            pw = [k for k in range(lo, hi + 1) if first[states[k]] in exact]
            say("  predicted exact window (one k per state, read from the 64): %s, %s the measured" % (
                ranges(pw), "matches" if pw == exact else "DIFFERS from"))
    finally:
        shutil.rmtree(workdir, ignore_errors=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
