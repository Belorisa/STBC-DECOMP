"""Which change of numbers gives retail's inline verdicts: the solution space of an inline-budget wall.

    python tools/inlinewant.py 0x4E60C0 [-v] [--no-pairs] [--seconds S]   one function: record, replay, solve
    python tools/inlinewant.py --walls [--cached] [--only 0xA,0xB]         every open inline wall, one line each
    python tools/inlinewant.py --case FILE                                  a recorded case (the tests' fixtures)

For one function it

1. records afresh: compiles the function's unit under tools/c2trace.py's debugger and keeps the inline trace of
   exactly that function (by its decorated name) in build/inlinewant/<addr>.case.json, with retail's out-of-line
   calls from tools/callset.py (counts and code order). A c2trace run of any kind (--header-override included)
   leaves this file alone; --cached reuses it only while build/report.json and the unit's source are unchanged;
2. aligns retail's calls to our sites: per callee retail's out-of-line count, and where our own code calls in the
   trace's order (the IL order), retail's call sequence embedded into our site tree; each site that matters gets
   retail's verdict (in, out) or "either" where several embeddings fit (the alignment is ambiguous there);
3. replays our trace under the documented rule (docs/c2-backend.md, "Inline expansion") and checks that it
   reproduces every verdict, budget and share the compiler printed. If it doesn't, the rule or the trace is
   incomplete for this function and nothing below is printed;
4. searches the quantities that move the verdicts, alone and in pairs, for the windows that give retail's verdicts at
   all sites at once (retail's call sequence where the order is trusted, else its count per callee):
   own     the function's own cost (front-end tuples; a tuple is two budget units above the 1000 floor)
   cost X  one inline callee's cost, at every site of it
   sites@k free sites added (or free sites removed) at top-level position k: the divisor of every share before k
   spend@k budget units spent (or saved) just before top-level site k, without another site
   share P the nested budget of the expanded site P (the share its copy's sites spend from)
5. prints one line a worker can act on (the "need"), the line cards.py takes as `inlinewant: <need>`.

A site our trace calls out of line has no copy in the record; when it flips to expanded it borrows the sites of
another expansion of the same callee in the record (its IL is the same), else its own calls are unknown and the
result says "approx".
"""
import argparse
import copy
import hashlib
import io
import json
import re
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import c2inline  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
CASES = ROOT / "build" / "inlinewant"
FREE, TOTAL_CAP, FLOOR = c2inline.FREE, c2inline.TOTAL_CAP, c2inline.FLOOR
MAX_BORROW_DEPTH = 10


# --- the site tree -----------------------------------------------------------------------------------------------------

class Node:
    __slots__ = ("id", "path", "raw", "callee", "cost", "force", "kind", "children", "rec", "borrowed", "depth",
                 "limit", "parent")

    def __repr__(self):
        return "[%s] %s" % (c2inline.path_text(self.path), self.callee)


def static_kind(s, depth=None):
    """'static' for a rejection no budget changes (depth, argument count, refused after the gate), 'late' for a site
    charged but undone after the copy, else 'normal'."""
    why = s.get("why") or ()
    if depth is not None:
        if depth > s.get("limit", 8):
            return "static"
    elif any(w.startswith("depth ") for w in why):
        return "static"
    if s.get("args") is not None and s.get("params") is not None and s["args"] != s["params"]:
        return "static"
    if s["verdict"] == "reject" and not why:
        return "static"
    if s["verdict"] == "late":
        return "late"
    return "normal"


def build_tree(fn):
    """[Node] of fn's top level; every node of the tree in `nodes` (visiting order). A site expanded in our trace
    keeps its recorded copy; one out of line borrows another expansion's copy (`borrowed` children), or None."""
    tmpl = c2inline.templates([fn])
    nodes = []

    def make(sites, path, depth, parent, borrowed, stack):
        out = []
        for i, s in enumerate(sites):
            n = Node()
            n.id = len(nodes)
            nodes.append(n)
            n.path = path + (i + 1,)
            n.raw, n.callee, n.cost, n.force = s["raw"], s["callee"], s["cost"], bool(s["force"])
            n.depth = depth
            n.limit = s.get("limit", 8)
            n.kind = static_kind(s, depth if borrowed else None)
            n.rec = None if borrowed else s
            n.borrowed = borrowed
            n.parent = parent
            nested = s.get("nested")
            if n.kind != "normal":
                n.children = []
            elif nested is not None:
                n.children = make(nested, n.path, depth + 1, n, borrowed, stack + (n.raw,))
            elif not borrowed and s["verdict"] == "inline":
                n.children = []     # expanded with no sites of its own (the driver never descended)
            elif False:
                n.children = make(nested, n.path, depth + 1, n, borrowed, stack + (n.raw,))
            elif n.raw in tmpl and n.raw not in stack and len(stack) < MAX_BORROW_DEPTH:
                n.children = make(tmpl[n.raw], n.path, depth + 1, n, True, stack + (n.raw,))
            else:
                n.children = None
            out.append(n)
        return out

    top = make(fn["sites"], (), 1, None, False, ())
    return top, nodes


# --- the driver's arithmetic, with edits -------------------------------------------------------------------------------

class Edit:
    """The quantities a search varies. own: tuples added to the own cost; cost: {raw: delta}; div: {level path:
    {index: divisor delta}} (sites added or removed); spend: {(level path, index): units}; share: {node path: delta}."""

    def __init__(self, own=0, cost=None, div=None, spend=None, share=None):
        self.own, self.cost = own, cost or {}
        self.div, self.spend, self.share = div or {}, spend or {}, share or {}


class Abort(Exception):
    pass


def simulate(fn, top, nodes, edit=None, check=None):
    """{node id: (verdict, budget, share)} for every visited node, and whether an expansion's sites were unknown.
    `check(raw)` is called for each out-of-line call in code order (the visible tree) and may raise Abort."""
    e = edit or Edit()
    own = fn["own"] + e.own
    res = {}
    state = {"total": own, "unknown": False}
    if 2 * own > TOTAL_CAP:
        for n in top:
            res[n.id] = ("reject", 0, None)
            if check:
                check(n.raw)
        return res, False

    def level(sites, budget, lpath):
        start = budget
        nsites = len(sites)
        div = e.div.get(lpath)
        for i, s in enumerate(sites):
            if e.spend:
                u = e.spend.get((lpath, i))
                if u:
                    budget -= u
            cost = s.cost + e.cost.get(s.raw, 0) if e.cost else s.cost
            if s.kind == "static" or (not s.force and ((cost > budget and cost > FREE) or state["total"] > TOTAL_CAP)):
                res[s.id] = ("reject", budget, None)
                if check:
                    check(s.raw)
                continue
            b0 = budget
            if not s.force and cost > FREE:
                budget -= cost
            if not s.force:
                state["total"] += cost
            if s.kind == "late":
                res[s.id] = ("late", b0, None)
                if check:
                    check(s.raw)
                continue
            if s.children is None:
                res[s.id] = ("inline", b0, None)
                state["unknown"] = True
                continue
            r = nsites - i
            if div:
                r += div.get(i, 0)
            share = c2inline.cdiv(budget, r) if r > 0 else budget
            if e.share:
                share += e.share.get(s.path, 0)
            res[s.id] = ("inline", b0, share)
            used = level(s.children, share, s.path)
            if not s.force:
                budget -= used
                state["total"] += used
        return start - budget

    level(top, max(FLOOR, 2 * own), ())
    return res, state["unknown"]


def replay_check(fn, top, nodes):
    """[(node, recorded (verdict, budget, share), replayed)] where the replay disagrees with the compiler."""
    res, _ = simulate(fn, top, nodes)
    bad = []
    for n in nodes:
        if n.borrowed or n.rec is None:
            continue
        r = n.rec
        got = res.get(n.id)
        want = (r["verdict"], r["budget"], r.get("share") if r["verdict"] == "inline" else None)
        if got is None:
            bad.append((n, want, None))
            continue
        g = (got[0], got[1], got[2] if r.get("nested") is not None else None)
        w = (want[0], want[1], want[2] if r.get("nested") is not None else None)
        if g != w:
            bad.append((n, w, g))
    return bad


def visible(top, res):
    """The out-of-line sites in code order (the IL order): [node]; unknown expansions are skipped."""
    out = []

    def walk(sites):
        for s in sites:
            v = res.get(s.id)
            if v is None:
                continue
            if v[0] != "inline":
                out.append(s)
            elif s.children:
                walk(s.children)
    walk(top)
    return out


# --- retail's verdicts ---------------------------------------------------------------------------------------------

def known_counts(case):
    """{raw: retail's out-of-line count} for the callees whose count is known. A callee without an address counts 0
    when retail has no call to unidentified code left (every retail call is named, so none is this callee's)."""
    unnamed = case.get("unnamed") or []
    out = {}
    for raw, n in case["retail"].items():
        if n is None:
            if unnamed:
                continue
            n = 0
        out[raw] = n
    return out


def order_trusted(case, top, res, known):
    """Our compiled call sequence (restricted to the known callees) equals our trace's out-of-line sites in IL
    order: then retail's code order stands for its IL order too."""
    ours = [r for r in case.get("ours_seq_raw", []) if r in known]
    trace = [s.raw for s in visible(top, res) if s.raw in known]
    return ours == trace, ours, trace


def embed(top, seq, known, fixed=None, cap=10 ** 6):
    """Number of ways (capped) to give every site a verdict so that the out-of-line sites, in IL order, spell `seq`
    (callees outside `known` emit nothing). `fixed`: {node id: verdict} constraints."""
    memo = {}
    fixed = fixed or {}
    L = len(seq)

    def lvl(sites, i, p):
        key = (id(sites), i, p)
        if key in memo:
            return memo[key]
        if i == len(sites):
            r = {p: 1}
            memo[key] = r
            return r
        s = sites[i]
        out = {}
        f = fixed.get(s.id)
        if f != "inline":
            if s.raw in known:
                if p < L and seq[p] == s.raw:
                    for q, c in lvl(sites, i + 1, p + 1).items():
                        out[q] = min(cap, out.get(q, 0) + c)
            else:
                for q, c in lvl(sites, i + 1, p).items():
                    out[q] = min(cap, out.get(q, 0) + c)
        if f != "out" and s.kind == "normal":
            kids = s.children or []
            for q1, c1 in lvl(kids, 0, p).items():
                for q, c in lvl(sites, i + 1, q1).items():
                    out[q] = min(cap, out.get(q, 0) + c1 * c)
        memo[key] = out
        return out

    sys.setrecursionlimit(max(10000, sys.getrecursionlimit()))
    return lvl(top, 0, 0).get(L, 0)


def retail_verdicts(case, top, nodes, res, known):
    """{node id: "inline" | "out" | "either"} for the sites of callees whose count differs (and their ancestors),
    with a note: how the alignment was made, or why it can't be."""
    ours_counts = {}
    for s in visible(top, res):
        ours_counts[s.raw] = ours_counts.get(s.raw, 0) + 1
    differ = {r for r, n in known.items() if ours_counts.get(r, 0) != n}
    want = {}
    if not differ:
        return want, differ, "the out-of-line counts agree on every known callee"
    focus = [n for n in nodes if n.raw in differ]
    anc = set()
    for n in focus:
        p = n.parent
        while p is not None:
            anc.add(p.id)
            p = p.parent
    focus_ids = {n.id for n in focus} | anc
    trusted, _, _ = order_trusted(case, top, res, known)
    seq = [r for r in case.get("retail_seq_raw", []) if r in known]
    if trusted and sum(1 for r in seq if r in known) == sum(known.values()):
        total = embed(top, seq, known)
        if total:
            byid = {n.id: n for n in nodes}
            for i in sorted(focus_ids):
                n = byid[i]
                can_in = n.kind == "normal" and embed(top, seq, known, {i: "inline"}, cap=1) > 0
                can_out = embed(top, seq, known, {i: "out"}, cap=1) > 0
                want[i] = "inline" if can_in and not can_out else "out" if can_out and not can_in else \
                    "either" if can_in else "none"
            return want, differ, "retail's call order embedded into our site tree (%s way%s)" % (
                "1" if total == 1 else ">= %d" % total if total >= 10 ** 6 else str(total), "" if total == 1 else "s")
        note = "retail's call order doesn't embed into our site tree: aligned by counts only"
    elif not trusted:
        note = "our code doesn't call in the trace's IL order: aligned by counts only"
    else:
        note = "retail's sequence misses calls: aligned by counts only"
    for n in focus:
        r = known[n.raw]
        k = sum(1 for m in nodes if m.raw == n.raw)
        want[n.id] = "inline" if r == 0 else "out" if r >= k else "either"
    return want, differ, note


# --- the search ----------------------------------------------------------------------------------------------------

class Target:
    """Retail's verdicts as a test on a replay: its call sequence (order trusted) or its counts per callee."""

    def __init__(self, known, seq=None):
        self.known, self.seq = known, seq

    def checker(self):
        if self.seq is not None:
            seq, known, pos = self.seq, self.known, [0]

            def chk(raw):
                if raw not in known:
                    return
                p = pos[0]
                if p >= len(seq) or seq[p] != raw:
                    raise Abort
                pos[0] = p + 1

            def done():
                return pos[0] == len(seq)
            return chk, done
        cnt = {}
        known = self.known

        def chk(raw):
            if raw not in known:
                return
            c = cnt.get(raw, 0) + 1
            if c > known[raw]:
                raise Abort
            cnt[raw] = c

        def done():
            return all(cnt.get(r, 0) == n for r, n in known.items())
        return chk, done

    def hit(self, fn, top, nodes, edit):
        chk, done = self.checker()
        try:
            _, unk = simulate(fn, top, nodes, edit, chk)
        except Abort:
            return False
        return done()


def runs(values):
    """[(lo, hi)] contiguous runs of a sorted list of integers."""
    out = []
    for v in values:
        if out and v == out[-1][1] + 1:
            out[-1][1] = v
        else:
            out.append([v, v])
    return [tuple(x) for x in out]


class Quantity:
    def __init__(self, key, label, lo, hi, make, unit, base=None, at=None):
        self.key, self.label, self.lo, self.hi, self.make, self.unit = key, label, lo, hi, make, unit
        self.base, self.at = base, at   # base: the quantity's current value (a cost, a share), for printing


def merge(a, b):
    e = Edit(a.own + b.own, dict(a.cost), {k: dict(v) for k, v in a.div.items()}, dict(a.spend), dict(a.share))
    for k, v in b.cost.items():
        e.cost[k] = e.cost.get(k, 0) + v
    for k, v in b.div.items():
        d = e.div.setdefault(k, {})
        for i, x in v.items():
            d[i] = d.get(i, 0) + x
    for k, v in b.spend.items():
        e.spend[k] = e.spend.get(k, 0) + v
    for k, v in b.share.items():
        e.share[k] = e.share.get(k, 0) + v
    return e


def div_edit(top, k, m):
    """m free sites added at top-level position k (0-based, before site k+1), or -m free sites removed: the free
    top-level sites nearest before k. None when there aren't enough free sites to remove."""
    if m >= 0:
        return {(): {i: m for i in range(k)}}
    free = [i for i in range(k) if top[i].cost <= FREE and top[i].kind == "normal" and not top[i].children]
    if len(free) < -m:
        return None
    gone = free[m:]
    d = {}
    for j in gone:
        for i in range(j):
            d[i] = d.get(i, 0) - 1
    return {(): d}


def quantities(fn, top, nodes, res, focus, differ):
    """The quantities worth varying for this function."""
    qs = []
    own = fn["own"]
    qs.append(Quantity("own", "own cost", -min(own - 12, 1200), 1500, lambda d: Edit(own=d), "tuples", own))
    raws = []
    for n in nodes:
        if n.id in focus and n.raw not in raws:
            raws.append(n.raw)
    byraw = {}
    for n in nodes:
        byraw.setdefault(n.raw, n)
    for raw in raws:
        c = byraw[raw].cost
        tag = "" if raw in differ else " (an ancestor)"
        qs.append(Quantity("cost:" + raw, "callee %s%s" % (byraw[raw].callee, tag), -c, 200,
                           (lambda r: lambda d: Edit(cost={r: d}))(raw), "tuples", c))
    first = min((n.path[0] for n in nodes if n.id in focus), default=1) - 1
    last = max((n.path[0] for n in nodes if n.id in focus), default=len(top)) - 1
    positions = list(range(1, len(top) + 1))
    if len(positions) > 150:
        step = len(positions) // 150 + 1
        positions = sorted(set(positions[::step]) | set(range(first + 1, min(len(top), last + 1) + 1)))
    for k in positions:
        qs.append(Quantity("sites@%d" % k, "top-level sites at %d" % k, -12, 60,
                           (lambda kk: lambda m: (lambda dv: Edit(div=dv) if dv is not None else None)(
                               div_edit(top, kk, m)))(k), "sites", 0, k))
    qs.append(Quantity("spend@%d" % first, "units spent before site [%d]" % (first + 1), -1500, 1500,
                       (lambda kk: lambda u: Edit(spend={((), kk): u}))(first), "units", 0, first))
    for n in nodes:
        if n.id in focus and res.get(n.id, ("",))[0] == "inline" and res[n.id][2] is not None and n.children:
            s = res[n.id][2]
            qs.append(Quantity("share:" + c2inline.path_text(n.path), "share of [%s] %s" % (
                c2inline.path_text(n.path), n.callee), -max(s, 0), 600,
                (lambda p: lambda d: Edit(share={p: d}))(n.path), "units", s))
    return qs


def scan(fn, top, nodes, target, q, deadline):
    hits = []
    for d in range(q.lo, q.hi + 1):
        if d == 0:
            continue
        e = q.make(d)
        if e is None:
            continue
        if target.hit(fn, top, nodes, e):
            hits.append(d)
        if time.time() > deadline:
            return runs(hits), False
    return runs(hits), True


PAIR_SPAN = 600    # a pair search samples each axis within +-600 of the current value


def pair_axis(q, n=None):
    """The values a pair search samples on one axis: every value near zero, coarser further out."""
    vals = set()
    for d in range(max(q.lo, -PAIR_SPAN), min(q.hi, PAIR_SPAN) + 1):
        a = abs(d)
        if a <= 40 or (a <= 160 and d % 2 == 0) or d % 8 == 0:
            vals.add(d)
    vals.discard(0)
    return sorted(vals, key=abs)


def pair_scan(fn, top, nodes, target, q1, q2, deadline):
    pts = []
    for d1 in pair_axis(q1):
        e1 = q1.make(d1)
        if e1 is None:
            continue
        for d2 in pair_axis(q2):
            e2 = q2.make(d2)
            if e2 is None:
                continue
            if target.hit(fn, top, nodes, merge(e1, e2)):
                pts.append((d1, d2))
            if time.time() > deadline:
                return pts, False
    return pts, True


def conflict(fn, top, nodes, known, differ, qs, deadline):
    """Two callees whose retail counts no single quantity gives at once, though each alone is reachable:
    [(raw a, raw b)]. Per callee the test is its count alone."""
    reach = {}
    for raw in differ:
        t = Target({raw: known[raw]})
        pts = set()
        for q in qs:
            for d in pair_axis(q):
                e = q.make(d)
                if e is not None and t.hit(fn, top, nodes, e):
                    pts.add((q.key, d))
            if time.time() > deadline:
                break
        reach[raw] = pts
    out = []
    ds = sorted(differ)
    for i, a in enumerate(ds):
        for b in ds[i + 1:]:
            if reach[a] and reach[b] and not (reach[a] & reach[b]):
                out.append((a, b))
    unreachable = [r for r in ds if not reach[r]]
    return out, unreachable


# --- the need line -------------------------------------------------------------------------------------------------

def window_text(q, w):
    lo, hi = w
    if q.key == "own":
        return "own cost %+d..%+d tuples (ours %d)" % (lo, hi, q.base) if lo != hi else \
            "own cost %+d tuples (ours %d)" % (lo, q.base)
    if q.key.startswith("cost:"):
        a, b = q.base + lo, q.base + hi
        if lo == q.lo or a <= FREE < b and lo < 0 and a == 0:
            span = "at most %d" % b
        elif hi == q.hi:
            span = "at least %d" % a
        else:
            span = "%d..%d" % (a, b) if a != b else str(a)
        return "%s must cost %s (ours %d)" % (q.label.split(" (")[0], span, q.base)
    if q.key.startswith("sites@"):
        after = "after [%d]" % q.at if q.at else "before [1]"
        if lo > 0:
            return "%s more top-level site%s %s" % ("%d..%d" % (lo, hi) if lo != hi else lo,
                                                   "" if hi == 1 else "s", after)
        if hi < 0:
            return "%s fewer free top-level site%s before [%d]" % ("%d..%d" % (-hi, -lo) if lo != hi else -lo,
                                                                   "" if lo == -1 else "s", q.at + 1)
        return "top-level sites %+d..%+d at [%d]" % (lo, hi, q.at + 1)
    if q.key.startswith("spend@"):
        if lo > 0:
            return "needs %s more units spent before site [%d]" % ("%d..%d" % (lo, hi) if lo != hi else lo, q.at + 1)
        if hi < 0:
            return "needs %s fewer units spent before site [%d]" % ("%d..%d" % (-hi, -lo) if lo != hi else -lo,
                                                                    q.at + 1)
        return "units before site [%d] %+d..%+d" % (q.at + 1, lo, hi)
    if q.key.startswith("share:"):
        a, b = q.base + lo, q.base + hi
        span = "at most %d" % b if lo == q.lo else "at least %d" % a if hi == q.hi else             "%d..%d" % (a, b) if a != b else str(a)
        return "%s must be %s (ours %d)" % (q.label, span, q.base)
    return "%s %+d..%+d" % (q.label, lo, hi)


def axis_text(q, lo, hi):
    """One axis of a pair's region, in the quantity's own terms."""
    if q.base and not q.key.startswith(("sites@", "spend@")):
        return "%s %d..%d" % (q.label.split(" (")[0].replace("callee ", ""), q.base + lo, q.base + hi)
    return "%s %+d..%+d" % (q.label, lo, hi)


def size(q, w):
    lo, hi = w
    d = lo if lo > 0 else hi if hi < 0 else 0
    weight = {"own": 2, "sites": 8}.get(q.key if q.key == "own" else q.unit, 1)
    return abs(d) * weight


def need_line(sol):
    """The one line for the card."""
    if sol["status"] != "solved":
        return sol["line"]
    best = sol["best"]
    return best


# --- recording -----------------------------------------------------------------------------------------------------

def report_rows():
    rep = json.loads((ROOT / "build" / "report.json").read_text(encoding="utf-8"))
    return {int(r["addr"], 16): r for r in rep["functions"]}


def stamp(row):
    rp = ROOT / "build" / "report.json"
    src = None
    for ext in (".cpp", ".c"):
        p = ROOT / "src" / (row["unit"] + ext)
        if p.exists():
            src = hashlib.sha1(p.read_bytes()).hexdigest()
    return "%d:%d:%s" % (rp.stat().st_mtime_ns, rp.stat().st_size, src)


def trace(addr, row):
    """Compile the function's unit under the debugger and return its inline record (its decorated name only)."""
    import c2dbg
    import c2trace
    import vc6
    unit = row["unit"]
    symbol = row.get("symbol")
    name = row["name"]
    CASES.mkdir(parents=True, exist_ok=True)

    def match(raw, und):
        return raw == symbol if symbol else (name in und)
    tracer = c2trace.InlineTracer(match, {"inline"}, out=io.StringIO())
    obj = CASES / ("%s.obj" % re.sub(r"[^\w.-]+", "_", unit))
    cmd = c2trace.build_command(unit, obj=obj)
    dbg = c2dbg.Debugger(cmd, env=vc6.env(), cwd=str(CASES))
    dbg.on_module("c2.dll", lambda base: tracer.install(dbg, base))
    dbg.run()
    tracer.close()
    recs = [r for r in tracer.records if (r["raw"] == symbol if symbol else name in r["name"])]
    return recs[0] if recs else None


def retail_data(addr, fn):
    """Retail's (and ours') call data for the trace's callees, from tools/callset.py."""
    import callset
    data = callset.load()
    f = data["functions"].get("0x%X" % addr)
    if f is None:
        return None
    raws = set()
    for _, s, _ in c2inline.walk(fn["sites"]):
        raws.add(s["raw"])
    by_target = {}
    for target, v in data["names"].items():
        if len(v) > 2 and v[2] in raws:
            by_target[target] = v[2]
    by_raw = {}
    for t, r in by_target.items():
        by_raw.setdefault(r, []).append(t)
    retail = {}
    for raw in raws:
        ts = by_raw.get(raw)
        retail[raw] = sum(f["retail"].get(t, 0) for t in ts) if ts else None
    unnamed = sorted(t for t in f["retail"] if t not in data["names"])

    def raw_of(t):
        if t.startswith("?"):
            return t[1:] if t[1:] in raws else None
        return by_target.get(t)
    return {"retail": retail, "unnamed": unnamed,
            "retail_seq_raw": [r for r in map(raw_of, f.get("retail_seq", [])) if r],
            "ours_seq_raw": [r for r in map(raw_of, f.get("ours_seq", [])) if r],
            "has_seq": "retail_seq" in f}


def record_case(addr, cached=False):
    rows = report_rows()
    row = rows.get(addr)
    if row is None:
        raise SystemExit("0x%X is not annotated in build/report.json" % addr)
    path = CASES / ("0x%X.case.json" % addr)
    st = stamp(row)
    if cached and path.exists():
        try:
            case = json.loads(path.read_text(encoding="utf-8"))
            if case.get("stamp") == st:
                return case
        except ValueError:
            pass
    fn = trace(addr, row)
    if fn is None:
        raise SystemExit("the back end compiled no function named %s" % row.get("symbol"))
    rd = retail_data(addr, fn)
    if rd is None:
        raise SystemExit("0x%X is not an open (DIFF) function: retail's calls are ours" % addr)
    case = {"addr": "0x%X" % addr, "name": row["name"], "unit": row["unit"], "symbol": row.get("symbol"),
            "score": row.get("score"), "stamp": st, "fn": fn}
    case.update(rd)
    CASES.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(case), encoding="utf-8")
    return case


# --- solving -------------------------------------------------------------------------------------------------------

def solve(case, pairs=True, seconds=120.0, say=None):
    """The analysis of one case: a dict with "status" (agree, unreproduced, solved, pair, none), "line" (the need)
    and the details. `say` prints the long form."""
    say = say or (lambda *_: None)
    deadline = time.time() + seconds
    fn = case["fn"]
    top, nodes = build_tree(fn)
    res, unk = simulate(fn, top, nodes)
    out = {"addr": case["addr"], "name": case["name"]}
    say("%s %s  (own cost %d, budget %d, %d top-level sites, %d in the tree)" % (
        case["addr"], case["name"], fn["own"], max(FLOOR, 2 * fn["own"]), len(top), len(nodes)))
    bad = replay_check(fn, top, nodes)
    if bad:
        n, w, g = bad[0]
        out.update(status="unreproduced", bad=len(bad), first=c2inline.path_text(n.path),
                   line="replay doesn't reproduce our verdicts at %d site%s (first [%s] %s: compiler %s, replay %s)"
                   % (len(bad), "" if len(bad) == 1 else "s", c2inline.path_text(n.path), n.callee,
                      "/".join(map(str, w)), "/".join(map(str, g)) if g else "not visited"))
        say("replay: DOES NOT reproduce our verdicts")
        for n, w, g in bad[:10]:
            say("  [%s] %-46s compiler %s  replay %s" % (c2inline.path_text(n.path), n.callee, w, g))
        say("need: " + out["line"])
        return out
    say("replay: reproduces every verdict, budget and share of our trace")
    known = known_counts(case)
    trusted, ours_seq, trace_seq = order_trusted(case, top, res, known)
    want, differ, note = retail_verdicts(case, top, nodes, res, known)
    unknown_raws = sorted(r for r, n in case["retail"].items() if n is None and r not in known)
    if unknown_raws:
        say("callees without an address while retail calls unidentified code (%s): their counts are left out: %s" % (
            ", ".join(case.get("unnamed", [])[:4]), ", ".join(nodes_callee(nodes, r) for r in unknown_raws[:6])))
    if not differ:
        out.update(status="agree", line="the out-of-line calls agree with retail's on every traced callee: "
                                        "not a budget difference")
        say("need: " + out["line"])
        return out
    say("alignment: " + note)
    byid = {n.id: n for n in nodes}
    rows = []
    for i in sorted(want, key=lambda i: byid[i].path):
        n = byid[i]
        v = res.get(i, ("not visited",))[0]
        rows.append((n, v, want[i]))
        say("  [%s] %-46s cost %4d  ours %-11s retail %s%s" % (
            c2inline.path_text(n.path), n.callee, n.cost, c2inline.verdict_word(v) if v != "not visited" else v,
            {"inline": "inlined", "out": "out of line", "either": "either (ambiguous)",
             "none": "no embedding"}[want[i]], "" if n.raw in differ else "  (ancestor)"))
    for r in sorted(differ):
        say("  %s: retail %d out of line, ours %d" % (nodes_callee(nodes, r), known[r],
                                                     sum(1 for s in visible(top, res) if s.raw == r)))
    seq = [r for r in case.get("retail_seq_raw", []) if r in known]
    use_seq = trusted and "doesn't embed" not in note and "misses" not in note
    target = Target(known, seq if use_seq else None)
    say("target: retail's %s" % ("call sequence (order trusted)" if use_seq else "counts per callee"))
    focus = set(want)
    qs = quantities(fn, top, nodes, res, focus, differ)
    found = []
    complete = True
    for q in qs:
        w, ok = scan(fn, top, nodes, target, q, deadline)
        complete &= ok
        if w:
            found.append((q, w))
            say("  %-52s %s" % (q.label, "  ".join(window_text(q, x) for x in w[:4])))
    out["differ"] = sorted(nodes_callee(nodes, r) for r in differ)
    out["single"] = [(q.key, w) for q, w in found]
    if found:
        cand = []
        for q, ws in found:
            for w in ws:
                cand.append((size(q, w), q, w))
        cand.sort(key=lambda x: x[0])
        lines, kinds = [], set()
        for _, q, w in cand:
            kind = q.key.split(":")[0].split("@")[0]
            if lines and kind in kinds:
                continue     # the second line is another kind of quantity
            lines.append(window_text(q, w))
            kinds.add(kind)
            if len(lines) == 2:
                break
        out["cands"] = [(sz, q.key, window_text(q, w)) for sz, q, w in cand[:12]]
        _, q0, w0 = cand[0]
        d0 = w0[0] if w0[0] > 0 else w0[1] if w0[1] < 0 else 0
        e0 = q0.make(d0) if d0 else None
        approx = bool(e0 is not None and simulate(fn, top, nodes, e0)[1])
        line = "; or ".join(lines) + (" (approx: an expansion's own sites are unknown)" if approx else "")
        out.update(status="solved", best=lines[0], line=line, keys=[q.key for _, q, _ in cand[:2]], approx=approx)
        say("need: " + out["line"])
        return out
    if not pairs:
        out.update(status="none", line="no single quantity gives retail's verdicts (pairs not searched)")
        say("need: " + out["line"])
        return out
    core = [q for q in qs if q.key == "own" or q.key.startswith(("cost:", "share:", "spend@"))][:6]
    core += [q for q in qs if q.key.startswith("sites@")][:2]
    best = None
    for i, q1 in enumerate(core):
        for q2 in core[i + 1:]:
            if q1.key.startswith("spend@") and q2.key == "own" or q2.key.startswith("spend@") and q1.key == "own":
                continue
            pts, ok = pair_scan(fn, top, nodes, target, q1, q2, deadline)
            complete &= ok
            if pts:
                p = min(pts, key=lambda x: size(q1, (x[0], x[0])) + size(q2, (x[1], x[1])))
                sz = size(q1, (p[0], p[0])) + size(q2, (p[1], p[1]))
                say("  pair %s x %s: %d points, nearest %s with %s" % (
                    q1.label, q2.label, len(pts), window_text(q1, (p[0], p[0])), window_text(q2, (p[1], p[1]))))
                if best is None or sz < best[0]:
                    best = (sz, q1, q2, p, len(pts), pts)
            if time.time() > deadline:
                break
        if time.time() > deadline:
            break
    if best:
        _, q1, q2, p, npts, _ = best
        pts = best[5]
        a1, b1 = min(x for x, _ in pts), max(x for x, _ in pts)
        a2, b2 = min(y for _, y in pts), max(y for _, y in pts)
        out.update(status="pair", keys=[q1.key, q2.key], points=npts,
                   line="no single quantity; a pair: %s with %s (%d sampled points, within %s / %s)" % (
                       window_text(q1, (p[0], p[0])), window_text(q2, (p[1], p[1])), npts,
                       axis_text(q1, a1, b1), axis_text(q2, a2, b2)))
        say("need: " + out["line"])
        return out
    pairs_c, unreach = conflict(fn, top, nodes, known, differ, qs, deadline)
    if pairs_c:
        a, b = pairs_c[0]
        sa = [c2inline.path_text(n.path) for n in nodes if n.raw == a][:3]
        sb = [c2inline.path_text(n.path) for n in nodes if n.raw == b][:3]
        line = ("no single quantity or pair: %s (sites [%s]) and %s (sites [%s]) contradict: every change that "
                "gives one retail's count takes the other's away" % (nodes_callee(nodes, a), ", ".join(sa),
                                                                       nodes_callee(nodes, b), ", ".join(sb)))
    elif unreach:
        line = ("no single quantity or pair: no budget change gives retail's count of %s: not a budget verdict "
                "(depth, argument count, a site retail lacks, or the structure)" % ", ".join(
                    nodes_callee(nodes, r) for r in unreach[:3]))
    else:
        line = "no single quantity or pair gives retail's verdicts at all sites at once"
    if not complete:
        line += " (search cut short at %d s)" % seconds
    out.update(status="none", line=line)
    say("need: " + line)
    return out


def nodes_callee(nodes, raw):
    for n in nodes:
        if n.raw == raw:
            return n.callee
    return raw


# --- the survey ----------------------------------------------------------------------------------------------------

def inline_walls():
    rows = report_rows()
    return sorted((a for a, r in rows.items() if r.get("status") == "DIFF" and r.get("wall") == "inline"),
                  key=lambda a: -rows[a].get("score", 0))


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                 formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("address", nargs="?")
    ap.add_argument("--case", help="solve a recorded case file (no compile)")
    ap.add_argument("--walls", action="store_true", help="every open inline wall (build/report.json), one line each")
    ap.add_argument("--only", help="with --walls: these addresses only (comma-separated)")
    ap.add_argument("--cached", action="store_true",
                    help="reuse build/inlinewant/<addr>.case.json while report.json and the unit source are unchanged")
    ap.add_argument("--no-pairs", action="store_true", help="search single quantities only")
    ap.add_argument("--seconds", type=float, default=120.0, help="search time per function (default 120)")
    ap.add_argument("--json", help="with --walls: write the results to this file")
    ap.add_argument("-v", "--verbose", action="store_true", help="--walls: the long form for each function")
    a = ap.parse_args(argv)
    if a.case:
        case = json.loads(Path(a.case).read_text(encoding="utf-8"))
        solve(case, not a.no_pairs, a.seconds, say=print)
        return 0
    if a.walls:
        addrs = [int(x, 16) for x in a.only.split(",")] if a.only else inline_walls()
        results = []
        for addr in addrs:
            try:
                case = record_case(addr, a.cached)
            except SystemExit as e:
                print("0x%X  error: %s" % (addr, e), flush=True)
                results.append({"addr": "0x%X" % addr, "status": "error", "line": str(e)})
                continue
            r = solve(case, not a.no_pairs, a.seconds, say=print if a.verbose else None)
            r["score"] = case.get("score")
            results.append(r)
            print("0x%X  %-12s %-40s %s" % (addr, r["status"], case["name"][:40], r["line"]), flush=True)
            if a.json:
                Path(a.json).write_text(json.dumps(results, indent=1), encoding="utf-8")
        return 0
    if not a.address:
        ap.error("name a function's address, --case FILE or --walls")
    case = record_case(int(a.address, 16), a.cached)
    solve(case, not a.no_pairs, a.seconds, say=print)
    return 0


if __name__ == "__main__":
    sys.exit(main())
