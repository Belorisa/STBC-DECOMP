"""What one shared inline's cost, or each function's own cost, would have to be for retail's call set.

Works on inline traces recorded by `tools/c2trace.py <unit> --all` (build/c2trace/<unit>.trace.json), with the
driver's arithmetic of tools/c2inline.py, and retail's out-of-line calls from tools/callset.py:

    python tools/callcost.py callee NAME [--deltas -20..20]   a cost change of one inline at every site of it, in every
                                                               recorded function: open functions whose call set comes
                                                               closer to retail's or moves away, matched ones that move
    python tools/callcost.py own [--range 300] [--callee NAME] per open function, the own-cost windows that give
                                                               retail's out-of-line count of every callee in its trace
    python tools/callcost.py units                             the recorded unit traces and their functions

A changed cost is modelled alone: the callee's nested sites stay as recorded (a header body respelt to another cost
usually keeps its calls). A site that flips to expanded borrows its copy's sites from another expansion of the same
callee in the record, else its nested calls are unknown and the function is listed as approximate. A matched
function's retail counts are its trace's own (its bytes are retail's); an open function's come from callset.py, for
the callees it pairs by decorated name.
"""
import argparse
import copy
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import c2inline  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
TRACES = ROOT / "build" / "c2trace"


def unit_traces():
    """[(unit, [record])] of the whole-unit traces (no '--' in the file name)."""
    out = []
    for p in sorted(TRACES.glob("*.trace.json")):
        if "--" in p.name:
            continue
        try:
            data = json.loads(p.read_text(encoding="utf-8"))
        except (OSError, ValueError):
            continue
        if data.get("function"):
            continue
        out.append((data["unit"], data["functions"]))
    return out


def load_context():
    report = json.loads((ROOT / "build" / "report.json").read_text(encoding="utf-8"))
    by_sym = {}
    for f in report["functions"]:
        if f.get("symbol"):
            by_sym.setdefault(f["symbol"], f)
    import callset
    cs = callset.load()
    by_raw = {}
    for target, v in cs["names"].items():
        if len(v) > 2 and v[2]:
            by_raw.setdefault(v[2], []).append(target)
    return by_sym, cs, by_raw


def counts(fn):
    """{callee raw: out-of-line sites} of a simulated (or recorded) record, and whether any count is unknown."""
    out, unknown = {}, False
    key = "sim"

    def walk(sites):
        nonlocal unknown
        for s in sites:
            v = s.get(key, {}).get("verdict", s["verdict"]) if key in s else s["verdict"]
            if v != "inline":
                out[s["raw"]] = out.get(s["raw"], 0) + 1
            else:
                out.setdefault(s["raw"], 0)
                if s.get(key, {}).get("unknown"):
                    unknown = True
                if s.get("nested"):
                    walk(s["nested"])
    walk(fn["sites"])
    return out, unknown


def subjects(traces, by_sym, cs, by_raw):
    """[(record, report row, {callee raw: retail out-of-line count})] for the matched and open functions."""
    rows = []
    for unit, records in traces:
        for fn in records:
            r = by_sym.get(fn["raw"])
            if r is None or r.get("unit") != unit:
                continue
            if r["status"] == "MATCH":
                base, _ = counts(fn)
                rows.append((fn, r, base))
            elif r["status"] == "DIFF":
                c = cs["functions"].get(r["addr"])
                if c is None:
                    continue
                retail = {}
                for raw in counts(fn)[0]:
                    t = by_raw.get(raw)
                    if t:
                        retail[raw] = sum(c["retail"].get(x, 0) for x in t)
                rows.append((fn, r, retail))
    return rows


def simulate(fn, tmpl, callee=None, delta=0, own=0):
    f = copy.deepcopy(fn)
    if own:
        f["own"] += own
        f["budget"] = c2inline.start_budget(f["own"])
    if delta:
        for _, s, _ in c2inline.walk(f["sites"]):
            if s["raw"] == callee:
                s["cost"] = max(0, s["cost"] + delta)
    for _, s, _ in c2inline.walk(f["sites"]):
        s.pop("sim", None)
    c2inline.simulate(f, tmpl)
    return counts(f)


def mismatch(sim, retail):
    return sum(abs(sim.get(raw, 0) - n) for raw, n in retail.items())


def resolve_callee(rows, name):
    raws = {}
    for fn, _, _ in rows:
        for _, s, _ in c2inline.walk(fn["sites"]):
            if name == s["raw"] or name in s["callee"]:
                raws.setdefault(s["raw"], s["callee"])
    return raws


def parse_range(text):
    m = re.fullmatch(r"(-?\d+)\.\.(-?\d+)", text)
    if not m:
        raise SystemExit("--deltas takes LO..HI")
    return range(int(m.group(1)), int(m.group(2)) + 1)


def cmd_callee(a):
    traces = unit_traces()
    by_sym, cs, by_raw = load_context()
    rows = subjects(traces, by_sym, cs, by_raw)
    tmpl = c2inline.templates([fn for _, recs in traces for fn in recs])
    raws = resolve_callee(rows, a.name)
    if not raws:
        raise SystemExit("no recorded site calls %r" % a.name)
    for raw, pretty in raws.items():
        users = [(fn, r, ret) for fn, r, ret in rows if any(s["raw"] == raw for _, s, _ in c2inline.walk(fn["sites"]))]
        cost = next(s["cost"] for fn, _, _ in users for _, s, _ in c2inline.walk(fn["sites"]) if s["raw"] == raw)
        n_m = sum(1 for _, r, _ in users if r["status"] == "MATCH")
        print("%s (%s): cost %d, %d recorded functions with a site (%d matched, %d open)"
              % (pretty, raw, cost, len(users), n_m, len(users) - n_m))
        base = {}
        for fn, r, ret in users:
            base[fn["raw"]] = simulate(fn, tmpl)[0]
        wrong = sum(1 for fn, r, ret in users if r["status"] != "MATCH" and raw in ret
                    and base[fn["raw"]].get(raw, 0) != ret[raw])
        print("  open functions whose count of it differs from retail's now: %d" % wrong)
        print("%6s %6s %6s %6s %6s %6s  %s" % ("delta", "open+", "open-", "lostM", "fixed", "broke",
                                               "open functions whose count of this callee becomes retail's"))
        for d in parse_range(a.deltas):
            if d == 0:
                continue
            better = worse = lost = hit = broke = 0
            fixed, lost_names, broke_names, worse_names = [], [], [], []
            for fn, r, ret in users:
                sim, unk = simulate(fn, tmpl, raw, d)
                b = base[fn["raw"]]
                if r["status"] == "MATCH":
                    if sim != b:
                        lost += 1
                        lost_names.append(r["name"])
                    continue
                m0, m1 = mismatch(b, ret), mismatch(sim, ret)
                better += m1 < m0
                worse += m1 > m0
                if m1 > m0:
                    worse_names.append(r["name"])
                if raw in ret and b.get(raw, 0) != ret[raw] and sim.get(raw, 0) == ret[raw]:
                    hit += 1
                    fixed.append(r["name"] + ("?" if unk else ""))
                if raw in ret and b.get(raw, 0) == ret[raw] and sim.get(raw, 0) != ret[raw]:
                    broke += 1
                    broke_names.append(r["name"])
            print("%+6d %6d %6d %6d %6d %6d  %s" % (d, better, worse, lost, hit, broke, ", ".join(fixed[:6])
                                                 + (" ..." if len(fixed) > 6 else "")))
            if a.verbose:
                for label, names in (("lost", lost_names), ("broke", broke_names), ("worse", worse_names)):
                    if names:
                        print("         %s: %s%s" % (label, ", ".join(names[:12]), " ..." if len(names) > 12 else ""))
        print()
    return 0


def windows(fn, tmpl, retail, lo, hi, only=None):
    """[(start, end)] own-cost deltas in lo..hi that give retail's count for every callee (or only `only`)."""
    out, cur = [], None
    for d in range(lo, hi + 1):
        sim, _ = simulate(fn, tmpl, own=d)
        keys = [only] if only else list(retail)
        ok = all(sim.get(k, 0) == retail[k] for k in keys if k in retail)
        if ok and cur is None:
            cur = d
        if not ok and cur is not None:
            out.append((cur, d - 1))
            cur = None
    if cur is not None:
        out.append((cur, hi))
    return out


def cmd_own(a):
    traces = unit_traces()
    by_sym, cs, by_raw = load_context()
    rows = subjects(traces, by_sym, cs, by_raw)
    tmpl = c2inline.templates([fn for _, recs in traces for fn in recs])
    raw_only = None
    if a.callee:
        raws = resolve_callee(rows, a.callee)
        if len(raws) != 1:
            raise SystemExit("--callee names %d callees: %s" % (len(raws), ", ".join(raws.values()) or "none"))
        raw_only = next(iter(raws))
    print("%-9s %-46s %5s %6s  %s" % ("addr", "function", "score", "own", "own-cost windows giving retail's counts"))
    for fn, r, ret in rows:
        if r["status"] != "DIFF":
            continue
        base, _ = simulate(fn, tmpl)
        diff = [k for k in ret if base.get(k, 0) != ret[k]]
        if not diff or (raw_only and raw_only not in diff):
            continue
        w = windows(fn, tmpl, ret, -a.range, a.range, raw_only)
        names = sorted({s["callee"] for _, s, _ in c2inline.walk(fn["sites"]) if s["raw"] in diff})
        print("%-9s %-46s %5.1f %6d  %s" % (r["addr"], r["name"][:46], r["score"], fn["own"],
                                          " ".join("%+d..%+d" % x for x in w) or "none"))
        print("          differs: " + ", ".join(names))
    return 0


def cmd_units(a):
    for unit, records in unit_traces():
        print("%-48s %d functions" % (unit, len(records)))
    return 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("callee")
    c.add_argument("name")
    c.add_argument("--deltas", default="-20..20")
    c.add_argument("-v", "--verbose", action="store_true")
    o = sub.add_parser("own")
    o.add_argument("--range", type=int, default=300)
    o.add_argument("--callee")
    sub.add_parser("units")
    a = ap.parse_args(argv)
    return {"callee": cmd_callee, "own": cmd_own, "units": cmd_units}[a.cmd](a)


if __name__ == "__main__":
    sys.exit(main())
