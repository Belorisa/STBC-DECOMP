"""What retail needed, and the evidenced candidates that could supply it: a read-only screen over the open functions.

    python tools/evidencefit.py 0x4201F0 [0x... ...]     # these functions, one block each
    python tools/evidencefit.py --all                     # every open function (DIFF and MATCH-PENDING)
    python tools/evidencefit.py --all --wall inline --min-score 60 [--fit-only] [--top N]
    python tools/evidencefit.py --all --brief [--summary]    # one line per function (its best candidate) / the table
    python tools/evidencefit.py --all --json build/evidencefit.json
    python tools/evidencefit.py --as-of <commit> 0x...  # a function as it stood at a commit (cards and source then)
    python tools/evidencefit.py --history 2026-11-20     # the history check (below)
    python tools/evidencefit.py --similar ...             # also matched look-alikes' calls (about a minute more)
    python tools/evidencefit.py --refresh ...             # re-record the inline survey first (compiles; slow)

The whole open set takes about 20 seconds from the caches (10 to load, 10 to screen); --similar adds about a minute.

Lanes keep ending with "retail needs one more inline site / symbol / local here, and nothing shows it existed".
This screen says, before a lane starts, which open functions have an evidenced answer to try and which have none.
It joins what earlier tools measured and changes nothing: no compile (unless --refresh), no source edit.

THE NEED (what retail measurably needed), each an alternative that would give retail's code on its own:
    sites    N more (or fewer) top-level inline sites after [k]: the divisor of the shares before k
    spend    N more (or fewer) budget units spent before site [k]: one more charged site there
    own      the function's own cost +a..+b tuples
    cost     an inline callee X must cost a..b (ours c): X's body
    share    the nested budget of the expanded site [p] X: sites at that level
    call     retail calls X out of line here and our source never names it (callset): the call itself
    budget   retail calls X out of line where ours expands it (or the reverse): a budget verdict, see the others
    text     a need written only as text: inlinewant's pair/contradict/unreachable lines, a card's reading, a
             MATCH-PENDING rule finding, the wall note (register, control-flow) -- unquantified
The quantified needs come from inlinewant's survey (build/inlinewant/survey.json and the other --walls --json files
there, `inlinewant: <need>` lines on the cards when the survey lacks the function), the call needs from
tools/callset.py's cache, the wall class from build/report.json (tools/walls.py).

THE CANDIDATES, each tagged by the kind of evidence that it existed:
  direct (tied to this function's own retail or sibling body):
    retail-call  retail calls X out of line in this function, our source doesn't name it (callset)
    nocall       retail's copy of a helper of this unit nothing calls, its referents held by this function's
                 retail body, our source doesn't name it (tools/nocall.py)
    animonly     the SDK's /Od NetImmerse (AnimOnly.exe) body paired with this function calls X (every inline is a
                 call at /Od), our source doesn't name it (build/sdkdebug/map.json, od.json)
    sibling      a sibling build's paired body calls X (DamageTool by its COFF names; the demo, ModelPropertyEditor,
                 the exporter and 1.0 by their pairs back to retail), our source doesn't name it (build/sibling-*.json)
    similar      (--similar) a matched function whose retail code looks alike calls X, a method of a class this one
                 touches, and our source doesn't name it (tools/similar.py): the same statement elsewhere
  pool (exists for a class the function is a member of or touches; not tied to this body):
    copy         a retail out-of-line copy: an annotated header inline, or a config/symbols.txt claim (absence
                 proves nothing: an inline every site expands leaves no copy)
    tree         a site of the inline in a matched function's recorded trace (build/c2trace, build/inlinewant)
    lineage      the Gamebryo 1.1.2 headers declare the method in the class (`inline` when the header has its body),
                 or AnimOnly holds its /Od copy (od.json)
    damagetool   DamageTool.exe's COFF symbols name Class::Method
    dtstatic     a file-local `static` function of the DamageTool object (COFF @comp.id run, tools/sibling.py
                 objects) that holds this function's DamageTool pair, else the one holding most of its class's
                 functions; `no retail address` flags a static paired to nothing in retail: expanded at every use
                 there (a helper ours may be missing), or the pairing missed it. A static inlined at every use in
                 DamageTool too left no symbol, so an object without statics proves nothing. Needs the DamageTool
                 executable (tools/sibling.py's path); without it the block says so.
    swig         a SWIG wrapper `Class_Method` exists (src/game/AppWrap.cpp); `scripts N`: N script files call it
  A pool candidate needs at least one of these; one our headers define and nothing else shows is not listed.
  `absent` marks a method the evidence names that no class of ours declares: a helper to add, not just to call.

FIT, per candidate against the function's quantified needs (the best over the alternatives):
    yes        the candidate's number satisfies a need: an inline (cost known) adds a top-level site for a
               `sites +N` need (one per use: the count of uses is not checked), a charged inline whose recorded
               cost lies in a `spend` window, a nocall helper for a negative `own` window (writing the call for the
               open code lowers the own cost), the very callee of a `call` need, an overload of a `cost` callee whose
               recorded cost lies in the window
    no         its number can't: a free inline (cost <= 40) for a spend need, a function with no inline body for a
               sites need, a candidate for a need that asks for fewer sites or units
    unchecked  the need is unquantified, or the candidate's cost is unknown (not in any recorded trace)
The cost data are the recorded inline traces (c2trace --all, inlinewant cases): the cost of a callee is what our
headers give it, which is the right number for a candidate taken as it is.

THE HISTORY CHECK (--history DATE): every function a card shows reaching MATCH since DATE whose source then calls a
name it didn't call when its lane started (the lane's base: the first `merge:` commit before the lane's tip) is
screened with the card and source of that base, and the tool says whether the new callee was among the candidates.
The other inputs are today's, so a hit resting only on `tree` or `copy` evidence counts only when the name already
existed in src/ at the base. Names that are macros, CRT calls or lower-case (locals, functors) are not counted.

The summary counts functions by their best candidate: `fit-direct` (a fitting direct candidate), `fit-pool` (a
fitting pool candidate only), `unchecked` (candidates, none fitting or refuted), `none` (no evidenced candidate),
by wall class. Reads: build/report.json, cards/, build/inlinewant/*.json, build/callset.json, build/c2trace/,
build/scan.pkl, build/sibling-*.json, build/sdkdebug/, build/names.pkl (tools/names.py), config/symbols.txt, the
retail image and AnimOnly.exe (call graphs only).
"""

import argparse
import bisect
import glob
import json
import pickle
import re
import subprocess
import sys
import time
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build"
FREE = 40   # c2inline.FREE: a callee of cost <= 40 is never charged
SIBLINGS = ("damagetool", "mpe", "demo", "exporter", "v10")
KEYWORDS = {"if", "for", "while", "switch", "return", "sizeof", "catch", "defined", "else", "do", "new", "delete",
            "case", "throw", "__asm", "operator", "static_cast", "reinterpret_cast", "const_cast", "dynamic_cast"}
# helpers no lane writes as a candidate: the CRT and the allocator, assert plumbing
NOISE = re.compile(r"^(?:_\w+|\?.*|operator (?:new|delete)(?:\[\])?|w?mem\w+|str\w+|w?cs\w+|sprintf|malloc|free|"
                   r"`.*'|NiAlloc|NiFree|__\w+|std::.*)$")
MACROS = {"NiIsKindOf", "NiIsExactKindOf", "NiDynamicCast", "NiSmartPointerCast", "TRUE", "FALSE"}
SITES_PER_CANDIDATE = 3   # a `sites +N` need one candidate can plausibly meet (one site per use)
STRENGTH = {"retail-call": 6, "nocall": 6, "animonly": 6, "sibling": 5, "similar": 3,
            "copy": 4, "tree": 3, "lineage": 3, "damagetool": 3, "dtstatic": 3, "swig": 2, "scripts": 1}
FIT_ORDER = {"yes": 0, "unchecked": 1, "no": 2}


# --- names ---------------------------------------------------------------------------------------------------------

def split_name(pretty):
    """(class, method) of `A<B::C>::D::M` at angle depth 0; (None, name) for a free function."""
    if not pretty:
        return None, pretty
    depth, cut = 0, -1
    i = 0
    while i < len(pretty) - 1:
        ch = pretty[i]
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        elif depth == 0 and pretty.startswith("::", i):
            cut = i
            i += 1
            if pretty.startswith("operator", i + 1):
                break   # `operator::` can't occur; an operator name ends the scope
        i += 1
    if cut < 0:
        return None, pretty
    return pretty[:cut], pretty[cut + 2:]


def base_class(cls):
    """The class without template arguments and without an enclosing scope's arguments: `NiTList<A *>` -> NiTList."""
    if not cls:
        return cls
    out, depth = [], 0
    for ch in cls:
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        elif depth == 0:
            out.append(ch)
    s = "".join(out).strip()
    return s.split("::")[-1] if s else s


def class_key(cls):
    """How classes are compared: a template instance by its full name (NiPointer<NiNode> is not NiPointer<NiAVObject>),
    any other class by its own name without the enclosing scope."""
    if cls and "<" in cls:
        return " ".join(cls.split())
    return base_class(cls)


def in_classes(cls, classes):
    """Whether a class is one of `classes` (class_key names), or a class nested in one of them
    (NiSkinController::BoneVertex for NiSkinController)."""
    if not cls:
        return False
    if class_key(cls) in classes:
        return True
    outer = cls.split("::")[0]
    return "<" not in outer and outer in classes


def method_key(method):
    """A method name as source spells a call to it: `~NiPointer<NiNode>` -> ~NiPointer."""
    return base_class(method or "")


def pretty_of(decorated):
    import callset
    if not decorated:
        return None
    try:
        return callset.pretty(decorated) or decorated
    except Exception:
        return decorated


# --- loading ---------------------------------------------------------------------------------------------------------

def load_json(path, default=None):
    try:
        return json.loads(Path(path).read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return default


class World:
    """Everything the screen reads, loaded once."""

    def __init__(self, similar=False, say=None):
        say = say or (lambda *_: None)
        t0 = time.time()
        self.timing = {}

        def tick(what):
            self.timing[what] = round(time.time() - t0 - sum(self.timing.values()), 2)
            say("  %-10s %.1fs" % (what, self.timing[what]))

        rep = load_json(BUILD / "report.json")
        if rep is None:
            sys.exit("build/report.json is missing: run `python tools/decomp.py build` first")
        self.rows = {int(r["addr"], 16): r for r in rep["functions"]}
        self.by_symbol = {}
        for a, r in self.rows.items():
            if r.get("symbol"):
                self.by_symbol.setdefault(r["symbol"], a)
        self.claims = {}
        for line in (ROOT / "config" / "symbols.txt").read_text(encoding="utf-8").splitlines():
            body = line.split("#")[0].split()
            if len(body) >= 2:
                try:
                    self.claims[body[0]] = int(body[1], 16)
                except ValueError:
                    pass
        self.claim_at = {a: d for d, a in self.claims.items()}
        tick("report")
        self.load_scan()
        tick("scan")
        self.load_traces()
        tick("traces")
        import callset
        try:
            self.callset = callset.load()
        except SystemExit:
            self.callset = {"functions": {}, "names": {}}
        tick("callset")
        self.load_surveys()
        tick("surveys")
        import names
        idx = names.load_index()
        src = idx["source"]
        self.bases = src["bases"]
        self.declared = {k: set(v) for k, v in src["declared"].items()}
        self.wrappers = idx["wrappers"][1]
        self.scripts = idx["scripts"]
        self.gamebryo = {}
        for cls, mem in idx["gamebryo"].items():
            self.gamebryo[cls] = {n: ("{" in st) for k, n, _, st in mem if k == "method"}
        tick("names")
        self.load_siblings()
        tick("siblings")
        self.load_dt_statics()
        tick("dtstatics")
        self.load_animonly()
        tick("animonly")
        self.load_nocall()
        tick("nocall")
        self.similar = None
        if similar:
            self.load_similar()
            tick("similar")

    # annotations: which addresses are header inlines, where each function's text is
    def load_scan(self):
        self.where = {}          # addr -> (path, annotation line 1-based)
        self.header_addrs = set()
        try:
            with open(BUILD / "scan.pkl", "rb") as f:
                _, data = pickle.load(f)
        except Exception:
            data = {}
        for (unit, path), (_, entries) in data.items():
            hdr = str(path).lower().endswith((".h", ".hpp", ".inl"))
            for e in entries:
                if e[0] != "FUNCTION":
                    continue
                self.where.setdefault(e[1], (path, e[3]))
                if hdr:
                    self.header_addrs.add(e[1])

    # inline sites with their costs, from every recorded trace
    def load_traces(self):
        self.sites = {}            # raw -> {"name", "costs": Counter, "matched": set(fn names), "open": set}
        self.fn_sites = {}         # function raw -> [site raws, top level and nested]
        self.parents = defaultdict(set)   # site raw -> the inlines whose expansions (anywhere) call it
        files = sorted(glob.glob(str(BUILD / "c2trace" / "*.trace.json"))) + \
            sorted(glob.glob(str(BUILD / "inlinewant" / "*.case.json")))
        for p in files:
            d = load_json(p)
            if not isinstance(d, dict):
                continue
            fns = d.get("functions") or ([d["fn"]] if isinstance(d.get("fn"), dict) else [])
            for fn in fns:
                raw = fn.get("raw")
                a = self.by_symbol.get(raw)
                row = self.rows.get(a) if a else None
                matched = row is not None and row["status"] == "MATCH" and not pending(row)
                seen = self.fn_sites.setdefault(raw, [])
                fresh = not seen
                stack = list(fn.get("sites") or ())
                while stack:
                    s = stack.pop()
                    if s.get("nested"):
                        stack.extend(s["nested"])
                        for k in s["nested"]:
                            if k.get("raw") and s.get("raw"):
                                self.parents[k["raw"]].add(s["raw"])
                    r = s.get("raw")
                    if not r:
                        continue
                    e = self.sites.setdefault(r, {"name": s.get("callee") or r, "costs": Counter(),
                                                  "matched": set(), "open": set(), "units": set()})
                    if matched:
                        e["units"].add(row.get("unit"))
                    if s.get("cost") is not None:
                        e["costs"][s["cost"]] += 1
                    (e["matched"] if matched else e["open"]).add(fn.get("name") or raw)
                    if fresh:
                        seen.append(r)

    def cost_of(self, raw):
        e = self.sites.get(raw)
        if not e or not e["costs"]:
            return None
        return e["costs"].most_common(1)[0][0]

    # inlinewant's survey: the quantified needs
    def load_surveys(self):
        self.survey = {}
        files = sorted(glob.glob(str(BUILD / "inlinewant" / "*.json")), key=lambda p: Path(p).stat().st_mtime)
        for p in files:
            if p.endswith(".case.json"):
                continue
            d = load_json(p)
            if not isinstance(d, list):
                continue
            date = time.strftime("%Y-%m-%d", time.localtime(Path(p).stat().st_mtime))
            for x in d:
                if isinstance(x, dict) and x.get("addr") and x.get("line"):
                    x = dict(x, source="%s (%s)" % (Path(p).name, date))
                    self.survey[int(x["addr"], 16)] = x   # the newest file wins

    def load_siblings(self):
        self.sib = {}
        for b in SIBLINGS:
            d = load_json(BUILD / ("sibling-%s.json" % b))
            if d:
                self.sib[b] = d
        rr = load_json(BUILD / "sibling-retail.json") or {}
        self.retail_calls = {int(a, 16): {int(t, 16): n for t, n in f.get("calls", {}).items()}
                             for a, f in rr.get("funcs", {}).items()}
        self.inverse = {}   # build -> {sibling addr: retail addr}
        for b, d in self.sib.items():
            self.inverse[b] = {v[0]: k for k, v in d.get("pairs", {}).items()}
        self.dt_names = set()   # (base class, method) DamageTool names
        for names in self.sib.get("damagetool", {}).get("symbols", {}).values():
            for n in names:
                c, m = split_name(pretty_of(n))
                if c:
                    self.dt_names.add((base_class(c), method_key(m)))

    def load_dt_statics(self):
        """DamageTool's objects (tools/sibling.py coff_objects) with their static functions and the classes of their
        code: self.dt_objects = [{"index", "static": [(name, dt addr)], "classes": Counter, "units": Counter}], or
        None with self.dt_note saying why (no executable, no symbol table)."""
        self.dt_objects, self.dt_note, self.dt_owner = None, None, None
        try:
            import sibling
            path = sibling.build_path("damagetool")
            img = sibling.pe.Image(Path(path).read_bytes())
        except (SystemExit, Exception) as e:
            self.dt_note = "DamageTool statics unavailable: %s" % (str(e).strip().splitlines() or ["no executable"])[0]
            return
        objs = sibling.coff_objects(img)
        if not objs:
            self.dt_note = "DamageTool statics unavailable: %s has no COFF symbol table" % path
            return
        symbols = sibling.coff_symbols(img)
        spans = sorted((a, a + max(n, 1), k) for k, o in enumerate(objs) for a, n in o["text"])
        keys = [a for a, _, _ in spans]

        def owner(addr):
            j = bisect.bisect_right(keys, addr) - 1
            return spans[j][2] if j >= 0 and addr < spans[j][1] else None

        self.dt_owner = owner
        inv = self.inverse.get("damagetool", {})
        self.dt_objects = []
        for k, o in enumerate(objs):
            self.dt_objects.append({"index": k, "static": o["static"], "classes": Counter(), "units": Counter()})
        for a, names in symbols.items():
            k = owner(a)
            if k is None:
                continue
            ra = inv.get("0x%X" % a)
            row = self.rows.get(int(ra, 16)) if ra else None
            if row and row.get("unit"):
                self.dt_objects[k]["units"][row["unit"]] += 1
            for n in names:
                if n.startswith("??_7"):
                    continue
                c, _ = split_name(pretty_of(n))
                if c:
                    self.dt_objects[k]["classes"][class_key(c)] += 1

    def dt_objects_of(self, addr, cls):
        """(objects, how): the DamageTool object holding this function's DamageTool pair, else the objects holding
        the most functions of its class."""
        if self.dt_objects is None:
            return [], self.dt_note
        pair = self.sib.get("damagetool", {}).get("pairs", {}).get("0x%X" % addr)
        if pair:
            k = self.dt_owner(int(pair[0], 16))
            if k is not None:
                return [self.dt_objects[k]], "holds its DamageTool pair %s" % pair[0]
        if not cls:
            return [], "no DamageTool pair, no class"
        best = max((o["classes"].get(cls, 0) for o in self.dt_objects), default=0)
        if not best:
            return [], "no DamageTool object holds a %s function" % cls
        return [o for o in self.dt_objects if o["classes"].get(cls, 0) == best], \
            "holds %d %s function%s" % (best, cls, "s" * (best > 1))

    def load_animonly(self):
        self.od_found = {}
        self.debug_pair = {}
        self.debug_name = {}
        self.debug_calls = {}
        self.debug_raw = {}
        self.debug_paired = set()
        self.debug_alike = defaultdict(list)   # debug address -> names whose /Od body od.json found there
        od =load_json(BUILD / "sdkdebug" / "od.json") or {}
        for n, addrs in od.get("found", {}).items():
            self.od_found[n] = addrs
            if len(addrs) <= 4:   # sdkdebug.debug_names' bound: more copies name nothing
                for a in addrs:
                    self.debug_alike[int(a, 16)].append(pretty_of(n))
                    self.debug_raw.setdefault(pretty_of(n), n)
        mp = load_json(BUILD / "sdkdebug" / "map.json") or {}
        for p in mp.get("pairs", []):
            self.debug_pair[int(p["retail"], 16)] = int(p["debug"], 16)
            if p.get("how", "").startswith("calls"):
                continue   # paired by a caller's call alone: too weak to name the callee
            self.debug_name[int(p["debug"], 16)] = p["name"]
            self.debug_paired.add(int(p["debug"], 16))
            if p.get("symbol"):
                self.debug_raw.setdefault(p["name"], p["symbol"])
        if not self.debug_pair:
            return
        try:
            import sdkdebug
            dbg = sdkdebug.load(None)
            self.debug_calls = {f: [t for _, t in calls] for f, calls in dbg.calls.items()}
        except (Exception, SystemExit):
            self.debug_calls = {}

    def load_nocall(self):
        """{caller addr: [(helper addr, helper name, status)]} where the caller's retail body holds the helper's
        referents and its source doesn't name it."""
        self.nocall = defaultdict(list)
        try:
            import nocall
            import decomp
            import io
            import contextlib
            rows = list(self.rows.values())
            img = decomp.pe.Image(decomp.target_image())
            with contextlib.redirect_stdout(io.StringIO()):
                refs = nocall.referenced(img)
                refs[nocall.entry_point(img)] += 1
                refs_of = nocall.RetailRefs(img, rows)
                cands = nocall.candidates(rows, nocall.annotated_sources(), refs, False, None, refs_of)
                refs_of.save()
        except (Exception, SystemExit) as e:
            print("nocall unavailable: %s" % e, file=sys.stderr)
            return
        for c in cands:
            for k in c.get("callers", ()):
                if k.get("holds") and not k.get("names_it"):
                    self.nocall[int(k["addr"], 16)].append((int(c["addr"], 16), c["name"], c.get("status")))

    def load_similar(self):
        import similar
        import openwork
        import decomp
        rows, claims = openwork.load()
        self.sim_img = decomp.pe.Image(decomp.target_image())
        self.sim_names = similar.all_names(rows, claims)
        self.sim_index = similar.load_index(self.sim_img, rows, self.sim_names)
        self.sim_rows, self.sim_claims = rows, claims
        self.similar = similar

    # names of retail addresses
    def name_at(self, addr):
        r = self.rows.get(addr)
        if r:
            return pretty_of(r.get("symbol")) if r.get("symbol") else r["name"], r.get("symbol")
        d = self.claim_at.get(addr)
        if d:
            return pretty_of(d), d
        return None, None


def pending(row):
    return row["status"] == "MATCH" and any(x.get("tier") == "match" for x in row.get("rules", ()))


def is_open(row):
    import cards
    return cards.comparable(row)   # the tools' one definition of open work (cards.open_kind)


def wall_of(row):
    if pending(row):
        return "pending"
    return row.get("wall") or "unknown"


# --- source ------------------------------------------------------------------------------------------------------------

_texts = {}


def file_text(path, commit=None):
    key = (str(path), commit)
    if key not in _texts:
        if commit:
            rel = Path(path).resolve().relative_to(ROOT).as_posix()
            try:
                _texts[key] = subprocess.run(["git", "-C", str(ROOT), "show", "%s:%s" % (commit, rel)],
                                             capture_output=True, check=True).stdout.decode("utf-8", "replace")
            except subprocess.CalledProcessError:
                _texts[key] = ""
        else:
            try:
                _texts[key] = Path(path).read_text(encoding="utf-8", errors="replace")
            except OSError:
                _texts[key] = ""
    return _texts[key]


def function_text(w, addr, commit=None):
    """The function's annotation block and body, from the working tree or a commit; "" when not found."""
    import funcsource
    loc = w.where.get(addr)
    if not loc:
        return ""
    text = file_text(loc[0], commit)
    lines = text.splitlines(keepends=True)
    import funcsource
    pat = funcsource.function_annotation(addr)
    ann = next((i for i, l in enumerate(lines) if pat.search(l)), None)
    if ann is None:
        return ""
    try:
        s, e = funcsource.function_span(lines, ann)
    except SystemExit:
        return ""
    return "".join(lines[s:e])


def called_names(text):
    """Every identifier the text calls (`Name(`, `obj->Name(`, `~Name(`), and operators written as calls."""
    code = re.sub(r"//[^\n]*", "", text)
    code = re.sub(r"/\*.*?\*/", "", code, flags=re.S)
    code = re.sub(r'"(?:\\.|[^"\\])*"', '""', code)
    out = set(m.group(1) for m in re.finditer(r"(~?[A-Za-z_]\w*)\s*(?:<[^<>;(){}]*>\s*)?\(", code))
    return out - KEYWORDS


# --- the need ------------------------------------------------------------------------------------------------------

class Need:
    def __init__(self, kind, text, lo=None, hi=None, at=None, callee=None, source=""):
        self.kind, self.text, self.lo, self.hi, self.at, self.callee, self.source = \
            kind, text, lo, hi, at, callee, source

    def as_dict(self):
        return {k: getattr(self, k) for k in ("kind", "text", "lo", "hi", "at", "callee", "source")}


N = r"([+-]?\d+)"
CARD_FORMS = [
    (re.compile(r"(\d+)(?:\.\.(\d+))? more top-level sites? after \[(\d+)\]"), "sites", 1),
    (re.compile(r"(\d+)(?:\.\.(\d+))? fewer free top-level sites? before \[(\d+)\]"), "sites", -1),
    (re.compile(r"needs (\d+)(?:\.\.(\d+))? more units spent before site \[?(\d+)\]?"), "spend", 1),
    (re.compile(r"needs (\d+)(?:\.\.(\d+))? fewer units spent before site \[?(\d+)\]?"), "spend", -1),
    (re.compile(r"own cost %s(?:\.\.%s)? tuples" % (N, N)), "own", 1),
]
COST_FORM = re.compile(r"callee (.+?) must cost (?:(\d+)\.\.(\d+)|at least (\d+)|at most (\d+)|(\d+)) \(ours (\d+)\)")
SHARE_FORM = re.compile(r"share of \[([\d.]+)\] (.+?) must be (?:(\d+)\.\.(\d+)|at least (\d+)|at most (\d+)|(\d+)) "
                        r"\(ours (\d+)\)")


def needs_from_line(line, source):
    """Needs parsed from an inlinewant need line (a card's `inlinewant: <need>` or a survey line)."""
    out = []
    if line.startswith("no single quantity") or "contradict" in line or "no budget change" in line or \
            "replay doesn't" in line:
        return [Need("text", line, source=source)]
    if "agree with retail" in line:
        return [Need("text", line, source=source)]
    for part in line.split("; or "):
        hit = False
        for rx, kind, sign in CARD_FORMS:
            m = rx.search(part)
            if not m:
                continue
            hit = True
            if kind == "own":
                lo = int(m.group(1))
                hi = int(m.group(2)) if m.group(2) else lo
                out.append(Need("own", part.strip(), lo, hi, source=source))
            else:
                lo = int(m.group(1))
                hi = int(m.group(2)) if m.group(2) else lo
                at = int(m.group(3))
                if kind == "spend":
                    at -= 1   # "before site [k]" is the survey's spend@(k-1)
                lo, hi = (lo, hi) if sign > 0 else (-hi, -lo)
                out.append(Need(kind, part.strip(), lo, hi, at, source=source))
            break
        if hit:
            continue
        m = COST_FORM.search(part)
        if m:
            ours = int(m.group(7))
            if m.group(2):
                lo, hi = int(m.group(2)), int(m.group(3))
            elif m.group(4):
                lo, hi = int(m.group(4)), 10 ** 6
            elif m.group(5):
                lo, hi = 0, int(m.group(5))
            else:
                lo = hi = int(m.group(6))
            n = Need("cost", part.strip(), lo, hi, callee=m.group(1), source=source)
            n.ours = ours
            out.append(n)
            continue
        m = SHARE_FORM.search(part)
        if m:
            out.append(Need("share", part.strip(), at=m.group(1), callee=m.group(2), source=source))
            continue
        if part.strip():
            out.append(Need("text", part.strip(), source=source))
    return out


def needs_from_survey(x, w):
    """Needs of one survey record: its single windows, structured (the line text for each)."""
    src = "inlinewant %s" % x.get("source", "")
    if x.get("status") in ("pair", "none", "unreproduced", "agree", "error") or not x.get("single"):
        return [Need("text", x["line"], source=src)]
    texts = {k: t for _, k, t in x.get("cands", [])}
    out = []
    for key, windows in x["single"]:
        for lo, hi in windows[:1]:
            text = texts.get(key) or "%s %+d..%+d" % (key, lo, hi)
            if key == "own":
                out.append(Need("own", text, lo, hi, source=src))
            elif key.startswith("sites@"):
                out.append(Need("sites", text, lo, hi, int(key[6:]), source=src))
            elif key.startswith("spend@"):
                out.append(Need("spend", text, lo, hi, int(key[6:]), source=src))
            elif key.startswith("cost:"):
                raw = key[5:]
                ours = w.cost_of(raw)
                n = Need("cost", text, (ours or 0) + lo, (ours or 0) + hi, callee=pretty_of(raw), source=src)
                n.raw, n.ours = raw, ours
                out.append(n)
            elif key.startswith("share:"):
                out.append(Need("share", text, lo, hi, key[6:], source=src))
    return out or [Need("text", x["line"], source=src)]


def card_entries(addr, commit=None):
    p = ROOT / "cards" / ("0x%X.jsonl" % addr)
    if commit:
        try:
            raw = subprocess.run(["git", "-C", str(ROOT), "show", "%s:cards/0x%X.jsonl" % (commit, addr)],
                                 capture_output=True, check=True).stdout.decode("utf-8", "replace")
        except subprocess.CalledProcessError:
            return []
    else:
        try:
            raw = p.read_text(encoding="utf-8")
        except OSError:
            return []
    out = []
    for line in raw.splitlines():
        try:
            out.append(json.loads(line))
        except ValueError:
            pass
    return out


def needs_of(w, addr, row, cards, commit=None):
    out = []
    survey = None if commit else w.survey.get(addr)
    if survey:
        out += needs_from_survey(survey, w)
    else:
        for e in reversed(cards):
            m = re.search(r"inlinewant: (.*)", e.get("how") or "")
            if m:
                out += needs_from_line(m.group(1).strip(), "card %s" % e.get("date", ""))
                break
    f = None if commit else w.callset["functions"].get("0x%X" % addr)
    if f:
        names = w.callset["names"]
        for side, kind in (("only_retail", "retail"), ("only_ours", "ours")):
            for t, n in (f.get(side) or {}).items():
                label = names.get(t, [None])[0] if t in names else None
                if t.startswith("?"):
                    label = pretty_of(t[1:]) or t[1:]
                out.append(Need("callset", "%s calls %s out of line (%d)" % (
                    "retail" if kind == "retail" else "ours", label or "%s (no identity)" % t, n),
                    callee=label, at=t, source="callset", lo=n if kind == "retail" else -n))
    if pending(row):
        for r in row.get("rules", ()):
            if r.get("tier") == "match":
                out.append(Need("text", "%s: %s" % (r["rule"], r["text"]), source="rules"))
    elif row.get("wall") and row.get("wall") != "inline":
        out.append(Need("text", "%s: %s" % (row["wall"], row.get("wall_note") or ""), source="walls"))
    return out


# --- candidates ----------------------------------------------------------------------------------------------------

class Cand:
    def __init__(self, name, tier, raw=None):
        self.name, self.tier, self.raw = name, tier, raw
        self.evidence = []      # [(kind, pointer)]
        self.cost = None
        self.inline = None      # True: has an inline body (recorded in a trace or a header copy); None: unknown
        self.absent = False
        self.fit, self.why = "unchecked", ""
        self.ours_calls = False

    def add(self, kind, pointer):
        if all(k != kind or p != pointer for k, p in self.evidence):
            self.evidence.append((kind, pointer))

    def strength(self):
        return sum(STRENGTH.get(k, 1) for k in {k for k, _ in self.evidence})

    def as_dict(self):
        return {"name": self.name, "tier": self.tier, "raw": self.raw, "cost": self.cost, "inline": self.inline,
                "absent": self.absent, "fit": self.fit, "why": self.why, "ours_calls": self.ours_calls,
                "evidence": [{"kind": k, "pointer": p} for k, p in self.evidence]}


def special(name):
    """A constructor, destructor or operator: written as a declaration or an expression, not as a call."""
    c, m = split_name(name)
    mk = method_key(m)
    return bool(mk) and (mk.startswith("~") or mk.startswith("operator") or (c is not None and mk == base_class(c)))


def ancestors(w, cls):
    out, todo = [], [cls]
    while todo:
        c = todo.pop()
        if c in out or c is None:
            continue
        out.append(c)
        todo.extend(base_class(b) for b in w.bases.get(c, ()))
    return out


def touched_classes(w, addr, row):
    """{base class: how} of the classes the function's calls (retail's and ours) and inline sites name."""
    out = {}
    for t in w.retail_calls.get(addr, {}):
        n, _ = w.name_at(t)
        c, _ = split_name(n)
        if c:
            out.setdefault(class_key(c), "retail calls")
    for r in w.fn_sites.get(row.get("symbol"), ()):
        c, _ = split_name(w.sites[r]["name"])
        if c:
            out.setdefault(class_key(c), "inline site")
    return out


def direct_candidates(w, addr, row, ours, classes, commit=None):
    """Candidates tied to this function's own bodies (retail's, AnimOnly's, the siblings')."""
    out = {}

    def cand(name, raw=None):
        key = name
        if key not in out:
            out[key] = Cand(name, "direct", raw)
        return out[key]

    f = {} if commit else (w.callset["functions"].get("0x%X" % addr) or {})
    ours_targets = set(f.get("ours") or ())
    ours_sites = set(w.fn_sites.get(row.get("symbol"), ())) if not commit else set()
    only_retail = set(f.get("only_retail") or ())

    def unnamed_by_ours(name, raw=None, target=None):
        """True when nothing of ours has the callee: the source doesn't name it, our compiled code doesn't call it,
        our trace has no site of it."""
        c, m = split_name(name)
        mk = method_key(m)
        if not mk or mk in ours or NOISE.match(mk) or NOISE.match(name):
            return False
        if c and mk == base_class(c) and not commit:
            return False   # a constructor: our source declares the object rather than naming the call
        if raw and raw in ours_sites:
            return False   # ours has the inline already (nested in another copy): a budget verdict, not a call
        if raw and w.parents.get(raw, set()) & ours_sites:
            return False   # inside an inline ours has here (expanded elsewhere, kept out of line here): a budget
            # verdict one level up, not a missing call
        if target is not None and ("0x%X" % target) in ours_targets and ("0x%X" % target) not in only_retail:
            return False
        return True

    # retail calls this function's source never names
    if not commit:
        for t, n in (f.get("only_retail") or {}).items():
            nm = w.callset["names"].get(t)
            if not nm:
                continue
            raw = nm[2] if len(nm) > 2 else None
            name = pretty_of(raw) if raw else nm[0]
            if unnamed_by_ours(name, raw, int(t, 16)):
                ours_n = (f.get("ours") or {}).get(t, 0)
                c = cand(name, raw)
                c.ours_calls = bool(ours_n)
                c.add("retail-call", "retail calls %s at %s out of line %s" % (
                    name, t, "%d more times than ours (%d): an extra statement or a budget verdict" % (n, ours_n)
                    if ours_n else "(%d), ours never calls it" % n))
    else:
        for t, n in w.retail_calls.get(addr, {}).items():
            name, raw = w.name_at(t)
            if name and unnamed_by_ours(name, raw, t):
                cand(name, raw).add("retail-call", "retail calls %s at 0x%X (%d), the source then didn't name it" % (
                    name, t, n))
    for h, name, st in w.nocall.get(addr, ()):
        nm, raw = w.name_at(h)
        nm = nm or name
        if unnamed_by_ours(nm, raw, h):
            cand(nm, raw).add("nocall", "retail copy 0x%X nothing calls (%s), its referents in this body" % (h, st))
    d = w.debug_pair.get(addr)
    if d is not None:
        for t in dict.fromkeys(w.debug_calls.get(d, ())):
            if t in w.debug_paired:
                names = [w.debug_name[t]]
            else:
                # an /Od body alike (od.json) names a callee only of a class this function touches: a two-line
                # accessor's /Od body is the same in many classes
                names = [n for n in w.debug_alike.get(t, ()) if in_classes(split_name(n)[0], classes)]
            for nm in names:
                if unnamed_by_ours(nm, debug_raw(w, nm)):
                    cand(nm).add("animonly", "AnimOnly 0x%X (debug body of this function) calls %s at 0x%X%s" % (
                        d, nm, t, "" if t in w.debug_paired else " (its /Od body is ours, od.json)"))
    for b, data in w.sib.items():
        pair = data.get("pairs", {}).get("0x%X" % addr)
        if not pair:
            continue
        body = data.get("sibling", {}).get(pair[0], {})
        for t in body.get("calls", {}):
            ra = w.inverse[b].get(t)
            ra = int(ra, 16) if ra else None
            nm = raw = None
            if ra is not None:
                nm, raw = w.name_at(ra)
            if not nm and b == "damagetool":
                names = data.get("symbols", {}).get(t) or []
                nm = pretty_of(names[0]) if names else None
            if ra is not None and ra in w.retail_calls.get(addr, {}) and ("0x%X" % ra) not in only_retail:
                continue   # retail calls it here too, and so does ours
            if nm and unnamed_by_ours(nm, raw, ra):
                cand(nm).add("sibling", "%s %s (paired body) calls %s at %s" % (b, pair[0], nm, t))
    if w.similar is not None and not commit:
        try:
            size = w.similar.body_size(w.sim_img, addr, w.sim_rows, w.sim_claims)
            hits = w.similar.query(w.sim_index, w.sim_img, addr, size, w.sim_names, 3)
        except Exception:
            hits = []
        for sim, e in hits:
            if sim < 0.6:
                continue
            a2, n2, _ = e["rows"][0]
            text = function_text(w, a2)
            for r in w.fn_sites.get((w.rows.get(a2) or {}).get("symbol"), ()):
                nm = w.sites[r]["name"]
                c, m = split_name(nm)
                if c and in_classes(c, classes) and method_key(m) in called_names(text) and unnamed_by_ours(nm, r):
                    cand(nm, r).add("similar", "%s (0x%X, %.2f alike, matched) calls it" % (n2, a2, sim))
    for c in out.values():
        if c.raw:
            c.cost = w.cost_of(c.raw)
            c.inline = True if c.cost is not None else None
    return list(out.values())


def debug_raw(w, name):
    """The decorated name of an AnimOnly callee named by od.json or the map (None when not known)."""
    return w.debug_raw.get(name)


def pool_candidates(w, addr, row, ours, classes):
    """Inline members of the classes, each with the evidence that it existed; and methods the evidence names that
    no class of ours declares."""
    out = {}
    want = set(classes)
    unit = row.get("unit") or ""
    module = unit.split("/")[0]
    for raw, e in w.sites.items():
        c, m = split_name(e["name"])
        if NOISE.match(method_key(m) or "") or NOISE.match(e["name"] or ""):
            continue
        if c is None:
            # a free inline: evidenced for this function when a matched function of its unit (or, for a NetImmerse
            # helper, of its module) has a site of it
            units = {u for u in e["units"] if u}
            if not (unit in units or (module == "netimmerse" and (m or "").startswith("Ni") and
                                      any(u.startswith("netimmerse/") for u in units))):
                continue
        elif not in_classes(c, want):
            continue
        cd = Cand(e["name"], "pool", raw)
        cd.cost = w.cost_of(raw)
        cd.inline = True
        a = w.by_symbol.get(raw)
        if a is not None and (a in w.header_addrs or w.rows[a]["status"] == "MATCH"):
            cd.add("copy", "retail copy 0x%X (annotated, %s)" % (a, w.rows[a]["status"]))
        elif raw in w.claims:
            cd.add("copy", "retail copy 0x%X (symbols.txt)" % w.claims[raw])
        others = e["matched"] - {row.get("name")}
        if others:
            ex = sorted(others)[0]
            cd.add("tree", "a site in %d matched function%s (%s)" % (len(others), "s" * (len(others) > 1), ex))
        if c:
            add_name_evidence(w, cd, base_class(c), method_key(m))
        if raw in w.od_found:
            cd.add("lineage", "AnimOnly /Od copy at %s" % w.od_found[raw][0])
        if not cd.evidence:
            continue
        cd.ours_calls = method_key(m) in ours
        key = (class_key(c), method_key(m), cd.cost)
        if key not in out or cd.strength() > out[key].strength():
            out[key] = cd
    # methods the evidence names that our class doesn't declare
    for c in want:
        if "<" in c:
            continue
        decl = set()
        for a in ancestors(w, c):
            decl |= w.declared.get(a, set())
        missing = {}
        for (dc, dm) in w.dt_names:
            if dc == c and dm not in decl and not dm.startswith("~") and dm != c and not NOISE.match(dm):
                missing.setdefault(dm, []).append(("damagetool", "DamageTool.exe names %s::%s" % (c, dm)))
        for gm, inl in w.gamebryo.get(c, {}).items():
            if gm not in decl and gm != c and not gm.startswith("~") and not gm.startswith("operator"):
                missing.setdefault(gm, []).append(("lineage", "Gamebryo 1.1.2 declares %s::%s%s" % (
                    c, gm, " (inline body)" if inl else "")))
        for wn in w.wrappers:
            if wn.startswith(c + "_"):
                wm = wn[len(c) + 1:]
                if wm and wm not in decl and re.match(r"(?:Get|Is|Set|Has|Num)", wm):
                    missing.setdefault(wm, []).append(("swig", "SWIG wrapper %s" % wn))
        have = {k[1] for k in out if k[0] == c}
        for mname, evs in missing.items():
            if mname in have:
                continue   # our headers define it after all (an inline the traces saw)
            cd = Cand("%s::%s" % (c, mname), "pool")
            cd.absent = True
            for k, p in evs:
                cd.add(k, p)
            gb = w.gamebryo.get(c, {}).get(mname)
            cd.inline = True if gb else None
            out[(c, mname, "absent")] = cd
    return list(out.values())


def dt_static_candidates(w, addr, row, ours, cls):
    """The static functions of DamageTool's object for this function (World.dt_objects_of), and a one-line note of
    which object that is."""
    objs, how = w.dt_objects_of(addr, cls)
    if not objs:
        return [], how
    out, notes = [], []
    inv = w.inverse.get("damagetool", {})
    for o in objs:
        units = ", ".join("%s (%d)" % kv for kv in o["units"].most_common(3)) or "no paired unit"
        notes.append("object %d (%s): %d static%s" % (o["index"], units, len(o["static"]),
                                                     "" if len(o["static"]) == 1 else "s"))
        for raw, da in o["static"]:
            name = pretty_of(raw) or raw
            ra = inv.get("0x%X" % da)
            if ra and int(ra, 16) == addr:
                continue   # the function itself
            cd = Cand(name, "pool", raw)
            mk = method_key(split_name(name)[1])
            cd.ours_calls = mk in ours
            if ra:
                ours_name, _ = w.name_at(int(ra, 16))
                cd.add("dtstatic", "static in DamageTool object %d at 0x%X, retail %s%s" % (
                    o["index"], da, ra, " (%s)" % ours_name if ours_name else ""))
            else:
                cd.absent = not cd.ours_calls
                cd.add("dtstatic", "static in DamageTool object %d at 0x%X, no retail address: expanded at every "
                                   "use in retail, or unpaired" % (o["index"], da))
            out.append(cd)
    return out, "%s (the object that %s)" % ("; ".join(notes), how)


def add_name_evidence(w, cd, cls, mk):
    if (cls, mk) in w.dt_names:
        cd.add("damagetool", "DamageTool.exe names %s::%s" % (cls, mk))
    gb = w.gamebryo.get(cls)
    if gb and mk in gb:
        cd.add("lineage", "Gamebryo 1.1.2 declares %s::%s%s" % (cls, mk, " (inline body)" if gb[mk] else ""))
    if "%s_%s" % (cls, mk) in w.wrappers:
        n = w.scripts.get(mk, 0)
        cd.add("swig", "SWIG wrapper %s_%s%s" % (cls, mk, ", scripts %d" % n if n else ""))


# --- fit -------------------------------------------------------------------------------------------------------------

def fit_one(c, n):
    """(fit, why) of one candidate against one need."""
    if n.kind == "callset":
        if n.lo and n.lo > 0 and n.callee and split_name(n.callee)[1] and \
                method_key(split_name(n.callee)[1]) == method_key(split_name(c.name)[1]) and \
                any(k == "retail-call" for k, _ in c.evidence):
            if c.ours_calls:
                return "unchecked", "ours calls it too, retail more often: the extra call's statement is unknown"
            return "yes", "it is the call retail makes here"
        return None
    if n.kind == "sites":
        if n.lo is None:
            return None
        if n.hi is not None and n.hi < 0:
            return "no", "the need is %d fewer sites" % -n.hi
        if c.inline is True and n.lo > SITES_PER_CANDIDATE:
            return "unchecked", "needs %s more sites: more uses than one candidate is likely to have" % rng(n.lo, n.hi)
        if c.inline is True:
            cost = "free, cost %d" % c.cost if c.cost is not None and c.cost <= FREE else \
                ("charged, cost %d: re-check the sites after [%d]" % (c.cost, n.at) if c.cost is not None
                 else "inline")
            return "yes", "+1 top-level site per use after [%d] (%s; needs %s)" % (n.at, cost, rng(n.lo, n.hi))
        if c.inline is False:
            return "no", "no inline body"
        return "unchecked", "inline body unknown"
    if n.kind == "spend":
        if n.hi is not None and n.hi < 0:
            return "no", "the need is %s fewer units spent" % rng(-n.hi, -n.lo)
        if c.cost is None:
            return "unchecked", "cost unknown"
        if c.cost <= FREE:
            return "no", "free (cost %d) spends nothing" % c.cost
        if n.lo <= c.cost <= n.hi:
            return "yes", "cost %d lies in %s units before [%d]" % (c.cost, rng(n.lo, n.hi), n.at + 1)
        return "no", "cost %d outside %s" % (c.cost, rng(n.lo, n.hi))
    if n.kind == "own":
        if any(k == "nocall" for k, _ in c.evidence):
            if n.hi is not None and n.hi < 0:
                return "yes", "calling the helper for the open code lowers own cost (need %s)" % rng(n.lo, n.hi)
            return "no", "a call for open code lowers own cost; the need is %s" % rng(n.lo, n.hi)
        return "unchecked", "own cost %s: the statement's tuples are not measured" % rng(n.lo, n.hi)
    if n.kind == "cost":
        cc, cm = split_name(c.name)
        nc, nm = split_name(n.callee or "")
        if cc and nc and base_class(cc) == base_class(nc) and method_key(cm) == method_key(nm):
            if c.raw and getattr(n, "raw", None) and c.raw != n.raw and c.cost is not None:
                if n.lo <= c.cost <= n.hi:
                    return "yes", "an overload costing %d lies in %s" % (c.cost, rng(n.lo, n.hi))
                return "no", "an overload costing %d, outside %s" % (c.cost, rng(n.lo, n.hi))
            return "unchecked", "the callee's own body: compare it against this evidence"
        return None
    if n.kind == "share":
        return "unchecked", "a site at [%s]'s level: the nested share is not replayed" % n.at
    return None


def rng(lo, hi):
    if lo is None:
        return "?"
    if hi is None or hi == lo:
        return "%d" % lo
    if hi >= 10 ** 6:
        return "at least %d" % lo
    return "%d..%d" % (lo, hi)


def fit(c, needs):
    best = None
    for n in needs:
        r = fit_one(c, n)
        if r is None:
            continue
        if best is None or FIT_ORDER[r[0]] < FIT_ORDER[best[0]]:
            best = r
    c.fit, c.why = best if best else ("unchecked", "no quantified need")


# --- one function --------------------------------------------------------------------------------------------------

def analyse(w, addr, commit=None, limit=8):
    row = w.rows.get(addr)
    if row is None:
        return {"addr": "0x%X" % addr, "error": "not annotated in build/report.json"}
    cards = card_entries(addr, commit)
    text = function_text(w, addr, commit)
    ours = called_names(text)
    needs = needs_of(w, addr, row, cards, commit)
    if commit:
        sc = [e for e in cards if e.get("kind") == "score"]
        score = sc[-1]["to"] if sc else row.get("score")
        tries = [e for e in cards if e.get("wall")]
        wall = tries[-1]["wall"] if tries else (row.get("wall") or "unknown")
        if not any(n.source != "rules" for n in needs):
            for e in reversed(cards):
                if e.get("kind") == "try" and e.get("how"):
                    needs.append(Need("text", e["how"][:200], source="card %s" % e.get("date", "")))
                    break
    else:
        score, wall = row.get("score"), wall_of(row)
    cls = base_class(split_name(row["name"])[0]) if "::" in (row.get("name") or "") else \
        base_class(split_name(pretty_of(row.get("symbol")) or "")[0])
    own = ancestors(w, cls) if cls else []
    touched = touched_classes(w, addr, row)
    if commit:
        for t in w.retail_calls.get(addr, {}):
            n, _ = w.name_at(t)
            c, _ = split_name(n)
            if c:
                touched.setdefault(class_key(c), "retail calls")
    for tok in set(re.findall(r"\b[A-Z]\w+", re.sub(r"//[^\n]*", "", text))):
        if tok in w.declared or tok in w.gamebryo:
            touched.setdefault(tok, "named in the source")
    classes = list(dict.fromkeys(own + sorted(touched)))
    direct = direct_candidates(w, addr, row, ours, set(classes), commit)
    quantified = [n for n in needs if n.kind in ("sites", "spend", "own", "cost", "share")]
    pool = []
    if quantified or pending(row) or commit:
        pool = pool_candidates(w, addr, row, ours, classes)
    statics, dt_note = dt_static_candidates(w, addr, row, ours, cls)
    seen = {c.name for c in direct}
    cands = direct + [c for c in pool if c.name not in seen]
    seen = {c.name for c in cands}
    cands += [c for c in statics if c.name not in seen]
    for c in cands:
        fit(c, needs)
        c.own_class = base_class(split_name(c.name)[0]) in own
    # ranked: fit, direct before pool, ordinary members before constructors, destructors and operators, the
    # function's own class first, then an accessor it already calls at another use (docs/levers/inline.md, "A
    # class's own accessor or setter at every use adds one site per use"), free sites, the strength of the evidence
    cands.sort(key=lambda c: (FIT_ORDER[c.fit], c.tier != "direct", special(c.name), not c.own_class,
                              not c.ours_calls, not (c.cost is not None and c.cost <= FREE), -c.strength(), c.absent,
                              c.name))
    cands = [c for c in cands if c.fit != "no"] + [c for c in cands if c.fit == "no"]
    fitting = [c for c in cands if c.fit == "yes"]
    if any(c.tier == "direct" for c in fitting):
        verdict = "fit-direct"
    elif fitting:
        verdict = "fit-pool"
    elif any(c.fit == "unchecked" for c in cands):
        verdict = "unchecked"
    else:
        verdict = "none"
    return {"addr": "0x%X" % addr, "name": row["name"], "unit": row.get("unit"), "score": score, "wall": wall,
            "status": "MATCH-PENDING" if pending(row) else row["status"], "classes": classes,
            "needs": [n.as_dict() for n in needs], "verdict": verdict, "count": len(cands), "dtstatic": dt_note,
            "candidates": [c.as_dict() for c in cands[:limit]],
            "all": [c.as_dict() for c in cands] if commit else [],
            "refuted": sum(1 for c in cands if c.fit == "no")}


def need_line(r):
    q = [n for n in r["needs"] if n["kind"] in ("sites", "spend", "own", "cost", "share")]
    if q:
        return "; or ".join(n["text"] for n in q[:3]) + "  [%s]" % q[0]["source"]
    calls = [n for n in r["needs"] if n["kind"] == "callset"]
    texts = [n for n in r["needs"] if n["kind"] == "text"]
    parts = [n["text"] for n in texts[:1]] + [n["text"] for n in calls[:3]]
    return "; ".join(parts)[:300] if parts else "(no need recorded)"


def print_block(r, out=sys.stdout):
    if "error" in r:
        print("%s  error: %s" % (r["addr"], r["error"]), file=out)
        return
    print("%s  %s  %s  %s  [%s]" % (r["addr"], r["name"], r["score"], r["wall"], r["verdict"]), file=out)
    print("  need: %s" % need_line(r), file=out)
    if r.get("dtstatic"):
        print("  damagetool: %s" % r["dtstatic"], file=out)
    if not r["candidates"]:
        print("  no evidenced candidate", file=out)
    for c in r["candidates"]:
        tag = "%s%s" % (c["tier"], ", absent" if c["absent"] else "")
        cost = "" if c["cost"] is None else " cost %d" % c["cost"]
        print("  - %-9s %-46s (%s%s%s)" % (c["fit"], c["name"][:46], tag, cost,
                                           ", ours calls it" if c["ours_calls"] else ""), file=out)
        print("      %s" % "; ".join("%s: %s" % (e["kind"], e["pointer"]) for e in c["evidence"][:3]), file=out)
        if c["why"]:
            print("      fit: %s" % c["why"], file=out)
    if r["count"] > len(r["candidates"]):
        print("  (%d more candidates; %d refuted by fit)" % (r["count"] - len(r["candidates"]), r["refuted"]),
              file=out)
    print(file=out)


def print_brief(r, out=sys.stdout):
    if "error" in r:
        print("%s  error: %s" % (r["addr"], r["error"]), file=out)
        return
    c = r["candidates"][0] if r["candidates"] else None
    best = "no evidenced candidate" if c is None else "%s %s (%s: %s)%s" % (
        c["fit"], c["name"], c["tier"], ",".join(dict.fromkeys(e["kind"] for e in c["evidence"])),
        "" if c["cost"] is None else " cost %d" % c["cost"])
    print("%s  %-44s %5s  %-12s %-10s %s" % (r["addr"], r["name"][:44], r["score"], r["wall"], r["verdict"], best),
          file=out)


def summary(results, out=sys.stdout):
    verdicts = ("fit-direct", "fit-pool", "unchecked", "none")
    by = defaultdict(Counter)
    for r in results:
        if "error" not in r:
            by[r["wall"]][r["verdict"]] += 1
    print("%-14s %6s %10s %8s %9s %5s" % ("wall", "total", *verdicts), file=out)
    tot = Counter()
    for wall in sorted(by, key=lambda k: -sum(by[k].values())):
        c = by[wall]
        tot.update(c)
        print("%-14s %6d %10d %8d %9d %5d" % (wall, sum(c.values()), *(c[v] for v in verdicts)), file=out)
    print("%-14s %6d %10d %8d %9d %5d" % ("all", sum(tot.values()), *(tot[v] for v in verdicts)), file=out)


def open_addrs(w):
    return sorted(a for a, r in w.rows.items() if is_open(r))


# --- the history check ---------------------------------------------------------------------------------------------

def git(*args):
    return subprocess.run(["git", "-C", str(ROOT), *args], capture_output=True, text=True, encoding="utf-8",
                          errors="replace").stdout


def lane_base(tip):
    """The main commit a lane tip was rebased on: the first `merge:` commit before it."""
    for line in git("log", "--format=%H %s", "-200", tip + "^").splitlines():
        h, _, subj = line.partition(" ")
        if subj.startswith("merge:"):
            return h
    return None


_existed = {}


def existed(commit, name):
    """Whether src/ at the commit spells `name` as a whole word anywhere."""
    key = (commit, name)
    if key not in _existed:
        _existed[key] = subprocess.run(["git", "-C", str(ROOT), "grep", "-q", "-w", "-F", name, commit, "--", "src"],
                                       capture_output=True).returncode == 0
    return _existed[key]


def matches_since(since):
    """[(addr, lane tip, date, lane)] of the card score entries that reached MATCH from a lower score since `since`."""
    out = []
    for p in sorted((ROOT / "cards").glob("0x*.jsonl")):
        for line in p.read_text(encoding="utf-8").splitlines():
            try:
                e = json.loads(line)
            except ValueError:
                continue
            if e.get("kind") == "score" and e.get("status") == "MATCH" and e.get("date", "") >= since and \
                    e.get("from") is not None and e["from"] < 100 and e.get("commit"):
                out.append((int(p.stem, 16), e["commit"], e["date"], e.get("lane")))
    return out


def history(w, since, limit=200, say=print):
    """Each function that matched since `since` by calling something its source didn't call before: was that
    callee among the screen's candidates on the source and card as they stood when its lane started?"""
    cases = []
    bases = {}
    for addr, tip, date, lane in matches_since(since):
        if tip not in bases:
            bases[tip] = lane_base(tip)
        pre = bases[tip]
        if not pre:
            continue
        before = function_text(w, addr, pre)
        after = function_text(w, addr, tip)
        if not before or not after:
            continue
        new = called_names(after) - called_names(before)
        new = {n for n in new if not NOISE.match(n) and n[:1].isupper() and n not in MACROS}
        if not new:
            continue
        r = analyse(w, addr, pre, limit)
        if "error" in r:
            continue
        hits = [c for c in r["all"] if method_key(split_name(c["name"])[1]) in new]
        # the screen reads today's traces and annotations: a hit resting only on them ("tree", "copy") counts only
        # when the name existed in src/ when the lane started (else the match itself made the evidence)
        hits = [c for c in hits if any(e["kind"] not in ("tree", "copy") for e in c["evidence"]) or
                existed(pre, method_key(split_name(c["name"])[1]))]
        best = min(hits, key=lambda c: (FIT_ORDER[c["fit"]], c["tier"] != "direct")) if hits else None
        rank = r["all"].index(best) + 1 if best else None
        cases.append({"addr": "0x%X" % addr, "name": r["name"], "date": date, "lane": lane, "pre": pre[:10],
                      "new": sorted(new), "found": bool(hits), "rank": rank, "of": len(r["all"]),
                      "candidate": best})
        say("0x%X %-48s %s %-22s new %-40s %s" % (
            addr, r["name"][:48], date, (lane or "")[:22], ",".join(sorted(new))[:40],
            "found #%d of %d (%s, %s, %s)" % (rank, len(r["all"]), best["tier"], best["fit"],
                                               best["evidence"][0]["kind"]) if best else "not found"))
        if len(cases) >= limit:
            break
    n = len(cases)
    found = sum(1 for c in cases if c["found"])
    top8 = sum(1 for c in cases if c["found"] and c["rank"] <= 8)
    say("%d matches since %s that added a call: %d had the new callee among the candidates (%d in the first 8)" % (
        n, since, found, top8))
    return cases


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                 formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("addresses", nargs="*")
    ap.add_argument("--all", action="store_true", help="every open function (DIFF and MATCH-PENDING)")
    ap.add_argument("--wall", help="only this wall class (inline, register, control-flow, pending, ...)")
    ap.add_argument("--min-score", type=float, default=0.0)
    ap.add_argument("--fit-only", action="store_true", help="print only functions with a fitting candidate")
    ap.add_argument("--top", type=int, default=0, help="print at most N blocks (ranked: fit-direct first)")
    ap.add_argument("--limit", type=int, default=8, help="candidates kept per function (default 8)")
    ap.add_argument("--similar", action="store_true", help="also read tools/similar.py's matched look-alikes")
    ap.add_argument("--as-of", help="read cards and source at this commit (the function as it stood then)")
    ap.add_argument("--summary", action="store_true", help="the summary table only")
    ap.add_argument("--brief", action="store_true", help="one line per function: its best candidate")
    ap.add_argument("--history", metavar="DATE",
                    help="the history check: functions matched since DATE by a new call, screened as they stood")
    ap.add_argument("--json", help="write every result to this file")
    ap.add_argument("--refresh", action="store_true",
                    help="re-record the inline survey first (inlinewant --walls --cached; compiles what changed)")
    ap.add_argument("-v", "--verbose", action="store_true", help="the load times")
    a = ap.parse_args(argv)
    if not a.addresses and not a.all and not a.history:
        ap.error("name addresses, --all or --history DATE")
    t0 = time.time()
    if a.refresh:
        import inlinewant
        inlinewant.main(["--walls", "--cached", "--json", str(BUILD / "inlinewant" / "survey.json")])
    w = World(similar=a.similar, say=print if a.verbose else None)
    t1 = time.time()
    if a.history:
        cases = history(w, a.history)
        print("history: %.1fs" % (time.time() - t1))
        if a.json:
            Path(a.json).write_text(json.dumps(cases, indent=1), encoding="utf-8")
        return 0
    addrs = [int(x, 16) for x in a.addresses] if a.addresses else open_addrs(w)
    results = []
    for addr in addrs:
        r = analyse(w, addr, a.as_of, a.limit)
        if "error" not in r and a.addresses == [] and (
                (a.wall and r["wall"] != a.wall) or (r["score"] or 0) < a.min_score):
            continue
        results.append(r)
    t2 = time.time()
    order = {"fit-direct": 0, "fit-pool": 1, "unchecked": 2, "none": 3}
    shown = sorted(results, key=lambda r: (order.get(r.get("verdict"), 9), -(r.get("score") or 0))) \
        if len(results) > 1 else results
    if a.fit_only:
        shown = [r for r in shown if r.get("verdict", "").startswith("fit")]
    if a.top:
        shown = shown[:a.top]
    if a.brief:
        for r in shown:
            print_brief(r)
    elif not a.summary:
        for r in shown:
            print_block(r)
    if len(results) > 1:
        summary(results)
    print("%d functions: load %.1fs, screen %.1fs" % (len(results), t1 - t0, t2 - t1))
    if a.json:
        Path(a.json).write_text(json.dumps({"timing": w.timing, "results": results}, indent=1), encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
