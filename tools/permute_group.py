"""Group search for tools/permute.py: permute a header definition several functions share, and score every one.

    python tools/permute.py --group hdr-bezier-cache                       # the group's headers, inferred from cards
    python tools/permute.py --group hdr-voxelslice-accessors --shared src/game/NiBinaryVoxelData.h:GetRowCount
    python tools/permute.py 0x4AA9F0 0x4AB910 --shared src/game/NiBinaryVoxelData.h

A header question (a card group `hdr-*`) is one definition that several functions inline: an accessor, a template's
member, a constructor. Permuting each function alone can't reach it, and a spelling that helps one member can drop
another (NiBezierPatch 0x852130's `x = x + e` left its three siblings and dropped a fourth). Here the shared
definition itself is permuted, once, and every variant is compiled in each member's unit and scored on every member:

- **members**: the group's functions (`cards.py` groups), or the addresses given, plus every other matched function
  of the members' units whose definition calls the shared definition (a guard: it must stay exact);
- **shared definitions**: `--shared HEADER[:NAME]`, else the headers the group's cards name; of each header, the
  function definitions (with a body) that at least two members call (one, for a group of one);
- **variants**: permute.py's rewrites of the definition, alone and (`--depth 2`) in pairs, each compiled in every
  member unit (the preprocessed unit with the header's lines replaced, or a scratch copy of the header for a /YX unit);
- **a variant counts** only when no member scores lower than with the header as it is; the counted ones rank by the
  group's total score, and one that makes an open member exact is printed with its diff.

The witnesses (permute_witness.py) are not run here: an exact result is applied to the header and checked through
`decomp.py match` of every member unit, and the rules, as any other.
"""
import concurrent.futures
import itertools
import os
import re
import shutil
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

HEAD = re.compile(r"^\s*(?:(?:inline|virtual|static|explicit)\s+)*(?:[\w:<>,*&\s]+?[\s*&])?(~?\w+(?:::~?\w+)*)\s*"
                  r"\([^;{}]*\)\s*(?:const\s*)?(?:\{.*)?$")
NOT_FUNCTIONS = {"if", "for", "while", "switch", "return", "sizeof", "catch", "do", "else"}
HEADER_REF = re.compile(r"(?:src/)?([\w/]+\.(?:h|inl))\b")


# --- pure parts (tools/tests/test_permute.py) ---------------------------------------------------------------------------

def definitions(lines):
    """[(name, first, last)] of the function definitions with a body in a header's lines (1-based, inclusive): a
    line whose head is `type name( params ) [const]` followed by `{` on it or on the next line."""
    import trial
    out, n = [], 0
    while n < len(lines):
        line = lines[n]
        m = HEAD.match(line)
        if m and m.group(1).split("::")[-1] not in NOT_FUNCTIONS and not line.lstrip().startswith(("//", "#")):
            brace = "{" in line[m.end(1):] or (n + 1 < len(lines) and lines[n + 1].strip().startswith("{"))
            if brace and not re.search(r"\)\s*;", line):
                end = trial.braced_end(lines, n + 1)
                if end:
                    out.append((m.group(1), n + 1, end))
                    n = end
                    continue
        n += 1
    return out


def calls(text, name):
    """Does `text` call `name` (its last component)?"""
    short = name.split("::")[-1]
    return re.search(r"(?<![\w~])%s\s*\(" % re.escape(short), text) is not None


def counts(base, variant):
    """(no member lower, total gain, members raised) of a variant's scores against the base's ({addr: score})."""
    ok = all(variant.get(a) is not None and variant[a] >= base[a] for a in base)
    gain = sum((variant.get(a) or 0) - base[a] for a in base)
    raised = [a for a in base if (variant.get(a) or 0) > base[a]]
    return ok, gain, raised


# --- compiling ---------------------------------------------------------------------------------------------------------

class UnitCtx:
    """One member unit: its preprocessed text and where the header's definition sits in it."""

    def __init__(self, unit, path, header, first, last, hlines):
        import decomp
        import trial
        self.unit, self.path, self.header = unit, path, header
        self.first, self.last, self.hlines = first, last, hlines
        self.entries = []
        self.pre, self.span = None, []
        if not decomp.auto_pch(path):
            self.pre = trial.preprocess(unit, path)
            self.span = trial.preprocessed_span(self.pre, header, first, last)

    def compile(self, img, variant, d):
        """{addr: result} for the unit's entries with `variant` (None: the header as it is) in the header."""
        import trial
        if self.pre is not None and self.span:
            text = trial.substitute(self.pre, self.span, variant) if variant is not None else self.pre
            c, err = trial.compile_object(self.unit, self.path, text, d, True)
        else:
            body = [variant] if variant is not None else self.hlines[self.first - 1:self.last]
            htext = "\n".join(self.hlines[:self.first - 1] + body + self.hlines[self.last:])
            c, err = trial.compile_object(self.unit, self.path, self.path.read_text(encoding="latin-1"), d / "src",
                                          False, header=(self.header, htext))
        out = {}
        for e in self.entries:
            if c is None:
                out[e.addr] = {"score": None, "error": err}
                continue
            got, err2 = trial.function_code(c, e)
            out[e.addr] = trial.scored(img, e, got) if got else {"score": None, "error": err2}
        return out


def group_members(group):
    import cards
    table = cards.groups()
    if group not in table:
        raise SystemExit("no group %s" % group)
    entries = table[group]
    hows = " ".join(e.get("how", "") for es in entries.values() for e in es)
    return [int(a, 16) for a in entries], hows


def resolve_header(name):
    import decomp
    p = Path(name)
    for cand in (decomp.ROOT / name, decomp.SRC / name):
        if cand.is_file():
            return cand.resolve()
    hits = [x for x in decomp.SRC.rglob(p.name)]
    return hits[0].resolve() if len(hits) == 1 else None


def run(addrs, group, shared, minutes, beam, depth, jobs, out=print, write=None):
    import decomp
    import pe
    import permute
    import trial
    t0 = time.time()
    members = [int(a, 16) for a in addrs]
    hows = ""
    if group:
        gm, hows = group_members(group)
        members += [a for a in gm if a not in members]
    rows = {int(r["addr"], 16): r for r in decomp.load_report()["functions"]}
    specs = []
    for s in shared or ():
        h, _, name = s.partition(":")
        specs.append((h, name or None))
    if not specs:
        specs = [(h, None) for h in sorted(set(HEADER_REF.findall(hows)))]
    headers = []
    for h, name in specs:
        p = resolve_header(h)
        if p is None:
            out("header %s: not found (or not unique) under src/" % h)
            continue
        headers.append((p, name))
    if not headers:
        raise SystemExit("no shared header: name one with --shared HEADER[:NAME]")
    found = {}
    for a in members:
        unit, path, entry = trial.find_entry(a)
        if entry is None:
            out("0x%X: no annotated function" % a)
            continue
        found[a] = (unit, path, entry)
    img = pe.Image(decomp.target_image())
    jobs = jobs or os.cpu_count() or 4
    work = trial.WORK / ("permute_group_%d" % os.getpid())
    results = []
    deadline = t0 + minutes * 60
    for hpath, only in headers:
        hlines = hpath.read_text(encoding="latin-1").split("\n")
        defs = definitions(hlines)
        texts = {a: entry.text for a, (_, _, entry) in found.items()}
        for name, first, last in defs:
            if only and name.split("::")[-1] != only.split("::")[-1]:
                continue
            users = [a for a in found if calls(texts[a], name)]
            if not only and len(users) < min(2, len(found)):
                continue
            if time.time() > deadline:
                out("time is up before %s" % name)
                break
            res = permute_definition(hpath, hlines, name, first, last, users or list(found), found, rows, img, jobs,
                                     work, beam, depth, deadline, out, write)
            if res:
                results.append(res)
    shutil.rmtree(work, ignore_errors=True)
    out("group search: %d definitions in %.0f s" % (len(results), time.time() - t0))
    return {"group": group, "members": ["0x%X" % a for a in found], "definitions": results,
            "seconds": time.time() - t0}


def permute_definition(hpath, hlines, name, first, last, users, found, rows, img, jobs, work, beam, depth, deadline,
                       out, write):
    import decomp
    import permute
    original = "\n".join(hlines[first - 1:last])
    try:
        f0 = permute.Function(original, lang="cpp")
    except ValueError as e:
        out("%s (%s:%d): not parsed: %s" % (name, hpath.name, first, e))
        return None
    units = {}
    for a in users:
        unit, path, entry = found[a]
        ctx = units.get(unit)
        if ctx is None:
            ctx = units[unit] = UnitCtx(unit, path, hpath, first, last, hlines)
        ctx.entries.append(entry)
    # guards: the units' other matched functions that call the definition
    for unit, ctx in units.items():
        have = {e.addr for e in ctx.entries}
        for e in decomp.scan(unit, ctx.path):
            if e.kind == "FUNCTION" and e.addr not in have and Path(e.path) == ctx.path and \
                    rows.get(e.addr, {}).get("status") == "MATCH" and calls(e.text, name):
                ctx.entries.append(e)
    numbers = itertools.count()

    def evaluate(variant):
        d = work / str(next(numbers))
        try:
            got = {}
            for ctx in units.values():
                got.update(ctx.compile(img, variant, d / ctx.unit.replace("/", "_")))
            return got
        finally:
            shutil.rmtree(d, ignore_errors=True)

    base_r = evaluate(None)
    base = {a: (r["score"] or 0.0) for a, r in base_r.items()}
    names = {e.addr: e.name for ctx in units.values() for e in ctx.entries}
    out("%s (%s:%d-%d): %d members in %d units; base %s" % (
        name, hpath.name, first, last, len(base), len(units),
        " ".join("0x%X %.1f" % (a, s) for a, s in sorted(base.items()))))
    seen = {permute.normal(original)}
    frontier = [((), original, f0)]
    pool, exact, compiled = [], [], 0
    for level in range(1, depth + 1):
        cands = []
        for chain, text, f in frontier:
            if f is None:
                try:
                    f = permute.Function(text, lang="cpp")
                except ValueError:
                    continue
            for kind, label, new in permute.rewrites_tagged(f):
                key = permute.normal(new)
                if key not in seen:
                    seen.add(key)
                    cands.append((chain + (label,), new))
        if not cands or time.time() > deadline:
            break
        with concurrent.futures.ThreadPoolExecutor(max(1, jobs // max(1, len(units)))) as ex:
            scored = list(ex.map(lambda c: (c, evaluate(c[1])), cands))
        compiled += len(cands) * len(units)
        for (chain, new), r in scored:
            v = {a: (x["score"] if x.get("score") is not None else None) for a, x in r.items()}
            ok, gain, raised = counts(base, v)
            hit = [a for a in raised if r[a].get("exact")]
            if ok and hit:
                exact.append((chain, new, hit, v))
            if ok:
                pool.append((gain, chain, new, v))
        pool.sort(key=lambda x: (-x[0], len(x[1])))
        out("  level %d: %d variants, %d keep every member; best gain %+.1f" % (
            level, len(cands), sum(1 for p in pool if len(p[1]) == level), pool[0][0] if pool else 0.0))
        if exact:
            break
        frontier = [(c, n_, None) for g, c, n_, v in pool if len(c) == level and g > 0][:beam]
        if not frontier:
            break
    for chain, new, hit, v in exact[:3]:
        out("  EXACT (masked) for %s: %s" % (", ".join("0x%X %s" % (a, names[a]) for a in hit), " + ".join(chain)))
        out(permute.diff_text(original, new))
    for gain, chain, new, v in pool[:5]:
        if gain <= 0:
            break
        out("  %+5.1f  %s  (%s)" % (gain, " + ".join(chain), " ".join("0x%X %.1f" % (a, s or 0)
                                                                    for a, s in sorted(v.items()) if s != base[a])))
    if write:
        wd = Path(write)
        wd.mkdir(parents=True, exist_ok=True)
        for i, item in enumerate((exact or [])[:3] + [(c, n_, None, v) for g, c, n_, v in pool[:3] if g > 0]):
            with open(wd / ("%s_%d.h.txt" % (re.sub(r"\W+", "_", name), i)), "w", encoding="latin-1",
                      newline="") as fh:
                fh.write(item[1] + "\n")
    return {"name": name, "header": str(hpath), "members": {"0x%X" % a: s for a, s in base.items()},
            "variants": len(seen) - 1, "compiles": compiled, "kept": len(pool),
            "best_gain": pool[0][0] if pool else 0.0, "best_chain": pool[0][1] if pool else (),
            "exact": [(c, ["0x%X" % a for a in hit]) for c, _, hit, _ in exact]}
