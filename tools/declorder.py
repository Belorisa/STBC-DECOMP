"""Declaration-order trials: compile a function with its local declarations reordered, nearest orders first.

    python tools/declorder.py 0x4AE0C0                       # one function: best order, any exact one
    python tools/declorder.py 0x4AE0C0 --show 3              # with the three best orders' declaration lines
    python tools/declorder.py --open --wall register --min 70 [--budget 90] [--apply --skip Ship --skip Nebula]

VC6 numbers locals and temporaries in declaration order, and that numbering breaks ties in the frame packer and the
register allocator (docs/c2-backend.md). The order of a run of declarations is the programmer's free choice, so an
order that compiles exact is an honest spelling, not a lever (BinaryVoxelizer::SliceData::CollectInsideSliceRanges,
BridgeObjectClass::ApplyColorTable).

A run is a sequence of one-line declaration statements in one block (blank and comment lines between them stay where
they are); `int i, j;` is split into its declarators, which are written back together when they stay adjacent. Only
orders that keep the code's meaning are generated. Two declarations keep their relative order when:
  - one's initialiser names the other;
  - one has a call in its initialiser (or a constructor's arguments): by default it is pinned in place; with
    `--calls` it may move across declarations without an initialiser or with a constant one, never across another
    call, a class object or an initialiser that reads state;
  - both are class objects (an unknown type without `*` or `&`): their constructors' order stays.
Initialisers that read members, parameters or earlier locals without a call move freely among themselves; with
`--getters`, so do initialisers whose only calls are argument-less Get*/Is*/Has* accessors (an accessor that changes
state would make such an order wrong: read the callees before keeping one; BridgeObjectClass::ApplyColorTable's
GetRowStride/GetPixels order was found this way).

The orders are visited nearest first (by the number of swapped pairs against the source's order, over every run of
the function together), up to `--max` (default 300). Each is compiled through trial.py's fast path and scored masked
(relocation fields zeroed, about 0.3 s each, parallel); the best few that beat the source's masked score, and every
masked-exact one, are then scored as `decomp.py match` scores them (trial.py's MatchScorer, about 7 s to load). An
exact order is reported with its declaration lines; `--apply` writes it into src/ (match's verdict MATCH only, and
not in a file a `--skip` substring names: files other lanes own) and runs `decomp.py match` on the unit. An exact
order still answers to the code rules and the reader test.

`--open` takes the open (DIFF) functions of build/report.json, filtered by score (`--min`, `--max-score`) and wall
(`--wall`: the report's wall or the function's last card wall), best score first, until `--budget` minutes are spent;
units whose order is not the programmer's (game/AppWrap's generated wrappers, pristine Python and CRT) are left out
unless `--every-unit` is given.
Results go to build/declorder/<ADDR>.json and, for --open, build/declorder/summary.json.
"""
import argparse
import concurrent.futures
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import decomp  # noqa: E402
import pe  # noqa: E402
import trial  # noqa: E402

OUT = decomp.BUILD / "declorder"
IDENT = re.compile(r"[A-Za-z_]\w*")
NOT_TYPES = {"return", "delete", "goto", "throw", "case", "else", "new", "sizeof", "do", "typedef", "using", "static",
             "extern", "break", "continue", "default", "if", "while", "for", "switch", "operator", "friend",
             "template", "public", "private", "protected", "class", "struct", "union", "enum"}
SCALARS = {"void", "bool", "char", "short", "int", "long", "float", "double", "unsigned", "signed", "BOOL", "BYTE",
           "WORD", "DWORD", "UINT", "ULONG", "LONG", "USHORT", "UCHAR", "size_t", "__int64", "HANDLE", "HRESULT",
           "HWND", "LPARAM", "WPARAM", "FILE", "Py_UNICODE"}
DECL = re.compile(
    r"^(?P<type>(?:(?:const|volatile|unsigned|signed|struct|class|union|enum|register)\s+)*"
    r"[A-Za-z_]\w*(?:\s*::\s*[A-Za-z_]\w*)*(?:\s*<[^;()]*?>)?(?:\s+(?:const|int|long|short|char|double))*)"
    r"(?P<rest>(?:\s*[*&]|\s+)\s*.*)$")
DECLARATOR = re.compile(
    r"^(?P<ptr>(?:[*&]\s*(?:const\s+)?)*)(?P<name>[A-Za-z_]\w*)\s*(?P<arr>(?:\[[^\]]*\]\s*)*)"
    r"(?:=\s*(?P<init>.+?)|(?P<ctor>\(.*\)))?\s*$")


# --- parsing (pure: tools/tests/test_declorder.py) --------------------------------------------------------------------

def split_top(text, sep=","):
    """text split at the separators outside (), [], {} and <>."""
    out, depth, cur = [], 0, ""
    for c in text:
        if c in "([{<":
            depth += 1
        elif c in ")]}>" and depth > 0:
            depth -= 1
        if c == sep and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += c
    out.append(cur)
    return out


def code_part(line):
    """(code, trailing comment) of a line: the comment from its first `//` outside a string."""
    q = None
    for i, c in enumerate(line):
        if q:
            if c == "\\":
                continue
            if c == q:
                q = None
        elif c in "\"'":
            q = c
        elif line.startswith("//", i):
            return line[:i].rstrip(), line[i:]
    return line.rstrip(), ""


GETTER = re.compile(r"^(Get|Is|Has)[A-Z0-9_]\w*$")


def init_kind(init, ctor):
    """none, const, plain (reads state, no call), getter (its only calls are Get*/Is*/Has* accessors without
    arguments) or call."""
    text = init if init is not None else (ctor[1:-1] if ctor else None)
    if text is None:
        return "none"
    if ctor is not None:
        return "call"
    if (re.search(r"\b(?!sizeof\b)[A-Za-z_]\w*\s*\(", text) or re.search(r"\bnew\b", text)
            or "++" in text or "--" in text or re.search(r"(?<![=!<>])=(?!=)", text)):
        called = re.findall(r"\b([A-Za-z_]\w*)\s*\(\s*(\)?)", text)
        if all(GETTER.match(n) and empty for n, empty in called if n != "sizeof") and not re.search(
                r"\bnew\b|\+\+|--|(?<![=!<>])=(?!=)", text):
            return "getter"
        return "call"
    names = set(IDENT.findall(re.sub(r"\b\d[\w.]*|\bsizeof\s*\([^()]*\)", "", text)))
    if all(n in ("NULL", "true", "false", "TRUE", "FALSE", "sizeof") or re.fullmatch(r"[A-Z][A-Z0-9_]+", n)
           for n in names):
        return "const"
    return "plain"


def parse_decl(code):
    """One declaration statement (code without the `;`): (type, [declarator dicts]), or None when the line isn't a
    plain declaration (a function pointer, a static, a statement)."""
    m = DECL.match(code.strip())
    if not m:
        return None
    typ = m.group("type").strip()
    words = IDENT.findall(typ)
    if not words or words[-1] in NOT_TYPES or words[0] in NOT_TYPES - {"class", "struct", "union", "enum"}:
        return None
    if any(w in ("static", "extern", "typedef") for w in words):
        return None
    decls = []
    for d in split_top(m.group("rest")):
        dm = DECLARATOR.match(d.strip())
        if not dm or dm.group("name") in NOT_TYPES:
            return None
        init, ctor = dm.group("init"), dm.group("ctor")
        kind = init_kind(init, ctor)
        base = [w for w in words if w not in ("const", "volatile", "struct", "class", "union", "enum", "register")]
        obj = not dm.group("ptr") and not dm.group("arr") and not (set(base) & SCALARS) and not (
            base and base[-1].endswith("_t"))
        refs = set(IDENT.findall(init or ctor or "")) - {dm.group("name")}
        decls.append({"text": d.strip(), "name": dm.group("name"), "kind": kind, "object": obj, "refs": refs})
    return typ, decls


def scan_body(lines):
    """For each line of a definition: (brace depth at its start, paren depth at its start, the line is inside a block
    comment at its start)."""
    out, depth, paren, inc = [], 0, 0, False
    for l in lines:
        out.append((depth, paren, inc))
        i = 0
        while i < len(l):
            c = l[i]
            if inc:
                if l.startswith("*/", i):
                    inc, i = False, i + 1
            elif l.startswith("//", i):
                break
            elif l.startswith("/*", i):
                inc, i = True, i + 1
            elif c in "\"'":
                j = i + 1
                while j < len(l) and l[j] != c:
                    j += 2 if l[j] == "\\" else 1
                i = j
            elif c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
            elif c == "(":
                paren += 1
            elif c == ")":
                paren -= 1
            i += 1
    return out


def find_runs(lines):
    """The runs of declarations of a definition's lines: each a dict with `lines` (indices of its declaration
    lines), `region` (first, last line index), `stmts` (per declaration line: indent, type, declarators, comment) and
    `items` ((statement, declarator) pairs in source order). Only runs of two or more items."""
    state = scan_body(lines)
    runs, cur = [], None

    def close():
        if cur and len(cur["items"]) >= 2:
            runs.append(cur)

    prev_end = True     # the previous code line ended a statement
    for i, l in enumerate(lines):
        depth, paren, inc = state[i]
        s = l.strip()
        if inc or not s or s.startswith("//"):
            continue
        code, comment = code_part(l)
        parsed = None
        if depth >= 1 and paren == 0 and prev_end and code.endswith(";") and code.count(";") == 1:
            parsed = parse_decl(code[:-1])
        if parsed is not None and cur is not None and cur["depth"] == depth:
            pass
        else:
            close()
            cur = None
        if parsed is not None:
            if cur is None:
                cur = {"depth": depth, "lines": [], "stmts": [], "items": []}
            k = len(cur["stmts"])
            cur["lines"].append(i)
            indent = l[:len(l) - len(l.lstrip())]
            cur["stmts"].append({"indent": indent, "type": parsed[0], "decls": parsed[1], "comment": comment,
                                 "line": l})
            cur["items"] += [(k, j) for j in range(len(parsed[1]))]
        prev_end = (code.endswith((";", "{", "}", ":")) or s.startswith("#")
                    or re.fullmatch(r"\s*(else|do)", code) is not None)
    close()
    for r in runs:
        r["region"] = (r["lines"][0], r["lines"][-1])
    return runs


def constrained(run, a, b, calls=False, getters=False):
    """Whether items a and b of the run keep their source order. With getters, an initialiser whose only calls are
    argument-less Get*/Is*/Has* accessors reads state like a member read; without, it is a call."""
    da = run["stmts"][a[0]]["decls"][a[1]]
    db = run["stmts"][b[0]]["decls"][b[1]]
    if da["name"] in db["refs"] or db["name"] in da["refs"]:
        return True
    kind = {id(d): ("plain" if getters else "call") if d["kind"] == "getter" else d["kind"] for d in (da, db)}
    for x, y in ((da, db), (db, da)):
        if kind[id(x)] == "call":
            if not calls:
                return True
            if kind[id(y)] in ("call", "plain") or y["object"]:
                return True
    return da["object"] and db["object"]


def orders(runs, limit, calls=False, getters=False):
    """Up to `limit` orders of the runs, nearest first: each a tuple of per-run permutations (tuples of item
    indices), with its distance (swapped pairs). The source's order comes first, at distance 0."""
    fixed = [{(i, j) for i in range(len(r["items"])) for j in range(len(r["items"]))
              if i < j and constrained(r, r["items"][i], r["items"][j], calls, getters)} for r in runs]
    start = tuple(tuple(range(len(r["items"]))) for r in runs)
    seen, out, frontier, dist = {start}, [(start, 0)], [start], 0
    while frontier and len(out) < limit:
        dist += 1
        nxt = []
        for st in frontier:
            for k, perm in enumerate(st):
                for p in range(len(perm) - 1):
                    x, y = perm[p], perm[p + 1]
                    if (min(x, y), max(x, y)) in fixed[k]:
                        continue
                    q = list(perm)
                    q[p], q[p + 1] = y, x
                    s2 = st[:k] + (tuple(q),) + st[k + 1:]
                    if s2 in seen:
                        continue
                    seen.add(s2)
                    nxt.append(s2)
                    out.append((s2, dist))
                    if len(out) >= limit:
                        return out
        frontier = nxt
    return out


def render_run(run, perm):
    """The declaration lines of a run in the order perm: adjacent declarators of one statement share its line (the
    source's line itself when the whole statement stays together in its own order)."""
    items = [run["items"][i] for i in perm]
    groups = []
    for it in items:
        if groups and groups[-1][0] == it[0]:
            groups[-1][1].append(it[1])
        else:
            groups.append((it[0], [it[1]]))
    out, commented = [], set()
    for k, ds in groups:
        st = run["stmts"][k]
        if ds == list(range(len(st["decls"]))):
            out.append(st["line"])
            commented.add(k)
            continue
        line = "%s%s %s;" % (st["indent"], st["type"], ", ".join(st["decls"][j]["text"] for j in ds))
        if st["comment"] and k not in commented:
            line += " " + st["comment"]
            commented.add(k)
        out.append(line)
    return out


def render(lines, runs, state):
    """The definition's lines with every run in the order of state."""
    new = list(lines)
    for run, perm in sorted(zip(runs, state), key=lambda rp: -rp[0]["region"][0]):
        decl = render_run(run, perm)
        slots = run["lines"]
        if len(decl) > len(slots):
            decl = decl[:len(slots) - 1] + ["\n".join(decl[len(slots) - 1:])]
        for k, i in enumerate(slots):
            new[i] = decl[k] if k < len(decl) else None
    return [l for l in new if l is not None]


def names_in_order(runs, state):
    return [" ".join(run["stmts"][run["items"][i][0]]["decls"][run["items"][i][1]]["name"] for i in perm)
            for run, perm in zip(runs, state)]


# --- compiling ----------------------------------------------------------------------------------------------------------

class Setup:
    """One function's trial context, as trial.main builds it."""

    def __init__(self, addr):
        self.addr = addr
        self.unit, self.path, self.entry = trial.find_entry(addr)
        if self.entry is None:
            raise LookupError("0x%X: no annotated function" % addr)
        raw = Path(self.entry.path).read_text(encoding="latin-1")
        self.lines = raw.split("\n")
        self.first, self.last = trial.definition_span(self.lines, self.entry)
        if Path(self.entry.path).resolve() != self.path.resolve():
            self.last = trial.braced_end(self.lines, self.first) or self.last
        self.crlf = self.lines[0].endswith("\r") if self.lines else False
        self.body = [l.rstrip("\r") for l in self.lines[self.first - 1:self.last]]

    def prepare(self):
        self.pre = trial.preprocess(self.unit, self.path)
        self.span = trial.preprocessed_span(self.pre, self.entry.path, self.first, self.last)
        if not self.span:
            raise LookupError("the definition's lines aren't in the preprocessed unit")
        self.known = set(trial.IDENT.findall(self.pre))
        self.img = pe.Image(decomp.target_image())

    def run(self, variants, jobs, scorer=None):
        """[(name, text)] -> result dicts (trial.run_variant's), in order."""
        d = trial.WORK / ("decl%X_%d" % (self.addr, os.getpid()))
        try:
            with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
                futs = [ex.submit(trial.run_variant, self.img, self.unit, self.path, self.entry, self.pre,
                                  self.known, self.span, self.lines, self.first, self.last, n, t, d / str(i), scorer)
                        for i, (n, t) in enumerate(variants)]
                return [f.result() for f in futs]
        finally:
            shutil.rmtree(d, ignore_errors=True)


def search(addr, limit=300, calls=False, jobs=None, top=5, out=print, show=0, getters=False):
    """Try the orders of one function; returns the result dict written to build/declorder/<ADDR>.json."""
    t0 = time.time()
    s = Setup(addr)
    runs = find_runs(s.body)
    res = {"addr": "0x%X" % addr, "name": s.entry.name, "unit": s.unit, "path": str(s.entry.path),
           "runs": [[run["stmts"][k]["decls"][j]["name"] for k, j in run["items"]] for run in runs],
           "calls": calls, "getters": getters, "max": limit}
    if not runs:
        out("0x%X %s: no run of two or more movable declarations" % (addr, s.entry.name))
        res.update(tried=0, seconds=round(time.time() - t0, 1))
        return res
    states = orders(runs, limit + 1, calls, getters)
    if len(states) < 2:
        out("0x%X %s: every declaration is held in place (a dependency, a call or class objects)" % (
            addr, s.entry.name))
        res.update(tried=0, seconds=round(time.time() - t0, 1))
        return res
    nl = "\n"
    variants = [("(base)", None)] + [("d%d#%d" % (dist, i), nl.join(render(s.body, runs, st)))
                                     for i, (st, dist) in enumerate(states[1:], 1)]
    s.prepare()
    jobs = jobs or os.cpu_count() or 4
    results = s.run(variants, jobs)
    base = results[0]
    if base["score"] is None:
        raise RuntimeError("the unmodified preprocessed unit doesn't compile: %s" % base.get("error"))
    scored = []
    for (st, dist), r in zip(states[1:], results[1:]):
        if r["score"] is not None:
            scored.append((r["score"], -dist, st, r))
    scored.sort(key=lambda x: (-x[0], -x[1]))
    res.update(tried=len(variants) - 1, failed=sum(1 for r in results[1:] if r["score"] is None),
               max_distance=states[-1][1], base_masked=base["score"],
               best_masked=scored[0][0] if scored else None)
    # match's verdict on the source and on the best candidates that beat it (every masked-exact one included)
    pick = [x for x in scored if x[3]["exact"]] + [x for x in scored if x[0] > base["score"] and not x[3]["exact"]]
    pick = pick[:max(top, sum(1 for x in scored if x[3]["exact"]))]
    exact, checked = [], []
    if pick:
        scorer = trial.MatchScorer(addr)
        again = s.run([("(base)", None)] + [(x[3]["name"], variants[int(x[3]["name"].split("#")[1])][1])
                                            for x in pick], min(jobs, len(pick) + 1), scorer)
        bm = again[0].get("match")
        res["base_match"] = bm and {"status": bm["status"], "score": bm["score"]}
        for x, r in zip(pick, again[1:]):
            m = r.get("match") or {}
            row = {"variant": r["name"], "distance": -x[1], "masked": x[0], "status": m.get("status"),
                   "score": m.get("score"), "order": names_in_order(runs, x[2]),
                   "text": variants[int(r["name"].split("#")[1])][1],
                   "decls": [l for run, perm in zip(runs, x[2]) for l in render_run(run, perm)]}
            checked.append(row)
            if m.get("status") == "MATCH":
                exact.append(row)
    checked.sort(key=lambda r: -(r["score"] or 0))
    res.update(checked=[{k: v for k, v in r.items() if k != "text"} for r in checked],
               exact=exact[:1], seconds=round(time.time() - t0, 1))
    if checked and res.get("base_match") and (checked[0]["score"] or 0) > res["base_match"]["score"]:
        res["best_text"] = checked[0]["text"]
    bs = res.get("base_match")
    out("0x%X %s (%s): %d orders (to distance %d) in %.0f s; masked base %.1f, best %.1f%s" % (
        addr, s.entry.name, s.unit, res["tried"], res["max_distance"], res["seconds"], base["score"],
        res["best_masked"] or 0, "; match base %.1f, best %.1f %s" % (
            bs["score"], checked[0]["score"] or 0, checked[0]["status"]) if bs and checked else ""))
    out("  runs: " + " | ".join(" ".join(r) for r in res["runs"]))
    for r in checked[:max(show, 1 if exact else 0)]:
        out("  %s %.1f (masked %.1f, distance %d): %s" % (r["status"], r["score"] or 0, r["masked"], r["distance"],
                                                        " | ".join(r["order"])))
    for r in checked[:show]:
        out("    %s %.1f:" % (r["variant"], r["score"] or 0))
        for l in r["decls"]:
            out("      " + l.strip())
    return res


def apply_exact(s_addr, res, skip, out=print, gain=None):
    """Write the exact order into src/ and confirm it with decomp.py match; True when match still says MATCH.
    With gain, the best order instead, when it raises match's score by at least gain, confirmed by match's score."""
    if gain is not None and not res.get("exact"):
        if not res.get("best_text") or res["checked"][0]["score"] - res["base_match"]["score"] < gain:
            return False
        text, want = res["best_text"], res["checked"][0]["score"]
    elif res.get("exact"):
        text, want = res["exact"][0]["text"], 100.0
    else:
        return False
    path = res["path"]
    if any(k.lower() in path.lower() for k in skip):
        out("  not applied: %s is owned by another lane (--skip)" % path)
        return False
    s = Setup(s_addr)
    text = text.split("\n")
    if s.crlf:
        text = [l + "\r" for l in text]
    new = s.lines[:s.first - 1] + text + s.lines[s.last:]
    with open(s.entry.path, "w", encoding="latin-1", newline="") as f:
        f.write("\n".join(new))
    r = subprocess.run([sys.executable, str(decomp.ROOT / "tools" / "decomp.py"), "match", s.unit],
                       capture_output=True, text=True)
    got = [float(m.group(2)) for m in (re.search(r"^\s*(MATCH|DIFF)\s+([\d.]+)\s+0x%X\b" % s_addr, l, re.I)
                                       for l in r.stdout.splitlines()) if m]
    ok = bool(got) and got[0] >= want
    out("  applied to %s: decomp.py match %s" % (path, ("%.1f" % got[0]) if ok else "did NOT confirm (reverted)"))
    if not ok:
        with open(s.entry.path, "w", encoding="latin-1", newline="") as f:
            f.write("\n".join(s.lines))
        subprocess.run([sys.executable, str(decomp.ROOT / "tools" / "decomp.py"), "match", s.unit],
                       capture_output=True, text=True)
    return ok


def already_done(addr, a):
    """--resume: an earlier result in build/declorder/ for the same options that the source hasn't outdated; with
    --getters, a result without it also stands when no run of the function has a getter initialiser."""
    f = OUT / ("%X.json" % addr)
    try:
        prev = json.loads(f.read_text(encoding="utf-8"))
        s = Setup(addr)
    except (OSError, ValueError, LookupError):
        return False
    if Path(s.entry.path).stat().st_mtime > f.stat().st_mtime or prev.get("max", a.max) < a.max:
        return False
    if prev.get("calls", False) != a.calls:
        return False
    if prev.get("getters", False) == a.getters:
        return True
    return a.getters and not any(d["kind"] == "getter" for run in find_runs(s.body)
                                 for st in run["stmts"] for d in st["decls"])


def card_walls():
    """{addr: the wall of the function's last card entry that names one}."""
    out = {}
    for p in (decomp.ROOT / "cards").glob("0x*.jsonl"):
        w = None
        for l in p.read_text(encoding="utf-8").splitlines():
            try:
                e = json.loads(l)
            except ValueError:
                continue
            w = e.get("wall") or w
        if w:
            out[int(p.stem, 16)] = w
    return out


# units whose declaration order is not the programmer's free choice: SWIG's generated wrappers, pristine upstream
NOT_FREE = ("game/AppWrap", "python/", "crt/")


def open_targets(lo, hi, wall, every_unit=False):
    rows = [r for r in decomp.load_report()["functions"] if r["status"] == "DIFF" and lo <= r["score"] <= hi
            and (every_unit or not r.get("unit", "").startswith(NOT_FREE))]
    if wall:
        cw = card_walls()
        rows = [r for r in rows if wall in (r.get("wall"), cw.get(int(r["addr"], 16)))]
    return sorted(rows, key=lambda r: -r["score"])


def main(argv=None, out=print):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("addr", nargs="?", help="the annotated function (0x...)")
    ap.add_argument("--max", type=int, default=300, help="orders to try per function (default 300)")
    ap.add_argument("--calls", action="store_true", help="let a call initialiser move across constant ones")
    ap.add_argument("--getters", action="store_true",
                    help="treat initialisers calling only argument-less Get*/Is*/Has* accessors as member reads")
    ap.add_argument("--top", type=int, default=5, help="candidates given match's verdict (default 5)")
    ap.add_argument("--show", type=int, default=0, help="print the N best orders' declaration lines")
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    ap.add_argument("--open", action="store_true", help="every open function of build/report.json in the filters")
    ap.add_argument("--min", type=float, default=0.0, help="--open: lowest score")
    ap.add_argument("--max-score", type=float, default=99.9, help="--open: highest score")
    ap.add_argument("--wall", help="--open: only this wall (report's or the last card's), e.g. register")
    ap.add_argument("--every-unit", action="store_true",
                    help="--open: also the generated wrappers (AppWrap) and upstream Python and CRT units")
    ap.add_argument("--budget", type=float, default=90.0, help="--open: minutes to spend (default 90)")
    ap.add_argument("--resume", action="store_true",
                    help="skip a function whose build/declorder result for these options is current")
    ap.add_argument("--apply", action="store_true", help="write an exact order into src/ and confirm with match")
    ap.add_argument("--apply-gain", type=float, metavar="G",
                    help="also write the best order when it raises match's score by at least G (confirmed by match)")
    ap.add_argument("--skip", action="append", default=[], help="--apply: never write a file whose path has this")
    a = ap.parse_args(argv)
    OUT.mkdir(parents=True, exist_ok=True)
    if a.open:
        targets = [int(r["addr"], 16) for r in open_targets(a.min, a.max_score, a.wall, a.every_unit)]
        out("%d open functions in the filters" % len(targets))
    elif a.addr:
        targets = [int(a.addr, 16)]
    else:
        ap.error("an address or --open")
    t0, summary = time.time(), []
    for addr in targets:
        if a.open and time.time() - t0 > a.budget * 60:
            out("budget spent: stopped before 0x%X" % addr)
            break
        if a.resume and already_done(addr, a):
            continue
        try:
            res = search(addr, a.max, a.calls, a.jobs, a.top, out, a.show, a.getters)
        except (LookupError, RuntimeError, SystemExit) as ex:
            out("0x%X: skipped: %s" % (addr, ex))
            summary.append({"addr": "0x%X" % addr, "error": str(ex)})
            continue
        if a.apply and res.get("exact"):
            res["applied"] = apply_exact(addr, res, a.skip, out)
        elif a.apply_gain is not None and res.get("best_text"):
            res["applied"] = apply_exact(addr, res, a.skip, out, a.apply_gain)
        (OUT / ("%X.json" % addr)).write_text(json.dumps(res, indent=1, default=list), encoding="utf-8")
        summary.append({k: res.get(k) for k in ("addr", "name", "unit", "path", "tried", "base_match", "seconds",
                                                 "applied")}
                       | {"best": res["checked"][0] if res.get("checked") else None,
                          "exact": bool(res.get("exact"))})
    if a.open:
        (OUT / "summary.json").write_text(json.dumps(summary, indent=1), encoding="utf-8")
        ex = [r for r in summary if r.get("exact")]
        out("%d functions tried in %.0f min; %d exact orders" % (len(summary), (time.time() - t0) / 60, len(ex)))
        for r in ex:
            out("  EXACT 0x%s %s (%s)%s" % (r["addr"][2:], r["name"], r["path"],
                                           "" if r.get("applied") else "  not applied"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
