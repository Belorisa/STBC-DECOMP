"""Type-signal census: instruction classes that show a local's or member's type, counted ours against retail.

A wall that comes from a misread type (an `int` that was `unsigned short`, a signed count read as unsigned) shows
as counts that differ in a few telling classes: signed against unsigned jumps, `sar` against `shr`, `movsx` against
`movzx`, 16-bit and 8-bit operands, `cdq`/`idiv`, `imul` kept against strength-reduced, a count-down `dec` against a
compare with a constant. The census prints, per function, only the classes whose counts differ.

    python tools/typecensus.py 0x4E40A0 0x4F5E30         # named functions
    python tools/typecensus.py --open [--min 40 --max 99.9] [--unit-prefix game/]   # every open function in range
    python tools/typecensus.py --open --only jsign,juns  # keep functions where these classes differ

A report: a lead for H6 (docs/levers/locals.md, "An `unsigned short` loop counter ..."), not a verdict. Retail is
read up to the next known address, as walls.py does.
"""

import argparse
import collections
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

CLASSES = {
    "jsign": re.compile(r"^j(l|g|ge|le|nl|ng|nge|nle)$"),
    "juns": re.compile(r"^j(b|a|ae|be|nb|na|nae|nbe)$"),
    "sar": re.compile(r"^sar$"),
    "shr": re.compile(r"^shr$"),
    "movsx": re.compile(r"^movsx$"),
    "movzx": re.compile(r"^movzx$"),
    "cdq/idiv": re.compile(r"^(cdq|idiv)$"),
    "div": re.compile(r"^div$"),
    "imul": re.compile(r"^imul$"),
    "dec": re.compile(r"^dec$"),
    "fild": re.compile(r"^fild$"),
}
W16 = re.compile(r"\b(ax|bx|cx|dx|si|di|bp)\b|(?<![dq])word ptr")
B8 = re.compile(r"\b(al|bl|cl|dl|ah|bh|ch|dh)\b|byte ptr")
CMP_IMM = re.compile(r"^e\w\w, (0x[0-9a-f]+|\d+)$")


def classes_of(mnemonic, operands):
    """The census classes one instruction counts in."""
    out = [k for k, r in CLASSES.items() if r.match(mnemonic)]
    if mnemonic not in ("movsx", "movzx") and W16.search(operands):
        out.append("w16")
    if mnemonic not in ("movsx", "movzx") and B8.search(operands):
        out.append("b8")
    if mnemonic == "cmp" and CMP_IMM.match(operands):
        out.append("cmp-imm")
    return out


def census(instructions):
    """Counter of classes over [(mnemonic, operands)]."""
    c = collections.Counter()
    for m, o in instructions:
        c.update(classes_of(m, o))
    return c


def differing(ours, retail):
    """[(class, ours, retail)] for the classes whose counts differ, in a fixed order."""
    order = list(CLASSES) + ["w16", "b8", "cmp-imm"]
    return [(k, ours[k], retail[k]) for k in order if ours[k] != retail[k]]


def instructions(session, target):
    """(ours, retail) as [(mnemonic, operands)] for one annotated function, from a decomp.DiffSession."""
    import decomp
    hit = next(((u, e) for u in session.units.values() for e in u.entries if session.wanted(target, e)), None)
    if hit is None:
        raise decomp.DiffError("no compiled function %s" % target)
    u, entry = hit
    sym = u.symbols.get(entry.addr)
    if sym is None:
        raise decomp.DiffError(u.errors.get(entry.addr) or "no symbol for %s" % target)
    sec = u.obj.section(sym.section)
    start, end = u.obj.function_extent(sym)
    data, _ = session.res.relocate(u, sec, start, end, entry.addr, unresolved={})
    stop = session.res.next_start(entry.addr)
    size = min(stop - entry.addr, 4 * len(data) + 256) if stop else len(data)
    retail = session.img.read(entry.addr, max(size, 1)) or b""
    ours = [(m, o) for _a, m, o in decomp.disasm(data, entry.addr)]
    theirs = [(m, o) for _a, m, o in decomp.disasm(retail, entry.addr)]
    return ours, theirs


def open_targets(lo, hi, prefix):
    import decomp
    rows = json.load(open(decomp.BUILD / "report.json"))["functions"]
    return ["0x%X" % int(r["addr"], 16) for r in rows
            if r["status"] == "DIFF" and lo <= (r["score"] or 0) <= hi and r["unit"].startswith(prefix or "")]


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("targets", nargs="*", help="0xADDRESS or name")
    ap.add_argument("--open", action="store_true", help="every DIFF function in the score range")
    ap.add_argument("--min", type=float, default=0.0)
    ap.add_argument("--max", type=float, default=99.99)
    ap.add_argument("--unit-prefix", help="only units starting with this (game/, netimmerse/)")
    ap.add_argument("--only", help="comma-separated classes: print a function only when one of them differs")
    a = ap.parse_args(argv)

    import decomp
    import funcsource
    targets = list(a.targets) + (open_targets(a.min, a.max, a.unit_prefix) if a.open else [])
    if not targets:
        ap.error("name a function, or give --open")
    only = set(a.only.split(",")) if a.only else None
    with funcsource.CheckoutLock():
        session = decomp.DiffSession(targets)
        for t in targets:
            try:
                ours, theirs = instructions(session, t)
            except decomp.DiffError as e:
                print("%s  ERROR  %s" % (t, e))
                continue
            d = differing(census(ours), census(theirs))
            if only is not None and not any(k in only for k, _, _ in d):
                continue
            print("%s  ours %d retail %d | %s" % (t, len(ours), len(theirs),
                                                  ", ".join("%s %d/%d" % x for x in d) or "same counts"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
