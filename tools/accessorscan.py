"""Direct member accesses that bypass the class's own inline accessor or setter: a lead list.

A function that reads `parentShip` or writes `rect.left` where the class (or a base) has an inline one-line getter
(`return parentShip;`) or setter (`left = x;`) for that member is a candidate for a spelling the original may have
used: the accessor compiles to the same computation but adds an inline site, which moves the inline budget, load
order and registers (the fresh-look lanes of 2026-12-06 found four of five new leads this way: GetParentShip,
GetAngularVelocity, TGRect's SetPosition/SetWidth/SetHeight, GetTime). In an exact function a swap that keeps the
bytes is a readability fix (helper-recovery, the reader test); one that moves them says the original read the member.

Each unit is parsed by libclang with clanglint's arguments (decomp.py's include paths, defines and forced includes,
VC6's headers). Accessors are methods defined inside their class whose body is one statement: `return <member>;` (a
getter, the member read through `this`) or `<member> = <parameter>;` (a setter with one parameter). An access is a
member expression naming such a member, outside the accessor itself, in a function defined in src/; a write is the
left side of a plain `=`, a read anything else except an address taken (`&x.f`), an increment or a compound
assignment, which no one-line accessor replaces. Each access is tied to the annotated function whose definition holds
it, with its status from build/report.json. A report only: the gate and the reader test decide.

    python tools/accessorscan.py                  # every compiled game and NetImmerse unit; open functions first
    python tools/accessorscan.py game/ShipClass   # one or more units
    python tools/accessorscan.py --open           # only open functions (DIFF, MATCH-PENDING)
    python tools/accessorscan.py --json build/accessorscan.json
"""

import argparse
import concurrent.futures
import json
import os
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import clanglint  # noqa: E402
import decomp  # noqa: E402

ROOT = decomp.ROOT
LIBCLANG = Path("C:/Program Files/LLVM/bin/libclang.dll")
ANNOT = re.compile(r"//\s*FUNCTION:\s*STBC\s+(0x[0-9A-Fa-f]+)")
OPEN = ("DIFF", "MATCH-PENDING")

_index = None


def index():
    global _index
    if _index is None:
        import clang.cindex as ci
        if not ci.Config.loaded and LIBCLANG.exists():
            ci.Config.set_library_file(str(LIBCLANG))
        _index = ci.Index.create()
    return _index


def strip(c):
    """The expression under implicit casts, parentheses and unexposed wrappers."""
    import clang.cindex as ci
    while c is not None and c.kind in (ci.CursorKind.UNEXPOSED_EXPR, ci.CursorKind.PAREN_EXPR,
                                       ci.CursorKind.CSTYLE_CAST_EXPR if False else ci.CursorKind.UNEXPOSED_EXPR):
        kids = list(c.get_children())
        if len(kids) != 1:
            break
        c = kids[0]
    return c


def this_member(c):
    """The field a member expression names through `this` (implicit or explicit), else None."""
    import clang.cindex as ci
    c = strip(c)
    if c is None or c.kind != ci.CursorKind.MEMBER_REF_EXPR:
        return None
    ref = c.referenced
    if ref is None or ref.kind != ci.CursorKind.FIELD_DECL:
        return None
    kids = [strip(k) for k in c.get_children()]
    if kids and not (len(kids) == 1 and kids[0] is not None and kids[0].kind == ci.CursorKind.CXX_THIS_EXPR):
        return None
    return ref


def accessor_of(m):
    """('get' | 'set', field cursor) for an inline one-statement accessor method, else None."""
    import clang.cindex as ci
    if m.kind != ci.CursorKind.CXX_METHOD or not m.is_definition() or m.is_static_method():
        return None
    if m.lexical_parent is None or m.lexical_parent.kind not in (ci.CursorKind.CLASS_DECL, ci.CursorKind.STRUCT_DECL,
                                                                  ci.CursorKind.CLASS_TEMPLATE):
        return None
    body = [k for k in m.get_children() if k.kind == ci.CursorKind.COMPOUND_STMT]
    if len(body) != 1:
        return None
    stmts = list(body[0].get_children())
    if len(stmts) != 1:
        return None
    s = stmts[0]
    params = [k for k in m.get_children() if k.kind == ci.CursorKind.PARM_DECL]
    if s.kind == ci.CursorKind.RETURN_STMT and not params:
        kids = list(s.get_children())
        f = this_member(kids[0]) if len(kids) == 1 else None
        return ("get", f) if f is not None else None
    if len(params) == 1:
        lhs = rhs = None
        if s.kind == ci.CursorKind.BINARY_OPERATOR:
            kids = list(s.get_children())
            toks = [t.spelling for t in s.get_tokens()]
            if len(kids) == 2 and "=" in toks and not any(t in toks for t in ("==", "+=", "-=", "*=", "/=")):
                lhs, rhs = kids
        elif s.kind == ci.CursorKind.CALL_EXPR and s.spelling == "operator=":
            kids = list(s.get_children())
            if len(kids) == 3:
                lhs, rhs = kids[0], kids[2]
        if lhs is not None:
            f = this_member(lhs)
            r = strip(rhs)
            if f is not None and r is not None and r.kind == ci.CursorKind.DECL_REF_EXPR and \
                    r.referenced is not None and r.referenced.kind == ci.CursorKind.PARM_DECL:
                return ("set", f)
    return None


def in_src(c):
    f = c.location.file
    if f is None:
        return None
    try:
        return Path(f.name).resolve().relative_to(ROOT).as_posix()
    except ValueError:
        return None


FUNCS = None


def scan_unit(unit, path):
    """(accessors {field usr: [(kind, method name, class, access)]}, accesses [dict]) for one unit."""
    import clang.cindex as ci
    global FUNCS
    if FUNCS is None:
        FUNCS = (ci.CursorKind.FUNCTION_DECL, ci.CursorKind.CXX_METHOD, ci.CursorKind.CONSTRUCTOR,
                 ci.CursorKind.DESTRUCTOR, ci.CursorKind.FUNCTION_TEMPLATE)
    args = ["--driver-mode=cl"] + [a for a in clanglint.clang_args(unit, path) if a != str(path) and a != "/Zs"]
    try:
        tu = index().parse(str(path), args=args, options=0)
    except Exception as e:
        return unit, {}, [], str(e)
    accessors = defaultdict(list)
    accesses = []

    def visit_decls(c, depth=0):
        for k in c.get_children():
            rel = in_src(k)
            if k.kind in (ci.CursorKind.NAMESPACE, ci.CursorKind.LINKAGE_SPEC):
                visit_decls(k, depth)
                continue
            if rel is None:
                continue
            if k.kind in (ci.CursorKind.CLASS_DECL, ci.CursorKind.STRUCT_DECL, ci.CursorKind.CLASS_TEMPLATE):
                visit_decls(k, depth + 1)
            if k.kind in FUNCS and k.is_definition():
                acc = accessor_of(k)
                if acc is not None:
                    kind, f = acc
                    ret = k.result_type.get_canonical().kind
                    accessors[f.get_usr()].append((kind, k.spelling, k.semantic_parent.spelling,
                                                   k.access_specifier.name.lower(), k.is_virtual_method(),
                                                   ret in (ci.TypeKind.FLOAT, ci.TypeKind.DOUBLE,
                                                           ci.TypeKind.LONGDOUBLE)))
                    continue
                walk_body(k, rel)

    def walk_body(fn, rel):
        owner = fn.semantic_parent.spelling if fn.semantic_parent is not None else ""
        start = fn.extent.start.line

        def walk(c, parent, first):
            if c.kind == ci.CursorKind.MEMBER_REF_EXPR and c.referenced is not None and \
                    c.referenced.kind == ci.CursorKind.FIELD_DECL:
                use = "read"
                if parent is not None:
                    pk = parent.kind
                    toks = None
                    if pk == ci.CursorKind.BINARY_OPERATOR or pk == ci.CursorKind.COMPOUND_ASSIGNMENT_OPERATOR:
                        toks = [t.spelling for t in parent.get_tokens()]
                        op = binary_op(parent)
                        if first and op == "=":
                            use = "write"
                        elif first and op and op.endswith("=") and op not in ("==", "!=", "<=", ">="):
                            use = "other"
                    elif pk == ci.CursorKind.UNARY_OPERATOR:
                        t = [x.spelling for x in parent.get_tokens()][:1]
                        if t and t[0] in ("&", "++", "--") or unary_postfix(parent):
                            use = "other"
                    elif pk == ci.CursorKind.CALL_EXPR and parent.spelling == "operator=" and first:
                        use = "write"
                f = c.referenced
                kids = list(c.get_children())
                base = " ".join(t.spelling for t in kids[0].get_tokens()) if kids else "this"
                accesses.append({"file": rel, "line": c.location.line, "fn_line": start, "fn": fn.spelling,
                                 "owner": owner, "field": f.spelling, "usr": f.get_usr(),
                                 "class": f.semantic_parent.spelling if f.semantic_parent is not None else "",
                                 "use": use, "base": base[:60], "field_access": f.access_specifier.name.lower()})
            kids = list(c.get_children())
            for i, k in enumerate(kids):
                walk(k, c, i == 0)

        for k in fn.get_children():
            if k.kind == ci.CursorKind.COMPOUND_STMT or k.kind == ci.CursorKind.MEMBER_REF:
                walk(k, None, False)

    visit_decls(tu.cursor)
    return unit, dict(accessors), accesses, None


def binary_op(c):
    """The operator token of a binary expression: the first token after the left operand's extent."""
    kids = list(c.get_children())
    if not kids:
        return None
    end = kids[0].extent.end.offset
    for t in c.get_tokens():
        if t.extent.start.offset >= end:
            return t.spelling
    return None


def unary_postfix(c):
    toks = [t.spelling for t in c.get_tokens()]
    return bool(toks) and toks[-1] in ("++", "--")


def annotations(rel, cache):
    """[(line of the definition's first line, address)] for a source file's FUNCTION annotations."""
    if rel not in cache:
        out = []
        try:
            lines = (ROOT / rel).read_text(encoding="latin-1").splitlines()
        except OSError:
            lines = []
        for i, l in enumerate(lines):
            m = ANNOT.search(l)
            if not m:
                continue
            j = i + 1
            while j < len(lines) and lines[j].lstrip().startswith("//"):
                j += 1
            out.append((j + 1, int(m.group(1), 16)))
        cache[rel] = out
    return cache[rel]


def address_for(rel, fn_line, cache):
    """The annotated address whose definition starts at fn_line (the line after its comments), else None."""
    for line, addr in annotations(rel, cache):
        if line == fn_line or line == fn_line - 1 or line == fn_line + 1:
            return addr
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("units", nargs="*", help="units (game/ShipClass); default every compiled game/NetImmerse unit")
    ap.add_argument("--open", action="store_true", help="only open functions (DIFF, MATCH-PENDING)")
    ap.add_argument("--json", help="write every hit to this file")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) - 1))
    ap.add_argument("--top", type=int, default=0, help="rows to print per list (0: all)")
    ap.add_argument("--clean", action="store_true",
                    help="only the swaps the matched trial found safe: no virtual or float accessor, no member the "
                         "function also writes directly without a setter")
    args = ap.parse_args()
    clanglint.write_shim()
    units = decomp.units_to_compile(decomp.source_files())
    if args.units:
        units = {u: units[u] for u in args.units}
    else:
        units = {u: p for u, p in units.items()
                 if not decomp.unit_config(p.relative_to(ROOT).as_posix()).get("upstream")}
    accessors = defaultdict(set)
    accesses = []
    errors = []
    with concurrent.futures.ProcessPoolExecutor(args.jobs) as pool:
        futs = [pool.submit(scan_unit, u, p) for u, p in units.items()]
        for fut in concurrent.futures.as_completed(futs):
            unit, acc, hits, err = fut.result()
            if err:
                errors.append((unit, err))
            for usr, lst in acc.items():
                accessors[usr].update(lst)
            accesses.extend(hits)
    rows = {int(r["addr"], 16): r for r in decomp.load_report()["functions"]}
    cache, seen, out = {}, set(), []
    writes = {(a["file"], a["fn_line"], a["usr"]) for a in accesses if a["use"] in ("write", "other")}
    for a in accesses:
        if a["usr"] not in accessors or a["use"] == "other":
            continue
        want = "get" if a["use"] == "read" else "set"
        mine = [t for t in accessors[a["usr"]] if t[0] == want]
        cands = sorted(t[1] for t in mine)
        if not cands or a["fn"] in cands:
            continue
        # what the matched trial of 2026-12-06 found moves bytes or reads worse (41 of 49 swaps neutral; 40 of 40
        # with these filters): a virtual accessor (a real call outside constructors), a float getter (an fld/fstp
        # copy where the member is a plain mov), a member the same function also writes directly without a setter
        flags = []
        if all(t[4] for t in mine):
            flags.append("virtual")
        if want == "get" and all(t[5] for t in mine):
            flags.append("float")
        written = (a["file"], a["fn_line"], a["usr"]) in writes and             not any(t[0] == "set" for t in accessors[a["usr"]])
        if want == "get" and written:
            flags.append("written")
        key = (a["file"], a["line"], a["field"], a["use"])
        if key in seen:
            continue
        seen.add(key)
        addr = address_for(a["file"], a["fn_line"], cache)
        row = rows.get(addr) if addr is not None else None
        status = row["status"] if row else "unannotated"
        if args.open and status not in OPEN:
            continue
        # who reads it: the member's own class (its methods often read members directly) or another class or a
        # free function (where a private member could only be read through the accessor)
        where = "own" if a["owner"] == a["class"] else "outside"
        out.append(dict(a, accessor=cands, addr="0x%X" % addr if addr is not None else None, status=status,
                        score=row.get("score") if row else None, name=row.get("name") if row else a["fn"],
                        where=where, flags=flags))
    if args.clean:
        out = [h for h in out if not h["flags"]]
    out.sort(key=lambda h: (h["status"] not in OPEN, h["where"] != "outside", h["addr"] or "", h["line"]))
    if args.json:
        Path(args.json).write_text(json.dumps(out, indent=1), encoding="utf-8")
    for title, part in (("open functions", [h for h in out if h["status"] in OPEN]),
                        ("matched and other functions", [h for h in out if h["status"] not in OPEN])):
        funcs = Counter(h["addr"] for h in part)
        print("== %s: %d accesses in %d functions" % (title, len(part), len(funcs)))
        for h in part[:args.top or None]:
            print("%-10s %-14s %5s  %-7s %s:%d  %s  %s.%s (%s %s, %s) -> %s" % (
                h["addr"] or "-", h["status"], "%.1f" % h["score"] if h["score"] is not None else "-", h["where"],
                h["file"], h["line"], h["name"], h["class"], h["field"], h["field_access"], "member", h["use"],
                "/".join(h["accessor"]) + (" [%s]" % ",".join(h["flags"]) if h["flags"] else "")))
        print("   from outside the class: %d, from its own methods: %d" % (
            sum(h["where"] == "outside" for h in part), sum(h["where"] == "own" for h in part)))
    print("accessorscan: %d units, %d accessor members, %d hits%s" % (
        len(units), len(accessors), len(out), ", %d units failed to parse" % len(errors) if errors else ""))
    for u, e in errors[:10]:
        print("  parse failed: %s: %s" % (u, e))


if __name__ == "__main__":
    main()
