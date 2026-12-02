"""Fast variant trials: compile spellings of one function (hand-written or generated) against retail, about 0.3 s each.

    python tools/trial.py 0x59D5B0 build/trial/forcetogroup-a.cpp            # one variant first: does it move?
    python tools/trial.py 0x59D5B0 a.cpp b.cpp c.cpp                         # a set, any size
    python tools/trial.py 0x59D5B0 a.cpp --show                              # with the diff of each against retail

A variant is a file the worker writes by hand: the function's whole definition as it would stand in the source (from
its return type to its closing brace; comment lines before it are kept). The tool preprocesses the function's unit
once with its own flags (`cl /E`, cached in build/trial/ by the unit's fingerprint), puts each variant in place of the
definition in the preprocessed text, compiles that with the unit's flags, and compares each object with retail as
`decomp.py match` does (MatchScorer: the same status and score match prints for that source; the units are loaded
from build/obj once a run, about 7 s, while the compiles run). The masked comparison (relocation fields zeroed on
both sides, trailing padding stripped) is printed beside it: it is on another scale, and its exact verdict ignores
which function or datum a relocation names, so a masked-exact variant can still be a DIFF or a WRONG-REFERENT;
`--masked` prints it alone, without loading the units. A variant that uses a macro (the preprocessed text has none) is
compiled from a scratch copy of the unit's source instead (a variant naming an identifier the preprocessed text never
spells goes there directly), at the cost of the unit's own compile. The unmodified preprocessed text is
compiled too, as the base; a base that differs from build/obj's object is reported (the fast path then doesn't
reproduce the unit and its results mean nothing). A function defined in a header (an inline, a class member) is
compiled from a scratch copy of the header with the variant in place, searched first on the include path (the
header's other files hard-linked beside it), the unit's own source unchanged. A unit built with /YX (its module's "auto_pch" switch) compiles every
variant, and the base, from the scratch copy: its code depends on where the precompiled include block ends.

Variants may be written by hand or generated, and a run takes any number of them (docs/rulings.md, "Variant trials
and permuters", 2026-11-23); a variant file that repeats another is refused. The output ranks the variants by score
and marks an exact one: the change is then made in src/ and matched through `decomp.py match`, and it counts only
when it also passes the [match] rules and the reader test (a fakematch is MATCH-PENDING, whatever produced it).

Method after C:/Recomp/x87-fast-variant-compile.py (an x87 lane's one-off script) and bw1-decomp's
tools/tiebreak-probe.py and variant-sweep.py (openblack's Black & White decompilation, CC0), which compile hand-made
variants of a unit; this one is bounded and compiles from the preprocessed unit.
"""
import argparse
import concurrent.futures
import difflib
import os
import re
import shutil
import threading
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import coff  # noqa: E402
import decomp  # noqa: E402
import pe  # noqa: E402

WORK = decomp.BUILD / "trial"


# --- pure parts (tools/tests/test_trial.py) ---------------------------------------------------------------------------

def definition_span(lines, entry):
    """(first, last) 1-based source lines of the definition under an annotation: from the first line after the
    annotation's comment stack to the definition's end."""
    i = entry.line          # 0-based index of the line after the annotation
    while i <= entry.end and lines[i].lstrip().startswith("//"):
        i += 1
    return i + 1, entry.end + 1


def braced_end(lines, first):
    """The 1-based line where the braces opened from line `first` (1-based) close, or None. A definition inside a
    class ends there, where the annotation scan's end (the next line starting with a brace) runs on to the class's
    end. Strings, character literals and comments are skipped."""
    depth, opened = 0, False
    in_comment = False
    for n in range(first - 1, len(lines)):
        l, i = lines[n], 0
        while i < len(l):
            c = l[i]
            if in_comment:
                if l.startswith("*/", i):
                    in_comment, i = False, i + 1
            elif l.startswith("//", i):
                break
            elif l.startswith("/*", i):
                in_comment, i = True, i + 1
            elif c in "\"'":
                j = i + 1
                while j < len(l) and l[j] != c:
                    j += 2 if l[j] == "\\" else 1
                i = j
            elif c == "{":
                depth, opened = depth + 1, True
            elif c == "}":
                depth -= 1
                if opened and depth == 0:
                    return n + 1
            i += 1
    return None


def preprocessed_span(text, path, first, last):
    """Indices of the lines of preprocessed `text` that came from lines first..last of path (cl /E's #line
    directives), or [] when none did."""
    want = os.path.normcase(str(path))
    out, current, n = [], None, 0
    for i, l in enumerate(text.split("\n")):
        m = decomp.LINE_DIRECTIVE.match(l) if l.startswith("#") else None
        if m:
            n = int(m.group(1))
            current = os.path.normcase(m.group(2).replace("\\\\", "\\"))
            continue
        if current == want and first <= n <= last:
            out.append(i)
        n += 1
    return out


def substitute(text, span, variant):
    """The preprocessed text with the lines of span replaced by the variant (on the first of them; the rest blank, so
    the line count stays)."""
    lines = text.split("\n")
    for k, i in enumerate(span):
        lines[i] = variant if k == 0 else ""
    return "\n".join(lines)


def masked(code, relocs, start, retail):
    """(ours, retail's) bytes with every relocation field of ours zeroed on both sides."""
    ours, theirs = bytearray(code), bytearray(retail or b"")
    for off, _, _ in relocs:
        o = off - start
        if 0 <= o < len(ours):
            ours[o:o + 4] = b"\0" * 4
            theirs[o:o + 4] = b"\0" * 4
    return bytes(ours), bytes(theirs[:len(ours)])


def normalised(ins):
    """Instructions with addresses left out: a branch or call target, an absolute address and a zero relocation field
    (ours, unrelocated) all read alike, so ours and retail's compare without their relocations."""
    out = []
    for _, m, o in ins:
        if m.startswith("j") or m == "call":
            o = "T" if re.fullmatch(r"0x[0-9a-f]+", o) else o
        o = re.sub(r"0x[0-9a-f]{5,}", "A", o)
        o = re.sub(r"\[(0x[0-9a-f]+|\d+)\]", "[A]", o)
        o = re.sub(r"\[(e\w\w\*\d)( \+ 0)?\]", r"[\g<1> + A]", o)
        o = re.sub(r"(^|, )0$", r"\g<1>A", o)   # an immediate that is a relocation field in ours
        out.append("%s %s" % (m, o))
    return out


def nav_score(ours, retail, addr):
    """The navigation score of ours (relocation fields zero) against retail's bytes, addresses normalised."""
    a = normalised(decomp.disasm(ours, addr))
    b = normalised(decomp.disasm(retail, addr))
    return round(100.0 * difflib.SequenceMatcher(None, a, b, autojunk=False).ratio(), 1)


def rank(results):
    """Results sorted by score, best first; failures last."""
    return sorted(results, key=lambda r: (r["score"] is None, -(r["score"] or 0), r["name"]))


# --- compiling ---------------------------------------------------------------------------------------------------------

def find_entry(addr):
    import ctxscan
    return ctxscan.find_entry(addr)


def preprocess(unit, path):
    """The unit's preprocessed text, cached by its fingerprint."""
    WORK.mkdir(parents=True, exist_ok=True)
    cached = WORK / (decomp.unit_fingerprint(unit, path) + ".i")
    if cached.exists():
        return cached.read_text(encoding="latin-1")
    rc, out = decomp.vc6.run("cl", ["/E", *decomp.cl_args(unit, path, pch=False)], compiler=decomp.compiler_of(path))
    if rc != 0:
        raise SystemExit("cl /E failed for %s" % unit)
    # vc6.run joins stdout and stderr: drop the compiler's own lines (the file name, D4025 warnings)
    text = "\n".join(l for l in out.split("\n") if not re.match(r"^(\S+\.(c|cpp)|Command line warning .*)$", l))
    tmp = cached.with_suffix(".tmp%d" % os.getpid())
    tmp.write_text(text, encoding="latin-1")
    os.replace(tmp, cached)
    return text


def i_flags(unit, path):
    """The unit's flags for compiling its preprocessed text: no /I, /D or /FI (already applied), no /YX (the text
    has no #include left to precompile), no source."""
    args = decomp.cl_args(unit, path, pch=False)[:-2]
    out, skip = [], False
    for a in args:
        if skip:
            skip = False
            continue
        if a == "/I":
            skip = True
            continue
        if a.startswith(("/I", "/D", "/FI")):
            continue
        out.append(a)
    return out


HEADER_SUFFIXES = (".h", ".hpp", ".inl")


def include_root(args, header):
    """The /I directory of args that holds the header (the deepest one), or its own directory."""
    best = None
    for i, a in enumerate(args[:-1]):
        if a == "/I":
            r = Path(args[i + 1])
            try:
                header.resolve().relative_to(r.resolve())
            except ValueError:
                continue
            if best is None or len(r.parts) > len(best.parts):
                best = r
    return best if best is not None else header.parent


def link_or_copy(src, dst):
    try:
        os.link(src, dst)
    except OSError:
        shutil.copy2(src, dst)


def make_shadow(root, header, text, sd):
    """A scratch include directory in place of root: the headers of root (and of the header's own directory when that
    is a subdirectory of it) hard-linked, the header written afresh with `text`. Returns sd."""
    root, header = root.resolve(), header.resolve()
    dirs = [(root, sd)]
    if header.parent != root:
        dirs.append((header.parent, sd / header.parent.relative_to(root)))
    for src_dir, dst_dir in dirs:
        dst_dir.mkdir(parents=True, exist_ok=True)
        for f in src_dir.iterdir():
            if f.is_file() and f.suffix.lower() in HEADER_SUFFIXES and f != header:
                link_or_copy(f, dst_dir / f.name)
    with open(sd / header.relative_to(root), "w", encoding="latin-1", newline="") as f:
        f.write(text)
    return sd


def compile_text(unit, path, entry, text, d, preprocessed, header=None):
    """Compile `text` (preprocessed, or a whole source file) in directory d; (code, relocs, start, object) or an
    error.
    header = (path, text) compiles the unit's source with that header's text in place of the file's, from a scratch
    copy searched first (text is then the unit's source, normally unchanged)."""
    c, err = compile_object(unit, path, text, d, preprocessed, header)
    if c is None:
        return None, err
    got, err = function_code(c, entry)
    return (None if got is None else got + (c,)), err


def function_code(c, entry):
    """(code, relocs, start) of the entry's function in a compiled object, or (None, error)."""
    s, err = decomp.find_symbol(c, entry)
    if s is None:
        return None, err
    sec = c.section(s.section)
    start, end = c.function_extent(s)
    return (sec.data[start:end], [r for r in sec.relocs if start <= r[0] < end], start), None


def compile_object(unit, path, text, d, preprocessed, header=None):
    """compile_text's compile: the object (a coff.Coff) or (None, error)."""
    d.mkdir(parents=True, exist_ok=True)
    obj = d / "t.obj"
    if preprocessed:
        src = d / "t.cpp"
        src.write_text(text, encoding="latin-1")
        args = ["/c", *i_flags(unit, path), "/Tp" if path.suffix.lower() == ".cpp" else "/Tc", str(src)]
    else:
        args = decomp.cl_args(unit, path, pch=d / "t.pch")
        inc, src_dir = [], d
        if header is not None:
            root = include_root(args, header[0])
            sd = make_shadow(root, header[0], header[1], d / "shadow")
            inc = ["/I", str(sd)]
            if path.parent.resolve() == root.resolve():
                src_dir = sd
        src = src_dir / path.name
        with open(src, "w", encoding="latin-1", newline="") as f:
            f.write(text)
        args = ["/c", args[0], *inc, "/I", str(path.parent), *args[1:-1], str(src)]
    pch = decomp.fresh_pch(args)
    rc, out = decomp.vc6.run("cl", [*args, "/Fo" + str(obj)], cwd=str(d), compiler=decomp.compiler_of(path))
    decomp.drop_pch(pch)
    if rc != 0 or not obj.exists():
        errs = [l for l in out.splitlines() if " error " in l]
        return None, (errs[0] if errs else (out.strip().splitlines() or ["compile failed"])[-1])
    return coff.Coff(obj.read_bytes()), None


IDENT = re.compile(r"[A-Za-z_]\w*")


def unknown_names(variant, known):
    """The identifiers of a variant that the preprocessed unit never spells: macros (NULL, Py_DECREF), which only
    the source path expands, or a name the variant introduces."""
    return set(IDENT.findall(variant)) - known


def run_variant(img, unit, path, entry, pre, known, span, source_lines, first, last, name, variant, d,
                scorer=None):
    """Compile one variant (None: the unmodified unit) and score it: the masked comparison (`scored`), and, with a
    MatchScorer, `match`'s row for the same object ("match": status and score)."""
    got, err, via = None, None, "i"
    # a /YX unit's code depends on where its precompiled include block ends, which the preprocessed text no longer
    # shows: under the switch every variant (and the base) compiles from the scratch copy of the source
    if not decomp.auto_pch(path) and (variant is None or not unknown_names(variant, known)):
        text = substitute(pre, span, variant) if variant is not None else pre
        got, err = compile_text(unit, path, entry, text, d, True)
    if got is None and (variant is not None or decomp.auto_pch(path)):
        # a macro the preprocessed text no longer has (or a /YX unit): the scratch copy of the source
        body = [variant] if variant is not None else source_lines[first - 1:last]
        src = "\n".join(source_lines[:first - 1] + body + source_lines[last:])
        if Path(entry.path).resolve() == path.resolve():
            got, err = compile_text(unit, path, entry, src, d / "src", False)
        else:
            # defined in a header: the variant goes into the header's text, the unit's source stays as it is
            unit_src = path.read_text(encoding="latin-1")
            got, err = compile_text(unit, path, entry, unit_src, d / "src", False,
                                    header=(Path(entry.path), src))
        via = "source"
    if got is None:
        return {"name": name, "score": None, "error": err}
    out = dict(scored(img, entry, got[:3]), name=name, via=via)
    if scorer is not None:
        out["match"] = scorer.row(got[3])
    return out


def scored(img, entry, got):
    """The result dict of one compiled function (code, relocs, start) against retail: score, exact, bytes, retail."""
    code, relocs, start = got
    while code and code[-1] in (0x90, 0xCC):
        code = code[:-1]
    retail = img.read(entry.addr, len(code)) or b""
    ours, theirs = masked(code, relocs, start, retail)
    exact = ours == theirs
    return {"score": 100.0 if exact else min(99.9, nav_score(ours, retail, entry.addr)),
            "exact": exact, "bytes": ours, "retail": retail}


class MatchScorer:
    """`decomp.py match`'s verdict on a compiled object of the unit: its status (MATCH, REFERENT, WRONG-REFERENT,
    DIFF) and score for one function, the same numbers `match` prints for that source.

    `match` scores the function's whole extent (its trailing padding included) with its relocations resolved to
    retail addresses, after the unit's earlier annotations have placed their referents; the masked score of
    `scored` strips the padding and zeroes the relocation fields, which is fast but on another scale (TGParagraph's
    0x732EF0: 90.4 masked, 86.7 by match). So each object is compared as `match` compares it: every unit loaded
    from build/obj (about 6 s, once a run), then, per object, a fresh resolver over them with the trial's unit in
    place of the unit's own, the tree's copies decided, and the unit's annotations compared in order up to the
    function. Serialised (the resolver's state is not shared between threads); about half a second each."""

    def __init__(self, addr):
        """Starts loading the units in a thread of its own, so the compiles run meanwhile; row() waits for it."""
        self.addr = addr
        self.lock = threading.Lock()
        self.failed = None
        self._loader = threading.Thread(target=self._load, daemon=True)
        self._loader.start()

    def _load(self):
        try:
            self._load_units()
        except Exception as ex:     # reported by row(): the masked scores still stand
            self.failed = "%s: %s" % (type(ex).__name__, ex)

    def _load_units(self):
        addr = self.addr
        all_units = decomp.source_files()
        objdir = decomp.BUILD / "obj"
        self.objs = {u: objdir / (u + ".obj") for u in all_units if (objdir / (u + ".obj")).exists()}
        self.img = pe.Image(decomp.target_image())
        self.units = decomp.load_units(self.objs, all_units)
        self.claims = decomp.extra_symbols()
        self.owner = next((u.name for u in self.units.values()
                           if any(e.kind == "FUNCTION" and e.addr == addr for e in u.entries)), None)
        # the other units' data reads, the tree's vote on each datum's copy (collect_reads, from its cache)
        reads = decomp.collect_reads(decomp.Resolver(self.img, self.units, self.claims), self.objs)
        self.reads = {k: v for k, v in reads.items() if k[0] != self.owner}

    def trial_unit(self, obj):
        """The owner's Unit with obj in place of its build/obj object: the same entries, in the same order, each
        found in obj (an entry the load gave an error keeps it)."""
        orig = self.units[self.owner]
        u = decomp.Unit(orig.name, obj, list(orig.entries))
        u.errors = {}
        for e in u.entries:
            if e.addr in orig.symbols or e.addr not in orig.errors:
                s, err = decomp.find_symbol(obj, e)
                if s is not None:
                    u.symbols[e.addr] = s
                elif err is not None:
                    u.errors[e.addr] = err
            else:
                u.errors[e.addr] = orig.errors[e.addr]
        return u

    def own_reads(self, res, u):
        """The tree's reads with the trial unit's own in place of its build/obj object's: collect_reads' loop for one
        unit, uncached, its agreeing sites kept in res.agree for compare_bytes (decomp.prepare_copies)."""
        reads = dict(self.reads)
        for e in u.entries:
            sym = u.symbols.get(e.addr)
            if e.kind != "FUNCTION" or sym is None or not sym.defined or not u.obj.section(sym.section).is_code:
                continue
            sec = u.obj.section(sym.section)
            start, end = u.obj.function_extent(sym)
            relocs = [r for r in sec.relocs if start <= r[0] < end]
            agree = decomp.agreeing_sites(sec.data[start:end], relocs, start, res.img.read(e.addr, end - start))
            res.agree[(u.name, e.addr)] = agree
            got = decomp.data_reads(res.img, u, e, agree)
            if got:
                reads[(u.name, e.addr)] = got
        return reads

    def row(self, obj):
        """The function's result row as `match` gives it for obj (a coff.Coff of the owner unit), or None when the
        units didn't load or no loaded unit holds the function."""
        self._loader.join()
        if self.failed is not None or self.owner is None:
            return None
        with self.lock:
            tu = self.trial_unit(obj)
            units = dict(self.units)
            units[self.owner] = tu
            for u in units.values():        # what a fresh `match` process starts from
                u.bases, u.bss = {}, {}
            res = decomp.Resolver(self.img, units, self.claims)
            res.copy_conflicts = decomp.decide_copies(res, self.own_reads(res, tu))
            for e in tu.entries:
                if e.kind == "DATA":
                    decomp.verify_data(res, tu, e)
                    continue
                row, _ = decomp.compare_function(res, tu, e)
                if e.addr == self.addr:
                    return row
        return None


def show_diff(r, addr, out):
    a = normalised(decomp.disasm(r["bytes"], addr))
    b = normalised(decomp.disasm(r["retail"], addr))
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag != "equal":
            out("      ours:   " + " ; ".join(a[i1:i2]))
            out("      retail: " + " ; ".join(b[j1:j2]))


def verdict(r):
    """The result's line tail: match's status, and why a masked-exact compile isn't a MATCH."""
    m = r.get("match")
    if m is None:
        return "  EXACT (masked; match's verdict unavailable)" if r["exact"] else ""
    if m["status"] == "MATCH":
        return ("  EXACT (match: MATCH): apply it to src/ and confirm with decomp.py match; the code rules and the "
                "reader test still decide")
    why = "; ".join(m.get("problems", [])[:2])
    if r["exact"]:
        return "  masked-exact, but match says %s%s" % (
            m["status"], ": " + why if why else " (a relocation target or the padding differs)")
    if m["status"] != "DIFF":
        return "  match: %s%s" % (m["status"], ": " + why if why else "")
    return ""


def main(argv=None, out=print):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("addr", help="the annotated function (0x...)")
    ap.add_argument("variants", nargs="+", help="hand-written variant files: the function's whole definition each")
    ap.add_argument("--show", action="store_true", help="print each variant's differences from retail")
    ap.add_argument("--masked", action="store_true",
                    help="the masked score only (no units loaded: about 6 s faster, on another scale than match's)")
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    a = ap.parse_args(argv)
    addr = int(a.addr, 16)
    unit, path, entry = find_entry(addr)
    if entry is None:
        raise SystemExit("0x%X: no annotated function" % addr)
    texts = {}
    for v in a.variants:
        t = Path(v).read_text(encoding="latin-1").rstrip("\n")
        if not t.strip():
            raise SystemExit("%s is empty" % v)
        if t in texts.values():
            raise SystemExit("%s repeats another variant" % v)
        texts[v] = t

    lines = Path(entry.path).read_text(encoding="latin-1").split("\n")
    first, last = definition_span(lines, entry)
    if Path(entry.path).resolve() != path.resolve():
        last = braced_end(lines, first) or last     # a member defined in its class: the scan's end is the class's
    pre = preprocess(unit, path)
    span = preprocessed_span(pre, entry.path, first, last)
    if not span:
        raise SystemExit("the definition's lines aren't in the preprocessed unit")
    img = pe.Image(decomp.target_image())
    scorer = None if a.masked else MatchScorer(addr)
    d = WORK / ("%X_%d" % (addr, os.getpid()))
    try:
        jobs = [("(base)", None)] + list(texts.items())
        with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
            known = set(IDENT.findall(pre))
            futs = [ex.submit(run_variant, img, unit, path, entry, pre, known, span, lines, first, last, n, t,
                              d / str(i), scorer)
                    for i, (n, t) in enumerate(jobs)]
            results = [f.result() for f in futs]
    finally:
        shutil.rmtree(d, ignore_errors=True)
    base, results = results[0], results[1:]
    if base["score"] is None:
        raise SystemExit("the unmodified preprocessed unit doesn't compile: %s" % base.get("error"))
    with_match = base.get("match") is not None
    if scorer is not None and not with_match:
        out("  note: match's verdict is unavailable (%s): the scores below are the masked ones, on another scale"
            % (scorer.failed or "no loaded unit holds 0x%X; build/obj may be stale" % addr))
    for r in [base] + results:
        if r["score"] is not None:
            r["masked"] = r["score"]
            if with_match and r.get("match") is not None:
                r["score"] = r["match"]["score"]
    if with_match:
        out("0x%X %s (%s): base %.1f (%s, as decomp.py match scores it; masked %.1f)%s" % (
            addr, entry.name or entry.decorated, unit, base["score"], base["match"]["status"], base["masked"],
            "  exact" if base["match"]["status"] == "MATCH" else ""))
    else:
        out("0x%X %s (%s): base %.1f (masked)%s" % (addr, entry.name or entry.decorated, unit, base["score"],
                                                    "  exact" if base["exact"] else ""))
    obj = decomp.BUILD / "obj" / (unit + ".obj")
    if obj.exists():
        c = coff.Coff(obj.read_bytes())
        s, _ = decomp.find_symbol(c, entry)
        if s is not None:
            st, en = c.function_extent(s)
            ours, _ = masked(c.section(s.section).data[st:en].rstrip(b"\x90\xcc"),
                             [r for r in c.section(s.section).relocs if st <= r[0] < en], st, b"")
            if ours != base["bytes"]:
                out("  warning: the base differs from build/obj's object: the fast path doesn't reproduce the unit")
    out("  rank  score  masked  moved  variant" if with_match else "  rank  score  moved  variant")
    for i, r in enumerate(rank(results), 1):
        if r["score"] is None:
            out("  -       -    %s-      %s  compile failed: %s" % ("        " if with_match else "", r["name"],
                                                                     r["error"]))
            continue
        mv = r["bytes"] != base["bytes"]
        cols = ("%5.1f  %6.1f" % (r["score"], r["masked"])) if with_match else "%5.1f" % r["score"]
        out("  %-4d %s  %-5s  %s%s%s" % (i, cols, "yes" if mv else "no", r["name"],
                                       " (from the source)" if r["via"] == "source" else "", verdict(r)))
        if a.show and r["score"] < 100.0:
            show_diff(r, addr, out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
