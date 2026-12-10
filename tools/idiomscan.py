"""Inline accessor variants the code reaches around: a lead list, as tools/accessorscan.py for plain getters/setters.

accessorscan finds `return member;` getters and `member = param;` setters bypassed by direct member accesses. This
scan finds four other one-statement inline accessors and the expressions that spell their body out by hand:

  flag    `return ( member & K ) != 0;` (or `member & K`, `( member & K ) == K`)  -> a site `x.member & K`
  index   `return member[i];` (one parameter)                                    -> a site `x.member[...]`
  nested  `return member.sub;`                                                    -> a site `x.member.sub`
  addr    `return &member;`                                                       -> a site `&x.member`

An accessor adds an inline site (budget, load order, copies, registers) where the hand-written body does not, so in
an open function a site is a lead for the original's spelling, and in an exact function a swap that keeps the bytes
is a readability fix (one that moves them proves the original wrote the body out). Same parse as accessorscan
(libclang with clanglint's arguments); sites inside the accessor's own class are reported as `own`, the others as
`outside`. A report only: the gate and the reader test decide.

    python tools/idiomscan.py [UNIT ...] [--open] [--kind flag|index|nested|addr] [--json FILE]
"""

import argparse
import concurrent.futures
import json
import os
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import accessorscan as A  # noqa: E402
import clanglint  # noqa: E402
import decomp  # noqa: E402

ROOT = decomp.ROOT
OPEN = ("DIFF", "MATCH-PENDING")


def const_value(c):
    """The integer value of a literal or an enumerator (through casts and parentheses), else None."""
    import clang.cindex as ci
    c = A.strip(c)
    while c is not None and c.kind in (ci.CursorKind.PAREN_EXPR, ci.CursorKind.CSTYLE_CAST_EXPR,
                                       ci.CursorKind.UNEXPOSED_EXPR):
        kids = list(c.get_children())
        if not kids:
            break
        c = kids[-1]
    if c is None:
        return None
    if c.kind == ci.CursorKind.INTEGER_LITERAL:
        toks = [t.spelling for t in c.get_tokens()]
        if toks:
            try:
                return int(toks[0].rstrip("uUlL"), 0)
            except ValueError:
                return None
    if c.kind == ci.CursorKind.DECL_REF_EXPR and c.referenced is not None and \
            c.referenced.kind == ci.CursorKind.ENUM_CONSTANT_DECL:
        return c.referenced.enum_value
    return None


def member_of(c):
    """The FIELD_DECL a member expression names (any base), else None."""
    import clang.cindex as ci
    c = A.strip(c)
    if c is not None and c.kind == ci.CursorKind.MEMBER_REF_EXPR and c.referenced is not None and \
            c.referenced.kind == ci.CursorKind.FIELD_DECL:
        return c
    return None


def mask_test(c):
    """(field cursor of a member expression, K) for `member & K` (either order), else None."""
    import clang.cindex as ci
    c = A.strip(c)
    if c is None or c.kind != ci.CursorKind.BINARY_OPERATOR or A.binary_op(c) != "&":
        return None
    a, b = list(c.get_children())[:2]
    for x, y in ((a, b), (b, a)):
        m = member_of(x)
        k = const_value(y)
        if m is not None and k is not None:
            return m, k
    return None


def variant_of(m):
    """(kind, key) for an inline one-statement accessor of the four kinds, else None. key identifies what a site
    must name: ('flag', field usr, K), ('index', field usr), ('nested', field usr, sub usr), ('addr', field usr)."""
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
    if len(stmts) != 1 or stmts[0].kind != ci.CursorKind.RETURN_STMT:
        return None
    kids = list(stmts[0].get_children())
    if len(kids) != 1:
        return None
    e = A.strip(kids[0])
    while e is not None and e.kind == ci.CursorKind.PAREN_EXPR:
        e = A.strip(list(e.get_children())[0])
    params = [k for k in m.get_children() if k.kind == ci.CursorKind.PARM_DECL]
    if e is None:
        return None
    # flag: ( member & K ) != 0, ( member & K ) == K, or member & K
    if e.kind == ci.CursorKind.BINARY_OPERATOR and not params:
        op = A.binary_op(e)
        inner = e
        if op in ("!=", "=="):
            l, r = list(e.get_children())[:2]
            inner = l
            l2 = A.strip(l)
            while l2 is not None and l2.kind == ci.CursorKind.PAREN_EXPR:
                l2 = A.strip(list(l2.get_children())[0])
            inner = l2
        mt = mask_test(inner)
        if mt is not None:
            mref, k = mt
            if A.this_member(mref) is not None:
                return "flag", ("flag", mref.referenced.get_usr(), k)
    # index: member[param]
    if e.kind == ci.CursorKind.ARRAY_SUBSCRIPT_EXPR and len(params) == 1:
        base, idx = list(e.get_children())[:2]
        f = A.this_member(base)
        i = A.strip(idx)
        if f is not None and i is not None and i.kind == ci.CursorKind.DECL_REF_EXPR and \
                i.referenced is not None and i.referenced.kind == ci.CursorKind.PARM_DECL:
            return "index", ("index", f.get_usr())
    # nested: member.sub
    if e.kind == ci.CursorKind.MEMBER_REF_EXPR and not params and e.referenced is not None and \
            e.referenced.kind == ci.CursorKind.FIELD_DECL:
        inner = list(e.get_children())
        if len(inner) == 1:
            f = A.this_member(inner[0])
            if f is not None:
                return "nested", ("nested", f.get_usr(), e.referenced.get_usr())
    # addr: &member
    if e.kind == ci.CursorKind.UNARY_OPERATOR and not params:
        toks = [t.spelling for t in e.get_tokens()]
        if toks[:1] == ["&"]:
            f = A.this_member(list(e.get_children())[0])
            if f is not None:
                return "addr", ("addr", f.get_usr())
    return None


def scan_unit(unit, path):
    import clang.cindex as ci
    args = ["--driver-mode=cl"] + [a for a in clanglint.clang_args(unit, path) if a != str(path) and a != "/Zs"]
    try:
        tu = A.index().parse(str(path), args=args, options=0)
    except Exception as e:
        return unit, {}, [], str(e)
    variants = defaultdict(list)     # key -> [(method, class, virtual)]
    sites = []
    funcs = (ci.CursorKind.FUNCTION_DECL, ci.CursorKind.CXX_METHOD, ci.CursorKind.CONSTRUCTOR,
             ci.CursorKind.DESTRUCTOR, ci.CursorKind.FUNCTION_TEMPLATE)

    def visit(c):
        for k in c.get_children():
            if k.kind in (ci.CursorKind.NAMESPACE, ci.CursorKind.LINKAGE_SPEC):
                visit(k)
                continue
            rel = A.in_src(k)
            if rel is None:
                continue
            if k.kind in (ci.CursorKind.CLASS_DECL, ci.CursorKind.STRUCT_DECL, ci.CursorKind.CLASS_TEMPLATE):
                visit(k)
            if k.kind in funcs and k.is_definition():
                v = variant_of(k)
                if v is not None:
                    variants[v[1]].append((k.spelling, k.semantic_parent.spelling, k.is_virtual_method()))
                    continue
                walk_fn(k, rel)

    def walk_fn(fn, rel):
        owner = fn.semantic_parent.spelling if fn.semantic_parent is not None else ""
        start = fn.extent.start.line

        def note(kind, key, c, field):
            sites.append({"file": rel, "line": c.location.line, "fn_line": start, "fn": fn.spelling, "owner": owner,
                          "kind": kind, "key": list(key), "field": field.spelling,
                          "class": field.semantic_parent.spelling if field.semantic_parent is not None else "",
                          "text": " ".join(t.spelling for t in c.get_tokens())[:80]})

        def walk(c, parent):
            mt = mask_test(c) if c.kind == ci.CursorKind.BINARY_OPERATOR else None
            if mt is not None:
                mref, k = mt
                note("flag", ("flag", mref.referenced.get_usr(), k), c, mref.referenced)
            if c.kind == ci.CursorKind.ARRAY_SUBSCRIPT_EXPR:
                m = member_of(list(c.get_children())[0])
                if m is not None and not (parent is not None and parent.kind == ci.CursorKind.BINARY_OPERATOR and
                                          A.binary_op(parent) == "=" and list(parent.get_children())[0] == c):
                    note("index", ("index", m.referenced.get_usr()), c, m.referenced)
            if c.kind == ci.CursorKind.MEMBER_REF_EXPR and c.referenced is not None and \
                    c.referenced.kind == ci.CursorKind.FIELD_DECL:
                inner = list(c.get_children())
                m = member_of(inner[0]) if len(inner) == 1 else None
                if m is not None:
                    note("nested", ("nested", m.referenced.get_usr(), c.referenced.get_usr()), c, m.referenced)
            if c.kind == ci.CursorKind.UNARY_OPERATOR and [t.spelling for t in c.get_tokens()][:1] == ["&"]:
                m = member_of(list(c.get_children())[0])
                if m is not None:
                    note("addr", ("addr", m.referenced.get_usr()), c, m.referenced)
            for k in c.get_children():
                walk(k, c)

        for k in fn.get_children():
            if k.kind == ci.CursorKind.COMPOUND_STMT:
                walk(k, None)

    visit(tu.cursor)
    return unit, {json.dumps(list(k)): v for k, v in variants.items()}, sites, None


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("units", nargs="*")
    ap.add_argument("--open", action="store_true", help="only open functions (DIFF, MATCH-PENDING)")
    ap.add_argument("--kind", choices=("flag", "index", "nested", "addr"))
    ap.add_argument("--json")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) - 1))
    ap.add_argument("--top", type=int, default=0)
    args = ap.parse_args()
    clanglint.write_shim()
    units = decomp.units_to_compile(decomp.source_files())
    if args.units:
        units = {u: units[u] for u in args.units}
    else:
        units = {u: p for u, p in units.items()
                 if not decomp.unit_config(p.relative_to(ROOT).as_posix()).get("upstream")}
    variants = defaultdict(set)
    sites = []
    with concurrent.futures.ProcessPoolExecutor(args.jobs) as pool:
        for unit, v, s, err in pool.map(scan_unit, list(units), list(units.values())):
            for k, lst in v.items():
                variants[k].update(tuple(x) for x in lst)
            sites.extend(s)
    rows = {int(r["addr"], 16): r for r in decomp.load_report()["functions"]}
    cache, seen, out = {}, set(), []
    for s in sites:
        key = json.dumps(s["key"])
        accs = variants.get(key)
        if not accs or (args.kind and s["kind"] != args.kind):
            continue
        names = sorted(a for a, c, virt in accs if not virt)
        if not names or s["fn"] in names:
            continue
        k2 = (s["file"], s["line"], key)
        if k2 in seen:
            continue
        seen.add(k2)
        addr = A.address_for(s["file"], s["fn_line"], cache)
        row = rows.get(addr) if addr is not None else None
        status = row["status"] if row else "unannotated"
        if args.open and status not in OPEN:
            continue
        out.append(dict(s, accessor=names, addr="0x%X" % addr if addr is not None else None, status=status,
                        score=row.get("score") if row else None, name=row.get("name") if row else s["fn"],
                        where="own" if s["owner"] == s["class"] else "outside"))
    out.sort(key=lambda h: (h["status"] not in OPEN, h["kind"], h["where"] != "outside", h["addr"] or ""))
    if args.json:
        Path(args.json).write_text(json.dumps(out, indent=1), encoding="utf-8")
    for title, part in (("open functions", [h for h in out if h["status"] in OPEN]),
                        ("matched and other functions", [h for h in out if h["status"] not in OPEN])):
        c = Counter((h["kind"], h["where"]) for h in part)
        print("== %s: %d sites in %d functions  (%s)" % (title, len(part), len({h["addr"] for h in part}),
                                                          ", ".join("%s/%s %d" % (k, w, n) for (k, w), n in sorted(c.items()))))
        for h in part[:args.top or None]:
            print("%-10s %-14s %5s  %-7s %-6s %s:%d  %s  %s -> %s" % (
                h["addr"] or "-", h["status"], "%.1f" % h["score"] if h["score"] is not None else "-", h["where"],
                h["kind"], h["file"], h["line"], h["name"], h["text"], "/".join(h["accessor"])))
    print("idiomscan: %d units, %d accessor variants, %d sites" % (len(units), len(variants), len(out)))


if __name__ == "__main__":
    main()
