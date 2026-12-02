"""The guided half of tools/permute.py (v2): what decides a function's difference, and which rewrites can touch it.

    python tools/permute_guide.py 0x561330          # print the diagnosis and the focus the search would use

permute.py asks four things of this module before and while it searches:

1. **The diagnosis** (`diagnose`): the function's wall class from build/report.json (tools/walls.py), and for the
   register class c2order's first divergence, decide a *mode*, and each mode a *focus*, the part of the source the
   rewrites must touch to be compiled at all:
   - `schedule` (a reorder window): c2order's verdict and the ties or nodes it names, with their source lines; only
     rewrites whose changed lines are among them (a moved statement counts by its own lines);
   - `operands` (an x87 operand swap, a base/index swap): the source line of the first differing instruction and the
     variables on it; only rewrites touching that line or changing the order in which those variables are first
     referenced (the front end numbers symbols in that order, and two same-shaped leaves sort by number);
   - `register` (the same instructions with other registers): `c2trace --why-retail`'s pop-order constraints, the two
     candidates of each and the blocks of the changes worth the gap; only rewrites touching those lines or a line that
     mentions one of the candidates;
   - `inline` (the call multiset differs): only rewrites that can move the function's own cost (the IL tuples it
     emits: a jump, a declaration's initialisation, a loop's shape) or the order of its call sites (a swap or an
     inverted `if` around a call); a comparison's sides, a commuted operand, `++i` for `i++` and a declaration moved
     without initialiser emit the same tuples;
   - `control-flow` (the branch sequence differs): the rewrites that change branches (early exit, `else`, an inverted
     or merged `if`, `?:`, `for`/`while`) and swaps of statements that hold a branch;
   - `full`: v1's whole set, when no diagnosis applies or a focus admits no rewrite at all (the fallback is reported).
2. **Habits** (`habit_delta`): tools/habits.py's per-module counts of each pair of spellings, measured on matched
   functions; a rewrite toward the module's habit gets a positive prior, away from it a negative one (the log of the
   two smoothed shares). The search compiles the likelier rewrites first and ranks equal scores by the prior.
3. **Internal consistency** (`consistency_break`): a function that spells every one of several parallel constructs
   alike (four loops' `i >= 0`, every null test explicit, every increment postfix) keeps doing so: a variant that makes
   exactly one of them differ is rejected before compiling (CameraMode::ReadFromStream's lone `0 <= i`, ruled
   MATCH-PENDING by the user on 2026-11-23).
4. **Chain focus**: a rewrite admitted because it touched the focus adds the lines it wrote to the focus of its chain,
   so a second rewrite of the same statement is admitted too.

The pure parts are tested in tools/tests/test_permute.py.
"""
import contextlib
import difflib
import io
import json
import math
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import permute  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent

# --- modes -------------------------------------------------------------------------------------------------------------

# rewrites that can change the function's own IL tuple count (its inline cost) or nothing but order
COST_KINDS = {"early-exit", "else-return", "if-merge", "ternary", "decl-split", "decl-join", "for-while", "compound",
              "for-init", "null-test"}
SITE_ORDER_KINDS = {"swap", "if-invert"}
BRANCH_KINDS = {"early-exit", "else-return", "if-invert", "if-merge", "ternary", "for-while"}
CALL = re.compile(r"[\w\]\)]\s*\(")
BRANCHY = re.compile(r"\b(?:if|for|while|do|switch|return|break|continue)\b")
COMMON_NAMES = {"this", "NULL", "true", "false"}


def norm_line(line):
    return re.sub(r"\s+", " ", line).strip()


def changed_lines(old, new):
    """(the old text's lines a rewrite replaced or moved, the new text's lines it wrote), as normalised texts. A pure
    insertion counts the old line it went in before, so a moved statement touches both its places."""
    a, b = old.split("\n"), new.split("\n")
    gone, wrote = [], []
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag == "equal":
            continue
        gone.extend(a[i1:i2] if i2 > i1 else a[i1:i1 + 1])
        wrote.extend(b[j1:j2])
    keep = lambda xs: [n for n in (norm_line(x) for x in xs) if n and n not in ("{", "}")]   # noqa: E731
    return keep(gone), keep(wrote)


def identifiers(text):
    """The identifiers of a text that name data: no keywords, types or called functions."""
    toks, _ = permute.tokenize(text)
    out = []
    for i, t in enumerate(toks):
        if t.kind != "id" or t.text in permute.KEYWORDS or t.text in permute.BUILTIN_TYPES:
            continue
        if i + 1 < len(toks) and toks[i + 1].text in ("(", "::"):
            continue
        out.append(t.text)
    return out


def first_refs(text, names):
    """The names of `names` in the order the text first references them."""
    seen = []
    for n in identifiers(text):
        if n in names and n not in seen:
            seen.append(n)
    return seen


class Focus:
    """What a mode lets the search compile: `lines` (normalised source lines), `names` (variables), and a reason."""

    def __init__(self, mode, lines=(), names=(), reason="", detail=None):
        self.mode, self.reason, self.detail = mode, reason, detail or {}
        self.lines = {norm_line(x) for x in lines if norm_line(x)}
        self.names = set(names) - COMMON_NAMES

    def __repr__(self):
        return "Focus(%s, %d lines, names %s)" % (self.mode, len(self.lines), sorted(self.names))

    def admits(self, kind, old, new, extra=frozenset()):
        """(admitted, the lines it adds to its chain's focus) for one rewrite of `old` into `new`."""
        if self.mode == "full":
            return True, frozenset()
        gone, wrote = changed_lines(old, new)
        touched = gone + wrote
        lines = self.lines | set(extra)
        on_lines = any(x in lines for x in gone)
        grow = frozenset(wrote)
        if self.mode == "schedule":
            return on_lines, grow
        if self.mode in ("operands", "site"):
            if on_lines:
                return True, grow
            if self.names and first_refs(old, self.names) != first_refs(new, self.names):
                return True, grow
            return False, frozenset()
        if self.mode == "register":
            if on_lines or any(set(identifiers(x)) & self.names for x in touched):
                return True, grow
            return False, frozenset()
        if self.mode == "inline":
            if kind in COST_KINDS:
                return True, frozenset()
            if kind in SITE_ORDER_KINDS and any(CALL.search(x) for x in touched):
                return True, frozenset()
            return False, frozenset()
        if self.mode == "control-flow":
            if kind in BRANCH_KINDS:
                return True, frozenset()
            if kind == "swap" and any(BRANCHY.search(x) for x in touched):
                return True, frozenset()
            return False, frozenset()
        return True, frozenset()


# --- habits ------------------------------------------------------------------------------------------------------------

# habits.py's names, by the rewrite that moves a function toward their first (+1) or second (-1) spelling
H_POINTER = "pointer test: !p / p versus p == NULL / p != NULL"
H_CONST_LEFT = "constant on the left (0 == x)"
H_AND = "&& in one condition versus a nested if"
H_TERNARY = "ternary ?: versus if/else assigning one value"
H_PRE = "pre-increment ++i versus post-increment i++ (statements and for headers)"
H_FOR = "for loop versus while loop"
H_COMPOUND = "compound assignment x += y versus x = x + y"
H_RETURNS = "several returns versus one (functions)"
CONSTANT = re.compile(r"^(?:NULL|0[xX][0-9a-fA-F]+|\d[\w.]*|'.*'|true|false)$")


def habit_moves(kind, label):
    """[(habit, +1 toward its first spelling | -1 toward its second)] for one rewrite, from its kind and label."""
    if kind == "null-test":
        m = re.search(r"-> `(.*)`$", label)
        return [(H_POINTER, -1 if m and re.search(r"[=!]= NULL$", m.group(1)) else 1)]
    if kind == "incdec":
        m = re.search(r"-> `(.*)`$", label)
        return [(H_PRE, 1 if m and m.group(1)[:2] in ("++", "--") else -1)]
    if kind == "for-while":
        return [(H_FOR, -1 if label.startswith("for -> while") else 1)]
    if kind == "compound":
        m = re.search(r"-> `(.*)`$", label)
        return [(H_COMPOUND, 1 if m and re.search(r"[-+*/%|&^]=|<<=|>>=", m.group(1)) else -1)]
    if kind == "ternary":
        return [(H_TERNARY, 1 if label.startswith("if/else -> ?:") else -1)]
    if kind == "if-merge":
        return [(H_AND, 1 if label.startswith("merge") else -1)]
    if kind == "early-exit":
        return [(H_RETURNS, 1 if label.startswith("early-exit") else -1)]
    if kind == "cmp-swap":
        m = re.search(r"`(.*)`$", label)
        if not m:
            return []
        parts = re.split(r"\s*(==|!=|<=|>=|<|>)\s*", m.group(1).strip(), maxsplit=1)
        if len(parts) != 3:
            return []
        left, right = parts[0].strip(), parts[2].strip()
        if CONSTANT.match(right) and not CONSTANT.match(left):
            return [(H_CONST_LEFT, 1)]       # the swap puts the constant on the left
        if CONSTANT.match(left) and not CONSTANT.match(right):
            return [(H_CONST_LEFT, -1)]
    return []


def habit_delta(priors, kind, label):
    """The log-prior a rewrite gains: log(share of the spelling it moves to) - log(share of the one it leaves), the
    shares smoothed (+1 each); 0 for a habit the module has no counts of."""
    total = 0.0
    for habit, side in habit_moves(kind, label):
        a, b = priors.get(habit, (0, 0))
        pa, pb = (a + 1.0) / (a + b + 2.0), (b + 1.0) / (a + b + 2.0)
        total += math.log(pa / pb) * side
    return total


def module_priors(module, cache=None):
    """{habit: (first count, second count)} for a module, measured by tools/habits.py on matched functions and cached
    in build/permute/habits.json against build/report.json's time."""
    import decomp
    cache = cache or decomp.BUILD / "permute" / "habits.json"
    report = decomp.BUILD / "report.json"
    stamp = report.stat().st_mtime if report.exists() else 0
    data = None
    if cache.exists():
        try:
            data = json.loads(cache.read_text(encoding="utf-8"))
            if data.get("stamp") != stamp:
                data = None
        except ValueError:
            data = None
    if data is None:
        import habits
        _, counts = habits.measure()
        data = {"stamp": stamp, "modules": {m: {h: list(v) for h, v in hs.items()} for m, hs in counts.items()}}
        cache.parent.mkdir(parents=True, exist_ok=True)
        cache.write_text(json.dumps(data), encoding="utf-8")
    return {h: tuple(v) for h, v in data["modules"].get(module, {}).items()}


# --- internal consistency ----------------------------------------------------------------------------------------------

def style_census(text, lang="cpp"):
    """{family: [style of each occurrence]} for the parallel constructs of a definition: loop conditions (the loop
    variable on the left or the right), comparisons with a constant (constant left or right), pointer tests
    (explicit `== NULL` or implicit `!p`), increments (prefix or postfix) and compound assignments."""
    try:
        f = permute.Function(text, lang=lang)
    except (ValueError, IndexError, KeyError):
        return {}
    t = f.toks
    out = {"loop condition": [], "constant side": [], "pointer test": [], "increment": [], "compound": []}
    for s in f.walk():
        if s.kind != "for":
            continue
        (ia, ib), (ca, cb), (sa, sb) = s.head
        var = None
        for k in range(sa, sb + 1):
            if t[k].kind == "id" and t[k].text not in permute.KEYWORDS:
                var = t[k].text
                break
        if var is None or ca > cb:
            continue
        ops = permute.top_level_ops(f, ca, cb)
        if len(ops) == 1 and ops[0][1] in permute.COMPARE_OPS:
            k = ops[0][0]
            left = {x.text for x in t[ca:k]}
            right = {x.text for x in t[k + 1:cb + 1]}
            if var in left and var not in right:
                out["loop condition"].append("variable left")
            elif var in right and var not in left:
                out["loop condition"].append("variable right")
    for ca, cb in permute.conditions(f):
        for a, b in permute.condition_parts(f, ca, cb):
            ops = permute.top_level_ops(f, a, b)
            if len(ops) == 1 and ops[0][1] in permute.COMPARE_OPS:
                k, op = ops[0]
                left, right = f.src(a, k - 1).strip(), f.src(k + 1, b).strip()
                lc, rc = bool(CONSTANT.match(left)), bool(CONSTANT.match(right))
                if lc != rc:
                    out["constant side"].append("constant left" if lc else "constant right")
                if op in ("==", "!=") and (left == "NULL" or right == "NULL"):
                    out["pointer test"].append("explicit")
            elif not ops:
                x = (a + 1, b) if t[a].text == "!" else (a, b)
                if x[0] == x[1] and f.local_kind(t[x[0]].text) == "pointer":
                    out["pointer test"].append("implicit")
    spans = [(s.a, s.b - 1) for s in permute.simple_statements(f)]
    spans += [s.head[2] for s in f.walk() if s.kind == "for" and s.head[2][0] <= s.head[2][1]]
    for a, b in spans:
        if t[b].text in ("++", "--") and permute.is_postfix(f, a, b - 1):
            out["increment"].append("postfix")
        elif t[a].text in ("++", "--") and permute.is_postfix(f, a + 1, b):
            out["increment"].append("prefix")
    for s in permute.simple_statements(f):
        k = permute.lhs_end(f, s)
        if k is None:
            continue
        op = t[k].text
        if op in permute.ASSIGN_OPS and op != "=":
            out["compound"].append("compound")
        elif op == "=":
            n = k - s.a
            if [x.text for x in t[k + 1:k + 1 + n]] == [x.text for x in t[s.a:k]]:
                ops = permute.top_level_ops(f, k + 1, s.b - 1)
                if ops and ops[0][0] == k + 1 + n and ops[0][1] in ("+", "-", "*", "/", "%", "|", "&", "^", "<<", ">>"):
                    out["compound"].append("spelled out")
    return out


def consistency_break(old, new, lang="cpp"):
    """A reason when `new` makes one of several parallel constructs that `old` spells alike differ from the rest
    (the family uniform with at least two occurrences before, mixed after), else None."""
    before, after = style_census(old, lang), style_census(new, lang)
    for family, styles in before.items():
        if len(styles) < 2 or len(set(styles)) != 1:
            continue
        now = after.get(family, [])
        if len(set(now)) > 1:
            return "%s: %d of %d spelled %s, the variant makes it %s" % (
                family, len(styles), len(styles), styles[0], ", ".join(sorted("%d %s" % (now.count(x), x)
                                                                             for x in set(now))))
    return None


# --- the diagnosis (compiles, debugger runs) ---------------------------------------------------------------------------

TRACE_LIMIT = 1 << 20      # bytes of unit source above which the debugger traces (c2order, --why-retail) are skipped
LINE_REF = re.compile(r"\(line (\d+):")
LINES_REF = re.compile(r"\(lines? (\d+)(?:-(\d+))?\)")
POP = re.compile(r"^(\S+) must pop before (\S+) ")


def report_row(addr):
    import decomp
    return next((r for r in decomp.load_report()["functions"] if int(r["addr"], 16) == addr), None)


def file_lines(path):
    return Path(path).read_text(encoding="latin-1").split("\n")


def diagnose(addr, out=print):
    """The Focus for one annotated function (see the module's docstring)."""
    row = report_row(addr)
    if row is None or not str(row.get("status", "")).startswith("DIFF"):
        return Focus("full", reason="not an open (DIFF) function in build/report.json")
    wall, note = row.get("wall"), row.get("wall_note", "")
    if wall == "inline":
        return Focus("inline", reason="call sets differ: " + note)
    if wall == "control-flow":
        return Focus("control-flow", reason=note)
    import c2order
    import trial
    _, _, entry = trial.find_entry(addr)
    src = file_lines(entry.path)
    target = "0x%X" % addr
    try:
        listings = c2order.Listings([target])
        _, ours, retail = listings.get(target)
    except SystemExit as e:
        return Focus("full", reason="no listing: %s" % e)
    div = c2order.first_divergence(ours, retail)
    kind = div["kind"]
    site = divergence_site(c2order, target, addr, ours, div, src)
    unit_path = trial.find_entry(addr)[1]
    if unit_path is not None and unit_path.stat().st_size > TRACE_LIMIT and kind in ("reorder", "reorder-regs",
                                                                                      "register"):
        # a unit this size (the SWIG wrappers' 3 MB) takes the debugger half an hour a trace: the site only
        if site is not None:
            site.reason = "first divergence %s (the unit is too big to trace), %s" % (kind, site.reason)
            return site
        return Focus("full", reason="first divergence %s, the unit too big to trace" % kind)
    if kind in ("reorder", "reorder-regs"):
        buf = io.StringIO()
        try:
            res = c2order.describe_function(target, listings, out=lambda s: buf.write(s + "\n"))
        except (SystemExit, Exception) as e:   # noqa: BLE001 - a failed trace falls back to the site
            return site or Focus("full", reason="c2order failed: %s" % e)
        text = buf.getvalue()
        nums = sorted({int(m.group(1)) for m in LINE_REF.finditer(text)})
        lines = [src[n - 1] for n in nums if 0 < n <= len(src)]
        if not lines:
            return site or Focus("full", reason="reorder, verdict %s, no source line named" % res.get("verdict"))
        return Focus("schedule", lines=lines, reason="reorder, c2order verdict %s, lines %s" % (
            res.get("verdict"), ",".join(map(str, nums))), detail={"lines": nums, "verdict": res.get("verdict")})
    if kind in ("x87-swap", "base-index"):
        if site is None:
            return Focus("full", reason="%s with no source line" % kind)
        site.mode, site.reason = "operands", "%s %s" % (kind, site.reason)
        return site
    if kind == "register":
        import c2trace
        buf = io.StringIO()
        try:
            with contextlib.redirect_stdout(buf):
                c2trace.main([target, "--why-retail"])
        except (SystemExit, Exception) as e:   # noqa: BLE001
            return site or Focus("full", reason="why-retail failed: %s" % e)
        text = buf.getvalue()
        names, nums = set(), set()
        for ln in text.splitlines():
            m = POP.match(ln.strip())
            if m:
                names |= {m.group(1).split("#")[0], m.group(2).split("#")[0]}
            for m in LINES_REF.finditer(ln):
                lo = int(m.group(1))
                hi = int(m.group(2) or lo)
                if hi - lo < 40:
                    nums |= set(range(lo, hi + 1))
        names -= {"const", "temp", "var"}
        lines = [src[n - 1] for n in sorted(nums) if 0 < n <= len(src)]
        if not names and not lines:
            return site or Focus("full", reason="register, no pop-order constraint")
        return Focus("register", lines=lines, names=names, reason="register: %s; %d lines" % (
            ", ".join(sorted(names)), len(lines)), detail={"names": sorted(names)})
    if site is not None:
        site.reason = "first divergence %s, %s" % (kind, site.reason)
        return site
    return Focus("full", reason="first divergence %s" % kind)


def divergence_site(c2order, target, addr, ours, div, src):
    """A `site` Focus on the source line of the first differing instruction (framemap's /Z7 line table) and the
    variables on it, or None."""
    lt, _ = c2order.source_lines(target)
    k = div.get("k")
    if not lt or k is None or k >= len(ours):
        return None
    n = c2order.line_at(lt, ours[k][0] - addr)
    if not n or not 0 < n <= len(src):
        return None
    names = set(identifiers(src[n - 1]))
    return Focus("site", lines=[src[n - 1]], names=names, reason="line %d (%s)" % (n, ", ".join(sorted(names))),
                 detail={"lines": [n]})


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    for a in argv:
        f = diagnose(int(a, 16))
        print("0x%X: mode %s: %s" % (int(a, 16), f.mode, f.reason))
        for x in sorted(f.lines):
            print("  line: " + x)
        if f.names:
            print("  names: " + " ".join(sorted(f.names)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
