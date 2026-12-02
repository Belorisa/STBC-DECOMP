"""Destructor identities from retail's unwind funclets.

An inline destructor whose body is one call (`~NiTList() { RemoveAll(); }`) compiles to the callee's bytes, so the
two out-of-line copies can't be told apart by their bytes. Retail's unwind funclets can: a funclet is
`lea ecx, [ebp-N]; jmp <destructor>`, and within one object a symbol has one address. When copies annotated with the
same destructor name are reached in two ways (some only by funclets, others only by body calls), the body-call-only
copies are suspects for another identity (the inner callee: RemoveAll, Clear, a `??_G`).

    python tools/funclets.py                 # suspects among every annotated destructor (??1) name
    python tools/funclets.py --all           # every annotated destructor copy with its counts
    python tools/funclets.py --name NiTList  # only names containing this text

A report only: the identity is the reader's call (docs/levers/inline.md, "A free destructor that retail calls out of
line is its nested callee").
"""

import argparse
import bisect
import collections
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def text_section(data):
    """(virtual address, bytes) of the PE image's .text section."""
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    nsec = struct.unpack_from("<H", data, pe + 6)[0]
    opt = struct.unpack_from("<H", data, pe + 20)[0]
    base = struct.unpack_from("<I", data, pe + 24 + 28)[0]
    for i in range(nsec):
        name, _vs, va, rs, rp = struct.unpack_from("<8sIIII", data, pe + 24 + opt + i * 40)
        if name.startswith(b".text"):
            return base + va, data[rp:rp + rs]
    raise ValueError("no .text section")


def is_funclet_jump(tb, i):
    """The E9 at i follows `lea ecx, [ebp+disp8]` (8D 4D xx) or `lea ecx, [ebp+disp32]` (8D 8D xx xx xx xx)."""
    if i >= 3 and tb[i - 3] == 0x8D and tb[i - 2] == 0x4D:
        return True
    return i >= 6 and tb[i - 6] == 0x8D and tb[i - 5] == 0x8D


def scan_refs(tva, tb, targets):
    """{target: {"call": [sites], "funclet": [sites], "jmp": [sites]}} for every rel32 E8/E9 into targets."""
    refs = {t: {"call": [], "funclet": [], "jmp": []} for t in targets}
    for i in range(len(tb) - 4):
        op = tb[i]
        if op not in (0xE8, 0xE9):
            continue
        t = (tva + i + 5 + struct.unpack_from("<i", tb, i + 1)[0]) & 0xFFFFFFFF
        if t not in refs:
            continue
        site = tva + i
        if op == 0xE8:
            refs[t]["call"].append(site)
        elif is_funclet_jump(tb, i):
            refs[t]["funclet"].append(site)
        else:
            refs[t]["jmp"].append(site)
    return refs


def suspects(copies, refs):
    """Copies of one name that only bodies call, while another copy of the name is reached only by funclets."""
    fun_only = [a for a in copies if refs[a]["funclet"] and not refs[a]["call"]]
    if not fun_only:
        return []
    return [a for a in copies if refs[a]["call"] and not refs[a]["funclet"]]


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--all", action="store_true", help="every annotated destructor copy with its counts")
    ap.add_argument("--name", help="only decorated names containing this text")
    ap.add_argument("--exe", default=str(ROOT / "orig" / "stbc.exe"))
    ap.add_argument("--report", default=str(ROOT / "build" / "report.json"))
    a = ap.parse_args(argv)

    tva, tb = text_section(Path(a.exe).read_bytes())
    funcs = json.load(open(a.report))["functions"]
    funcs = list(funcs.values()) if isinstance(funcs, dict) else funcs
    byaddr = sorted((int(f["addr"], 16), f) for f in funcs)
    keys = [k for k, _ in byaddr]

    def owner(site):
        i = bisect.bisect_right(keys, site) - 1
        return byaddr[i][1] if i >= 0 else None

    names = collections.defaultdict(list)
    for addr, f in byaddr:
        sym = f.get("symbol") or ""
        if sym.startswith("??1") and (not a.name or a.name in sym):
            names[sym].append(addr)
    refs = scan_refs(tva, tb, {x for v in names.values() for x in v})

    found = 0
    for sym, copies in sorted(names.items()):
        sus = suspects(copies, refs)
        if not (sus or a.all):
            continue
        print(sym)
        for c in copies:
            r = refs[c]
            mark = "  SUSPECT" if c in sus else ""
            print("  0x%06X calls %-3d funclets %-3d jmps %-2d%s" % (c, len(r["call"]), len(r["funclet"]),
                                                                 len(r["jmp"]), mark))
            if c in sus:
                found += 1
                for s in r["call"]:
                    f = owner(s)
                    print("      body call 0x%06X in %s %s %s %s" % (
                        s, f["addr"], f["name"], f["status"], f.get("score")) if f else "      body call 0x%06X" % s)
    print("%d suspect cop%s" % (found, "y" if found == 1 else "ies"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
