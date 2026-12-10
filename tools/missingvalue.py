"""The values retail keeps in a callee-saved register that our compile has no register value for, each with its
lifetime and what our code does with the value instead.

`c2trace --why-retail` says of such a value only that "no candidate X holds <reg> in the unforced run". This reads
the value itself from retail's code (framemap's register values and its alignment of the two disassemblies): where
it is set and from what, how often it is used, the calls it lives across, the source lines of ours its uses align
with, and the form the value has in ours at those uses (a scratch register, a frame slot, a memory operand read
again, an immediate, or no counterpart). The other way round is printed too: a register value of ours that retail
has none for. A report: it suggests what to look for in the source, it proves nothing.

  python tools/missingvalue.py 0x57F2B0
  python tools/missingvalue.py --census [--wall register] [--out build/missingvalue]   every open function of a wall
"""

import argparse
import json
import re
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import decomp  # noqa: E402
import framemap  # noqa: E402

SCRATCH = ("eax", "ecx", "edx")
IMM = re.compile(r"-?(0x[0-9a-f]+|\d+)$")


def operands(ins):
    return [p.strip() for p in ins.ops.split(",")] if ins.ops else []


def definition(ins, v, frame):
    """(kind, text) of the instruction that sets a register value."""
    i = ins[v.start]
    ops = operands(i)
    src = ops[1] if len(ops) > 1 else ""
    if i.mnem == "xor":
        return "constant", "0"
    if i.mnem == "lea":
        return "address", "&" + src
    if IMM.fullmatch(src):
        # an address of the image: retail's is the absolute value, ours the unrelocated field of a relocation
        if i.reloc or 0x400000 <= int(src, 0) < 0xC00000:
            return "address", "&global"
        return "constant", src
    if framemap.REG.fullmatch(src):
        r = framemap.reg32(src)
        if r == "eax":
            for j in range(v.start - 1, max(v.start - 4, -1), -1):
                if ins[j].mnem == "call":
                    return "call result", "call %s" % ins[j].ops
        if r == "ecx" and not any(x.mnem == "call" for x in ins[:v.start]):
            return "this", "ecx at entry"
        return "copy", src
    mm = framemap.MEM.search(src) if hasattr(framemap, "MEM") else None
    if mm:
        if i.slots:
            off = i.slots[0][0]
            return ("argument" if off > 0 else "frame slot"), "[entry%+d]" % off
        return "member load", src
    return "other", "%s %s" % (i.mnem, i.ops)


def our_form(a, v, reg, side):
    """What the other side has where this side's instructions use the value: Counter of forms, and the other
    side's instruction indices. side: 'retail' (v is retail's, look in ours) or 'ours'."""
    mine, theirs = (a.retail, a.ours) if side == "retail" else (a.ours, a.retail)
    link = {j: i for i, j, _ in a.pairs} if side == "retail" else {i: j for i, j, _ in a.pairs}
    forms, where = Counter(), []
    for k in range(v.start, min(v.end, len(mine) - 1) + 1):
        i = mine[k]
        regs = [framemap.reg32(x) for x in framemap.REG.findall(i.ops)]
        if reg not in regs:
            continue
        p = link.get(k)
        if p is None:
            forms["no counterpart"] += 1
            continue
        where.append(p)
        t = theirs[p]
        tregs = [framemap.reg32(x) for x in framemap.REG.findall(t.ops)]
        mo, to = operands(i), operands(t)
        if len(regs) == len(tregs):
            other = tregs[regs.index(reg)]
            forms["saved register %s" % other if other in framemap.SAVED else "scratch register"] += 1
            continue
        pos = next((n for n, x in enumerate(mo) if framemap.REG.fullmatch(x) and framemap.reg32(x) == reg), None)
        if pos is not None and pos < len(to):
            x = to[pos]
            if IMM.fullmatch(x):
                forms["immediate"] += 1
            elif "[" in x:
                if t.slots:
                    forms["frame slot"] += 1
                else:
                    forms["memory operand %s" % re.sub(r"^\w+ ptr ", "", x)] += 1
            else:
                forms["scratch register"] += 1
        else:
            forms["other shape"] += 1
    return forms, where


def lines_of(a, idxs):
    """Source lines of ours for instruction indices of ours."""
    out = set()
    for k in idxs:
        n = framemap.line_at(a.o, a.ours[k].addr - a.ours[0].addr)
        if n:
            out.add(n)
    return sorted(out)


def hint(kind, forms, calls):
    """One line: what the pattern usually means in source. A suggestion, from the levers' cases."""
    top = forms.most_common(1)[0][0] if forms else "no counterpart"
    if top.startswith("saved register"):
        return "ours has it in another saved register for part of its life: check framemap's swaps first"
    if top == "frame slot":
        return "ours has the value but keeps it in the frame: a priority question (c2trace --why-retail), not a missing value"
    if kind == "constant":
        return "retail holds the constant in a register: count its uses (stores and pushes of it) against ours"
    if top.startswith("memory operand"):
        return "ours reads the memory again at each use: look for a local (or an accessor result) holding it"
    if kind == "call result":
        return ("the call's result lives across %d call(s): a named local for it, or statements in another order"
                % calls if calls else "the call's result is kept past its first use: a named local, or a second use ours lacks")
    if top == "scratch register":
        return ("ours keeps it in a scratch register, so it doesn't live across a call here: retail's crosses %d"
                % calls if calls else "ours keeps it in a scratch register: same uses, a register choice")
    if top == "no counterpart":
        return "the instructions using it have no counterpart in ours: a statement or an inline expansion differs"
    return "-"


def body_end(ins):
    """Index of the function's last `ret`: what follows is fill (`mov edi, edi`, int3) or, where the other side is
    longer and the comparison read on, the next function."""
    last = len(ins) - 1
    for k in range(len(ins) - 1, -1, -1):
        if ins[k].mnem.startswith("ret"):
            return k
    return last


def value_key(ins, v, frame):
    kind, text = definition(ins, v, frame)
    if kind == "call result":
        return kind, text, ("call", sum(1 for x in ins[:v.start] if x.mnem == "call"))
    return kind, text, (kind, framemap.REG.sub("R", text))


LOOSE = ("copy", "other", "frame slot")   # a reload, a register copy: says too little about the value to refuse a pair


def compatible(kr, tr, ko, to):
    """Whether two definitions can be one value: the aligned instructions pair registers, not what they hold."""
    if kr in LOOSE or ko in LOOSE:
        return True
    if kr != ko:
        return False
    if kr in ("constant", "argument"):
        return tr == to
    if kr in ("member load", "address"):
        mr, mo = framemap.REG.sub("R", tr), framemap.REG.sub("R", to)
        frame = re.search(r"(esp|ebp)", tr) or re.search(r"(esp|ebp)", to)
        return bool(frame) or mr == mo
    return True


def unpaired(a):
    """([retail-only], [ours-only]): dicts describing each register value the other side has no saved-register
    value aligned with. unpaired.swapped: the same value in another register; unpaired.other: [(retail, ours)]
    where the aligned instructions use one register for two different values."""
    votes = framemap.pair_values(a.ovals, a.rvals, a.pairs, a.ours, a.retail)
    keys_r = {(reg, m): value_key(a.retail, v, a.rf) for reg, vs in a.rvals.items() for m, v in enumerate(vs)}
    keys_o = {(reg, n): value_key(a.ours, v, a.of) for reg, vs in a.ovals.items() for n, v in enumerate(vs)}
    seen_r, seen_o, clash = set(), set(), {}
    for (oreg, n), c in votes.items():
        for (rreg, m), w in c.items():
            if m is None:
                continue
            (kr, tr, _), (ko, to, _) = keys_r[(rreg, m)], keys_o[(oreg, n)]
            if compatible(kr, tr, ko, to):
                seen_r.add((rreg, m))
                seen_o.add((oreg, n))
            else:
                clash[(rreg, m)] = (oreg, n)
    ends = {"retail": body_end(a.retail), "ours": body_end(a.ours)}
    out_r, out_o = [], []
    for side, vals, seen, ins, frame, out, keys in (("retail", a.rvals, seen_r, a.retail, a.rf, out_r, keys_r),
                                                    ("ours", a.ovals, seen_o, a.ours, a.of, out_o, keys_o)):
        for reg, vs in vals.items():
            for m, v in enumerate(vs):
                if (reg, m) in seen or v.uses == 0 or v.start > ends[side]:
                    continue
                ops = operands(ins[v.start])
                if ins[v.start].mnem == "mov" and len(ops) == 2 and ops[0] == ops[1]:
                    continue   # `mov edi, edi`: fill
                kind, text, key = keys[(reg, m)]
                calls = sum(1 for x in ins[v.start + 1:v.end] if x.mnem == "call")
                forms, where = our_form(a, v, reg, side)
                own = list(range(v.start, min(v.end, len(ins) - 1) + 1)) if side == "ours" else where
                out.append({
                    "key": key, "id": (reg, m), "pos": v.start / max(len(ins), 1),
                    "side": side, "reg": reg, "kind": kind, "text": text, "uses": v.uses, "calls": calls,
                    "span": v.span(ins), "forms": dict(forms), "lines": lines_of(a, own),
                    "name": getattr(v, "name", None) if side == "ours" else None,
                    "hint": hint(kind, forms, calls) if side == "retail" else "",
                })
    # the same value in another register, where the alignment lost it: set by the same call (by its ordinal among
    # the function's calls) or from the same operand with the registers masked; then, across a length shift, a value
    # of the same kind (a constant: the same one) set at about the same place in the function
    swapped = []
    for d in list(out_r):
        twin = next((e for e in out_o if e["key"] == d["key"]), None)
        if twin is None:
            near = [e for e in out_o if e["kind"] == d["kind"] and abs(e["pos"] - d["pos"]) < 0.08
                    and (d["kind"] != "constant" or e["text"] == d["text"])]
            twin = min(near, key=lambda e: abs(e["pos"] - d["pos"])) if near else None
        if twin is not None:
            out_r.remove(d)
            out_o.remove(twin)
            swapped.append((d, twin))
    # a value of retail's that ours sets too, somewhere: two copies in retail against one in ours (a tail ours
    # cross-jumps, a block retail duplicates), not a missing value
    all_o = {k[2] for k in keys_o.values()}
    for d in out_r:
        if d["key"] in all_o and set(d["forms"]) <= {"no counterpart"}:
            d["hint"] = ("ours sets this value too, once: retail has it in a second copy of the code (a tail ours "
                         "merges, a block retail duplicates), not a missing value")
    other = []
    by_id = {d["id"]: d for d in out_r}
    for rid, oid in clash.items():
        if rid in by_id:
            ko, to, _ = keys_o[oid]
            by_id[rid]["hint"] = ("ours has another value in the register at the aligned uses (%s %s, in %s): "
                                  "this one is not held by ours" % (ko, to[:30], oid[0]))
            other.append((by_id[rid], oid))
    unpaired.swapped, unpaired.other = swapped, other
    return out_r, out_o


def signature(d):
    top = max(d["forms"].items(), key=lambda kv: kv[1])[0] if d["forms"] else "no counterpart"
    top = "memory operand" if top.startswith("memory operand") else "saved register" if top.startswith("saved") else top
    return "%s | ours: %s | %s" % (d["kind"], top, "across calls" if d["calls"] else "no call crossed")


def report(target):
    a = framemap.analyse(target)
    only_r, only_o = unpaired(a)
    out = ["missingvalue %s (0x%X, unit %s)" % (a.o.entry.name, a.o.entry.addr, a.o.unit)]
    for d, e in unpaired.swapped:
        out.append("same value, another register: %s %s is %s in retail, %s in ours%s" % (
            d["kind"], d["text"][:30], d["reg"], e["reg"], " (%s)" % e["name"] if e["name"] else ""))
    if not only_r and not only_o:
        out.append("every saved-register value of one side aligns with one of the other: the registers differ by "
                   "assignment or order, not by what is held (framemap, c2trace --why-retail)")
        return "\n".join(out), only_r, only_o
    if only_r:
        out.append("retail holds, ours has no saved-register value for:")
    for d in sorted(only_r, key=lambda d: -d["uses"]):
        forms = ", ".join("%s x%d" % kv for kv in sorted(d["forms"].items(), key=lambda kv: -kv[1]))
        lines = ",".join(str(n) for n in d["lines"][:6]) + ("..." if len(d["lines"]) > 6 else "")
        out.append("  %s  %-11s %-28s retail %s, %d uses, %d call(s) crossed" % (
            d["reg"], d["kind"], d["text"][:28], d["span"], d["uses"], d["calls"]))
        out.append("       in ours: %s; our lines %s" % (forms or "-", lines or "-"))
        out.append("       look for: %s" % d["hint"])
    if only_o:
        out.append("ours holds, retail has no saved-register value for:")
    for d in sorted(only_o, key=lambda d: -d["uses"]):
        forms = ", ".join("%s x%d" % kv for kv in sorted(d["forms"].items(), key=lambda kv: -kv[1]))
        lines = ",".join(str(n) for n in d["lines"][:6]) + ("..." if len(d["lines"]) > 6 else "")
        out.append("  %s  %-11s %-28s ours %s, %d uses, %d call(s) crossed%s" % (
            d["reg"], d["kind"], d["text"][:28], d["span"], d["uses"], d["calls"],
            ", %s" % d["name"] if d["name"] else ""))
        out.append("       in retail: %s; our lines %s" % (forms or "-", lines or "-"))
    return "\n".join(out), only_r, only_o


def census(wall, outdir):
    import openwork
    outdir.mkdir(parents=True, exist_ok=True)
    rows, _ = openwork.load()
    todo = [r for r in rows if openwork.status_of(r) in ("draft", "diff", "parked")
            and (wall == "all" or openwork.wall_of(r)[0] == wall)]
    groups, results = Counter(), []
    members = {}
    for n, r in enumerate(todo):
        try:
            text, only_r, only_o = report(r["addr"])
        except (framemap.FramemapError, Exception) as e:   # a report over hundreds of functions: note and go on
            text, only_r, only_o = "missingvalue %s: %s: %s" % (r["addr"], type(e).__name__, e), None, None
        (outdir / ("%s.txt" % r["addr"][2:].upper())).write_text(text + "\n", encoding="utf-8")
        if only_r is None:
            groups["(failed)"] += 1
        elif not only_r and not only_o:
            groups["(all values pair)"] += 1
        for d in only_r or ():
            s = signature(d)
            groups[s] += 1
            members.setdefault(s, []).append("%s %s" % (r["addr"], r["name"]))
        for d in (only_r or []) + (only_o or []):
            for k in ("key", "id", "pos"):
                d.pop(k, None)
        results.append({"addr": r["addr"], "name": r["name"], "score": r.get("score"),
                        "retail_only": only_r, "ours_only": only_o})
        print("%d/%d %s %s" % (n + 1, len(todo), r["addr"], r["name"]), flush=True)
    (outdir / "census.json").write_text(json.dumps(results, indent=1), encoding="utf-8")
    lines = ["missingvalue census: %d open functions (wall: %s)" % (len(todo), wall), "",
             "values retail holds that ours has no saved-register value for, by signature "
             "(what sets it | the form in ours | lifetime):"]
    for s, c in groups.most_common():
        fns = sorted(set(members.get(s, ())))
        lines.append("%5d  %s%s" % (c, s, "  (%d functions)" % len(fns) if fns else ""))
        lines += ["         " + f for f in fns[:12]] + (["         ..."] if len(fns) > 12 else [])
    (outdir / "census.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines[:40]))
    return 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("function", nargs="?", help="address (0x...) or name of an annotated function")
    ap.add_argument("--census", action="store_true", help="every open function of --wall; one file each and a "
                    "census.txt grouped by signature")
    ap.add_argument("--wall", default="register", help="wall class for --census (default register; 'all')")
    ap.add_argument("--out", default=str(decomp.BUILD / "missingvalue"))
    args = ap.parse_args(argv)
    import funcsource
    if args.census:
        with funcsource.CheckoutLock():
            return census(args.wall, Path(args.out))
    if not args.function:
        ap.error("a function, or --census")
    try:
        with funcsource.CheckoutLock():
            text, _, _ = report(args.function)
        print(text)
    except framemap.FramemapError as e:
        sys.exit(str(e))
    return 0


if __name__ == "__main__":
    sys.exit(main())
