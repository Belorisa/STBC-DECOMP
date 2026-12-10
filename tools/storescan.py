"""Read-modify-write and repeated stores where retail stores once: a lead list over the open functions.

    python tools/storescan.py                       # every open (DIFF) function, ranked by score
    python tools/storescan.py --unit game/TGInputManager --min 40 [--json FILE] [--show N]

Two shapes of one source difference: retail builds a value in a register and stores it with one `mov [mem], reg`,
where ours writes the member in place or twice.
  rmw     ours has `or|and|add|sub|xor [mem], reg|imm` on a memory operand that retail only writes with a plain `mov`
          (a member `|=` / `&=` that retail spells as one conditional assignment: TGInputManager::SetGamepadButtonFlag)
  twice   ours stores to a memory operand more often than retail does, retail storing it at least once (a value
          stored, then overwritten on a fallback path, that retail stores once after the fallback:
          WeaponSystem::UpdateWeapons)
Ours' writes are counted per operand text (one base register: one object); retail's per key (size, displacement,
and the base register when that is esp or ebp), for the base register that writes the key most, since the two
allocations may give an object different registers. A `twice` finding is one store more on ours' side exactly. Retail's function is
read to the next annotated or listed function (trailing padding dropped), so instructions past our function's end are
still counted; a frame slot (esp-based) moves with the frame and push depth, so its hits are marked `frame` and ranked
after the member ones. A lead list: the gate and the reader test decide.
"""
import argparse
import bisect
import json
import re
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import decomp  # noqa: E402
import funcsource  # noqa: E402

RMW = ("or", "and", "add", "sub", "xor")
MEM = re.compile(r"^(?P<size>byte|word|dword|qword) ptr \[(?P<inner>[^\]]+)\]$")


def mem_key(op):
    """(size, base class, displacement) of a memory operand, or None. A two-register or absolute address keeps its
    text (a global's address is retail's own on both sides)."""
    m = MEM.match(op.strip())
    if not m:
        return None
    inner = m.group("inner").replace(" ", "")
    b = re.fullmatch(r"(e[a-z]{2})(?:([+-])(0x[0-9a-f]+|\d+))?", inner)
    if not b:
        if re.fullmatch(r"0x[0-9a-f]+", inner):
            return (m.group("size"), "abs", inner)
        # a two-register address: its terms sorted ([eax+ecx+4] and [ecx+eax+4] are one operand)
        terms = re.findall(r"[+-]?[^+-]+", inner)
        return (m.group("size"), "x", "+".join(sorted(t.lstrip("+") for t in terms)))
    disp = int(b.group(3), 0) if b.group(3) else 0
    if b.group(2) == "-":
        disp = -disp
    base = b.group(1) if b.group(1) in ("esp", "ebp") else "r"
    return (m.group("size"), base, disp)


def fmt_key(k):
    size, base, disp = k
    if base in ("abs", "x"):
        return "%s [%s]" % (size, disp)
    return "%s [%s%s]" % (size, base if base != "r" else "reg", "%+#x" % disp if disp else "")


def writes(ins):
    """{key: Counter(kind)} of the memory writes of an instruction list: `mov` (from a register), `movi` (an
    immediate), `rmw` (an arithmetic op on the memory operand), with the instructions."""
    out = {}
    for _, m, o in ins:
        parts = [p.strip() for p in o.split(",", 1)]
        if len(parts) != 2:
            continue
        k = mem_key(parts[0])
        if k is None:
            continue
        if m == "mov":
            kind = "mov" if re.fullmatch(r"[a-d]l|[a-d]h|[a-d]x|e\w\w|[sd]i|bp", parts[1]) else "movi"
        elif m in RMW:
            kind = "rmw"
        else:
            continue
        d = out.setdefault(k, {"n": Counter(), "ins": []})
        d["n"][kind] += 1
        d["ins"].append("%s %s" % (m, o))
    return out


def operand_id(op):
    """A memory operand's key with its base register: one object's member (a two-register address is its key)."""
    k = mem_key(op)
    if k is None or k[1] in ("abs", "x"):
        return k
    return k + (re.match(r"\w+ ptr \[(e\w\w)", op.strip()).group(1),)


def by_operand(ins):
    """{operand id: [instructions]} of the memory writes of an instruction list."""
    out = {}
    for _, m, o in ins:
        parts = [p.strip() for p in o.split(",", 1)]
        if len(parts) == 2 and (m == "mov" or m in RMW) and mem_key(parts[0]) is not None:
            out.setdefault(operand_id(parts[0]), []).append("%s %s" % (m, o))
    return out


def garbage(i):
    """`add byte ptr [reg], reg8`: zero bytes (a table or padding) read as code."""
    return re.fullmatch(r"add byte ptr \[e\w\w\], [a-d][lh]", i) is not None


def hits(ours, retail):
    """The rmw and twice findings of one function: [{shape, key, ours, retail}]. Ours' writes are counted per operand
    text (one base register: one object); retail's per key, for the base register that writes it most."""
    wo, wr = writes(ours), writes(retail)
    ro = by_operand(retail)
    out = []
    for op, ins in by_operand(ours).items():
        ins = [i for i in ins if not garbage(i)]
        k = op[:3]
        if not ins or k not in wr:
            continue
        theirs = max((v for o, v in ro.items() if o[:3] == k), key=len)
        rmw_o = sum(1 for i in ins if i.split()[0] in RMW)
        rmw_r = sum(1 for i in theirs if i.split()[0] in RMW)
        if wo[k]["n"]["rmw"] > wr[k]["n"]["rmw"] and wr[k]["n"]["mov"] > wo[k]["n"]["mov"]:
            # counted over the key on both sides: an rmw retail has on another base register is no finding
            out.append({"shape": "rmw", "key": k, "ours": ins, "retail": theirs})
        elif len(ins) >= 2 and len(theirs) == len(ins) - 1 and rmw_r <= rmw_o:
            out.append({"shape": "twice", "key": k, "ours": ins, "retail": theirs})
    return out


def trimmed(ins):
    while ins and ins[-1][1] in ("int3", "nop"):
        ins = ins[:-1]
    return ins


class Reader:
    """Ours and retail's instructions of open functions, from one load of the units (decomp.DiffSession's)."""

    def __init__(self, targets, starts):
        self.session = decomp.DiffSession(targets)
        self.starts = starts

    def pair(self, addr):
        s = self.session
        hit = next(((u, e) for u in s.units.values() for e in u.entries
                    if e.kind == "FUNCTION" and e.addr == addr), None)
        if hit is None:
            return None
        u, entry = hit
        sym = u.symbols.get(entry.addr)
        if sym is None:
            return None
        sec = u.obj.section(sym.section)
        start, end = u.obj.function_extent(sym)
        relocs = [r for r in sec.relocs if start <= r[0] < end]
        agree = decomp.agreeing_sites(sec.data[start:end], relocs, start, s.img.read(entry.addr, end - start))
        data, _ = s.res.relocate(u, sec, start, end, entry.addr, unresolved={}, trusted=agree.__contains__)
        i = bisect.bisect_right(self.starts, addr)
        nxt = self.starts[i] if i < len(self.starts) else addr + len(data)
        size = max(len(data), min(nxt - addr, 4 * len(data) + 64))
        retail = s.img.read(entry.addr, size) or b""
        return trimmed(decomp.disasm(data, addr)), trimmed(decomp.disasm(retail, addr))


def main(argv=None, out=print):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--unit", action="append", default=[], help="only these units (prefixes)")
    ap.add_argument("--min", type=float, default=0.0, help="lowest score")
    ap.add_argument("--json", help="write the findings here (default build/storescan.json)")
    ap.add_argument("--show", type=int, default=60, help="print the N best findings (default 60)")
    a = ap.parse_args(argv)
    rows_all = decomp.load_report()["functions"]
    starts = sorted(int(r["addr"], 16) for r in rows_all)
    rows = [r for r in rows_all if r["status"] == "DIFF" and r["score"] >= a.min
            and (not a.unit or r.get("unit", "").startswith(tuple(a.unit)))]
    with funcsource.CheckoutLock():
        reader = Reader([r["addr"] for r in rows], starts)
        found = []
        for r in rows:
            try:
                got = reader.pair(int(r["addr"], 16))
            except Exception as ex:     # one function's failure doesn't stop the scan
                out("  %s: %s" % (r["addr"], ex))
                continue
            if not got:
                continue
            for h in hits(*got):
                found.append({"addr": r["addr"], "name": r["name"], "unit": r["unit"], "score": r["score"],
                              "shape": h["shape"], "operand": fmt_key(h["key"]),
                              "frame": h["key"][1] in ("esp", "ebp"), "ours": h["ours"], "retail": h["retail"]})
    found.sort(key=lambda f: (f["frame"], f["shape"] != "rmw", -f["score"]))
    path = Path(a.json) if a.json else decomp.BUILD / "storescan.json"
    path.write_text(json.dumps(found, indent=1), encoding="utf-8")
    funcs = {f["addr"] for f in found}
    out("%d open functions scanned; %d findings in %d functions (%s)" % (
        len(rows), len(found), len(funcs), ", ".join("%s %d" % (k, v) for k, v in sorted(
            Counter(f["shape"] + ("/frame" if f["frame"] else "") for f in found).items()))))
    for f in found[:a.show]:
        out("%s %-50s %5.1f  %-5s %s%s" % (f["addr"], f["name"][:50], f["score"], f["shape"], f["operand"],
                                           "  (frame)" if f["frame"] else ""))
        out("      ours:   " + " ; ".join(f["ours"][:4]))
        out("      retail: " + " ; ".join(f["retail"][:4]))
    out("written to %s" % path)
    return 0


if __name__ == "__main__":
    sys.exit(main())
