"""Identities that rest only on bytes another function shares: annotated twins and how retail reaches each copy.

A one-call body (`~NiTList() { RemoveAll(); }`, a Clear that is one call, a virtual thunk) compiles to its callee's
bytes, and a copy constructor to its operator='s, so a copy annotated with the wrong name of the pair still matches.
What tells the copies apart is how retail reaches them: a body call, an unwind funclet (`lea ecx, [ebp-N]; jmp`,
named by its parent through the EH tables: the prologue's `push offset handler`, the handler's FuncInfo and its
unwind map), a plain jump, an absolute reference (a vtable slot in data, a `push offset` in code). An inline or
template member is one COMDAT, and the linker keeps one copy of each name (it folds no identical bodies: hundreds of
template instances for same-layout types keep their own copies), so

- `split`: a decorated name annotated at several addresses whose copies are reached in disjoint ways (one only by
  funclets or vtables, another only by body calls) has a suspect copy: the body-call-only one may be the inner callee;
- `unit`: one unit's functions (funclets included) reach two copies of one name, two addresses for one symbol in one
  object, so one of those copies carries another name;
- `mixed`: an exact twin group (equal bytes, relocations masked, the same relocation targets) whose members carry
  different names, a destructor name among them reached only by body calls while a twin is reached by a funclet or a
  vtable (expected for a base destructor that a derived class's inlined destructor calls: EdgeMap's NiTMap);
- `swap`: a function that doesn't match calls copy Y where retail calls copy X, and X and Y are exact twins: either
  the caller's source names the wrong one of two same-bodied functions (a copy constructor for an assignment, one
  template argument for another), or one of the two annotations is the wrong identity;
- `funclet`: an unwind funclet reaches a copy annotated with a name that is not a destructor: a funclet only destroys;
- `unproven` (--unproven): a member of a twin group of several names that no matched function reaches (no call,
  funclet, jump or `push offset` from a MATCH row) and no data references: nothing but its bytes ties the name to
  the copy. Mostly benign (dead copies, callers still open); a matched caller proves the pairing as far as its own
  source is right;
- `aliases` (--aliases): one retail address that matched code reaches under two names, read from the units' objects
  in build/obj: equal bytes resolve both (a COMDAT without an annotation takes retail's address and is verified by
  its content), but one function has one name. The CRT's old names (`_close` for `__close`) and aliases listed
  together in config/symbols.txt are left out.

    python tools/twins.py                  # the suspects of split, unit, mixed, swap and funclet
    python tools/twins.py --aliases        # addresses matched code reaches under several names
    python tools/twins.py --unproven       # also the unproven twin-group members
    python tools/twins.py --groups         # every twin group with two or more names, with reference counts
    python tools/twins.py --name NiTList   # only groups with a name containing this text
    python tools/twins.py --who 0x416F80   # every reference to an address, with the function it comes from

A report only: the identity is the reader's call, settled with independent evidence (docs/evidence.md). Run `build`
first: the statuses and the wall notes are build/report.json's.
"""
import argparse
import bisect
import collections
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

KINDS = ("call", "funclet", "jmp", "data", "code")


def is_funclet_jump(tb, i):
    """The E9 at i follows `lea ecx, [ebp+disp8]` (8D 4D xx) or `lea ecx, [ebp+disp32]` (8D 8D xx xx xx xx)."""
    if i >= 3 and tb[i - 3] == 0x8D and tb[i - 2] == 0x4D:
        return True
    return i >= 6 and tb[i - 6] == 0x8D and tb[i - 5] == 0x8D


def scan_refs(tva, tb, targets, abs_sites=()):
    """{target: {kind: [sites]}} for every rel32 E8/E9 in tb and every absolute dword in abs_sites ((site, value,
    in_code)) into targets."""
    refs = {t: {k: [] for k in KINDS} for t in targets}
    n = len(tb)
    for i in range(n - 4):
        op = tb[i]
        if op != 0xE8 and op != 0xE9:
            continue
        t = (tva + i + 5 + struct.unpack_from("<i", tb, i + 1)[0]) & 0xFFFFFFFF
        r = refs.get(t)
        if r is None:
            continue
        if op == 0xE8:
            r["call"].append(tva + i)
        elif is_funclet_jump(tb, i):
            r["funclet"].append(tva + i)
        else:
            r["jmp"].append(tva + i)
    for site, value, in_code in abs_sites:
        r = refs.get(value)
        if r is not None:
            r["code" if in_code else "data"].append(site)
    return refs


EH_MAGIC = 0x19930520   # VC6's FuncInfo magic number


def funclet_parents(tva, tb, read):
    """{funclet address: {sites of the parent's `push offset handler`}} from retail's EH tables.

    A function with unwind actions starts `mov eax, fs:[0]; push -1; push offset handler`; the handler stub is
    `mov eax, offset FuncInfo; jmp __CxxFrameHandler`; FuncInfo is (magic, maxState, pUnwindMap, ...) and each
    unwind map entry is (toState, action), the action being the funclet. read(address, n) reads the image."""
    def dword(a):
        b = read(a, 4)
        return struct.unpack("<I", b)[0] if b and len(b) == 4 else None

    out = {}
    for m in re.finditer(re.escape(bytes([0x6A, 0xFF, 0x68])), tb):
        i = m.start()
        stub = struct.unpack_from("<I", tb, i + 3)[0]
        b = read(stub, 10)
        if not b or len(b) < 10 or b[0] != 0xB8 or b[5] != 0xE9:
            continue
        info = struct.unpack_from("<I", b, 1)[0]
        if dword(info) != EH_MAGIC:
            continue
        n, umap = dword(info + 4), dword(info + 8)
        if not n or not umap or n > 4096:
            continue
        for k in range(n):
            action = dword(umap + 8 * k + 4)
            if action:
                out.setdefault(action, set()).add(tva + i)
    return out


def funclet_owner(site, starts, parents):
    """The parent site of the funclet holding the jump at site: the nearest funclet start at or before it (a funclet
    is a few bytes: `lea ecx, [ebp-N]` then the jump), or None."""
    i = bisect.bisect_right(starts, site) - 1
    if i < 0 or site - starts[i] > 16:
        return None
    return min(parents[starts[i]])


def profile(r):
    """The set of ways a copy is reached: 'body' (calls), 'frame' (funclets, vtables or other data), 'jmp', 'code'."""
    p = set()
    if r["call"]:
        p.add("body")
    if r["funclet"] or r["data"]:
        p.add("frame")
    if r["jmp"]:
        p.add("jmp")
    if r["code"]:
        p.add("code")
    return p


def split_suspects(copies, refs):
    """Copies of one name reached only by body calls while another copy is reached only by funclets or data."""
    frame_only = [a for a in copies if profile(refs[a]) == {"frame"}]
    if not frame_only:
        return []
    return [a for a in copies if profile(refs[a]) == {"body"}]


def unit_conflicts(copies, refs, unit_of):
    """{unit: [copies]} for units whose functions reach two or more copies of one name."""
    seen = collections.defaultdict(set)
    for a in copies:
        for kind in ("call", "funclet", "jmp", "code"):
            for s in refs[a][kind]:
                u = unit_of(s)
                if u:
                    seen[u].add(a)
    return {u: sorted(v) for u, v in seen.items() if len(v) > 1}


def frame_name(sym):
    """A name retail reaches by funclet or vtable rather than body call: a destructor or deleting destructor."""
    return sym.startswith(("??1", "??_G", "??_E"))


def mixed_suspects(group, refs):
    """[(address, symbol, why)] in a twin group of several names: a destructor-like name reached only by body calls
    while a twin of another name is reached by funclets or data."""
    out = []
    framed = [a for a, s in group if "frame" in profile(refs[a])]
    for a, s in group:
        if frame_name(s) and profile(refs[a]) == {"body"} and any(b != a for b in framed):
            out.append((a, s, "destructor name reached only by body calls; twin %s reached by funclet/data" %
                        ", ".join("0x%X" % b for b in framed if b != a)))
    return out


def proven_by(r, status_of):
    """The sites of r (code references only) whose function is a matched row."""
    return [x for k in ("call", "funclet", "jmp", "code") for x in r[k] if status_of(x) == "MATCH"]


def counts(r):
    return " ".join("%s %d" % (k, len(r[k])) for k in KINDS if r[k])


def swap_pairs(note, sig_of):
    """[(retail X, ours Y)] from a row's wall note ("only retail calls ...; only ours calls ...") whose bodies are
    exact twins (sig_of(address) -> signature or None)."""
    m = re.search(r"only retail calls (.*?)(?:;|$)", note or "")
    if not m:
        return []
    o = re.search(r"only ours calls (.*)$", note)
    retail = [int(x, 16) for x in re.findall(r"0x[0-9a-f]+", m.group(1))]
    ours = [int(x, 16) for x in re.findall(r"0x[0-9a-f]+", o.group(1))] if o else []
    out = []
    for x in retail:
        sx = sig_of(x)
        if sx is None:
            continue
        for y in ours:
            if y != x and sig_of(y) == sx:
                out.append((x, y))
    return out


def is_destructor(name):
    """A decorated destructor (??1, ??_D) or a display name of one (~Name)."""
    return name.startswith(("??1", "??_D", "~")) or "::~" in name


REL32, DIR32 = 0x14, 0x06


def function_name(name):
    """A decorated or C name that can stand for code: not a datum, a string, a constant, a label or EH state."""
    if name.startswith(("??_C@", "__real@", "$", "__except_list", "??_R", "??_7", "??_8", "__imp_")):
        return False
    if name.startswith("?") and re.search(r"@@[23][A-Z_]", name):
        return False   # a global or static datum (?name@scope@@3..., @@2...)
    return True


def matched_targets(rows, load_obj, read):
    """{retail address: {decorated name: [(unit, function address)]}}: for each matched function, every relocation
    of its compiled object to a code-like name, with the address retail's identical bytes give it there."""
    out = collections.defaultdict(lambda: collections.defaultdict(list))
    by_unit = collections.defaultdict(list)
    for r in rows:
        if r["status"] == "MATCH" and r.get("symbol") and r.get("unit") and not r["unit"].startswith("("):
            by_unit[r["unit"]].append(r)
    for unit, rs in by_unit.items():
        obj = load_obj(unit)
        if obj is None:
            continue
        defined = {}
        for s in obj.symbols.values():
            if s.defined and s.section > 0 and obj.section(s.section).is_code:
                defined.setdefault(s.name, s)
        for r in rs:
            s = defined.get(r["symbol"])
            if s is None:
                continue
            sec = obj.section(s.section)
            start, end = obj.function_extent(s)
            addr = int(r["addr"], 16)
            for off, symidx, typ in ((x[0], x[1], x[2]) for x in sec.relocs):
                if not start <= off < end or typ not in (REL32, DIR32):
                    continue
                name = obj.symbols[symidx].name
                if not function_name(name):
                    continue
                b = read(addr + off - start, 4)
                if not b or len(b) < 4:
                    continue
                v = struct.unpack("<I", b)[0]
                target = (addr + off - start + 4 + v) & 0xFFFFFFFF if typ == REL32 else v
                out[target][name].append((unit, addr))
    return out


def alias_suspects(targets, weak=(), code=None):
    """[(address, {name: sites})] where matched code reaches one retail address under two or more names. `weak` is a
    set of frozensets of names known to share an address (aliases listed together in config/symbols.txt); `code`,
    when given, a (low, high) range the address must lie in (.text: a datum's address plus an addend is not an
    alias). The CRT's old names (`_unlink` for `__unlink`, OLDNAMES.LIB) count as one name."""
    out = []
    for x, names in sorted(targets.items()):
        if code and not code[0] <= x < code[1]:
            continue
        distinct = {n[1:] if n.startswith("__") else n for n in names}
        if len(distinct) < 2:
            continue
        key = frozenset(names)
        if any(key <= w for w in weak):
            continue
        out.append((x, names))
    return out


def main(argv=None):
    import decomp
    import dupescan
    import openwork

    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--aliases", action="store_true",
                    help="only list retail addresses that matched code reaches under two or more names (reads the "
                         "units' objects in build/obj)")
    ap.add_argument("--groups", action="store_true", help="every twin group with two or more names")
    ap.add_argument("--unproven", action="store_true", help="also list twin-group members no matched code reaches")
    ap.add_argument("--name", help="only groups or names containing this text")
    ap.add_argument("--min-size", type=int, default=8, help="leave out bodies under N bytes (default 8)")
    ap.add_argument("--who", action="append", metavar="ADDR",
                    help="only list every reference to this address with the function it comes from (funclets "
                         "named by their parent); repeatable")
    a = ap.parse_args(argv)

    rows, claims = openwork.load()
    if a.aliases:
        img = decomp.pe.Image(decomp.target_image())

        def load_obj(unit):
            p = decomp.BUILD / "obj" / (unit + ".obj")
            return decomp.load_coff(p) if p.exists() else None

        listed = collections.defaultdict(set)
        for name, x, _ in claims:
            listed[x].add(name)
        weak = [frozenset(v) for v in listed.values() if len(v) > 1]
        found = alias_suspects(matched_targets(rows, load_obj, img.read), weak, (img.text[1], img.text[1] + img.text[2]))
        for x, names in found:
            print("0x%06X" % x)
            for n, sites in sorted(names.items()):
                units = sorted({u for u, _ in sites})
                print("  %-60s %d site%s in %s" % (n, len(sites), "" if len(sites) == 1 else "s",
                                                  ", ".join(units[:4]) + (" ..." if len(units) > 4 else "")))
        print("%d address%s reached under several names" % (len(found), "" if len(found) == 1 else "es"))
        return 0
    rows = [r for r in rows if not (r.get("name") or "").startswith("_$E")]
    img = decomp.pe.Image(decomp.target_image())
    retail = dupescan.Retail(img)
    text_lo = img.text[1]
    text_hi = text_lo + img.text[2]

    info = {}    # address -> [names, unit, status, row size]
    for r in rows:
        x = int(r["addr"], 16)
        e = info.setdefault(x, [[], r.get("unit", "?"), r["status"], r.get("size")])
        e[0].append(r.get("symbol") or r["name"])
    for name, x, _ in claims:
        if text_lo <= x < text_hi:
            e = info.setdefault(x, [[], "(symbols.txt)", "CLAIM", None])
            if name not in e[0]:
                e[0].append(name)
    starts = sorted(info)

    def stop_of(x):
        i = bisect.bisect_right(starts, x)
        return min(starts[i] if i < len(starts) else x + openwork.SCAN_CAP, x + openwork.SCAN_CAP)

    sigs = {}

    def sig_of(x):
        if x not in sigs:
            sigs[x] = retail.body(x, stop_of(x)) if text_lo <= x < text_hi else None
        return sigs[x]

    by_sig = collections.defaultdict(list)
    for x in starts:
        sig = sig_of(x)
        if sig is not None and len(sig[0]) >= a.min_size:
            by_sig[sig].append(x)

    by_name = collections.defaultdict(set)
    for x, e in info.items():
        for n in e[0]:
            by_name[n].add(x)

    _, va, vsize, rawptr, rawsize = img.text
    tb = img.data[rawptr:rawptr + min(vsize, rawsize)]
    targets = set(info)
    abs_sites = []
    for site in img.relocs:
        v = img.read(site, 4)
        if v is None:
            continue
        v = struct.unpack("<I", v)[0]
        if v in targets:
            abs_sites.append((site, v, text_lo <= site < text_hi))
    refs = scan_refs(va, tb, targets, abs_sites)

    owned = [x for x in starts if info[x][2] != "CLAIM"]
    parents = funclet_parents(va, tb, img.read)
    fstarts = sorted(parents)

    def owner(site):
        """The annotated function whose extent holds site (a funclet's parent for a funclet), or None."""
        p = funclet_owner(site, fstarts, parents)
        if p is not None:
            site = p
        i = bisect.bisect_right(owned, site) - 1
        if i < 0:
            return None
        x = owned[i]
        end = x + (info[x][3] or (stop_of(x) - x))
        return x if site < end else None

    def unit_of(site):
        x = owner(site)
        return info[x][1] if x is not None else None

    def status_of(site):
        x = owner(site)
        return info[x][2] if x is not None else None

    def label(x):
        return " = ".join(info[x][0])

    def line(x, mark=""):
        names, unit, status, _ = info[x]
        return "  0x%06X %-6s %-40s %s  [%s; by MATCH %d]%s" % (
            x, status, label(x), unit, counts(refs[x]), len(proven_by(refs[x], status_of)), mark)

    def wanted(names):
        return not a.name or any(a.name in n for n in names)

    if a.who:
        for t in a.who:
            x = int(t, 16)
            if x not in refs:
                refs.update(scan_refs(va, tb, {x}, [(s_, v, c) for s_, v, c in abs_sites if v == x]))
            print("0x%X %s" % (x, label(x) if x in info else "(not annotated)"))
            for kind in KINDS:
                for site in refs[x][kind]:
                    o = owner(site)
                    print("  %-7s 0x%06X  %s" % (kind, site, "%s 0x%X %s (%s)" % (
                        info[o][2], o, label(o), info[o][1]) if o is not None else "?"))
        retail.save()
        return 0

    found = 0
    print("== split: one name, copies reached in disjoint ways")
    for sym, copies in sorted(by_name.items()):
        if len(copies) < 2 or not wanted([sym]):
            continue
        sus = split_suspects(sorted(copies), refs)
        if sus:
            print(sym)
            for c in sorted(copies):
                print(line(c, "  SUSPECT" if c in sus else ""))
            found += len(sus)
    print("== unit: one unit reaches two copies of one name")
    for sym, copies in sorted(by_name.items()):
        if len(copies) < 2 or not wanted([sym]):
            continue
        for u, cs in sorted(unit_conflicts(sorted(copies), refs, unit_of).items()):
            print("%s in %s" % (sym, u))
            for c in cs:
                print(line(c))
            found += 1
    print("== mixed: twin groups of several names")
    for sig, group in sorted(by_sig.items(), key=lambda kv: kv[1][0]):
        names = {n for x in group for n in info[x][0]}
        if len(group) < 2 or len(names) < 2 or not wanted(names):
            continue
        sus = mixed_suspects([(x, info[x][0][0]) for x in group], refs)
        if a.groups or sus:
            print("group of %d, %d bytes" % (len(group), len(sig[0])))
            for x in group:
                why = [w for y, _, w in sus if y == x]
                print(line(x, ("  SUSPECT: " + why[0]) if why else ""))
            found += len(sus)
    print("== swap: a caller that doesn't match calls a twin of retail's callee")
    for r in rows:
        if r["status"] == "MATCH" or not wanted([r.get("symbol") or r["name"]]):
            continue
        pairs = swap_pairs(r.get("wall_note"), sig_of)
        if pairs:
            print("%s %s (%s %s)" % (r["addr"], r["name"], r["status"], r.get("score")))
            for x, y in pairs:
                print("  retail 0x%06X %s\n    ours 0x%06X %s" % (x, label(x) if x in info else "?", y,
                                                           label(y) if y in info else "?"))
            found += len(pairs)
    print("== funclet: an unwind funclet reaches a copy annotated with no destructor name")
    for x in starts:
        if refs[x]["funclet"] and not any(is_destructor(n) for n in info[x][0]) and wanted(info[x][0]):
            print(line(x, "  SUSPECT"))
            found += 1
    if a.unproven:
        print("== unproven: twin-group members no matched function or data reaches")
        for sig, group in sorted(by_sig.items(), key=lambda kv: kv[1][0]):
            names = {n for x in group for n in info[x][0]}
            if len(group) < 2 or len(names) < 2 or not wanted(names):
                continue
            lone = [x for x in group if not refs[x]["data"] and not proven_by(refs[x], status_of)]
            if lone:
                print("group of %d, %d bytes" % (len(group), len(sig[0])))
                for x in group:
                    print(line(x, "  UNPROVEN" if x in lone else ""))
                found += len(lone)
    retail.save()
    print("%d suspect%s" % (found, "" if found == 1 else "s"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
