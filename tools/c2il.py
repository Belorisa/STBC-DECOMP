"""Compare the IL the front end hands to the back end for two spellings of a unit: is an edit byte-neutral everywhere?

    python tools/c2il.py compare game/SetManager edited.cpp              # the unit's source against an edited copy
    python tools/c2il.py compare game/SetManager a.cpp b.cpp             # two edited copies
    python tools/c2il.py compare 0x418510 renamed.cpp                    # a definition variant of one function
    python tools/c2il.py compare game/SetManager --rev HEAD              # the unit at a revision against the tree
    python tools/c2il.py changed                                         # every unit an edit reaches (since main)
    python tools/c2il.py changed --rev HEAD -j 8                         # ... since the last commit

cl.exe runs the front end (C1XX.DLL) and the back end (C2.DLL) one after the other, and they share nothing but the IL
files named by the `-il <prefix>` of their command lines (suffixes `ex` the code tuples, `gl` globals, `sy` symbols,
`in` an index, `db` debug data under /Zi). `cl /B2 <batch>` runs the batch in place of C2.DLL, with the pass's command
line in the environment variable MSC_CMD_FLAGS; the batch here copies the IL files away, so a compile yields its IL
and no object. Each side is compiled from the same scratch path (the IL records file paths) with the unit's flags,
and the verdict is one of:

- `identical`: every IL file is equal once the code IL's source-line markers (`4F 01 <line>`) are left out: the
  back end gets the same input, so every function of the unit (inline budgets, frame and register choices, COMDAT
  order) comes out the same. Renames of nothing, layout, comments, blank lines (a shift across line 128 or 65535
  changes a marker's size, and the symbol file's offsets into the code IL with it: `same code`);
- `same code`: the code IL is equal and the symbol files differ (a local renamed, a declaration moved, a member,
  method or virtual slot renamed): the same instructions, though the symbols' order can differ;
- `same object`: the code IL differs, and both sides were then compiled to objects, which are equal: the same
  sections, bytes, relocations and symbols in the same order, the header's timestamp aside, the names of symbols
  only one side has paired one to one (a renamed method). The code IL numbers the front end's symbols, and that
  numbering can follow the names (AppWrap's last functions read other symbol numbers after a virtual's rename while
  its object stayed byte-identical; a class moved to another header reads the same way: the IL's file markers and
  symbol numbers move);
- `reordered`: the objects differ only in the order of their sections (the same sections, bytes, relocations and
  definitions, compared as a multiset): every function's bytes are the same, only the COMDAT order the front end's
  names decide moved. Not a failure; `comdat.py order` is where section order matters;
- `different`: the code IL differs and so do the objects: the compiler sees another program. The first differing
  tuple offset, and where the objects first differ, are printed.

With an address the files are definition variants, as `tools/trial.py` takes them: the function's whole definition,
put in place of the annotated one in a copy of its unit's source.

With `--rev` (and in `changed`) the two sides are whole trees: src/ as it is at the revision (`git archive`) and as
it is in the working tree (uncommitted and untracked edits included), the revision exported to a scratch folder
(build/c2il/<pid>/tree/src) and then the working tree's differing files laid over it, the unit compiled in place there, so a header edit (a rename) is compared with every
header on each side its own. `changed` picks the units whose compile reads a file that differs between the revision
and the working tree (the source, forced includes and every #include they reach, as the object cache's fingerprint
walks them), compares each, prints one line per unit and a summary, and exits non-zero when any unit is `different`
or doesn't compile on a side (`error`). A renamed method or static changes a decorated name, which reaches the bytes
through relocations, not the IL: `same code` plus the build is the proof of a rename.

After bw1-decomp's tools/c2-il.py and docs/msvc6_passes.md (openblack's Black & White decompilation, CC0). Unlike
`c2trace --cost`, which counts one function's tuples under a debugger, this compares whole units without one.
"""
import argparse
import collections
import concurrent.futures
import hashlib
import io
import os
import re
import shutil
import struct
import subprocess
import sys
import tarfile
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import coff  # noqa: E402
import decomp  # noqa: E402
import vc6  # noqa: E402

WORK = decomp.BUILD / "c2il"
CODE = "ex"
SYMBOLS = ("gl", "sy", "in")
SUFFIXES = (CODE,) + SYMBOLS
# A source-line marker: the tuple 4F 01 and the line as the IL writes an integer, one byte below 0x80, else 80 and a
# u16 (a line past 65535 gets no marker at all). Line numbers reach the code only through __LINE__, which is a constant
# in the IL, not a marker (the game's code has none; NetImmerse's and the CRT's asserts are compiled out).
LINE_MARKER = re.compile(rb"\x4f\x01(?:\x80..|[\x00-\x7f])", re.S)
FAILING = ("different", "error")

BATCH = ('@echo off\r\n'
         'for /f "tokens=2" %%P in ("%MSC_CMD_FLAGS%") do (\r\n'
         '  for %%S in (ex gl sy in db) do if exist "%%P%%S" copy /y "%%P%%S" "%C2IL_OUT%\\%%S" >nul\r\n'
         ')\r\n'
         'exit /b 0\r\n')


class CaptureError(Exception):
    """A compile that wrote no IL (it didn't compile): the compiler's output."""


def strip_lines(code):
    """The code IL without its source-line markers."""
    return LINE_MARKER.sub(b"", code)


def digest(cap):
    """What a comparison needs of a capture {suffix: bytes}: the code IL without line markers, and the symbol files'
    digests."""
    return strip_lines(cap.get(CODE, b"")), {s: hashlib.sha1(cap[s]).hexdigest() for s in SYMBOLS if s in cap}


def verdict_of(a, b):
    """('identical' | 'same code' | 'different', detail) for two digest()s."""
    (ca, sa), (cb, sb) = a, b
    if ca != cb:
        n = next((i for i in range(min(len(ca), len(cb))) if ca[i] != cb[i]), min(len(ca), len(cb)))
        return "different", "code IL differs from byte %d (%d against %d bytes, line markers left out)" % (
            n, len(ca), len(cb))
    differ = [s for s in SYMBOLS if sa.get(s) != sb.get(s)]
    if differ:
        return "same code", "symbol files differ: %s" % ", ".join(differ)
    return "identical", "every IL file is equal (line markers left out)"


def verdict(a, b):
    """verdict_of for two captures {suffix: bytes}."""
    return verdict_of(digest(a), digest(b))


def run_capture(args, compiler, workdir):
    """{suffix: bytes} of the IL the front end writes for a compile with these arguments, run from workdir (the batch
    stands in for C2.DLL); CaptureError when nothing was written."""
    workdir.mkdir(parents=True, exist_ok=True)
    out = workdir / "il"
    shutil.rmtree(out, ignore_errors=True)
    out.mkdir()
    bat = workdir / "capture.bat"
    bat.write_bytes(BATCH.encode("ascii"))
    args = [a for a in args if a not in ("/Zi", "/Z7")]
    decomp.fresh_pch(args)
    env = vc6.env()
    env["C2IL_OUT"] = str(out)
    exe = vc6.COMPILERS[compiler] / "CL.EXE"
    p = subprocess.run([str(exe), "/c", "/B2", str(bat), *args], cwd=str(workdir), env=env, capture_output=True,
                       text=True, errors="replace")
    got = {s: (out / s).read_bytes() for s in SUFFIXES if (out / s).exists()}
    shutil.rmtree(out, ignore_errors=True)
    if CODE not in got:
        raise CaptureError("no IL captured (cl exit %d): %s" % (p.returncode, (p.stdout + p.stderr).strip()[-400:]))
    return got


def run_object(args, compiler, workdir):
    """The object file a full compile with these arguments writes, run from workdir; CaptureError when it doesn't
    compile."""
    workdir.mkdir(parents=True, exist_ok=True)
    obj = workdir / "c2il.obj"
    try:
        obj.unlink()
    except FileNotFoundError:
        pass
    args = [a for a in args if a not in ("/Zi", "/Z7")]
    decomp.fresh_pch(args)
    exe = vc6.COMPILERS[compiler] / "CL.EXE"
    p = subprocess.run([str(exe), "/c", "/Fo" + str(obj), *args], cwd=str(workdir), env=vc6.env(), capture_output=True,
                       text=True, errors="replace")
    if not obj.exists():
        raise CaptureError("no object (cl exit %d): %s" % (p.returncode, (p.stdout + p.stderr).strip()[-400:]))
    data = obj.read_bytes()
    obj.unlink()
    return data


def object_verdict(a, b):
    """(True, detail) when two object files are the same code: byte-identical with the COFF header's timestamp left
    out, or, symbol by symbol and section by section in the same order, equal in everything but the names of symbols
    one side alone has, paired one to one (a rename); else (False, where they first differ)."""
    if a[:4] + a[8:] == b[:4] + b[8:]:
        return True, "the objects are byte-identical (the header's timestamp aside)"
    try:
        ca, cb = coff.Coff(a), coff.Coff(b)
    except (ValueError, IndexError, struct.error) as e:
        return False, "an object doesn't read: %s" % e
    if len(ca.sections) != len(cb.sections):
        return False, "%d sections against %d" % (len(ca.sections), len(cb.sections))
    names_a = {s.name for s in ca.symbols.values()}
    names_b = {s.name for s in cb.symbols.values()}
    pairs = {}
    taken = {}

    def same_name(x, y):
        """x (side a) and y (side b) name the same symbol: equal, or a pair of names one side alone has."""
        if x == y:
            return True
        if x in names_b or y in names_a:
            return False   # a name both sides have stands for itself: another target is another program
        if pairs.setdefault(x, y) != y or taken.setdefault(y, x) != x:
            return False
        return True

    syms_a, syms_b = list(ca.symbols.values()), list(cb.symbols.values())
    if len(syms_a) != len(syms_b):
        return False, "%d symbols against %d" % (len(syms_a), len(syms_b))
    for x, y in zip(syms_a, syms_b):
        if (x.index, x.value, x.section, x.type, x.storage) != (y.index, y.value, y.section, y.type, y.storage):
            return False, "symbol %d: %s against %s" % (x.index, x.name, y.name)
        if x.storage in (coff.SC_STATIC, coff.SC_LABEL) and x.name.startswith("$") and y.name.startswith("$"):
            continue   # a compiler-numbered local label or literal ($L123, $SG456): its number is not code
        if not same_name(x.name, y.name):
            return False, "symbol %d: %s against %s" % (x.index, x.name, y.name)
    for sa, sb in zip(ca.sections, cb.sections):
        if (sa.name, sa.flags, sa.size, sa.data) != (sb.name, sb.flags, sb.size, sb.data):
            return False, "section %d (%s) differs" % (sa.index, sa.name)
        if len(sa.relocs) != len(sb.relocs):
            return False, "section %d (%s): %d relocations against %d" % (sa.index, sa.name, len(sa.relocs),
                                                                           len(sb.relocs))
        for (oa, ia, ta), (ob, ib, tb) in zip(sa.relocs, sb.relocs):
            if (oa, ta) != (ob, tb) or ia != ib:
                return False, "section %d (%s): relocation at 0x%X differs" % (sa.index, sa.name, oa)
    return True, "the objects are equal, %d renamed symbol%s paired" % (len(pairs), "" if len(pairs) == 1 else "s")


def judge_objects(a, b, il):
    """(verdict, detail) for a unit whose code IL differs (il: that detail), from its two objects: `same object`,
    `reordered` (the same sections in another order) or `different`."""
    same, why = object_verdict(a, b)
    if same:
        return "same object", "%s; %s" % (why, il)
    moved, how = object_reordered(a, b)
    if moved:
        return "reordered", "%s; %s" % (how, il)
    return "different", "%s; %s" % (il, why)


def object_reordered(a, b):
    """(True, detail) when two objects hold the same sections in another order: every section (its name, flags,
    bytes, relocations and the symbols it defines) has an equal one on the other side, a relocation's target read
    by name, or, for a section symbol or a compiler-numbered `$` label, by the content of the section it lies in;
    names one side alone has must be as many on each side (a rename). That is what a rename can do to COMDAT order
    (the front end emits some functions in an order its names decide): every function's bytes are the same."""
    try:
        ca, cb = coff.Coff(a), coff.Coff(b)
    except (ValueError, IndexError, struct.error) as e:
        return False, "an object doesn't read: %s" % e
    only_a = {s.name for s in ca.symbols.values()} - {s.name for s in cb.symbols.values()}
    only_b = {s.name for s in cb.symbols.values()} - {s.name for s in ca.symbols.values()}
    only_a = {n for n in only_a if not n.startswith("$")}
    only_b = {n for n in only_b if not n.startswith("$")}
    if len(only_a) != len(only_b):
        return False, "%d names on one side only against %d" % (len(only_a), len(only_b))

    def records(c, only):
        content = {s.index: (s.name, s.flags, hashlib.sha1(s.data).hexdigest()) for s in c.sections}

        def canon(sym):
            if sym.section > 0 and (sym.name == c.section(sym.section).name or sym.name.startswith("$")):
                return ("at", content[sym.section], sym.value if sym.name.startswith("$") else 0)
            return "?" if sym.name in only else sym.name
        defs = collections.defaultdict(list)
        for s in c.symbols.values():
            if s.section > 0:
                defs[s.section].append((s.value, s.type, s.storage, canon(s)))
        out = collections.Counter()
        for s in c.sections:
            relocs = tuple((o, t, canon(c.symbols[i])) for o, i, t in s.relocs)
            out[(content[s.index], relocs, tuple(sorted(defs[s.index], key=repr)))] += 1
        return out
    ra, rb = records(ca, only_a), records(cb, only_b)
    if ra != rb:
        missing = ra - rb
        k = next(iter(missing)) if missing else next(iter(rb - ra))
        return False, "a section (%s) has no equal on the other side" % k[0][0]
    return True, "the objects hold the same %d sections in another order" % sum(ra.values())


def capture(unit, path, text, workdir):
    """{suffix: bytes} of the IL the front end writes for `text` compiled as the unit's source from workdir."""
    workdir.mkdir(parents=True, exist_ok=True)
    src = workdir / path.name
    with open(src, "w", encoding="latin-1", newline="") as f:
        f.write(text)
    args = decomp.cl_args(unit, path, pch=workdir / "il.pch")
    args = [*args[:1], "/I", str(path.parent), *args[1:-1], str(src)]
    try:
        return run_capture(args, decomp.compiler_of(path), workdir)
    except CaptureError as e:
        raise SystemExit(str(e))


def capture_object(unit, path, text, workdir):
    """The object file `text` compiles to as the unit's source from workdir (capture's paths and flags)."""
    workdir.mkdir(parents=True, exist_ok=True)
    src = workdir / path.name
    with open(src, "w", encoding="latin-1", newline="") as f:
        f.write(text)
    args = decomp.cl_args(unit, path, pch=workdir / "il.pch")
    args = [*args[:1], "/I", str(path.parent), *args[1:-1], str(src)]
    try:
        return run_object(args, decomp.compiler_of(path), workdir)
    except CaptureError as e:
        raise SystemExit(str(e))


def sources(target, files):
    """(unit, path, [(label, text)]) for a unit and whole-file variants, or an address and definition variants."""
    if re.fullmatch(r"0x[0-9A-Fa-f]+", target):
        import trial
        unit, path, entry = trial.find_entry(int(target, 16))
        if entry is None:
            raise SystemExit("%s: no annotated function" % target)
        if Path(entry.path) != path:
            raise SystemExit("%s is annotated in a header: give the unit and whole-file variants" % target)
        lines = decomp.source_text(path).split("\n")
        first, last = trial.definition_span(lines, entry)
        texts = [(f, "\n".join(lines[:first - 1] + [Path(f).read_text(encoding="latin-1").rstrip("\n")]
                               + lines[last:])) for f in files]
    else:
        unit, path = unit_of(target)
        texts = [(f, Path(f).read_text(encoding="latin-1")) for f in files]
    if len(texts) == 1:
        texts.insert(0, ("(source)", decomp.source_text(path)))
    return unit, path, texts


def unit_of(target):
    """(unit, path) for a unit name or a source path (src/game/X.cpp, game/X)."""
    unit = target.replace("\\", "/").removeprefix("src/")
    unit = re.sub(r"\.(c|cpp)$", "", unit)
    path = decomp.source_files().get(unit)
    if path is None:
        raise SystemExit("no unit %s" % unit)
    return unit, path


# ---------------------------------------------------------------------------
# whole trees: a unit as it compiles at a git revision against the working tree

def git(*args, root=None):
    p = subprocess.run(["git", *args], cwd=str(root or decomp.ROOT), capture_output=True)
    if p.returncode != 0:
        raise SystemExit("git %s: %s" % (" ".join(args), p.stderr.decode("utf-8", "replace").strip()))
    return p.stdout


def export_rev(rev, tree, root=None):
    """src/ as it is at rev, written to tree/src (every include root the units use lies under src/)."""
    shutil.rmtree(tree / "src", ignore_errors=True)
    tree.mkdir(parents=True, exist_ok=True)
    data = git("archive", "--format=tar", rev, "--", "src", root=root)
    with tarfile.open(fileobj=io.BytesIO(data), mode="r:") as tar:
        if hasattr(tarfile, "data_filter"):
            tar.extractall(tree, filter="data")
        else:
            tar.extractall(tree)


def overlay_worktree(tree, files, root=None):
    """Turn an export of rev into the working tree's src/: copy over each file that differs (changed_files(rev)) and
    delete those the working tree no longer has. Every other file is the same at rev and in the working tree."""
    root = Path(root or decomp.ROOT)
    for f in files:
        dest = tree / f.relative_to(root.resolve())
        if f.is_file():
            dest.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(f, dest)
        elif dest.is_file():
            dest.unlink()


def default_rev():
    """The merge base of HEAD and main: what a lane's branch changed."""
    return git("merge-base", "HEAD", "main").decode().strip()


def changed_files(rev, root=None):
    """Resolved paths under src/ that differ between rev and the working tree (untracked files included)."""
    root = Path(root or decomp.ROOT)
    names = git("diff", "--name-only", "--no-renames", rev, "--", "src", root=root).decode("utf-8", "replace")
    names += git("ls-files", "--others", "--exclude-standard", "--", "src", root=root).decode("utf-8", "replace")
    return {(root / n).resolve() for n in names.splitlines() if n.strip()}


def closure(unit, path):
    """Every project file the unit's compile can read: the source, forced includes and every #include they reach
    (inside #if or not: a superset), as decomp.unit_fingerprint walks them."""
    args = decomp.cl_args(unit, path)
    inc_dirs = tuple(args[i + 1] for i, a in enumerate(args) if a == "/I") + tuple(
        a[2:] for a in args if a.startswith("/I") and len(a) > 2)
    roots = [Path(path)]
    for forced in (a[3:] for a in args if a.startswith("/FI")):
        hit = next((d / forced for d in (Path(path).parent,) + tuple(Path(x) for x in inc_dirs)
                    if (d / forced).is_file()), None)
        if hit is not None:
            roots.append(hit)
    seen, todo = set(), [r.resolve() for r in roots]
    while todo:
        f = todo.pop()
        if f in seen:
            continue
        seen.add(f)
        todo.extend(decomp.project_includes(f, inc_dirs)[1])
    return seen


def affected_units(changed, units):
    """The units of {unit: path} whose compile reads a changed file, and the changed sources no longer on disk."""
    hit = {u: p for u, p in units.items() if p.resolve() in changed or closure(u, p) & changed}
    gone = sorted(c for c in changed if c.suffix.lower() in (".c", ".cpp") and not c.exists())
    return hit, gone


def tree_args(unit, path, tree, workdir):
    """The unit's compiler arguments with every path under the repository moved into the exported tree."""
    root = str(decomp.ROOT)
    args = decomp.cl_args(unit, path, pch=workdir / "il.pch")
    return [a.replace(root, str(tree)) if root in a else a for a in args]


def compare_trees(rev, units, jobs=None, work=None, progress=None, files=None):
    """{unit: (verdict, detail)} for each unit of {unit: path}, compiled at rev and in the working tree, each in place
    in the same exported folder. A side that doesn't compile reads `error`, a unit on one side only `added` or
    `removed`. A unit whose code IL differs is then compiled to an object on both sides: `same object` when the
    objects agree (object_verdict), else `different`. files: changed_files(rev), when the caller has it."""
    files = changed_files(rev) if files is None else files
    work = Path(work or WORK / ("%d" % os.getpid()))
    tree = work / "tree"
    sides, objects = {}, {}

    def workdir(unit):
        return work / "units" / unit.replace("/", "__")

    def one(unit):
        wd = workdir(unit)
        try:
            return unit, digest(run_capture(tree_args(unit, units[unit], tree, wd),
                                            decomp.compiler_of(units[unit]), wd))
        except CaptureError as e:
            return unit, e

    def one_object(unit):
        wd = workdir(unit)
        try:
            return unit, run_object(tree_args(unit, units[unit], tree, wd), decomp.compiler_of(units[unit]), wd)
        except CaptureError as e:
            return unit, e

    def both_sides(run, todo, label, into):
        for side, export in (("rev", lambda: export_rev(rev, tree)), ("tree", lambda: overlay_worktree(tree, files))):
            t0 = time.time()
            export()
            present = [u for u in sorted(todo) if (tree / units[u].relative_to(decomp.ROOT)).exists()]
            with concurrent.futures.ThreadPoolExecutor(max_workers=jobs or os.cpu_count()) as ex:
                into[side] = dict(ex.map(run, present))
            if progress:
                progress("%s side: %d units%s in %.1fs" % (side, len(present), label, time.time() - t0))

    out = {}
    try:
        both_sides(one, units, "", sides)
        for u in sorted(units):
            a, b = sides["rev"].get(u), sides["tree"].get(u)
            if a is None or b is None:
                out[u] = ("added" if a is None else "removed", "the unit exists on one side only")
            elif isinstance(a, CaptureError) or isinstance(b, CaptureError):
                bad = [("at %s" % rev[:10], a), ("in the working tree", b)]
                out[u] = ("error", "; ".join("%s: %s" % (w, e) for w, e in bad if isinstance(e, CaptureError)))
            else:
                out[u] = verdict_of(a, b)
        redo = [u for u, (v, _) in out.items() if v == "different"]
        if redo:
            both_sides(one_object, redo, " (objects: their code IL differs)", objects)
            for u in redo:
                a, b = objects["rev"].get(u), objects["tree"].get(u)
                if isinstance(a, bytes) and isinstance(b, bytes):
                    out[u] = judge_objects(a, b, out[u][1])
    finally:
        shutil.rmtree(work, ignore_errors=True)
    return out


def changed(rev=None, jobs=None, out=print, units=None):
    """Compare every unit an edit since rev reaches; the exit status (1 when any is different or an error)."""
    t0 = time.time()
    rev = rev or default_rev()
    files = changed_files(rev)
    if units is None:
        units = decomp.units_to_compile(decomp.source_files())
    hit, gone = affected_units(files, units)
    out("c2il changed: %d files differ from %s under src/, %d of %d compiled units read one"
        % (len(files), rev[:10], len(hit), len(units)))
    for g in gone:
        out("  %s: removed in the working tree (not compared)" % g.relative_to(decomp.ROOT).as_posix())
    results = compare_trees(rev, hit, jobs, progress=lambda s: out("  " + s), files=files) if hit else {}
    counts = {}
    for u, (v, detail) in sorted(results.items()):
        counts[v] = counts.get(v, 0) + 1
        out("%s: %s (%s)" % (u, v, detail))
    order = ("identical", "same code", "same object", "reordered", "different", "error", "added", "removed")
    out("summary: %d units: %s (%.1fs)" % (len(results), ", ".join(
        "%d %s" % (counts[k], k) for k in order if counts.get(k)) or "nothing to compare", time.time() - t0))
    return 1 if any(counts.get(k) for k in FAILING) else 0


def main(argv=None, out=print):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("compare", help="compare the IL of two spellings")
    c.add_argument("target", help="a unit (game/SetManager) or an annotated function's address")
    c.add_argument("files", nargs="*", help="one or two variants (whole files for a unit, definitions for an address)")
    c.add_argument("--rev", help="compare the unit as it compiles at this git revision (its source and every header) "
                                 "against the working tree; exits 0 unless the verdict is different")
    g = sub.add_parser("changed", help="compare every unit whose inputs differ between a revision and the tree")
    g.add_argument("--rev", help="the revision (default: the merge base of HEAD and main)")
    g.add_argument("-j", "--jobs", type=int, default=None)
    a = ap.parse_args(argv)
    if a.cmd == "changed":
        return changed(a.rev, a.jobs, out)
    if a.rev:
        if a.files:
            ap.error("--rev takes no variant files")
        unit, path = unit_of(a.target)
        v, detail = compare_trees(a.rev, {unit: path}, 1)[unit]
        out("%s: at %s against the working tree: %s (%s)" % (unit, a.rev, v, detail))
        return 1 if v in FAILING else 0
    if not 1 <= len(a.files) <= 2:
        ap.error("one or two variants")
    unit, path, texts = sources(a.target, a.files)
    work = WORK / ("%d" % os.getpid())
    try:
        caps = [capture(unit, path, t, work) for _, t in texts]
    finally:
        shutil.rmtree(work, ignore_errors=True)
    v, detail = verdict(*caps)
    if v == "different":
        try:
            objs = [capture_object(unit, path, t, work) for _, t in texts]
        finally:
            shutil.rmtree(work, ignore_errors=True)
        v, detail = judge_objects(objs[0], objs[1], detail)
    out("%s: %s against %s: %s (%s)" % (unit, texts[0][0], texts[1][0], v, detail))
    return 0 if v == "identical" else 1


if __name__ == "__main__":
    sys.exit(main())
