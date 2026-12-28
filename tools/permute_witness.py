"""Independent witnesses for an exact permute.py candidate: builds of the same source that retail's bytes don't decide.

    python tools/permute_witness.py 0x7B2910 variant.cpp      # check one variant definition against the witnesses

An exact candidate makes retail's bytes; so may many spellings. A witness is another compile of the same source:

- **AnimOnly** (tools/sdkdebug.py): the SDK's /Od debug build of NetImmerse 3.1. /Od keeps statements nearly literal
  (no scheduling, every operand in source order), so a reordered statement or swapped comparison shows. The base and
  the candidate are both compiled at /Od (the /Od variant that reads AnimOnly's copy best for the base) and compared
  with AnimOnly's copy of the function (its map pair) by the masked ratio `sdkdebug cmp` prints, then by the number of
  jumps that go to another place (the ratio blanks targets). The candidate is **refuted** when it reads AnimOnly's
  copy worse than the base does, **supported** when better, neutral when equal.
- **Sibling builds** (tools/sibling.py: demo, the 1.0 executable, DamageTool, MPE): release builds of nearly the same
  source, with the same compiler. When a sibling's copy is the base's code (instructions equal with addresses
  masked) and not retail's, that build compiled the base's spelling into what ours makes: retail's difference comes
  from something outside the function's text (a header, a callee's inline cost), and the candidate is **refuted**. A
  sibling copy equal to retail's agrees with retail and decides nothing; one unlike both says nothing either.

A refuted candidate is dropped from the search's exact list and printed as such; the rest stay clues, to be applied in
src/ and confirmed by `decomp.py match` and the rules.
"""
import re
import shutil
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

SIBLINGS = ("demo", "v10", "damagetool", "mpe")
_views = {}
_anim = {}


def unit_text(se, definition):
    """The unit's source (or, for a header-defined function, the header's) with the definition in place."""
    body = definition.split("\n")
    return "\n".join(se.lines[:se.first - 1] + body + se.lines[se.last:])


# --- AnimOnly ----------------------------------------------------------------------------------------------------------

def od_listing(se, definition, gz, back, workdir):
    """Our /Od listing of the function with `definition` in place, or None."""
    import coff
    import decomp
    import sdkdebug
    import trial
    import vc6
    workdir.mkdir(parents=True, exist_ok=True)
    args = sdkdebug.od_args(se.unit, se.path, gz)
    text = unit_text(se, definition)
    inc = []
    if Path(se.entry.path).resolve() != se.path.resolve():
        header = Path(se.entry.path)
        root = trial.include_root(decomp.cl_args(se.unit, se.path, pch=False), header)
        sd = trial.make_shadow(root, header, text, workdir / "shadow")
        inc = ["/I", str(sd)]
        src = workdir / se.path.name
        shutil.copyfile(se.path, src)
    else:
        src = workdir / se.path.name
        with open(src, "w", encoding="latin-1", newline="") as f:
            f.write(text)
    obj = workdir / "od.obj"
    if obj.exists():
        obj.unlink()
    cmd = ["/c", args[0], *inc, "/I", str(se.path.parent), *args[1:-2], "/Fo" + str(obj), args[-2], str(src)]
    rc, _ = vc6.run("cl", cmd, cwd=str(workdir), compiler=back or decomp.compiler_of(se.path))
    if rc != 0 or not obj.exists():
        return None
    sym, _ = decomp.find_symbol(coff.Coff(obj.read_bytes()), se.entry)
    if sym is None:
        return None
    return sdkdebug.object_listings(obj, {sym.name}).get(sym.name)


def animonly(se, base_text, cand_text, workdir):
    """('refuted' | 'supported' | 'neutral' | None, detail) of the candidate against AnimOnly's copy."""
    import sdkdebug
    if not se.unit.startswith("netimmerse/"):
        return None, "not NetImmerse"
    pairs = sdkdebug.load_pairs()
    p = next((x for x in pairs if int(x["retail"], 16) == se.addr and x.get("debug")), None)
    if p is None:
        return None, "no AnimOnly pair"
    if "dbg" not in _anim:
        dbg = sdkdebug.load()
        _anim["dbg"], _anim["lst"] = dbg, sdkdebug.DebugListings(dbg)
    theirs = _anim["lst"].raw(int(p["debug"], 16))
    best = None
    for gz, back in sdkdebug.od_variants(se.unit, pairs):
        ours = od_listing(se, base_text, gz, back, workdir / "base")
        if ours is None:
            continue
        r, _, sm, _ = sdkdebug.compare(ours, theirs)
        j = len(sdkdebug.jumps_differ(ours, theirs, sm))
        if best is None or (r, -j) > (best[0], -best[3]):
            best = (r, gz, back, j)
    if best is None:
        return None, "the base doesn't compile at /Od"
    rb, gz, back, jb = best
    cand = od_listing(se, cand_text, gz, back, workdir / "cand")
    if cand is None:
        return None, "the candidate doesn't compile at /Od"
    rc, _, sm, _ = sdkdebug.compare(cand, theirs)
    jc = len(sdkdebug.jumps_differ(cand, theirs, sm))
    detail = "AnimOnly 0x%s at %s: base %.1f%%, candidate %.1f%%" % (p["debug"][2:].upper(),
                                                                    sdkdebug.variant_name(gz, back),
                                                                    100 * rb, 100 * rc)
    if jb or jc:
        detail += "; jumps that go elsewhere: base %d, candidate %d" % (jb, jc)
    if rc + 1e-9 < rb or abs(rc - rb) <= 1e-9 and jc > jb:
        return "refuted", detail
    if rc > rb + 1e-9 or jc < jb:
        return "supported", detail
    return "neutral", detail


# --- sibling builds ----------------------------------------------------------------------------------------------------

def normal_listing(code, addr):
    import decomp
    import trial
    return trial.normalised(decomp.disasm(code, addr))


def sibling_verdict(base, retail, sibling):
    """'refuted' when the sibling's listing is the base's and not retail's; 'agrees' when it is retail's; else
    'differs'. Listings are normalised instruction texts (addresses masked)."""
    if sibling == retail:
        return "agrees"
    if sibling == base:
        return "refuted"
    return "differs"


def siblings(se, base_bytes, retail_bytes):
    """[(build, verdict, detail)] for each sibling build that pairs the function."""
    import pe
    import sibling as sib
    out = []
    for b in SIBLINGS:
        if b not in _views:
            try:
                _views[b] = sib.load_views([b], out=open(_devnull(), "w")).get(b)
                _views[b + ":img"] = pe.Image(sib.build_path(b).read_bytes()) if _views[b] else None
            except SystemExit:
                _views[b] = None
        v = _views.get(b)
        if v is None or se.addr not in v.pairs:
            continue
        d, how = v.pairs[se.addr]
        size = v.data["sibling"]["0x%X" % d]["size"]
        code = _views[b + ":img"].read(d, size)
        sl = cut(normal_listing(code, d))
        bl = cut(normal_listing(base_bytes, se.addr))
        rl = cut(normal_listing(retail_bytes, se.addr))
        verdict = sibling_verdict(bl, rl, sl)
        out.append((b, verdict, "0x%X (paired by %s)" % (d, how)))
    return out


def cut(listing):
    """A listing up to its last `ret` (fill and the next function's start left out)."""
    for k in range(len(listing) - 1, -1, -1):
        if re.match(r"ret", listing[k]):
            return listing[:k + 1]
    return listing


def _devnull():
    import os
    return os.devnull


# --- both --------------------------------------------------------------------------------------------------------------

def check(se, base_text, base_result, cand_text, workdir):
    """(refuted: bool, [lines]) for one exact candidate."""
    notes, refuted = [], False
    try:
        v, detail = animonly(se, base_text, cand_text, workdir)
    except Exception as e:   # noqa: BLE001 - a witness that can't be read decides nothing
        v, detail = None, "AnimOnly check failed: %s" % e
    notes.append("AnimOnly: %s (%s)" % (v or "n/a", detail))
    refuted |= v == "refuted"
    try:
        sibs = siblings(se, base_result["bytes"], base_result["retail"])
    except Exception as e:   # noqa: BLE001
        sibs = []
        notes.append("siblings: check failed: %s" % e)
    for b, verdict, detail in sibs:
        notes.append("%s: %s (%s)" % (b, {"refuted": "refuted: its copy is the base's code",
                                          "agrees": "its copy is retail's", "differs": "unlike both"}[verdict],
                                      detail))
        refuted |= verdict == "refuted"
    return refuted, notes


def main(argv=None):
    import permute
    argv = sys.argv[1:] if argv is None else argv
    addr = int(argv[0], 16)
    se = permute.Search(addr, 4)
    base = se.evaluate([se.original])[0]
    for p in argv[1:]:
        cand = Path(p).read_text(encoding="latin-1").rstrip("\n")
        refuted, notes = check(se, se.original, base, cand, se.work / "witness")
        print("%s: %s" % (p, "REFUTED" if refuted else "not refuted"))
        for n in notes:
            print("  " + n)
    se.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
