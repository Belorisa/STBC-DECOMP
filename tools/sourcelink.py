"""Link the whole tree into a runnable stbc.exe with VC6's own LINK.EXE (a source link, not the byte gate).

    python tools/sourcelink.py [--no-build] [--require-clean] [--install DIR] [--run SECONDS]

The byte gate splices matched functions into a copy of retail; this links every compiled object of build/obj (exact
or not) into an executable of its own, the way the original build did, to see whether the tree is a program. It
writes everything under build/link/ (ignored): the response file, the generated import libraries and GUID object,
stbc.exe, stbc.map and link.log. Nothing here is committed output, and orig/ is only read.

Flags, from retail's PE header (`dumpbin /headers orig/stbc.exe`): linker 6.00, i386, subsystem Windows 4.00
(/SUBSYSTEM:WINDOWS,4.00), image base 0x400000 (/BASE), section and file alignment 0x1000 (LINK 6's defaults),
stack and heap reserve 1 MB commit 4 KB (the defaults), relocations kept (.reloc present: no /FIXED), entry point
WinMainCRTStartup (retail's entry RVA 0x45AC73 is wincrt0.c's WinMainCRTStartup at 0x85AC73), and a CodeView NB10
record naming ...\\ReleaseSymbols\\stbc.pdb (/DEBUG with a PDB, kept here for the map and a debugger; /OPT:REF given
explicitly because /DEBUG turns it off). /NODEFAULTLIB:LIBC: the CRT's crt0init object asks for the single-threaded
LIBC, the game units (/MT) for LIBCMT; retail's CRT code is the multithreaded one (the tree's crt units build with
_MT), so LIBC is refused rather than mixed in.

Objects: every unit decomp.py compiles, except crt/crt0 (crt0.c compiled on its own is the console variant:
mainCRTStartup and a reference to _main; retail's entry is wincrt0.c, which #includes it). They go to LINK in
retail's order, each unit at the lowest retail address of its own functions: LINK runs the static initialisers
(.CRT$XCU) in object order, and the game's pools and registries are global objects whose constructors must run in
retail's order.

Libraries: the objects' own /DEFAULTLIB directives give VC6's LIBCMT and OLDNAMES (the routines the tree lists as
ORIGINAL-ASM, the math and string routines, and the few CRT functions not written yet), and the system DLLs come from
VC6's import libraries (KERNEL32 ... COMCTL32, WSOCK32 by ordinal as retail imports it, LARGEINT for timemodule).
Retail imports three DLLs VC6 has no library for, or no library new enough: mss32.dll (Miles), binkw32.dll (Bink)
and DINPUT.dll's DirectInputCreateEx (DirectX 7). Their import libraries are generated from the names retail's
import table gives (LIB /DEF, then each short import member's name type set so the imported name is exactly
retail's: `_AIL_startup@0` as is, `DirectInputCreateEx` undecorated). The DirectX 7 GUIDs VC6's dxguid.lib lacks
are compiled from the tree's own DEFINE_GUID lines (TGDirectInput7.h, NiD3D7.h) into build/link/dx7guids.obj.
Each of these is a link-only stopgap for an SDK this toolchain doesn't have, never source.

No export table, as retail: the units build without USE_DL_EXPORT (retail has no export directory, so no object
of it carried `__declspec(dllexport)`). With MS_NO_COREDLL and no USE_DL_EXPORT, Python's PC/config.h puts
`#pragma comment(lib, "python15.lib")` in every object that includes it; the Python core is linked here from its own
objects, so /NODEFAULTLIB:python15.lib refuses that name (a link stand-in; retail's team presumably linked a static
python15.lib).

--install DIR copies the game's files from an installed retail game (data, scripts, sfx, the Miles and Bink DLLs,
options.cfg) into build/link/game/ once, sets the copy's options.cfg to windowed mode with its Game Path on the copy,
and puts the linked exe there as stbc_source.exe; the install itself is only read. --run SECONDS then starts it
under tools/crashprobe.py (exceptions named against the map, OutputDebugString lines), pressing Escape at 12, 18, 24
and 30 seconds to skip the intro movies to the main menu.

Every link records its source: the commit (`git rev-parse HEAD`), the uncommitted paths under src/, config/ and
tools/ (`git status --porcelain`, untracked files included), the time and whether the objects were built for it
(not with --no-build), in build/link/source.json and, beside the copied exe, build/link/game/source.json; the last
line printed (and appended to link.log) is `linked from <rev> (clean)` or, framed in asterisks, `linked from <rev>
+ N uncommitted file(s): ...`. Linking a dirty tree is allowed (playtest fixes are tried before they are
committed); --require-clean refuses to link while src/ or config/ has uncommitted changes.
"""
import argparse
import re
import shutil
import struct
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import decomp  # noqa: E402
import vc6  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build" / "link"
OBJ = ROOT / "build" / "obj"
RETAIL = ROOT / "orig" / "stbc.exe"
VC6LIB = vc6.VC6 / "VC98" / "LIB"

# Units left out of the link: crt0.c on its own is the console startup (see the docstring).
EXCLUDE = {"crt/crt0"}

# DLLs whose import library is generated from retail's import table, with the name type each needs:
# 1 = IMPORT_NAME (the symbol's name exactly), 3 = IMPORT_NAME_UNDECORATE (no prefix, no @n suffix).
GENERATED_IMPORTS = {"mss32.dll": 1, "binkw32.dll": 1, "DINPUT.dll": 3}

SYSTEM_LIBS = ["KERNEL32.LIB", "USER32.LIB", "GDI32.LIB", "ADVAPI32.LIB", "WINMM.LIB", "WSOCK32.LIB",
               "COMCTL32.LIB", "DDRAW.LIB", "DINPUT.LIB", "DXGUID.LIB", "LARGEINT.LIB"]

FLAGS = ["/NOLOGO", "/MACHINE:IX86", "/SUBSYSTEM:WINDOWS,4.00", "/BASE:0x400000", "/ENTRY:WinMainCRTStartup",
         "/NODEFAULTLIB:LIBC", "/NODEFAULTLIB:python15.lib", "/DEBUG", "/OPT:REF", "/INCREMENTAL:NO", "/MAP:" + str(OUT / "stbc.map"), "/PDB:" + str(OUT / "stbc.pdb")]


def retail_imports():
    """{dll: [imported name, ...]} from retail's import table (dumpbin /imports)."""
    rc, text = vc6.run("dumpbin", ["/IMPORTS", str(RETAIL)])
    out, dll = {}, None
    for line in text.splitlines():
        s = line.strip()
        if re.fullmatch(r"[\w.]+\.dll", s, re.I):
            dll = s
            out[dll] = []
        elif dll and re.fullmatch(r"[0-9A-F]+\s+\S+", s):
            out[dll].append(s.split()[1])
    return out


# Retail's C++ initialiser table (.CRT$XCU): its _cinit (0x85A981) calls _initterm( 0x8BB000, 0x8D84D0 ).
RETAIL_XCU = (0x8BB000, 0x8D84D0)


def retail_order(units):
    """The order of the original link's command line, as far as retail shows it.

    LINK runs the objects' static initialisers (.CRT$XCU) in object order, and the game's global objects take
    their TGObject IDs, pools and registries in that order (a save names objects by ID), so the units with an
    annotated initialiser in retail's table come in the order its entries first name them. Every other unit is
    placed by the lowest retail address of the functions annotated in its own source file. A header's annotation
    that binds to the unit doesn't count there: it is an inline or template COMDAT, kept where the first object
    that emitted it sits (TGMusic.h's GetObjType and NiTMap.h's TGMusicPeriod instances lie among TGSoundModule's
    code, 0x70AB50..0x70AF90, while TGMusic.cpp's own code starts at 0x7136D0: counting them linked TGMusic before
    TGSoundManager, the music manager took object ID 3, retail's sound manager's, and loading a retail save
    crashed). A unit with no annotation of its own falls back to every function the report binds to it; units
    with none go last. The units of the table take the slots the address order gives them, in the table's order."""
    import json
    import pe
    first = {}
    for u, path in units.items():
        own = [e.addr for e in decomp.scan(u, path) if e.kind == "FUNCTION" and e.bind in (None, u)]
        if own:
            first[u] = min(own)
    unit_of, bound = {}, {}
    for f in json.loads((ROOT / "build" / "report.json").read_text())["functions"]:
        u = f.get("unit")
        if u in units:
            a = int(f["addr"], 16)
            unit_of[a] = u
            if u not in first:
                bound[u] = min(bound.get(u, a), a)
    first.update(bound)
    order = sorted(units, key=lambda u: (first.get(u, 1 << 32), u))

    image = pe.Image(decomp.target_image())
    start, end = RETAIL_XCU
    table = []
    for va in range(start, end, 4):
        u = unit_of.get(image.dword(va))
        if u is not None and u not in table:
            table.append(u)
    seen = set(table)
    slots = iter(table)
    return [next(slots) if u in seen else u for u in order]


def objects():
    units = decomp.units_to_compile(decomp.source_files())
    objs, missing = [], []
    for u in retail_order(units):
        if u in EXCLUDE:
            continue
        p = OBJ / (u + ".obj")
        (objs if p.exists() else missing).append(p if p.exists() else u)
    return objs, missing


def referenced_externals(objs):
    """Undefined external names the objects reference."""
    import coff
    refs, defs = set(), set()
    for p in objs:
        c = coff.Coff(p.read_bytes())
        for s in c.symbols.values():
            if s.storage not in (coff.SC_EXTERNAL, coff.SC_WEAK_EXTERNAL):
                continue
            (defs if s.defined else refs).add(s.name)
    return refs - defs


def import_lib(dll, names, name_type):
    """Generate an import library for `dll` exporting the decorated `names` (symbols as the objects reference
    them, without `__imp_`); every short import member gets `name_type`."""
    stem = Path(dll).stem.lower()
    d = OUT / "implib"
    d.mkdir(parents=True, exist_ok=True)
    deff = d / (stem + ".def")
    # LIB /DEF adds the leading underscore itself: list each name without it.
    deff.write_text("LIBRARY %s\nEXPORTS\n%s\n" % (dll, "\n".join("  " + n[1:] for n in sorted(names))))
    lib = d / (stem + ".lib")
    rc, text = vc6.run("lib", ["/NOLOGO", "/MACHINE:IX86", "/DEF:" + str(deff), "/OUT:" + str(lib)])
    if rc:
        sys.exit("LIB /DEF failed for %s:\n%s" % (dll, text))
    data = bytearray(lib.read_bytes())
    # Archive members after the "!<arch>\n" signature: a 60-byte header, then the data (even-padded).
    pos, patched = 8, 0
    while pos + 60 <= len(data):
        size = int(data[pos + 48:pos + 58].decode().strip())
        body = pos + 60
        if data[body:body + 4] == b"\x00\x00\xff\xff":  # short import object: Sig1 0, Sig2 0xFFFF
            word = struct.unpack_from("<H", data, body + 18)[0]
            word = (word & ~0x1C) | (name_type << 2)
            struct.pack_into("<H", data, body + 18, word)
            patched += 1
        pos = body + size + (size & 1)
    lib.write_bytes(bytes(data))
    return lib, patched


def dx7_guids(unresolved):
    """Compile the tree's DEFINE_GUID lines for the GUIDs no VC6 library defines into one object."""
    lines = []
    for h in ("src/game/TGDirectInput7.h", "src/netimmerse/renderer/NiD3D7.h"):
        for m in re.finditer(r"^DEFINE_GUID\(\s*(\w+).*$", (ROOT / h).read_text(errors="replace"), re.M):
            if "_" + m.group(1) in unresolved:
                lines.append(m.group(0))
    if not lines:
        return None
    src = OUT / "dx7guids.c"
    src.write_text("/* Link-only: DirectX 7 GUIDs VC6's dxguid.lib lacks, from the tree's DEFINE_GUID lines. */\n"
                   "#define INITGUID\n#include <objbase.h>\n" + "\n".join(lines) + "\n")
    obj = OUT / "dx7guids.obj"
    rc, text = vc6.run("cl", ["/nologo", "/c", "/O2", "/Fo" + str(obj), str(src)])
    if rc:
        sys.exit("dx7guids.c failed:\n" + text)
    return obj


def in_vc6_libs(name):
    pat = name.encode() + b"\x00"
    for lib in SYSTEM_LIBS:
        if pat in (VC6LIB / lib).read_bytes():
            return True
    return False


def link():
    OUT.mkdir(parents=True, exist_ok=True)
    objs, missing = objects()
    if missing:
        print("units without an object (not linked): %s" % ", ".join(missing))
    refs = referenced_externals(objs)
    imports = retail_imports()
    libs = []
    for dll, name_type in GENERATED_IMPORTS.items():
        wanted = set(imports.get(dll, []))
        names = set()
        for r in refs:
            n = r[len("__imp_"):] if r.startswith("__imp_") else r
            base = n[1:].split("@")[0]
            if n in wanted or base in wanted:
                names.add(n)
        if names:
            lib, patched = import_lib(dll, names, name_type)
            print("generated %s: %d names (%d import members)" % (lib.relative_to(ROOT), len(names), patched))
            libs.append(lib)
    guids = [r for r in refs if re.match(r"_(IID|GUID|CLSID)_", r) and not in_vc6_libs(r[1:])]
    extra = dx7_guids(set(guids))
    if extra:
        print("compiled %s: %s" % (extra.relative_to(ROOT), ", ".join(sorted(guids))))
        objs.append(extra)
    rsp = OUT / "link.rsp"
    exe = OUT / "stbc.exe"
    rsp.write_text("\n".join(FLAGS + ["/OUT:" + str(exe)] + ['"%s"' % p for p in objs]
                             + ['"%s"' % p for p in libs] + SYSTEM_LIBS) + "\n")
    t = time.time()
    rc, text = vc6.run("link", ["@" + str(rsp)], cwd=str(OUT))
    (OUT / "link.log").write_text(text)
    errors = [l for l in text.splitlines() if " error " in l or "fatal error" in l]
    warnings = [l for l in text.splitlines() if " warning " in l]
    print("LINK exit %d in %.0f s: %d error lines, %d warning lines (build/link/link.log)"
          % (rc, time.time() - t, len(errors), len(warnings)))
    summarize(errors, "errors")
    summarize(warnings, "warnings")
    return rc, exe


MAX_PATCH_BYTES = 16


def retail_patches(exe):
    """Apply retail's binary patches (the PATCHED functions: the 1.1 disc-check crack) to the linked exe, as the
    patch was applied to the original's build: the source stays the original. For each PATCHED function of
    build/report.json, our object's bytes are compared with retail's outside the relocation fields; the bytes that
    differ (a few per function) are written at the same offsets of our linked copy, found by its symbol in the map.
    A function that differs in more than MAX_PATCH_BYTES bytes, or whose size differs, is left alone and named."""
    import json
    import coff
    import pe
    report = json.loads((ROOT / "build" / "report.json").read_text())
    rows = [f for f in report["functions"] if f.get("status") == "PATCHED"]
    if not rows:
        return
    retail = pe.Image(decomp.target_image())
    ours = pe.Image(exe.read_bytes())
    where = {}
    for line in (OUT / "stbc.map").read_text(errors="replace").splitlines():
        m = re.match(r"\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+f\b", line)
        if m:
            where[m.group(1)] = int(m.group(2), 16)
    data = bytearray(ours.data)
    for f in rows:
        addr, sym_name = int(f["addr"], 16), f["symbol"]
        obj = coff.Coff((OBJ / (f["unit"] + ".obj")).read_bytes())
        sym = next((s for s in obj.symbols.values() if s.name == sym_name and s.defined), None)
        va = where.get(sym_name)
        if sym is None or va is None:
            print("patch %s: not found in the object or the map; left as the original" % f["name"])
            continue
        start, end = obj.function_extent(sym)
        sec = obj.section(sym.section)
        mine = sec.data[start:end]
        theirs = retail.read(addr, len(mine))
        masked = set()
        for off, _, _ in sec.relocs:
            if start <= off < end:
                masked.update(range(off - start, off - start + 4))
        diffs = [i for i in range(len(mine)) if i not in masked and mine[i] != theirs[i]]
        if not diffs or len(diffs) > MAX_PATCH_BYTES:
            print("patch %s: %d differing bytes; left as the original" % (f["name"], len(diffs)))
            continue
        off = ours.offset(va)
        for i in diffs:
            data[off + i] = theirs[i]
        print("patch %s: %d bytes as retail (%s)" % (f["name"], len(diffs),
                                                    ", ".join("0x%X" % (addr + i) for i in diffs)))
    # CDCheckWindow::RunCheck reads 0x4F bytes of the program file at 0x2D0 and fails when they are all zero (the
    # 1.0 CD's protected exe had section headers there). Retail 1.1 passes because its longer DOS stub and five
    # section headers reach that far (the bytes are .reloc's header); ours ends before it. Retail's bytes are
    # copied into ours where they fall in the unused padding after our section table, which the loader never reads.
    sig = SIGNATURE_OFFSET
    pe_off = struct.unpack_from("<I", data, 0x3C)[0]
    nsec = struct.unpack_from("<H", data, pe_off + 6)[0]
    table_end = pe_off + 24 + struct.unpack_from("<H", data, pe_off + 20)[0] + 40 * nsec
    first_raw = min(s[3] for s in ours.sections if s[4])
    if table_end <= sig and sig + SIGNATURE_SIZE <= first_raw and not any(data[sig:sig + SIGNATURE_SIZE]):
        theirs = retail.data[sig:sig + SIGNATURE_SIZE]
        data[sig:sig + SIGNATURE_SIZE] = theirs
        print("signature block at 0x%X: retail's %d bytes in the header padding" % (sig, SIGNATURE_SIZE))
    exe.write_bytes(bytes(data))


SIGNATURE_OFFSET, SIGNATURE_SIZE = 0x2D0, 0x4F


def summarize(lines, what):
    from collections import Counter
    codes = Counter(re.search(r"(LNK\d+)", l).group(1) if re.search(r"LNK\d+", l) else "?" for l in lines)
    for code, n in codes.most_common():
        sample = next(l for l in lines if code in l or code == "?")
        print("  %s %s x%d, e.g. %s" % (what, code, n, sample.strip()[:200]))


# The paths whose uncommitted changes a link records (STAMP_PATHS) and the ones --require-clean refuses (CLEAN_PATHS).
STAMP_PATHS = ("src", "config", "tools")
CLEAN_PATHS = ("src", "config")
STAMP = "source.json"


def git_out(root, *args):
    return subprocess.run(["git", "-C", str(root)] + list(args), capture_output=True, check=True).stdout


def source_stamp(root=ROOT, built=True):
    """What a link is built from: {"rev", "dirty" (the changed or untracked paths under STAMP_PATHS, as git status
    lists them), "time", "built" (False: --no-build linked objects of an earlier build)}."""
    rev = git_out(root, "rev-parse", "HEAD").decode().strip()
    entries = git_out(root, "status", "--porcelain", "-z", "--untracked-files=all", "--", *STAMP_PATHS).split(b"\0")
    dirty, i = [], 0
    while i < len(entries):
        e = entries[i].decode("utf-8", "replace")
        i += 1
        if len(e) < 4:
            continue
        dirty.append(e[3:])
        if "R" in e[:2] or "C" in e[:2]:
            i += 1   # a rename or copy: its original path follows
    import datetime
    return {"rev": rev, "dirty": sorted(dirty), "built": built,
            "time": datetime.datetime.now().astimezone().isoformat(timespec="seconds")}


def stamp_line(stamp):
    """`linked from <rev> (clean)`, or `... + N uncommitted file(s): a, b, ...`."""
    rev = stamp["rev"][:10]
    tail = "" if stamp.get("built", True) else "; objects of an earlier build (--no-build)"
    if not stamp["dirty"]:
        return "linked from %s (clean)%s" % (rev, tail)
    shown = stamp["dirty"][:12]
    more = len(stamp["dirty"]) - len(shown)
    return "linked from %s + %d uncommitted file(s): %s%s%s" % (
        rev, len(stamp["dirty"]), ", ".join(shown), ", ... %d more" % more if more else "", tail)


def unclean(stamp):
    """The dirty paths --require-clean refuses: those under CLEAN_PATHS."""
    return [p for p in stamp["dirty"] if p.split("/", 1)[0] in CLEAN_PATHS]


def write_stamp(stamp, *dirs):
    import json
    for d in dirs:
        (Path(d) / STAMP).write_text(json.dumps(stamp, indent=1) + "\n")


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--no-build", action="store_true", help="link the objects build/obj already has")
    ap.add_argument("--install", help="an installed retail game to copy the data from (read only)")
    ap.add_argument("--run", type=float, metavar="SECONDS", help="start the linked exe under crashprobe")
    ap.add_argument("--original", action="store_true",
                    help="leave out retail's binary patches (the disc check stays, as on the 1.0 CD)")
    ap.add_argument("--require-clean", action="store_true",
                    help="refuse to link when src/ or config/ has uncommitted changes")
    args = ap.parse_args(argv)
    stamp = source_stamp(built=not args.no_build)
    if args.require_clean and unclean(stamp):
        print("refused (--require-clean): %d uncommitted file(s) under src/ or config/: %s"
              % (len(unclean(stamp)), ", ".join(unclean(stamp)[:12])))
        return 1
    if not args.no_build:
        subprocess.run([sys.executable, str(ROOT / "tools" / "decomp.py"), "build", "-s"], cwd=str(ROOT))
    rc, exe = link()
    line = stamp_line(stamp)
    with open(OUT / "link.log", "a") as f:
        f.write("\n" + line + "\n")
    if rc:
        return rc
    if not args.original:
        retail_patches(exe)
    write_stamp(stamp, OUT)
    game = OUT / "game"
    if args.install:
        setup_game(Path(args.install), game)
    if game.exists():
        shutil.copy2(exe, game / "stbc_source.exe")
        write_stamp(stamp, game)
        print("copied to %s" % (game / "stbc_source.exe").relative_to(ROOT))
    if stamp["dirty"]:
        print("*" * 78)
        print("*** " + line)
        print("*" * 78)
    else:
        print(line)
    if args.run:
        if not game.exists():
            sys.exit("no game copy: pass --install DIR once")
        subprocess.run([sys.executable, str(ROOT / "tools" / "crashprobe.py"), str(game / "stbc_source.exe"),
                        "--seconds", str(args.run), "--esc", "12", "18", "24", "30"], cwd=str(ROOT))
    return 0


GAME_FILES = ["data", "scripts", "sfx", "Mss32.dll", "binkw32.dll", "options.cfg", "texture.dat",
              "masterserver.txt", "saves"]   # saves: the folder the game saves into (it never creates it)


def setup_game(install, game):
    """Copy what the game reads (and may write) from the install into `game`, once."""
    if not (install / "stbc.exe").exists():
        sys.exit("%s has no stbc.exe" % install)
    game.mkdir(parents=True, exist_ok=True)
    for name in GAME_FILES:
        src, dst = install / name, game / name
        if dst.exists() or not src.exists():
            continue
        (shutil.copytree if src.is_dir() else shutil.copy2)(src, dst)
        print("copied %s" % name)
    (game / "saves").mkdir(exist_ok=True)
    cfg = game / "options.cfg"
    if cfg.exists():
        lines = cfg.read_bytes().split(b"\n")
        for i, l in enumerate(lines):
            if l.startswith(b"Game Path="):
                lines[i] = b"Game Path=" + str(game).encode()
            elif l.startswith(b"Fullscreen Mode|"):
                lines[i] = b"Fullscreen Mode|0"
        cfg.write_bytes(b"\n".join(lines))


if __name__ == "__main__":
    sys.exit(main())
