# Project status (technical)

The technical side of the project: the target binary, what it is built from, the module map, the per-module counts
and the toolchain. The human-oriented overview is `README.md`; how the work is done (commands, statuses, rules) is
`AGENTS.md`.

The goal: readable C/C++ source of the retail `stbc.exe` and a working game built from it. The measure is the byte
gate: built with the original compiler and flags, each function reproduces retail's bytes; on top of it, the source
is checked for behaviour against retail and linked into a runnable game. Method: the skills in `.claude/skills/` (from
https://github.com/lemiur/Game-Decompilation-Skill-For-Claude). Start a session here and run `/orchestrator`.

The counts below are refreshed by `python tools/merge_lane.py counts` at every merge.

## Game files

- Installed game (GOG release): `C:\Recomp\Star Trek Bridge Commander`
- Target binary: `orig/stbc.exe` (copied from the install; not committed)
  - SHA-1 `f3f9932a5b0f9de353ba9a87e430818a4f61e59d`, 6,164,543 bytes
  - PE timestamp 2002-04-09 (patched 1.1 build; see `readme_patch.txt` in the install)
- Game logic is mostly Python 1.5.2 bytecode in the install's `scripts/` (`*.pyc`). That is not part of
  this decompilation; it only serves as evidence (it calls the engine through the `App` module).

## What the binary tells us

- **PE32 x86**, image base `0x400000`, `.text` about 4.7 MB. Linker 6.0. PDB name `stbc.pdb` (not shipped).
- **Compiler (Rich header):** most C/C++ objects (446 C++ and 80 C) carry build **8966**, the build of VC6 SP5's
  `c1`, `c1xx` and `c2`; its `cl.exe` is 12.00.8804 (below). Other
  objects come from builds 8799, 8047 and 8447, probably prebuilt third-party and CRT libraries.
- **Statically linked libraries** (these are separate modules for the project plan):
  - **NetImmerse 3.1** (NDL), the 3D engine (`NetImmerse Version 3.1`)
  - **Python 1.5.2**, embedded interpreter. Its public source is a strong reference.
  - SWIG-generated `App` wrapper layer (bindings between the scripts and the engine)
  - Miles Sound System (`Mss32.dll`) and Bink (`binkw32.dll`), both imported DLLs, not linked in
  - MSVC6 CRT and Dinkumware STL (`std::basic_*` RTTI)
- **RTTI:** only the std/CRT classes have it, so the game itself was built without `/GR`. Class identity has
  to come from vtables, constructors and strings.

## Approximate module map

Rough ranges, from which code refers to each module's identifying strings; the annotations in `src/` hold the exact ones.

| range (VA) | module | evidence |
|---|---|---|
| `0x401000`–`~0x73xxxx` | game + Totally Games `TG*` framework, SWIG `App` wrappers in roughly `0x55xxxx`–`0x6Exxxx` | `TG*` strings, `App.` strings, multiplayer `banlist`/`masterserver` near `0x6Axxxx`–`0x6Bxxxx` |
| `~0x740000`–`~0x786000` | Python 1.5.2 | `Py_Initialize` at `0x74A6xx`, list/tuple/string objects at `0x748`–`0x751xxx`, ceval/import/marshal at `0x758`–`0x777xxx` |
| `0x78CB70`–`~0x855760`, plus `0x86E3F0`–`0x86F720` after the CRT | NetImmerse 3.1 | its own RTTI registration (153 classes); application framework (command line, display-device dialog) at `0x7B6300`–`0x7BFCB0`; DirectX 7 renderer (`NiD3DRender`) at `0x7BFCB0`–`~0x7D84C0`; `NiObject` from `0x7D84C0`, `NiNode` at `0x7E3xxx`, `NiTriShape` at `0x7F1`–`0x80Cxxx` |
| `~0x850000`–`0x887FFF` | MSVC6 CRT + Dinkumware STL | entry point `0x85AC73`, STL exception strings at `0x857`–`0x858xxx` |

Ghidra (auto-analysis and the project's analysis passes): 28,255 functions, 331 imports. The count includes
thunks and fragments, so it overstates what the compiler emitted; bytes are the firmer measure.

## Progress

Counted by `python tools/decomp.py gate` (see `AGENTS.md`).

| module | matched under the rules | bytes matched | MATCH-PENDING |
|---|---|---|---|
| Python 1.5.2 | 1491 | 1491 | 0 |
| SWIG `App` wrappers (`game/AppWrap`) | 5488 | 5488 | 0 |
| Totally Games framework (`src/game`, other units) | 11261 | 11504 | 243 |
| MSVC6 C runtime (LIBCMT and LIBCPMT C members, `src/crt`) | 495 | 495 | 0 |
| MSVC6 C++ runtime (LIBCPMT and LIBCMT C++ members, `src/cpprt`) | 215 | 215 | 0 |
| NetImmerse 3.1 | 3706 | 3708 | 2 |
| GameSpy SDK (`src/gamespy`) | 134 | 134 | 0 |
| **total** | **22790** | **23035** | **245** |

`.text` built from source: 4,331,974 of 4,745,714 bytes (91.282%) under the rules; bytes matched: 4,568,401 (96.264%).
Compiler-generated static initialisers (`_$E`), counted apart: 60,271 of 60,275 matched, 4 MATCH-PENDING.
Counted as matched: 22,790 by the general rules, 0 by the user's ruling on the function itself (`RULED-MATCH`).
Open work: 28 functions not yet exact, 245 MATCH-PENDING, 0 that don't compile or resolve.
Behaves as retail (not byte-exact, never counted as matched): the functions open on 2026-12-28 pass
`tools/behave.py`, 24 of 28 with at least half of their code exercised; none differs. Those opened since are exact text under other headers. Refreshed on request (`python tools/behave.py --all`), not at every merge.
A pass can rest on few completed trials: most of some functions' trials end in a fault or at the step limit on both sides
(MetaVolumePolygonizer::FloodGroup: 1 of 40 completes).
Outside those counts: NetFile::GetFileChecksum (0x6A62F0, ORIGINAL-ASM, 73.1) isn't exact, and 15 pieces of code have no source: 12 of the game's
(some 70 bytes) and 3 of the CRT's assembly; `openwork.py gaps` lists none, since each is under 64 bytes.
MATCH-PENDING functions (exact bytes, held back by a [match] rule) are listed in `config/exceptions.md`; what is
open, by class and wall, is `python tools/openwork.py phases` and `triage`, the placeholder names still to give
`python tools/names.py --summary`, and the playtest sightings `docs/issues/README.md`.
ORIGINAL-ASM (listed apart, not counted): the 53 MASM objects of the CRT, and the annotated functions written with
inline `__asm` or as naked functions (compared, spliced by the gate when exact, not counted).

## Toolchain status

- [x] MSVC 6.0 SP5, portable install in `tools/vc6/` (not committed). Run `call tools\vc6env.bat` to set it up.
      - Base: Visual C++ 6.0 Enterprise disc 1 (X04-68511, image MD5 `711f996dc7ebc83455e997048a8c71e3`).
        Only `VC98\` and the `COMMON\MSDEV98\BIN` DLLs were extracted; the setup program was never run.
      - SP5: `vs6sp5.exe` (MD5 `971e5b1791ee90e6f397ec7fae520ba9`, valid Microsoft signature). Its
        `vc98\bin` was copied over the base, plus `msvcep.dll` installed as `C2.DLL` (12.00.8966, the Enterprise
        optimizer, as `sp598ent.inf` installs it). The RTM binaries are kept in `tools/vc6/_rtm_backup/`.
      - The C++ standard headers that the disc stores under 8.3 names were also copied to their real names in
        `VC98\INCLUDE`, as Setup would have done: `STREAMBF`→`streambuf`, `ALGRITHM`→`algorithm`, `FCTIONAL`→
        `functional`, `STDXCEPT`→`stdexcept`, `STRSTREM`→`strstream`, `XCEPTION`→`exception`.
      - Verified: `cl` 12.00.8804. Objects are stamped `@comp.id` prod 10 (C) and prod 11 (C++), build 8966,
        the same as the game's Rich header.
      - Not covered yet: 4 objects in the Rich header are prod 49, build 9044. `sp598ent.inf` lists a `vcpp.dll`
        13.0.9044 build of `c2.dll`, which is likely the Processor Pack. Only needed if those 4 units are targeted.
- [x] MSVC 6.0 SP4 compiler in `tools/vc6/_sp4/BIN` (not committed), for the Rich header's build-8799 objects.
      - Source: Internet Archive item `X05-86594`, `2000-08_X05-86594_X05-86829_vs6sp4.7z` (MD5
        `aa8654befa6a002947fc180b1bbaf59f`), a raw CD image (`vs6sp4.mdf`, 2448-byte sectors) converted to ISO.
      - From its `enu` tree, as `sp498ent.inf` installs them: `vc98\bin\cl.exe` (12.00.8804), `c1.dll` and
        `c1xx.dll` (12.0.8867), and `os\system\msvcep.dll` as `C2.DLL` (12.0.8799, the Enterprise optimizer).
        Verified: C++ objects are stamped `@comp.id` prod 11, build 8799.
- [x] Ghidra with the GhidraMCP plugin. The loaded program is the install's `stbc.exe`, which is identical to
      `orig/stbc.exe` (SHA-256 `f2e2a7da…3a383fbc`).
- [x] Compare, byte gate and rule checker: `tools/decomp.py` (see `AGENTS.md`)
