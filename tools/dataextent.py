"""List annotated data whose extents overlap: a datum inside another, two data at one address, a datum running over
the next one.

    python tools/dataextent.py                 # every finding, grouped by kind
    python tools/dataextent.py --kind inside   # one kind: inside, same, over
    python tools/dataextent.py --all           # also every datum's extent
    python tools/dataextent.py --json build/dataextent.json

The verifier places each `// DATA:` annotation on its own and compares its bytes over its own extent; nothing checks
that two annotated data don't claim the same bytes. A global that is really another object's member (an input
manager's cursor fields declared as globals of their own) compares equal as long as both hold retail's bytes, and a
link of the source then gives it storage of its own. This tool reads every DATA annotation of the tree as
`decomp.py` binds it (`load_units`, `find_symbol` over the last build's `build/obj/`) and sizes each datum by its
type, in this order:

1. the CodeView data record (S_GDATA32/S_LDATA32) of the unit's /Z7 object in `build/types/` (export_types' build:
   a unit with DATA annotations is compiled again there when its object is older than its `build/obj/` one; `--no-compile`
   skips that), its type sized from the object's type records;
2. the type in the decorated name (VC6 writes no CodeView record for a function-local static), for the types this
   reader decodes (primitives, pointers, enums, arrays, non-template classes);
3. a communal symbol's value (an uninitialised global);
4. the extent in `build/obj/` (`Coff.extent`, what verify_data compares: to the next symbol of its section), shown as
   `~N`: an upper bound, padding included, and in `.bss`, where our object's order is not retail's, possibly much more.

It lists:

- `inside`: an annotated datum that lies wholly inside another annotated datum (the inner one is a member or element
  of the outer, or the outer's type is too large);
- `same`: two annotated data at one address;
- `over`: a datum whose extent runs past the start of the next annotated datum without containing it (its type is
  too large, or the next datum is its tail).

A datum with no compiled symbol is listed under `unmeasured`, with decomp.py's reason. A report only: it writes
nothing but the optional JSON file and the /Z7 objects. Run `build` (or `match` for the units in question) first:
a stale `build/obj/` object binds stale names.
"""
import argparse
import json
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent / "ghidra"))
import coff     # noqa: E402
import decomp   # noqa: E402
import export_types   # noqa: E402

# CodeView primitive types (low byte of a type index below 0x1000) -> size in bytes; a pointer mode in bits 8-11
# makes it a 32-bit pointer.
PRIMITIVE_SIZES = {
    0x03: 0, 0x10: 1, 0x20: 1, 0x70: 1, 0x68: 1, 0x69: 1, 0x30: 1, 0x08: 1,
    0x11: 2, 0x21: 2, 0x72: 2, 0x73: 2, 0x71: 2, 0x31: 2,
    0x12: 4, 0x22: 4, 0x74: 4, 0x75: 4, 0x40: 4, 0x32: 4,
    0x13: 8, 0x23: 8, 0x76: 8, 0x77: 8, 0x41: 8, 0x42: 10,
}
S_LDATA32_ST, S_GDATA32_ST = 0x1007, 0x1008   # VC6's data symbols: 32-bit type index, length-prefixed name


class Datum:
    def __init__(self, addr, size, name, unit, where):
        self.addr = addr
        self.size = size      # bytes, or None when the datum has no compiled symbol to measure
        self.name = name
        self.unit = unit
        self.where = where    # "path:line" of the annotation
        self.bound = False    # the size is the object extent, an upper bound, not the type's size
        self.error = None     # why decomp.py found no compiled symbol for it

    @property
    def end(self):
        return self.addr + (self.size or 0)

    def label(self):
        size = "?" if self.size is None else "%s%d" % ("~" if self.bound else "", self.size)
        return "0x%06X+%s %s (%s)" % (self.addr, size, self.name, self.where)


def type_size(tt, index, complete, depth=0):
    """The size of CodeView type `index` of TypeTable `tt`, or None. A forward reference to a class is completed
    from `complete` ({name: size} of the object's complete definitions)."""
    if index < 0x1000:
        if (index >> 8) & 0xF:
            return 4
        return PRIMITIVE_SIZES.get(index & 0xFF)
    rec = tt.get(index)
    if rec is None or len(rec) < 2 or depth > 12:
        return None
    (leaf,) = struct.unpack_from("<H", rec, 0)
    if leaf == 0x1001:   # LF_MODIFIER
        return type_size(tt, struct.unpack_from("<I", rec, 2)[0], complete, depth + 1)
    if leaf == 0x1002:   # LF_POINTER (a near32 pointer; VC6's pointers to member data are 4 bytes as well)
        return 4
    if leaf == 0x1003:   # LF_ARRAY
        return export_types.numeric(rec, 10)[0]
    if leaf in (0x1004, 0x1005, 0x1006):   # LF_CLASS, LF_STRUCTURE, LF_UNION
        size, off = export_types.numeric(rec, 10 if leaf == 0x1006 else 18)
        (prop,) = struct.unpack_from("<H", rec, 4)
        if prop & 0x80:   # forward reference
            return complete.get(export_types.pstring(rec, off)[0])
        return size
    if leaf == 0x1007:   # LF_ENUM
        return 4
    return None


def debug_sizes(path):
    """({qualified name: size} of the data a /Z7 object defines, from its S_GDATA32/S_LDATA32 symbol records and
    their types, {class name: size} of its complete definitions). A name defined twice maps to None."""
    obj = coff.Coff(Path(path).read_bytes())
    tables = list(export_types.debug_types(Path(path)))
    if not tables:
        return {}, {}
    tt = tables[0]
    complete = {n: d["size"] for n, d in tt.definitions().items()}
    out = {}
    for s in obj.sections:
        if s.name != ".debug$S" or len(s.data) < 4:
            continue
        d, off = s.data, 4
        while off + 4 <= len(d):
            length, kind = struct.unpack_from("<HH", d, off)
            if length < 2:
                break
            if kind in (S_LDATA32_ST, S_GDATA32_ST) and length >= 13:
                rec = d[off + 4:off + 2 + length]
                (ti,) = struct.unpack_from("<I", rec, 0)
                name = export_types.pstring(rec, 10)[0]
                size = type_size(tt, ti, complete)
                out[name] = size if name not in out or out[name] == size else None
            off += 2 + length
    return out, complete


MANGLED_PRIMITIVES = {"C": 1, "D": 1, "E": 1, "F": 2, "G": 2, "H": 4, "I": 4, "J": 4, "K": 4, "M": 4, "N": 8,
                      "O": 8, "_N": 1, "_J": 8, "_K": 8, "_W": 2}


def mangled_number(text, i):
    """A VC6 mangled number at text[i]: a digit is 1-10, else hex digits A-P ending in '@'. (value, next index)."""
    if text[i].isdigit():
        return int(text[i]) + 1, i + 1
    v = 0
    while text[i] != "@":
        v = v * 16 + ord(text[i]) - ord("A")
        i += 1
    return v, i + 1


def mangled_type_size(text, i, complete):
    """The size of the mangled data type at text[i], or None for a type this reader doesn't decode (a template)."""
    if text[i] in "PQRS":
        return 4
    if text[i] == "_":
        return MANGLED_PRIMITIVES.get(text[i:i + 2])
    if text[i] in MANGLED_PRIMITIVES:
        return MANGLED_PRIMITIVES[text[i]]
    if text.startswith("W4", i):
        return 4
    if text[i] in "TUV":
        end = text.find("@@", i)
        if end < 0 or text[i + 1] == "?":
            return None
        return complete.get("::".join(reversed(text[i + 1:end].split("@"))))
    if text[i] == "Y":
        dims, i = mangled_number(text, i + 1)
        count = 1
        for _ in range(dims):
            n, i = mangled_number(text, i)
            count *= n
        elem = mangled_type_size(text, i, complete)
        return None if elem is None else count * elem
    return None


def decorated_size(name, complete):
    """The size of a datum read from its decorated name (VC6 writes no CodeView record for a function-local static):
    the type after the storage class, `2`/`3` for a global or static member, `4` for a function-local static."""
    local = name.rfind("@Z@4")
    if name.lstrip("_").startswith("?") and local >= 0:
        i = local + 4
    else:
        m = re.search(r"@@[0-3]", name)
        if not m:
            return None
        i = m.end()
    try:
        return mangled_type_size(name, i, complete)
    except IndexError:
        return None


def symbol_size(obj, sym):
    """A datum's size in its object: a communal symbol (uninitialised global, section 0) carries it as its value;
    a defined one runs to the next symbol of its section (Coff.extent, what verify_data compares)."""
    if sym.section == 0 and sym.storage == coff.SC_EXTERNAL and sym.value > 0:
        return sym.value
    if not sym.defined:
        return None
    start, end = obj.extent(sym)
    return end - start


def collect(compile_types=True, objdir=None, fresh=False):
    """Every DATA annotation of the tree with its size: its type's size from the unit's /Z7 object (build/types/,
    compiled again when older than the unit's build/obj/ object, as export_types builds it; every one compiled again
    with `fresh`), else its extent in `objdir` (default build/obj; `Datum.bound`: an upper bound, padding and, in
    .bss, unrelated statics included)."""
    all_units = decomp.source_files()
    objdir = Path(objdir) if objdir is not None else decomp.BUILD / "obj"
    objs = {u: objdir / (u + ".obj") for u in all_units if (objdir / (u + ".obj")).exists()}
    units = decomp.load_units(objs, all_units)
    with_data = {u.name: all_units[u.name] for u in units.values()
                 if u.name in all_units and any(e.kind == "DATA" for e in u.entries)}
    if compile_types:
        typed = dict(export_types.build_objects(with_data, stale_only=not fresh))
    else:
        typed = {u: export_types.OUTDIR / (u + ".obj") for u in with_data}
    out, complete = [], {}
    for u in units.values():
        sizes = None
        for e in u.entries:
            if e.kind != "DATA":
                continue
            if sizes is None:
                p = typed.get(u.name)
                sizes, complete[u.name] = debug_sizes(p) if p is not None and Path(p).exists() else ({}, {})
            sym = u.symbols.get(e.addr)
            size, bound = sizes.get(e.name), False
            if not size and sym is not None:
                size = decorated_size(sym.name, complete.get(u.name, {}))
            if not size and sym is not None and u.obj is not None:
                size = symbol_size(u.obj, sym)
                bound = size is not None and sym.section != 0
            where = "%s:%d" % (Path(e.path).relative_to(decomp.ROOT).as_posix(), e.line)
            d = Datum(e.addr, size, e.name or e.decorated, u.name, where)
            d.bound = bound
            d.error = u.errors.get(e.addr)
            out.append(d)
    return out


def overlaps(data):
    """{"inside": [(outer, inner)], "same": [(a, b)], "over": [(datum, next)], "unmeasured": [datum]}.

    Each pair is reported once. `inside` and `over` compare a datum with every later-starting datum its extent
    reaches, so a datum holding three annotated members gives three `inside` pairs."""
    found = {"inside": [], "same": [], "over": [], "unmeasured": []}
    ordered = sorted(data, key=lambda d: (d.addr, -(d.size or 0), d.where))
    for d in ordered:
        if d.size is None:
            found["unmeasured"].append(d)
    for i, a in enumerate(ordered):
        for b in ordered[i + 1:]:
            if b.addr == a.addr:
                found["same"].append((a, b))
                continue
            if a.size is None or b.addr >= a.end:
                break
            if b.size is not None and b.end <= a.end:
                found["inside"].append((a, b))
            else:
                found["over"].append((a, b))
    return found


def gate_errors(found):
    """The findings the gate refuses: (errors, warnings), each a list of lines. A finding whose outer size is only the
    object extent (`Datum.bound`, an upper bound) is a warning, not an error."""
    errors, warnings = [], []
    for kind in ("inside", "same", "over"):
        for a, b in found[kind]:
            line = "%s: %s / %s" % (kind, a.label(), b.label())
            (warnings if kind != "same" and a.bound else errors).append(line)
    return errors, warnings


TITLES = {
    "inside": "annotated datum inside another's extent",
    "same": "two annotated data at one address",
    "over": "extent runs over the next annotated datum",
    "unmeasured": "no compiled symbol to measure",
}


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--kind", choices=["inside", "same", "over", "unmeasured"], action="append")
    ap.add_argument("--all", action="store_true", help="also print every datum's extent")
    ap.add_argument("--json", type=Path)
    ap.add_argument("--no-compile", action="store_true", help="use build/types/ as it is, stale objects included")
    args = ap.parse_args(argv)
    data = collect(not args.no_compile)
    found = overlaps(data)
    kinds = args.kind or ["inside", "same", "over"]
    for kind in kinds:
        rows = found[kind]
        print("%s: %d" % (TITLES[kind], len(rows)))
        for row in rows:
            if kind == "unmeasured":
                print("  " + row.label() + ("  [%s]" % row.error if row.error else ""))
            else:
                a, b = row
                print("  %s\n      %s" % (a.label(), b.label()))
    if args.all:
        for d in sorted(data, key=lambda d: d.addr):
            print(d.label())
    if args.json:
        def js(d):
            return {"addr": "0x%06X" % d.addr, "size": d.size, "name": d.name, "unit": d.unit, "where": d.where}
        payload = {k: ([js(r) for r in v] if k == "unmeasured" else [[js(a), js(b)] for a, b in v])
                   for k, v in found.items()}
        args.json.write_text(json.dumps(payload, indent=1), encoding="utf-8")
    print("data: %d annotated, %d sized by type, %d by object extent, %d unmeasured" % (
        len(data), sum(1 for d in data if d.size is not None and not d.bound), sum(1 for d in data if d.bound),
        len(found["unmeasured"])))
    return 0


if __name__ == "__main__":
    sys.exit(main())
