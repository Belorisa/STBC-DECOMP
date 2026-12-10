"""Flag sweep: is an open function exact under another compile recipe (a unit flag or a per-function pragma)?

    python tools/flagsweep.py --open build/flag_sweep/open.txt          # the open functions, score >= 95 first
    python tools/flagsweep.py --jobs 6 --list build/flag_sweep/open.txt --out build/flag_sweep/run
    python tools/flagsweep.py --summary build/flag_sweep/run
    python tools/flagsweep.py --diff 0x5267E0 //Oa [--retail]          # the function under the unit's flags against
                                                                        # extra flags (or retail against them)

A hit is a DIAGNOSIS (the unit's flags, or a per-function pragma, are the cause), never a match by itself: flags and
pragmas need evidence and the user's ruling.

Two kinds of job, run by --jobs worker processes (each loads the tree's units once, as trial.py's MatchScorer does):
  unit job  (one per unit of the list): the unit compiled with each flag recipe (its source in place, its command
            line otherwise unchanged); every annotated function of the unit compared as `decomp.py match` compares it
            (MatchScorer's pass: a fresh resolver, the tree's copies decided, the unit's annotations in order). The
            base is build/obj's object (run `decomp.py build -s` first). Writes one line per unit to units.jsonl:
            per recipe the listed functions' (status, score), and how many of the unit's base matches it loses.
  function job (one per listed function): a scratch copy of the source (or of the header defining it: trial.py's
            source path), the function's definition wrapped in one pragma at a time. Pragma lines already standing
            in or directly above the definition are removed first, and that stripped copy is compiled as "plain".
            Writes one line per function to functions.jsonl.
Resumable: a rerun skips every unit and function already recorded. --summary merges both files into one line per
function (merged.jsonl) and prints the functions with an exact recipe and those whose best recipe gains >= 3 points.
"""
import argparse
import json
import multiprocessing
import os
import re
import shutil
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
os.chdir(ROOT)

import coff  # noqa: E402
import decomp  # noqa: E402
import trial  # noqa: E402

WORK = ROOT / "build" / "flag_sweep" / "work"

# --- flag recipes ------------------------------------------------------------------------------------------------------

G_FLAGS = ("/G3", "/G4", "/G5", "/G6", "/GB")


def eff_ob(args):
    """The effective /Ob level: the last /Ob<n>, else 1 under /O1 or /O2 (both imply /Ob1), else 0."""
    ob = None
    for a in args:
        if re.fullmatch(r"/Ob\d", a):
            ob = int(a[3])
    if ob is None:
        ob = 1 if any(a in ("/O1", "/O2") for a in args) else 0
    return ob


def without(args, pred):
    return [a for a in args if not pred(a)]


def r_g(flag):
    return lambda a: without(a, lambda x: x in G_FLAGS) + [flag]


def r_op(flag):
    return lambda a: without(a, lambda x: x in ("/Op", "/Op-")) + [flag]


def r_replace_o2(new):
    def f(a):
        if "/O2" not in a:
            return None
        i = a.index("/O2")
        return a[:i] + new + a[i + 1:]
    return f


def r_append(flag):
    return lambda a: a + [flag]


def r_ob(a):
    return a + ["/Ob1" if eff_ob(a) == 2 else "/Ob2"]


def r_no(flag, neg=None):
    def f(a):
        out = without(a, lambda x: x == flag)
        return out + [neg] if neg else out
    return f


def r_gx_off(a):
    if "/GX" not in a:
        return None
    return without(a, lambda x: x == "/GX") + ["/GX-"]


# (name, transform of the unit's arguments without their trailing /Tp <source>); a transform returning None or the
# unchanged list is recorded as "same" (nothing to compile)
FLAG_RECIPES = [
    ("/G3", r_g("/G3")), ("/G4", r_g("/G4")), ("/G5", r_g("/G5")), ("/G6", r_g("/G6")), ("/GB", r_g("/GB")),
    ("/Op", r_op("/Op")), ("/Op-", r_op("/Op-")),
    ("/O1", r_replace_o2(["/O1"])), ("/O2 /Os", r_replace_o2(["/O2", "/Os"])),
    ("/Oy-", r_append("/Oy-")), ("/Ob swap", r_ob), ("/Oa", r_append("/Oa")), ("/Ow", r_append("/Ow")),
    # no "/Gy-": VC6's cl ignores it (D4002) and /O1 and /O2 imply /Gy, so /Gy can't be turned off under them
    ("/Gy", lambda a: a if "/Gy" in a else a + ["/Gy"]),
    ("/GF", lambda a: a if "/GF" in a else a + ["/GF"]), ("no /GF", r_no("/GF")),
    ("/Gf", r_append("/Gf")), ("/GX-", r_gx_off),
    ("/Zp4", r_append("/Zp4")), ("/Zp1", r_append("/Zp1")),
]

# per-function pragmas: (name, line above the definition, line below it)
OPT_RESET = '#pragma optimize( "", on )'
PRAGMA_RECIPES = [
    ('optimize("s",on)', '#pragma optimize( "s", on )', OPT_RESET),
    ('optimize("t",on)', '#pragma optimize( "t", on )', OPT_RESET),
    ('optimize("p",on)', '#pragma optimize( "p", on )', OPT_RESET),
    ('optimize("y",off)', '#pragma optimize( "y", off )', OPT_RESET),
    ('optimize("g",off)', '#pragma optimize( "g", off )', OPT_RESET),
    ('optimize("a",on)', '#pragma optimize( "a", on )', OPT_RESET),
    ('optimize("w",on)', '#pragma optimize( "w", on )', OPT_RESET),
    ('optimize("",off)', '#pragma optimize( "", off )', OPT_RESET),
    ("inline_depth(0)", "#pragma inline_depth( 0 )", "#pragma inline_depth()"),
    ("inline_depth(255)", "#pragma inline_depth( 255 )", "#pragma inline_depth()"),
    ("inline_recursion(on)", "#pragma inline_recursion( on )", "#pragma inline_recursion( off )"),
    ("auto_inline(off)", "#pragma auto_inline( off )", "#pragma auto_inline( on )"),
]
PRAGMA_LINE = re.compile(r"^\s*#\s*pragma\s+(optimize|inline_depth|inline_recursion|auto_inline)\b")

EH_PROLOGUE = (b"\x64\xa1\x00\x00\x00\x00", b"\x64\x89\x25\x00\x00\x00\x00")   # mov eax, fs:[0] / mov fs:[0], esp

# --- worker state --------------------------------------------------------------------------------------------------------


class Scorer(trial.MatchScorer):
    """MatchScorer loaded once per worker for every unit: rows(owner, obj) compares every annotation of the owner
    unit in obj as `match` does (the owner's own reads replaced by obj's)."""

    def __init__(self):
        super().__init__(None)
        self._loader.join()
        if self.failed:
            raise SystemExit("units didn't load: " + self.failed)

    def _load_units(self):
        all_units = decomp.source_files()
        objdir = decomp.BUILD / "obj"
        self.objs = {u: objdir / (u + ".obj") for u in all_units if (objdir / (u + ".obj")).exists()}
        import pe
        self.img = pe.Image(decomp.target_image())
        self.units = decomp.load_units(self.objs, all_units)
        self.claims = decomp.extra_symbols()
        self.all_reads = decomp.collect_reads(decomp.Resolver(self.img, self.units, self.claims), self.objs)

    def rows(self, owner, obj, want=None):
        """{addr: (status, score)} for the owner's annotated functions in obj, in annotation order; with want, up to
        that function only."""
        self.owner = owner
        self.reads = {k: v for k, v in self.all_reads.items() if k[0] != owner}
        tu = self.trial_unit(obj)
        units = dict(self.units)
        units[owner] = tu
        for u in units.values():
            u.bases, u.bss = {}, {}
        res = decomp.Resolver(self.img, units, self.claims)
        res.copy_conflicts = decomp.decide_copies(res, self.own_reads(res, tu))
        out = {}
        for e in tu.entries:
            if e.kind == "DATA":
                decomp.verify_data(res, tu, e)
                continue
            row, _ = decomp.compare_function(res, tu, e)
            out[e.addr] = (row["status"], row["score"])
            if want is not None and e.addr == want:
                break
        return out


_S = {}


def worker_init():
    _S["scorer"] = Scorer()
    _S["files"] = decomp.source_files()


def code_key(c):
    """Every code section's bytes and relocations: equal keys, equal code."""
    return tuple((s.name, bytes(s.data), tuple(s.relocs)) for s in c.sections if s.is_code)


def compile_args(args, d, path):
    """Compile with the given arguments (their /Fp moved into d); (coff, None, warnings) or (None, error, '')."""
    d.mkdir(parents=True, exist_ok=True)
    obj = d / "t.obj"
    if obj.exists():
        obj.unlink()
    args = [("/Fp" + str(d / "t.pch")) if a.startswith("/Fp") else a for a in args]
    pch = decomp.fresh_pch(args)
    rc, out = decomp.vc6.run("cl", ["/c", *args, "/Fo" + str(obj)], cwd=str(d), compiler=decomp.compiler_of(path))
    decomp.drop_pch(pch)
    warns = sorted(set(re.findall(r"\b(D4\d\d\d)\b", out)))
    if rc != 0 or not obj.exists():
        errs = [l for l in out.splitlines() if " error " in l]
        return None, (errs[0] if errs else (out.strip().splitlines() or ["compile failed"])[-1]), ""
    return coff.Coff(obj.read_bytes()), None, ",".join(warns)


def unit_job(unit, addrs):
    t0 = time.time()
    sc, files = _S["scorer"], _S["files"]
    path = files[unit]
    d = WORK / ("u%d" % os.getpid())
    out = {"unit": unit, "addrs": ["0x%X" % a for a in addrs], "recipes": {}}
    try:
        base_obj = coff.Coff((decomp.BUILD / "obj" / (unit + ".obj")).read_bytes())
        base = sc.rows(unit, base_obj)
        base_key = code_key(base_obj)
        out["base"] = {"0x%X" % a: base.get(a) for a in addrs}
        out["base_matched"] = sum(1 for s in base.values() if s[0] == "MATCH")
        out["eh"] = {}
        for a in addrs:
            size = None
            sym = sc.units[unit].symbols.get(a)
            if sym is not None:
                s0, s1 = base_obj.function_extent(sym)
                size = s1 - s0
            retail = sc.img.read(a, size or 0x400) or b""
            out["eh"]["0x%X" % a] = any(p in retail for p in EH_PROLOGUE)
        full = decomp.cl_args(unit, path, pch=d / "t.pch")
        core, tail = full[:-2], full[-2:]
        seen = {}
        for name, tf in FLAG_RECIPES:
            new = tf(list(core))
            if new is None or new == core:
                out["recipes"][name] = {"same": True}
                continue
            key = tuple(new)
            if key in seen:
                out["recipes"][name] = dict(seen[key], alias=True)
                continue
            c, err, warns = compile_args(new + tail, d, path)
            if c is None:
                r = {"error": err}
            else:
                identical = code_key(c) == base_key
                rows = base if identical else sc.rows(unit, c)
                r = {"funcs": {"0x%X" % a: rows.get(a) for a in addrs},
                     "lost": ["0x%X" % k for k, s in base.items()
                              if s[0] == "MATCH" and (rows.get(k) or ("",))[0] != "MATCH"],
                     "gained": ["0x%X" % k for k, s in rows.items()
                                if s[0] == "MATCH" and (base.get(k) or ("",))[0] != "MATCH"]}
                if identical:
                    r["identical"] = True
                if warns:
                    r["warnings"] = warns
            seen[key] = r
            out["recipes"][name] = r
    except Exception as ex:
        out["error"] = "%s: %s" % (type(ex).__name__, ex)
    finally:
        shutil.rmtree(d, ignore_errors=True)
    out["seconds"] = round(time.time() - t0, 1)
    return "unit", out


def function_job(addr):
    t0 = time.time()
    sc = _S["scorer"]
    out = {"addr": "0x%X" % addr, "pragmas": {}}
    d = WORK / ("f%X_%d" % (addr, os.getpid()))
    try:
        unit, path, entry = trial.find_entry(addr)
        if entry is None:
            raise RuntimeError("no annotated function")
        out["unit"] = unit
        lines = Path(entry.path).read_text(encoding="latin-1").split("\n")
        first, last = trial.definition_span(lines, entry)
        in_header = Path(entry.path).resolve() != path.resolve()
        if in_header:
            last = trial.braced_end(lines, first) or last
        # pragma lines already in the definition or in the comment/pragma block directly above it
        stripped = list(lines)
        removed = []
        i = first - 2
        while i >= 0 and (stripped[i].lstrip().startswith("//") or PRAGMA_LINE.match(stripped[i])):
            if PRAGMA_LINE.match(stripped[i]):
                removed.append(stripped[i].strip())
                stripped[i] = ""
            i -= 1
        for i in range(first - 1, last):
            if PRAGMA_LINE.match(stripped[i]):
                removed.append(stripped[i].strip())
                stripped[i] = ""
        if removed:
            out["removed"] = removed
        variants = [("plain", None, None)] + PRAGMA_RECIPES
        for name, above, below in variants:
            text_lines = list(stripped)
            if above is not None:
                text_lines[first - 1] = above + "\n" + text_lines[first - 1]
                text_lines[last - 1] = text_lines[last - 1] + "\n" + below
            text = "\n".join(text_lines)
            vd = d / re.sub(r"\W+", "_", name)
            if in_header:
                got, err = trial.compile_text(unit, path, entry, path.read_text(encoding="latin-1"), vd, False,
                                              header=(Path(entry.path), text))
            else:
                got, err = trial.compile_text(unit, path, entry, text, vd, False)
            if got is None:
                out["pragmas"][name] = {"error": err}
            else:
                row = sc.rows(unit, got[3], want=addr).get(addr)
                out["pragmas"][name] = {"row": row, "bytes": hash((bytes(got[0]), tuple((o - got[2], t) for o, _, t in got[1])))}
            shutil.rmtree(vd, ignore_errors=True)
        plain = out["pragmas"].get("plain", {}).get("bytes")
        for name, r in out["pragmas"].items():
            b = r.pop("bytes", None)
            if name != "plain" and b is not None and b == plain:
                r["moved"] = False
    except Exception as ex:
        out["error"] = "%s: %s" % (type(ex).__name__, ex)
    finally:
        shutil.rmtree(d, ignore_errors=True)
    out["seconds"] = round(time.time() - t0, 1)
    return "func", out


def run_job(job):
    kind, arg = job
    if kind == "unit":
        return unit_job(*arg)
    return function_job(arg)


# --- driver --------------------------------------------------------------------------------------------------------------

def read_jsonl(p):
    out = []
    if p.exists():
        for l in p.read_text(encoding="utf-8").splitlines():
            if l.strip():
                try:
                    out.append(json.loads(l))
                except ValueError:
                    pass
    return out


def read_list(p):
    addrs = []
    for l in Path(p).read_text(encoding="utf-8").splitlines():
        l = l.split("#")[0].strip()
        if l:
            addrs.append(int(l.split()[0], 16))
    return addrs


def unit_of(addrs):
    """{addr: unit} from build/report.json (the unit whose object holds the function)."""
    rows = json.loads((decomp.BUILD / "report.json").read_text(encoding="utf-8"))["functions"]
    by = {int(r["addr"], 16): r["unit"] for r in rows}
    return {a: by.get(a) for a in addrs}


def run(args):
    out = Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    addrs = read_list(args.list)
    units_done = {r["unit"] for r in read_jsonl(out / "units.jsonl") if "error" not in r}
    funcs_done = {int(r["addr"], 16) for r in read_jsonl(out / "functions.jsonl") if "error" not in r}
    owners = unit_of(addrs)
    by_unit = {}
    for a in addrs:
        if owners[a] is None:
            print("0x%X: not in build/report.json, skipped" % a)
            continue
        by_unit.setdefault(owners[a], []).append(a)
    jobs = []
    if not args.no_flags:
        jobs += [("unit", (u, by_unit[u])) for u in sorted(by_unit, key=lambda u: -len(by_unit[u]))
                 if u not in units_done]
    if not args.no_pragmas:
        jobs += [("func", a) for a in addrs if owners[a] is not None and a not in funcs_done]
    print("%d jobs (%d unit, %d function); %d units and %d functions already recorded" % (
        len(jobs), sum(1 for j in jobs if j[0] == "unit"), sum(1 for j in jobs if j[0] == "func"),
        len(units_done), len(funcs_done)), flush=True)
    if not jobs:
        return
    WORK.mkdir(parents=True, exist_ok=True)
    t0 = time.time()
    with multiprocessing.Pool(args.jobs, initializer=worker_init) as pool:
        for n, (kind, res) in enumerate(pool.imap_unordered(run_job, jobs), 1):
            f = out / ("units.jsonl" if kind == "unit" else "functions.jsonl")
            with open(f, "a", encoding="utf-8") as fh:
                fh.write(json.dumps(res) + "\n")
            print("[%d/%d %.0fs] %s %s %ss%s" % (n, len(jobs), time.time() - t0, kind,
                                                res.get("unit") if kind == "unit" else res["addr"],
                                                res.get("seconds"), "  ERROR " + res["error"] if "error" in res else ""),
                  flush=True)


def merged(out):
    """One dict per function: base, every recipe's (status, score) and the unit's lost matches."""
    units = {}
    for r in read_jsonl(out / "units.jsonl"):
        if "error" not in r or r["unit"] not in units:
            units[r["unit"]] = r
    funcs = {}
    for r in read_jsonl(out / "functions.jsonl"):
        if "error" not in r or r["addr"] not in funcs:
            funcs[r["addr"]] = r
    rows = {}
    for u in units.values():
        for a in u.get("addrs", []):
            base = (u.get("base") or {}).get(a)
            m = rows.setdefault(a, {"addr": a, "unit": u["unit"], "base": base, "eh": (u.get("eh") or {}).get(a),
                                    "recipes": {}})
            for name, r in u.get("recipes", {}).items():
                if name == "/GX-" and m["eh"]:
                    continue
                if r.get("same"):
                    continue
                if "error" in r:
                    m["recipes"][name] = {"error": r["error"]}
                    continue
                m["recipes"][name] = {"row": (r.get("funcs") or {}).get(a), "lost": len(r.get("lost") or []),
                                      "gained": len(r.get("gained") or []), "warnings": r.get("warnings")}
    for f in funcs.values():
        m = rows.setdefault(f["addr"], {"addr": f["addr"], "unit": f.get("unit"), "base": None, "recipes": {}})
        if "error" in f:
            m["pragma_error"] = f["error"]
            continue
        plain = f["pragmas"].get("plain", {}).get("row")
        m["plain"] = plain
        if f.get("removed"):
            m["removed"] = f["removed"]
        for name, r in f["pragmas"].items():
            if name == "plain":
                continue
            m["recipes"]["#pragma " + name] = ({"error": r["error"]} if "error" in r else
                                               {"row": r.get("row"), "moved": r.get("moved", True)})
    return rows


def summary(args):
    out = Path(args.summary)
    rows = merged(out)
    with open(out / "merged.jsonl", "w", encoding="utf-8") as fh:
        for a in sorted(rows):
            fh.write(json.dumps(rows[a]) + "\n")
    exact, gains, errors = [], [], {}
    for a, m in sorted(rows.items()):
        base = m["base"] or m.get("plain")
        bs = base[1] if base else None
        best = None
        for name, r in m["recipes"].items():
            if "error" in r:
                errors.setdefault(name, set()).add(m["unit"])
                continue
            row = r.get("row")
            if not row:
                continue
            ref = m.get("plain") if name.startswith("#pragma") and m.get("plain") else base
            if row[0] == "MATCH" and (ref is None or ref[0] != "MATCH"):
                exact.append((a, m["unit"], name, ref, r.get("lost")))
            if best is None or row[1] > best[1]:
                best = (name, row[1], ref[1] if ref else None)
        if best and best[2] is not None and best[1] - best[2] >= args.gain and not any(e[0] == a for e in exact):
            gains.append((a, m["unit"], best[0], best[2], best[1]))
    print("%d functions recorded (%s)" % (len(rows), out))
    print("\nEXACT under a recipe (%d):" % len(exact))
    for a, u, name, ref, lost in exact:
        print("  %s %-40s %-22s base %s%s" % (a, u, name, ref and "%s %.1f" % tuple(ref),
                                              "  (unit loses %d matches)" % lost if lost else ""))
    print("\nbest recipe gains >= %.1f points (%d):" % (args.gain, len(gains)))
    for a, u, name, b, s in sorted(gains, key=lambda g: g[3] - g[4]):
        print("  %s %-40s %-22s %.1f -> %.1f" % (a, u, name, b, s))
    if errors:
        print("\nrecipes that failed to compile (units):")
        for name, us in sorted(errors.items()):
            print("  %-22s %d: %s" % (name, len(us), ", ".join(sorted(us)[:6]) + (" ..." if len(us) > 6 else "")))


def write_open(dest):
    """The open functions (DIFF; not ORIGINAL-ASM, PATCHED, MATCH-PENDING or declaration-sensitive) from
    build/report.json, score >= 95 first, each group by score."""
    rows = json.loads((decomp.BUILD / "report.json").read_text(encoding="utf-8"))["functions"]
    listed = set(decomp.declaration_sensitive_listed())
    op = [r for r in rows if r["status"] == "DIFF" and not r.get("asm") and not r.get("patched")
          and int(r["addr"], 16) not in listed]
    op.sort(key=lambda r: (r["score"] < 95, -r["score"]))
    Path(dest).parent.mkdir(parents=True, exist_ok=True)
    with open(dest, "w", encoding="utf-8", newline="") as f:
        f.write("# open functions (DIFF; not ORIGINAL-ASM, PATCHED, MATCH-PENDING or declaration-sensitive), "
                "score >= 95 first\n")
        for r in op:
            f.write("%s  # %.1f %s %s\n" % (r["addr"], r["score"], r["unit"], r["name"]))
    print("%d functions in %d units -> %s" % (len(op), len({r["unit"] for r in op}), dest))


def flag_diff(addr, extra, retail):
    """Side by side, the differing rows only: the function under its unit's flags (or retail's bytes) against the
    same unit compiled with extra flags; relocation fields zeroed."""
    import difflib
    import pe
    unit, path, entry = trial.find_entry(addr)
    if entry is None:
        raise SystemExit("0x%X: no annotated function" % addr)
    d = WORK / ("diff%d" % os.getpid())
    full = decomp.cl_args(unit, path, pch=d / "t.pch")
    c, err, _ = compile_args(full[:-2] + extra + full[-2:], d, path)
    shutil.rmtree(d, ignore_errors=True)
    if c is None:
        raise SystemExit(err)

    def code(obj):
        got, err = trial.function_code(obj, entry)
        if got is None:
            raise SystemExit(err)
        return trial.masked(got[0].rstrip(b"\x90\xcc"), got[1], got[2], b"")[0]
    right = code(c)
    left = (pe.Image(decomp.target_image()).read(addr, len(right)) if retail else
            code(coff.Coff((decomp.BUILD / "obj" / (unit + ".obj")).read_bytes())))
    la = ["%s %s" % (m, o) for _, m, o in decomp.disasm(left, addr)]
    lb = ["%s %s" % (m, o) for _, m, o in decomp.disasm(right, addr)]
    print("left: %s   right: %s" % ("retail" if retail else "the unit's flags", " ".join(extra)))
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, la, lb, autojunk=False).get_opcodes():
        if tag != "equal":
            for k in range(max(i2 - i1, j2 - j1)):
                print("  %-45s | %s" % (la[i1 + k] if i1 + k < i2 else "", lb[j1 + k] if j1 + k < j2 else ""))
            print("  ---")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--list", help="addresses to sweep, one per line (# comments)")
    ap.add_argument("--out", help="result folder (units.jsonl, functions.jsonl)")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--no-flags", action="store_true", help="skip the unit (flag) jobs")
    ap.add_argument("--no-pragmas", action="store_true", help="skip the function (pragma) jobs")
    ap.add_argument("--summary", metavar="DIR", help="merge and print a result folder")
    ap.add_argument("--gain", type=float, default=3.0, help="--summary: the gain listed (points)")
    ap.add_argument("--open", metavar="FILE", help="write the open functions' list to FILE")
    ap.add_argument("--diff", nargs="+", metavar="ARG",
                    help="ADDR FLAG...: the function against the unit compiled with extra flags (from Git Bash write "
                         "//Oa, or set MSYS_NO_PATHCONV=1)")
    ap.add_argument("--retail", action="store_true", help="--diff: retail's bytes on the left")
    a = ap.parse_args()
    if a.open:
        write_open(a.open)
    elif a.diff:
        flag_diff(int(a.diff[0], 16), ["/" + f.lstrip("/") for f in a.diff[1:]], a.retail)
    elif a.summary:
        summary(a)
    elif a.list and a.out:
        run(a)
    else:
        ap.error("give --list and --out, --summary DIR, --open FILE or --diff ADDR FLAG...")


if __name__ == "__main__":
    main()
