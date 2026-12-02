"""c2memo: the jcc threading memo of VC6's back end, which keeps the last retargeted (branch, label) pair across
functions, and the functions whose bytes depend on it.

    python tools/c2memo.py game/ModelHelpers                  # every check of the unit, its verdict and pair
    python tools/c2memo.py game/ModelHelpers --force 0x45CD20 # the coincidence forced at the function's first check
    python tools/c2memo.py --all [--jobs 8]                   # tree scan: skips and same-shape pairs only
    python tools/c2memo.py --source C:/scratch/x.cpp --flags "/O2"

VC6 SP5's C2.DLL (8966) threads a conditional branch through the conditional branches at its target in sub_1073CDF8,
called from the late flow pass sub_10735067 (run until nothing changes, at most 17 times, by sub_10735042). On its
chain path (up to four branches whose conditions follow from the first one's, table 0x107A2DF4) it retargets the
branch (sub_1070429B) unless the pair (branch tuple, new label) equals the pair it retargeted last, kept in
0x107AC728 (branch) and 0x107AC72C (label). Nothing clears that pair: it survives into the next function, whose
tuples live in pool pages (sub_10701011, 4 KB pages from a last-freed-first free list at 0x1079F4F8) that the
previous function freed. When the next function's first chain retarget has its branch and label at the addresses the
previous one's had (the same page at the same offsets: code of the same shape), the retarget is refused, and refused
again at every repetition of the pass, since the pair is only written on a retarget.

What decides the coincidence is the allocation history of the pools, not the source of the function: the back end's
pool 0 holds the unit's symbol and file names (sub_10742499 from 0x1074244D, the IL's full header paths among them),
so the checkout's path length, a header's name, or anything that changes pool 0's bytes before the function moves the
pages the next functions get (docs/c2-backend.md, "Threading memo and the path's length").

The unit form prints each check: the function, the branch and label tuples, the memo it met, `retarget` or `SKIP`,
and `same-shape` when it is the function's first check and its branch-label distance equals the memo's (the pair a
coincidence needs; the page itself is not compared). `--force F` (an address or a decorated-name substring) writes the
function's own pair into the memo at its first check, compiles, and says whether the function's bytes change: a
function whose bytes change is one a path or header change can flip. `--all` scans every unit and lists the SKIPs and
same-shape pairs. A report only: objects go to build/c2memo/, src/ is never edited.
"""
import argparse
import concurrent.futures
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import c2dbg  # noqa: E402
import vc6  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
WORK = ROOT / "build" / "c2memo"
CHECK = 0x1073CE83       # cmp esi, [0x107AC72C]: esi = the new label, edi = the branch
STORE = 0x1073CE98       # the memo's writes after the retarget
MEMO_BRANCH = 0x107AC728
MEMO_LABEL = 0x107AC72C


# ---------------------------------------------------------------------------------------------------------------------
# pure part (tools/tests/test_c2memo.py)

def classify(events):
    """Rows for the checks of a trace. An event is (kind, function, branch, label, memo_branch, memo_label) with kind
    'check' (memo as met) or 'store'. A row: dict(function, branch, label, memo, memo_function, verdict 'SKIP' |
    'retarget', first (the function's first check), same_shape)."""
    rows, owner, seen = [], None, set()
    last = (0, 0)
    for kind, fn, branch, label, mb, ml in events:
        if kind == "store":
            owner, last = fn, (branch, label)
            continue
        first = fn not in seen
        seen.add(fn)
        skip = (mb, ml) == (branch, label)
        same = (first and mb != 0 and owner is not None and owner != fn
                and (branch - label) == (mb - ml))
        rows.append({"function": fn, "branch": branch, "label": label, "memo": (mb, ml), "memo_function": owner,
                     "verdict": "SKIP" if skip else "retarget", "first": first, "same_shape": same})
    return rows


def summary(rows):
    """{function: 'SKIP' | 'same-shape'} for the functions a scan lists (a SKIP outranks a same-shape pair)."""
    out = {}
    for r in rows:
        if r["verdict"] == "SKIP":
            out[r["function"]] = "SKIP"
        elif r["same_shape"] and r["function"] not in out:
            out[r["function"]] = "same-shape"
    return out


# ---------------------------------------------------------------------------------------------------------------------
# tracing

def trace(cmd, force=None):
    """(events, exit code) of one compile; with force (a decorated-name substring) the memo is set to the function's
    own pair at its first check."""
    events, forced = [], []

    def on_check(dbg, ctx):
        fn = c2dbg.current_function(ctx) or "-"
        mb_at, ml_at = c2dbg.c2_va(dbg, MEMO_BRANCH), c2dbg.c2_va(dbg, MEMO_LABEL)
        if force and force in fn and not forced:
            dbg.write(mb_at, ctx.edi.to_bytes(4, "little"))
            dbg.write(ml_at, ctx.esi.to_bytes(4, "little"))
            forced.append(fn)
        events.append(("check", fn, ctx.edi, ctx.esi, ctx.u32(mb_at), ctx.u32(ml_at)))

    def on_store(dbg, ctx):
        events.append(("store", c2dbg.current_function(ctx) or "-", ctx.edi, ctx.esi, 0, 0))

    dbg = c2dbg.Debugger(cmd, env=vc6.env(), cwd=str(WORK))
    c2dbg.install(dbg, [c2dbg.Probe(CHECK, on_check), c2dbg.Probe(STORE, on_store)])
    rc = dbg.run()
    return events, rc


def unit_command(unit, out, tag=""):
    cmd, _compiler = c2dbg.compile_command(unit=unit, out=out / tag if tag else out)
    obj = Path(next(a[3:] for a in cmd if a.startswith("/Fo")))
    return cmd, obj


def function_bytes(obj, symbol):
    import coff
    c = coff.Coff(Path(obj).read_bytes())
    for s in c.symbols.values():
        if s.name == symbol and s.section > 0:
            a, b = c.function_extent(s)
            return c.section(s.section).data[a:b]
    return None


def resolve(target):
    """(unit, decorated name) of an annotated address, from build/report.json."""
    addr = int(target, 16)
    rows = json.loads((ROOT / "build" / "report.json").read_text(encoding="utf-8"))["functions"]
    row = next((r for r in rows if int(r["addr"], 16) == addr), None)
    if row is None or not row.get("symbol"):
        raise SystemExit("%s: not in build/report.json (run a match of its unit)" % target)
    return row["unit"], row["symbol"]


def scan_unit(unit):
    try:
        cmd, _obj = unit_command(unit, WORK / "all")
        events, _rc = trace(cmd)
        rows = classify(events)
        return unit, summary(rows), len({r["function"] for r in rows}), None
    except Exception as e:      # a unit that doesn't compile is reported, not fatal
        return unit, {}, 0, str(e)


def main(argv=None, out=print):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("unit", nargs="?", help="a unit (game/ModelHelpers)")
    ap.add_argument("--source", help="a loose source file instead of a unit")
    ap.add_argument("--flags", default="/O2", help="flags for --source")
    ap.add_argument("--force", help="an address (0x45CD20) or a decorated-name substring")
    ap.add_argument("--all", action="store_true", help="scan every unit")
    ap.add_argument("--jobs", type=int, default=8)
    a = ap.parse_args(argv)
    WORK.mkdir(parents=True, exist_ok=True)

    if a.all:
        import decomp
        units = sorted(decomp.source_files())
        found = checked = 0
        with concurrent.futures.ProcessPoolExecutor(a.jobs) as ex:
            for unit, funcs, nfuncs, err in ex.map(scan_unit, units):
                checked += nfuncs
                if err:
                    out("%s: error %s" % (unit, err))
                for fn, what in sorted(funcs.items()):
                    found += 1
                    out("%-40s %-10s %s" % (unit, what, fn))
        out("%d units, %d functions with a chain check, %d listed" % (len(units), checked, found))
        return 0

    if a.source:
        cmd, _ = c2dbg.compile_command(source=a.source, flags=a.flags.split(), out=WORK)
        obj = Path(next(x[3:] for x in cmd if x.startswith("/Fo")))
    elif a.unit:
        cmd, obj = unit_command(a.unit, WORK)
    else:
        ap.error("give a unit, --source or --all")

    symbol = None
    if a.force and a.force.lower().startswith("0x"):
        unit, symbol = resolve(a.force)
        if a.unit and unit != a.unit.replace("\\", "/").removeprefix("src/"):
            raise SystemExit("%s belongs to %s" % (a.force, unit))
    force = symbol or a.force

    events, rc = trace(cmd)
    rows = classify(events)
    for r in rows:
        out("%-9s %-50s branch %08x label %08x memo %08x/%08x%s%s" % (
            r["verdict"], r["function"][:50], r["branch"], r["label"], r["memo"][0], r["memo"][1],
            "  first" if r["first"] else "", "  same-shape (memo of %s)" % r["memo_function"] if r["same_shape"] else ""))
    if not force:
        return rc
    if a.source:
        fcmd = cmd
        base = None
    else:
        fcmd, _fobj = unit_command(a.unit, WORK, "forced")
    fobj = Path(next(x[3:] for x in fcmd if x.startswith("/Fo")))
    hit = next((r["function"] for r in rows if force in r["function"]), None)
    if hit is None:
        out("forced: no chain check in a function matching %s; nothing to force" % force)
        return rc
    base = function_bytes(obj, hit)       # read before a --source recompile overwrites the object
    trace(fcmd, force=hit)
    changed = function_bytes(fobj, hit) != base
    out("forced at the first check of %s: its bytes %s" % (
        hit, "CHANGE (a path or header change can flip it)" if changed else "stay the same"))
    return rc

if __name__ == "__main__":
    sys.exit(main() or 0)
