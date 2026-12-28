"""A load on the other side of a branch: retail reads a value in the block before a conditional jump where ours
reads it in the block after it (or the reverse). docs/c2-backend.md, "Scheduling": VC6's scheduler never moves a
load across a branch, so such a load sits where the source read it (docs/rulings-cases.md, 2026-11-24, "MATCH on a proven
compiler rule").

    python tools/branchload.py 0x4F5780 [0x... ...]      # each function's crossing loads
    python tools/branchload.py --json out.json 0x...
    python tools/branchload.py --open --min 90           # every DIFF function of the report scoring 90 or more

What it does: splits ours and retail (as `decomp.py diff` relocates them, tools/c2order.py's Listings) into blocks
at every branch and return. The blocks are paired by their branch mnemonics (by index when the sequences agree, else
over the runs difflib finds equal), and
a read of memory (`load_key`: its masked address, whatever instruction the read was folded into) whose text with its
registers masked sits in retail's block i and ours' block i+1 (and not in ours' i nor retail's i+1) is reported
`retail-above`; the mirror case is `ours-above`. A function whose branch sequences differ and whose paired runs show
no crossing is reported `flow`: its difference is control flow, not a load's place.
"""
import argparse
import difflib
import json
import re
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

REG = re.compile(r"\b(?:e?[abcd]x|[abcd][lh]|e?[sd]i|e?[sb]p)\b")
INT_LOADS = ("mov", "movsx", "movzx", "push", "cmp", "test")   # an integer read of memory, in any form
FLOAT_LOADS = ("fld", "fild")


def is_branch(mnem):
    return mnem.startswith("j") or mnem.startswith("ret")


def is_cond(mnem):
    return mnem.startswith("j") and mnem != "jmp"


def load_key(ins):
    """The masked memory operand of a read, else None: `int [R + 8]` for an integer read in any of its forms (a `mov`
    into a register, a `push` of memory, a `cmp`/`test` against it, which the code generator folds the read into
    when the value has no other use), `fld [R + 8]` for an x87 load. A read through esp is a frame read: its
    displacement moves with every push, so it is left out."""
    mnem, ops = ins[1], ins[2]
    if mnem in FLOAT_LOADS:
        kind, src = "fld", ops
    elif mnem in INT_LOADS:
        parts = ops.split(", ", 1)
        if mnem in ("mov", "movsx", "movzx"):
            if len(parts) != 2 or "[" in parts[0]:
                return None   # a store
            src = parts[1]
        else:
            src = next((p for p in parts if "[" in p), "")
        kind = "int"
    else:
        return None
    m = re.search(r"\[[^\]]*\]", src)
    if not m or "esp" in m.group(0) or "fs:" in src:
        return None
    return "%s %s" % (kind, REG.sub("R", m.group(0)))


def blocks(listing):
    """[(branch mnemonic or None, [instructions])]: the instructions up to and including each branch."""
    out, cur = [], []
    for i in listing:
        cur.append(i)
        if is_branch(i[1]):
            out.append((i[1], cur))
            cur = []
    if cur:
        out.append((None, cur))
    return out


def loads(block):
    return Counter(k for k in (load_key(i) for i in block) if k)


def crossing_loads(ours, retail):
    """{'kind': 'flow'|'partial'|'none'|'crossing', 'hits': [...]} for two instruction lists [(addr, mnem, ops, ...)].
    When the branch sequences differ, only the runs of blocks whose branches agree (difflib on the mnemonics) are
    examined, and a run without a hit is reported `flow`."""
    bo, br = blocks(ours), blocks(retail)
    so, sr = [b[0] for b in bo], [b[0] for b in br]
    pairs = []   # (ours index, retail index) of paired blocks, each followed by its paired successor
    if so == sr:
        pairs = [(i, i) for i in range(len(br) - 1)]
    else:
        sm = difflib.SequenceMatcher(None, so, sr, autojunk=False)
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == "equal":
                pairs += [(i1 + d, j1 + d) for d in range(i2 - i1 - 1)]
    hits = []
    for io, ir in pairs:
        if not is_cond(br[ir][0] or ""):
            continue
        lo, lr = loads(bo[io][1]), loads(br[ir][1])
        no, nr = loads(bo[io + 1][1]), loads(br[ir + 1][1])
        where = "%s at %08X" % (br[ir][0], br[ir][1][-1][0])
        for key in (lr - lo):
            if (no - nr)[key]:
                hits.append({"dir": "retail-above", "load": key, "branch": where})
        for key in (lo - lr):
            if (nr - no)[key]:
                hits.append({"dir": "ours-above", "load": key, "branch": where})
    if hits:
        kind = "crossing"
    else:
        kind = "none" if so == sr else "flow"
    return {"kind": kind, "hits": hits}


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("targets", nargs="*")
    ap.add_argument("--open", action="store_true", help="every DIFF function of build/report.json")
    ap.add_argument("--min", type=float, default=0.0, help="with --open: only scores at least this")
    ap.add_argument("--json")
    a = ap.parse_args(argv)
    if a.open:
        import decomp
        for r in decomp.load_report()["functions"]:
            st = r.get("status", "")
            if st.startswith("DIFF") and float(r.get("score") or 0) >= a.min:
                a.targets.append("0x%X" % int(r["addr"], 16))
    if not a.targets:
        ap.error("name a function, or --open")
    import c2order
    listings = c2order.Listings(a.targets)
    results = []
    for t in a.targets:
        try:
            entry, ours, retail = listings.get(t)
        except SystemExit as e:
            print("%-10s ERROR %s" % (t, e))
            continue
        r = crossing_loads(ours, retail)
        print("%-10s %-8s %s" % (t, r["kind"], entry.name))
        for h in r["hits"]:
            print("    %-12s %-40s before %s" % (h["dir"], h["load"], h["branch"]))
        results.append({"addr": t, "name": entry.name, **r})
    if a.json:
        Path(a.json).write_text(json.dumps(results, indent=1), encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
