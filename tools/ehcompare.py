"""Compare the EH unwind funclets and handler stubs of the compiled functions with retail's.

VC6 compiles a function with unwind actions (/GX and a destructible local, a `new` whose constructor can throw, a
try block) with a `.text$x` section beside its code: the unwind funclets (`lea ecx, [ebp-N]; jmp ~T`), the catch
blocks, and last the handler stub (`mov eax, offset FuncInfo; jmp ___CxxFrameHandler`), with the FuncInfo, its unwind
map and its try-block map in `.xdata$x`. The linker groups every `.text$x` at the end of retail's `.text`
(from 0x870FB6 to the end of the section), where nothing is annotated and nothing is counted.

For each compiled function whose object section pushes a handler label, this tool finds retail's handler through the
annotated address's `push -1; push offset handler`, places our `.text$x` so the two handlers coincide, and compares:

- the bytes of each piece (funclet, catch block, handler stub), with every relocation resolved: a destructor or other
  callee by its annotation (the unit's own copy first) or config/symbols.txt, a label of the section by its place;
- the FuncInfo: the state count, and per unwind state its `toState` and its action (which piece it runs);
- the try blocks: their state ranges, their catch count and the catch handlers' pieces.

A state whose action or `toState` differs says the locals were declared (constructed) in another order, or a local
is missing or extra; a funclet whose destructor differs is a wrong type at that state.

    python tools/ehcompare.py                  # the totals, and each function whose EH data differs
    python tools/ehcompare.py --unit game/TGTrace
    python tools/ehcompare.py --all            # every function, the matching ones too
    python tools/ehcompare.py --addr 0x720AB0  # one function, piece by piece

A report only: it changes nothing, and whether funclets count is the user's ruling.
"""

import argparse
import bisect
import collections
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import coff  # noqa: E402

REL32 = coff.IMAGE_REL_I386_REL32
DIR32 = coff.IMAGE_REL_I386_DIR32
EH_MAGIC = 0x19930520
EH_LO = 0x870FB6     # retail's grouped .text$x runs from here to the end of .text


# ---------------------------------------------------------------- retail side

def retail_handler(read, addr, scan=48):
    """(site of the handler's address, handler address, FuncInfo address) from the function's prologue, or None.

    The prologue pushes the handler (`push -1; push offset handler`, 68 imm32, which /O2 may schedule apart) or, in
    the /O1 runtime library, loads it for __EH_prolog (`mov eax, offset handler`, B8 imm32). The handler is
    `mov eax, offset FuncInfo` (B8) then a jump (E9), and the FuncInfo starts with VC6's magic number."""
    b = read(addr, scan)
    if not b:
        return None
    for i in range(len(b) - 4):
        if b[i] not in (0x68, 0xB8):
            continue
        h = struct.unpack_from("<I", b, i + 1)[0]
        s = read(h, 10)
        if not s or len(s) < 10 or s[0] != 0xB8 or s[5] != 0xE9:
            continue
        fi = struct.unpack_from("<I", s, 1)[0]
        m = read(fi, 4)
        if m and len(m) == 4 and struct.unpack("<I", m)[0] == EH_MAGIC:
            return addr + i + 1, h, fi
    return None


def retail_funcinfo(read, fi):
    """The FuncInfo at fi as {'max', 'unwind': [(toState, action)], 'try': [(low, high, catchHigh, [handler])]}, or
    None when its magic is wrong."""
    def dw(a):
        b = read(a, 4)
        return struct.unpack("<I", b)[0] if b and len(b) == 4 else None

    if dw(fi) != EH_MAGIC:
        return None
    n, umap, ntry, tmap = dw(fi + 4), dw(fi + 8), dw(fi + 12), dw(fi + 16)
    unwind = []
    for k in range(min(n or 0, 4096)):
        to = dw(umap + 8 * k)
        unwind.append((None if to is None else struct.unpack("<i", struct.pack("<I", to))[0], dw(umap + 8 * k + 4)))
    tries = []
    for k in range(min(ntry or 0, 256)):
        e = tmap + 20 * k
        low, high, chigh, ncatch, harr = (dw(e + 4 * j) for j in range(5))
        handlers = [dw(harr + 16 * j + 12) for j in range(min(ncatch or 0, 64))]
        tries.append((low, high, chigh, handlers))
    return {"max": n, "unwind": unwind, "try": tries}


# ---------------------------------------------------------------- our side

class Obj:
    """An object's symbols by section, and its relocations by (section, offset)."""

    def __init__(self, c):
        self.c = c
        self.by_sec = collections.defaultdict(list)
        self.by_name = {}
        for s in c.symbols.values():
            if s.section > 0:
                self.by_sec[s.section].append(s)
            if s.defined and s.name not in self.by_name:
                self.by_name[s.name] = s
        self.relocs = {}
        for sec in c.sections:
            self.relocs[sec.index] = {off: (c.symbols[si], typ) for off, si, typ in sec.relocs}

    def section(self, n):
        return self.c.sections[n - 1]

    def labels(self, n):
        """The section's labels ($L) and other named offsets, sorted, without the section symbol itself."""
        return sorted({s.value for s in self.by_sec[n] if s.name != self.section(n).name} | {0})

    def dword(self, n, off):
        """(stored value, relocation symbol or None) of the dword at the section's offset."""
        data = self.section(n).data
        v = struct.unpack_from("<I", data, off)[0] if off + 4 <= len(data) else None
        r = self.relocs[n].get(off)
        return v, (r[0] if r else None)


def handler_label(obj, fsym):
    """(.text$x section number, handler offset) the function's code pushes: a DIR32 relocation in the function's
    section to a symbol defined in a .text$x section."""
    sec = fsym.section
    lo, hi = fsym.value, fsym.value + obj.section(sec).size
    for off, (s, typ) in sorted(obj.relocs[sec].items()):
        if typ != DIR32 or not (lo <= off < hi) or s.section <= 0:
            continue
        if obj.section(s.section).name.startswith(".text$x"):
            stored = obj.dword(sec, off)[0] or 0
            return s.section, s.value + stored
    return None


def our_funcinfo(obj, xsec, hoff):
    """Our FuncInfo, read through the handler stub's `mov eax, offset $T`: like retail_funcinfo's, with actions and
    catch handlers as (section number, offset), None for none."""
    v, s = obj.dword(xsec, hoff + 1)
    if s is None or s.section <= 0:
        return None
    fsec, fo = s.section, s.value + (v or 0)

    def at(sec, off):
        val, sym = obj.dword(sec, off)
        if sym is None:
            return val, None, None
        return val, sym.section, sym.value + (val or 0)

    magic = at(fsec, fo)[0]
    if magic != EH_MAGIC:
        return None
    n = at(fsec, fo + 4)[0]
    _, us, uo = at(fsec, fo + 8)
    ntry = at(fsec, fo + 12)[0]
    _, ts, to = at(fsec, fo + 16)
    unwind = []
    for k in range(n or 0):
        st = at(us, uo + 8 * k)[0]
        _, asec, aoff = at(us, uo + 8 * k + 4)
        unwind.append((struct.unpack("<i", struct.pack("<I", st))[0], (asec, aoff) if asec else None))
    tries = []
    for k in range(ntry or 0):
        e = to + 20 * k
        low, high, chigh, ncatch = (at(ts, e + 4 * j)[0] for j in range(4))
        _, hs, ho = at(ts, e + 16)
        handlers = []
        for j in range(ncatch or 0):
            _, cs, co = at(hs, ho + 16 * j + 12)
            handlers.append((cs, co) if cs else None)
        tries.append((low, high, chigh, handlers))
    return {"max": n, "unwind": unwind, "try": tries}


# ---------------------------------------------------------------- comparing

def compare_section(data, relocs, labels, base, read, resolve):
    """Each piece of a .text$x placed at base against retail, as a dict: offset, size, status ('ok'; 'referent' when
    the bytes and every resolved relocation agree but a name has no retail address; 'diff'), notes, and refs: the
    (symbol name, retail target, our candidate addresses) of each relocation to a name, and whether the piece's other
    bytes agree ('bytes_ok').

    relocs is {offset: (symbol name, type, symbol section offset or None, stored value)}; resolve(name) gives the set
    of retail addresses a name may stand for (empty when unknown). A label of the section resolves to base + offset."""
    retail = read(base, len(data)) or b""
    bounds = sorted(set(labels) | {len(data)})
    pieces = []
    for a, b in zip(bounds, bounds[1:]):
        if a >= len(data):
            break
        p = {"offset": a, "size": b - a, "status": "ok", "notes": [], "refs": [], "bytes_ok": True}
        mask = set()
        for off, (name, typ, local, stored) in sorted(relocs.items()):
            if not (a <= off < b):
                continue
            mask.update(range(off, off + 4))
            if off + 4 > len(retail):
                p["status"] = "diff"
                continue
            field = struct.unpack_from("<I", retail, off)[0]
            if typ == REL32:
                got = (base + off + 4 + struct.unpack("<i", struct.pack("<I", field))[0]) & 0xFFFFFFFF
            else:
                got = field
            if local is not None:
                want = {base + local + stored}
            elif typ != REL32 and name.startswith("$T"):
                want = {got}            # the FuncInfo: compared structurally
            else:
                want = {x + stored for x in resolve(name)}
                p["refs"].append((name, got, want))
            if not want:
                p["notes"].append("unresolved %s (retail 0x%X)" % (name, got))
                if p["status"] == "ok":
                    p["status"] = "referent"
            elif got not in want:
                p["status"] = "diff"
                p["notes"].append("%s: retail 0x%X, ours %s" % (name, got, "/".join("0x%X" % w for w in sorted(want))))
        for i in range(a, b):
            if i in mask:
                continue
            if i >= len(retail) or retail[i] != data[i]:
                p["status"] = "diff"
                p["bytes_ok"] = False
                p["notes"].append("bytes differ at +0x%X" % i)
                break
        pieces.append(p)
    return pieces


def state_diffs(ours, retail, place):
    """The unwind states and try blocks that differ, as text lines. place((section, offset)) is the retail address
    our label stands for (None when unknown)."""
    def where(t):
        return None if t is None else place(t)

    out = []
    if ours["max"] != retail["max"]:
        out.append("states: ours %d, retail %d" % (ours["max"], retail["max"]))
    for k in range(max(len(ours["unwind"]), len(retail["unwind"]))):
        o = ours["unwind"][k] if k < len(ours["unwind"]) else None
        r = retail["unwind"][k] if k < len(retail["unwind"]) else None
        ov = None if o is None else (o[0], where(o[1]))
        if r is not None and not r[1]:
            r = (r[0], None)
        if ov != r:
            out.append("state %d: ours %s, retail %s" % (k, fmt_state(ov), fmt_state(r)))
    if len(ours["try"]) != len(retail["try"]):
        out.append("try blocks: ours %d, retail %d" % (len(ours["try"]), len(retail["try"])))
    for k, (o, r) in enumerate(zip(ours["try"], retail["try"])):
        oh = [where(h) for h in o[3]]
        if tuple(o[:3]) != tuple(r[:3]) or oh != r[3]:
            out.append("try %d: ours states %s catches %s, retail states %s catches %s"
                       % (k, o[:3], fmt_list(oh), r[:3], fmt_list(r[3])))
    return out


def fmt_state(s):
    if s is None:
        return "-"
    return "(to %d, %s)" % (s[0], "none" if not s[1] else "0x%X" % s[1])


def fmt_list(xs):
    return "[" + ", ".join("-" if x is None else "0x%X" % x for x in xs) + "]"


# ---------------------------------------------------------------- the tree

def name_index(rows, claims):
    """(by (unit, decorated name) -> addresses, by decorated name -> addresses)."""
    by_unit = collections.defaultdict(set)
    by_name = collections.defaultdict(set)
    for r in rows:
        sym = r.get("symbol")
        if not sym:
            continue
        x = int(r["addr"], 16)
        by_unit[(r.get("unit"), sym)].add(x)
        by_name[sym].add(x)
    for name, x, _ in claims:
        by_name[name].add(x)
    return by_unit, by_name


def analyse(rows, claims, read, load_obj, only_unit=None, only_addr=None):
    """One result per compiled function with a handler in our object or in retail."""
    by_unit, by_name = name_index(rows, claims)
    results = []
    for r in rows:
        unit, sym = r.get("unit"), r.get("symbol")
        if not sym or not unit or unit.startswith("("):
            continue
        x = int(r["addr"], 16)
        if only_unit and unit != only_unit:
            continue
        if only_addr is not None and x != only_addr:
            continue
        obj = load_obj(unit)
        if obj is None or sym not in obj.by_name:
            continue
        fs = obj.by_name[sym]
        ours = handler_label(obj, fs) if fs.section > 0 else None
        ret = retail_handler(read, x, min(48, r.get("size") or 48))
        if ours is None and ret is None:
            continue
        res = {"addr": x, "name": r.get("name"), "unit": unit, "status": r["status"], "pieces": [], "states": [],
               "size": 0, "matched": 0, "referent": 0, "base": None}
        results.append(res)
        if ours is None or ret is None:
            res["states"].append("handler: ours %s, retail %s" % ("yes" if ours else "none", "yes" if ret else "none"))
            continue
        xsec, hoff = ours
        _, h, fi = ret
        base = h - hoff
        res["base"] = base
        sec = obj.section(xsec)

        def resolve(name, unit=unit):
            return by_unit.get((unit, name)) or by_name.get(name, set())

        relocs = {}
        for off, (s, typ) in obj.relocs[xsec].items():
            stored = obj.dword(xsec, off)[0] or 0
            local = s.value if s.section == xsec else None
            relocs[off] = (s.name, typ, local, stored if typ == DIR32 else 0)
        pieces = compare_section(sec.data, relocs, obj.labels(xsec), base, read, resolve)
        res["pieces"] = pieces
        res["size"] = len(sec.data)
        res["matched"] = sum(p["size"] for p in pieces if p["status"] == "ok")
        res["referent"] = sum(p["size"] for p in pieces if p["status"] == "referent")
        of = our_funcinfo(obj, xsec, hoff)
        rf = retail_funcinfo(read, fi)
        if of is None or rf is None:
            res["states"].append("FuncInfo: ours %s, retail %s" % ("ok" if of else "unreadable",
                                                                   "ok" if rf else "unreadable"))
        else:
            code_base = x - fs.value

            def place(t, xsec=xsec, base=base, fsec=fs.section, code_base=code_base):
                sec_n, off = t
                if sec_n == xsec:
                    return base + off
                if sec_n == fsec:
                    return code_base + off
                return None

            res["states"] = state_diffs(of, rf, place)
    return results


def summarize(results):
    """Totals over the placed sections, each COMDAT function's section counted once."""
    counted = {}
    for r in results:
        if r["base"] is not None and r["size"]:
            counted.setdefault(r["base"], r)
    rs = list(counted.values())
    exact = [r for r in rs if r["matched"] == r["size"] and not r["states"]]
    return {
        "functions": len(results),
        "compared": len(rs),
        "exact": len(exact),
        "bytes": sum(r["size"] for r in rs),
        "matched": sum(r["matched"] for r in rs),
        "referent": sum(r["referent"] for r in rs),
        "state_diffs": sum(1 for r in rs if r["states"]),
        "no_handler": sum(1 for r in results if r["base"] is None),
        "exact_fn_sections": sum(1 for r in rs if r["status"] == "MATCH"),
        "exact_fn_matched": sum(r["matched"] for r in rs if r["status"] == "MATCH"),
        "exact_fn_referent": sum(r["referent"] for r in rs if r["status"] == "MATCH"),
        "exact_fn_bytes": sum(r["size"] for r in rs if r["status"] == "MATCH"),
    }


def name_votes(results, statuses=("MATCH",)):
    """{decorated name: Counter(retail target)} from the funclets of functions with these statuses whose bytes agree
    with retail's apart from the relocation: what each destructor (or other callee) name reaches in retail."""
    votes = collections.defaultdict(collections.Counter)
    ours = {}
    for r in results:
        if r["status"] not in statuses:
            continue
        for p in r["pieces"]:
            if not p["bytes_ok"]:
                continue
            for name, got, want in p["refs"]:
                votes[name][got] += 1
                ours.setdefault(name, set()).update(want)
    return votes, ours


def main(argv=None):
    import decomp
    import openwork

    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--unit", help="only this unit's functions")
    ap.add_argument("--addr", help="only the function at this address, piece by piece")
    ap.add_argument("--all", action="store_true", help="list every function, the matching ones too")
    ap.add_argument("--names", action="store_true",
                    help="what each callee name of the exact functions' funclets reaches in retail, against its "
                         "annotation: unannotated targets and disagreeing identities")
    a = ap.parse_args(argv)

    rows, claims = openwork.load()
    rows = [r for r in rows if not (r.get("name") or "").startswith("_$E")]
    img = decomp.pe.Image(decomp.target_image())
    cache = {}

    def load_obj(unit):
        if unit not in cache:
            p = decomp.BUILD / "obj" / (unit + ".obj")
            cache[unit] = Obj(decomp.load_coff(p)) if p.exists() else None
        return cache[unit]

    addr = int(a.addr, 16) if a.addr else None
    results = analyse(rows, claims, img.read, load_obj, a.unit, addr)
    if a.names:
        votes, ours = name_votes(results)
        annotated = {int(r["addr"], 16): (r.get("symbol") or r.get("name")) for r in rows}
        for name in sorted(votes, key=lambda n: -sum(votes[n].values())):
            for got, n in votes[name].most_common():
                want = ours.get(name) or set()
                if got in want:
                    continue
                held = annotated.get(got)
                print("%-70s retail 0x%06X x%-3d ours %-20s %s" % (
                    name, got, n, "/".join("0x%X" % w for w in sorted(want)) or "(none)",
                    "annotated as " + held if held else "not annotated"))
        return 0
    for r in sorted(results, key=lambda r: r["addr"]):
        bad = r["states"] or r["matched"] != r["size"]
        if not (bad or a.all or addr is not None):
            continue
        print("0x%06X %-6s %-50s %s  EH 0x%s  %d/%d bytes" % (
            r["addr"], r["status"], (r["name"] or "")[:50], r["unit"],
            "%X" % r["base"] if r["base"] is not None else "-", r["matched"], r["size"]))
        for line in r["states"]:
            print("    " + line)
        for p in r["pieces"]:
            if p["status"] != "ok" or addr is not None:
                print("    piece +0x%X (%d bytes) %s %s" % (p["offset"], p["size"], p["status"], "; ".join(p["notes"])))
    s = summarize(results)
    hi = img.text[1] + img.text[2]
    print("functions with EH data: %d; %d .text$x sections placed in retail (a COMDAT's once), %d with no handler on "
          "one side" % (s["functions"], s["compared"], s["no_handler"]))
    print("sections exact (bytes, relocations and FuncInfo states): %d of %d" % (s["exact"], s["compared"]))
    print(".text$x bytes matched: %d of %d placed (%d more with a callee not yet annotated)"
          % (s["matched"], s["bytes"], s["referent"]))
    print("  of the %d sections of exact functions: %d of %d bytes (%d more with a callee not yet annotated)"
          % (s["exact_fn_sections"], s["exact_fn_matched"], s["exact_fn_bytes"], s["exact_fn_referent"]))
    print("sections whose unwind states or try blocks differ: %d" % s["state_diffs"])
    print("retail's grouped .text$x: 0x%X-0x%X (%d bytes, alignment fill included)" % (EH_LO, hi, hi - EH_LO))
    return 0


if __name__ == "__main__":
    sys.exit(main())
