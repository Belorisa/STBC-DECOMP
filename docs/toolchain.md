# Toolchain, worktrees and Ghidra sync

Read this when a unit doesn't compile, when its flags or compiler are in question, when setting up a worktree, or
when syncing names into Ghidra. `AGENTS.md` is the project guide; this file holds the details it points to.

## Worktrees

`orig/`, `tools/vc6/` and `ref/` are not committed. A worktree needs `orig/stbc.exe` copied in,
and `tools/vc6` as a junction to the main checkout's copy
(`cmd /c mklink /J tools\vc6 C:\Recomp\stbc-decomp\tools\vc6`). Reference trees are read from the main
checkout: `C:\Recomp\stbc-decomp\ref\Python-1.5.2` is pristine upstream
(`https://www.python.org/ftp/python/src/py152.tgz`, SHA-256 `c6651472...ab6265`).

To remove a worktree, delete the `tools\vc6` junction first (`cmd /c rmdir <worktree>\tools\vc6`, which removes the
link only), then `git worktree remove --force <worktree>`: a recursive delete that follows the junction empties the
main checkout's compiler.

Don't use `git stash` in a worktree: every worktree shares one stash list, so a `git stash pop` after a stash that
saved nothing applies another lane's entry. Commit, or copy the files aside, instead.

## Object cache

`build`, `match` and `diff` reuse an object from `build/objcache` (per checkout) when its fingerprint matches: the
compiler, its arguments, the unit's source and every project file it reaches through `#include` (forced includes
too, and includes inside `#if` blocks, so the set errs on the side of recompiling). Files outside the repository and
the VC6 headers aren't followed. Entries unused for 14 days are pruned (a sweep at most once a day); deleting the folder is always safe. The gate
never reads the cache: it compiles every unit afresh into `build/gate`.

The rule checker caches the same way. A file's active lines (`cl /E`) are kept in `build/objcache` under the same
fingerprint (`.lines`), and each function's findings in `build/rulecache/` (256 shards by key, each rewritten only when one of its entries changed), keyed by a digest of everything the
check reads: `tools/rules.py` itself, the definition's text and line, the module's settings, the pristine upstream,
the active lines over the definition, the duplicated types and its class's vtable findings. Deleting either is safe,
and the gate reads neither: it preprocesses and checks every function afresh.

Three more files in `build/` only save repeated reading, and deleting any of them is safe: `includes.pkl` (each
file's digest and resolved `#include`s, valid while the file keeps its timestamp and size and no file under `src/`
was added or removed), `typedefs.pkl` (the duplicated-type table, valid while no source file changed) and
`similar_cache.pkl` (retail disassembly and features for `similar.py`). A cached object already in `build/obj` with
the cache entry's timestamp and size isn't copied again.

## Compilers and flags

- MSVC 6.0 SP5: `cl` 12.00.8804 with `c1`/`c1xx`/`c2` build 8966, matching the Rich header
  (`docs/project-status.md`). The portable install in `tools/vc6` is driven by `tools/vc6.py`. Nothing is linked: the gate splices the functions the
  comparator found exact into a copy of the retail image (`AGENTS.md`, "What a MATCH does not prove").
- Flags live in `config/project.json`, per source directory (longest prefix wins), with per-unit `overrides`. A
  module may set `"compiler"` to build with another VC6 compiler instead of SP5: `"rtm"` (`tools/vc6/_rtm_backup/BIN`,
  12.00.8168) or `"sp4"` (`tools/vc6/_sp4/BIN`: `c1`/`c1xx` 8867 and the Enterprise `c2` 8799, which stamps objects
  with the build 8799 that the Rich header gives for 147 C++ objects). A single unit may set its own compiler with
  `"unit_compiler"`: `"pp"` (`tools/vc6/_pp/BIN`) is SP5's front end with the Processor Pack back end, `c2` 13.00.9044
  (SP5's `cabs/os/system/vcpp.dll`, renamed `C2.DLL`). It builds the four "prod 49, build 9044"
  objects of `docs/project-status.md`, the sound units NiListener, NiSoundSystem, NiSource and NiProvider_Info: their EH tables put the unwind map first, they
  tail-jump, and their float compares test for NaN.
  - `src/python`: `/O2 /W3 /MT`, defines `NDEBUG WIN32 _WINDOWS USE_DL_EXPORT MS_NO_COREDLL` (a static build).
    `/MT`: errno is read through `_errno()` and `getc` is a call. `MS_NO_COREDLL`: `_PyObject_NewVar` takes two
    arguments and allocates itself.
  - `src/gamespy` (the GameSpy SDK, C): `/O2 /G6 /W3 /MT`, defines `NDEBUG WIN32 _WINDOWS`, includes `src/gamespy`,
    `src/gamespy/goaceng`, `src/gamespy/qr` (the game module includes the same three). `/G6` is the SDK's own: without
    it darray.c matched 5 of 19 functions, with it 19 (accepted on that evidence, user's ruling, 2026-11-16). The SDK calls the CRT's malloc and free, not the pools (no
    `TGMemory.h`). Unchanged lines of `upstream/gamespy-ign-2011/` (darray, hashtable) are exempt from R2, R4, R17.
  - Per-unit overrides (an `/I` override is relative to the repository root): `python/PC/import_nt` adds
    `/Isrc/python/Python` for `importdl.h`; `python/Modules/getbuildinfo` defines `DATE` and `TIME` as the
    original build's `__DATE__`/`__TIME__` ("Jan 17 2002", "03:24:04", the retail strings at 0x975E68 and
    0x975E74), which upstream `getbuildinfo.c` takes in place of the compiler's own.
  - `src/game`: `/O2 /W3 /GX /MT /FITGMemory.h`, C++, no `/GR`; defines as `src/python` (the wrappers include
    `Python.h`). Proven by the SWIG runtime and 1371 wrappers; `/GX` is required by the EH frames of inline header
    functions emitted in the unit (not byte-proven yet). `/FITGMemory.h` models the game-wide prelude that routes
    `malloc`/`free` to `g_kPoolManager`. `game/AppWrap` adds `/DSWIG_GLOBAL /DSTATIC_LINKED` (another unit calls
    the SWIG runtime). `game/TGFontGroup` adds `/Ob2`: its static initialisers have the `/Ob2` shape, the only game
    unit's that do (each `<iostream>` initialiser merged with its atexit at 0x743DB0 and 0x743DE0, the locale pair one
    function at 0x744670, the NiMain registrations without `jmp` stubs); with it and `<iostream>` its 9 functions
    still match, all 75 initialisers match, and 52 of them fall in retail's order against 47 (`comdat.py order`).
  - `src/netimmerse`: `/O2 /Ob2 /W3 /GX /MT` (`/Ob2` proven by NiMatrix3's inlining). NetImmerse shipped as
    separate libraries (Gamebryo 1.1.2's `sdk/*.LIB` exports name each class's library), and the inline level is a
    per-library setting, written as per-unit `/Ob1` overrides because the tree isn't split by library:
    - **NiAnimation** (the controllers, the keys, the key data, NiAnimBlender, NiKeyframeManager): `/Ob1`. Retail calls
      `ReplaceAnim` and constructors out of line that `/Ob2` inlines, and every unit of the library matches under
      `/Ob1`, the base key classes and NiSequenceStreamHelper included.
    - **NiOldParticle** (NiGravity, NiParticleBomb, NiParticleSystemController, the two colliders): `/Ob1`.
    - **NiMain**, **NiCollision**, **NiSystem** and the renderer: `/Ob2`. `/Ob1` on NiCollision loses matches in
      NiOBBNode, NiOBBRoot and NiTriIntersect.
    - **The `<iostream>` run's shape names a unit's inline level** (every NetImmerse unit includes `<iostream>`
      through `NiRTLib.h`): five functions (the locale guard and two init/exit pairs) under `/Ob2`, ten (the guard,
      its atexit and two quads) under `/Ob1`. NiForce and NiBox are `/Ob1` by their run's shape.
    - The Miles audio units **NiListener, NiSoundSystem, NiSource, NiProvider_Info** don't follow their library:
      `/Ob1`, the Processor Pack build. NiProvider_Info's run (its rtti quad 0x790CA0-0x790CFF before its code, the
      locale pair, the `<iostream>` quads and eight registration pairs 0x790E50-0x790FFA after it, its `.bss`
      0x99FE14-0x99FE43) has the `/Ob1` shape, and under `/Ob1` all of its functions and 30 initialisers match, the
      destructor testing the open flag itself (written as Close's body: Close is called from NiSoundSystem, so it is
      no header inline). NiOBBLeaf is NiCollision's `/Ob2`: its run (0x827ED0-0x827F4F, the registrations from
      0x827F50) has the `/Ob2` shape, and under `/Ob2` its 15 functions and 17 initialisers match.
    - `netimmerse/renderer/D3DTextureManager` adds `/Isrc/game /FITGMemory.h`: it is the only NetImmerse unit
    with C allocation calls, and they go to the pool manager (no NetImmerse code calls the CRT's malloc/calloc/free).
  - `src/crt`: the floating-point units, `crt/fpexcept`, `crt/ieeemisc` and `crt/util` (user's ruling, 2026-11-15) and
    the math functions `crt/floor`, `crt/ceil`, `crt/frexp`, `crt/modf`, `crt/ldexp`, `crt/fabs` and `crt/hypot`, add
    `/Op` (the ruling extended by the user, 2026-11-16, to the floating-point CRT units whose bytes show this pattern). The evidence is their bytes alone: every function of them matches with it, with FP results stored to frame
    temporaries and reloaded and FP comparisons reading their operands from memory (floor: 91.5 without it). VC6's CRT makefiles
    don't cover the floating-point tree, so there is no build record. `/Oa` was rejected: nothing else supports it.
  - `"auto_pch"` (a module's switch; on for `src/netimmerse` by the user's ruling of 2026-11-18 night, off for
    `src/game` since the ruling of 2026-11-20: the game units fit retail's order better without it; a module's
    `"auto_pch_units"` list turns it on for single units, under the ruling's two proofs: DamagePolygonizer by matches
    and section order; Nebula, PhaserProperty, PositionOrientationProperty, ViewScreenNode, PhaserGraphic,
    TractorBeamGraphic and ShieldPatchParticles (AtmosphereShockWave's EH state 3 inside the inlined
    NiVertexColorProperty constructor, SetBit judged possibly throwing; 35 -> 36, nothing lost) by retail's EH states and
    matches; BackdropSphere, which holds StarSphere too, by the same two (user's ruling, 2026-12-29: StarSphere::CreateMesh has
    retail's 8 EH states with it and 6 without, the cleanups of the inlined NiAlphaProperty and NiTextureModeProperty
    constructors; 62 -> 63, nothing lost, the functions' order 62 -> 54 of 62); TGModelPropertySet by matches, 15 -> 16 of 16, and section order, 14 -> 15; VisibleDamageBuilder by
    SubdivideTri, exact and pending, whose frame is retail's 0x154 only when NiPoint3's constructor (0x414540) is compiled
    after it, and by the initialisers' order, 46 -> 48 of 60, the functions' unchanged at 54 of 63; NiBinaryVoxelData by
    CreateEdgeLines, 78 -> 79 of 81, exact with its source unchanged, and by the initialisers' order, 34 -> 38 of 52, the
    functions' unchanged at 60 of 63; a doubt kept open, `docs/rulings-cases.md`; 36 units of the TG framework's Network, Model,
    ModelProperty, Python, Sound and System libraries, 20 game files
    with short include lists and the 224 that read GameHeaders.h first, by their initialisers' exact places alone (user's rulings, 2026-12-30)): build the module with VC6's automatic precompiled header, `/YX`, as the Developer Studio projects of the
    time did. It is on because retail's `_$E` stub and inline-copy placement fits it (an explicit `/Yu` contradicts
    it): over the whole tree it gains MetaVolumePolygonizer::CreateGridLinesNode, ViewScreenNode::SetOffTexture,
    PositionOrientationProperty::UpdateAxisLines, NiBezierRectangle3::CreateRectangle2 and NiFile::NiFile, and lost
    PhaserBank::GetArcPosition and GameSpy::ServerListCallBack, which are exact since the shared list ends the block earlier. The unit's leading include
    block is precompiled, and that changes where the compiler emits the headers' inline copies relative to the unit's
    own functions, which decides when an inline is known not to throw (an EH state) and where its out-of-line copy
    lands. Under the switch `cl_args` adds `/YX /Fp<pch>`. Each compile creates its `.pch` afresh beside its object
    (`build/obj/<unit>.pch`, `build/gate/obj/<unit>.pch`) and deletes it afterwards, so parallel compiles never share
    one. VC6 does reuse an existing `.pch` whose include list is a prefix of the unit's, and the precompiled block then
    ends where that list ends; it recreates one whose list is longer or differs (measured 2026-12-24). The block also ends
    at the unit's first declaration or at `#pragma hdrstop`. The fingerprint
    covers the flag through the arguments (with the default path `build/pch/<unit>.pch`); the `.pch` content follows
    from the headers it already digests. `cl /E` runs without `/YX` (`cl_args(..., pch=False)`). The trace tools
    (`c2trace`, `c2dbg`, `framemap`, `ctxscan`, `c2il`, `tools/ghidra/export_types.py`) pass the same flags with a `.pch`
    in their own work folders; `trial.py` compiles every variant of a `/YX` unit, the base included, from the scratch
    copy of the source, because the preprocessed text no longer shows where the precompiled block ends. The
    switch is the user's ruling (`docs/rulings.md`, "Build flags and precompiled headers").
  - `/Z7` and `/Zi` can change codegen with this compiler (3 of 41 functions in `listobject.c` were once seen to): never
    add them to a unit's flags. `framemap.py` compiles a diagnosis copy with `/Z7` under `build/framemap/`, never
    gated, and compares its code with the gated object's function by function (it warns when they differ).
- Codegen seen in game code: frame-pointer omission, `/GX` EH frames, 16-byte function alignment filled with
  `0x90`, string literals in `.data` (`/Gf`).
- **The flag sweep (2026-12-05) finds no unit flag and no per-function pragma that explains an open function.** It ran
  over the 457 open functions (DIFF; not ORIGINAL-ASM, PATCHED, MATCH-PENDING or declaration-sensitive) of 197 units
  (`tools/flagsweep.py`). Each recipe was applied alone against the unit's flags, and every annotated function of the
  unit was compared as `match` does.
  - `/G3`, `/G4`, `/G5`, `/GB`, `/Op-`, `/Gy`, `/GF` and `/Gf` give byte-identical code in all 197 units. `/Zp4` does
    in 191; in the other 6 it loses 32 matches. `/Gy-` is ignored by `cl` (D4002), so it was not run.
  - Every other recipe loses matches in almost every unit and gains almost none. The counts are units changed / units
    that lose no match / matches lost / matches gained:

    | recipe | changed | lose none | lost | gained |
    |---|---|---|---|---|
    | `/G6` | 197 | 3 | 7,897 | 2 |
    | `/Op` | 164 | 20 | 1,443 | 0 |
    | `/O1` | 197 | 0 | 10,438 | 0 |
    | `/O2 /Os` | 197 | 0 | 10,435 | 0 |
    | `/Oy-` | 197 | 2 | 10,569 | 0 |
    | `/Ob` swapped | 197 | 1 | 27,167 | 0 |
    | `/Oa` | 195 | 9 | 2,252 | 1 |
    | `/Ow` | 192 | 11 | 1,751 | 0 |
    | `/GX-` | 191 | 11 | 2,121 | 0 |
    | `/Zp1` | 177 | 8 | 3,619 | 0 |

    The units that lose no match under a recipe gain none either.
  - The three functions a flag makes exact are all register-class residues, and in each case the unit loses matches
    under that flag. STMenu::Resize is exact under `/Oa` (the unit loses 4): the alias assumption drops the frame
    home of `subPane->GetHeight()`'s inline temporary. TGIconGroup::GetIconScreenWidth and GetIconScreenHeight are
    exact under `/G6` (the unit loses 21): the P6 model's unpaired epilogue pops let the `fdiv` issue between them.
    Their cards say more (`--group flag-sweep`).
  - None of the 12 per-function pragmas makes an open function exact: `optimize` with `s`, `t`, `p` or `a`/`w` on,
    with `y` or `g` off, or `("", off)`; `inline_depth( 0 )` and `( 255 )`; `inline_recursion( on )`;
    `auto_inline( off )`.
  - The functions whose best recipe gains 3 points or more have a card entry each in group `flag-sweep`.

  To rerun it: `python tools/flagsweep.py --open build/flag_sweep/open.txt`, then
  `python tools/flagsweep.py --jobs 6 --list build/flag_sweep/open.txt --out build/flag_sweep/run` (about 35 minutes;
  a rerun skips what is recorded), then `--summary build/flag_sweep/run`.

## Report and lead tools

The verbs `AGENTS.md`'s adapter table doesn't list: reports and leads a lane reaches for when its task needs one. Each is a report unless its row says otherwise.

| verb | meaning | this project's command |
|---|---|---|
| `c2trace <function>` | the real back end's decisions for one function (an inline, register or frame wall becomes arithmetic): inline sites in visiting order with cost, budget left and verdict; `--regs` register candidates (named), priorities and choices; `--frame` the packer's locals, slots and offsets; `--cost` the front end's IL tuple count per statement, which is the inline cost (`--worth N`: the statements worth N); under each budget verdict what flips it; `--whatif` replays the inline arithmetic with a site added or removed or another own cost; `--retail` marks the callees whose out-of-line count differs from retail's; `--force NAME[#K]=REG` / `--force-retail` narrow register candidates to a register and score the result against retail (a diagnostic, never a match); `--why-retail` the pop order retail's registers need, each gap with the blocks behind it and the source changes worth it, checked by a compile with the priorities shifted (`--prio NAME#K=+N` by hand) | `python tools/c2trace.py 0x59A2C0 [--regs] [--frame] [--cost [--worth N]] [--whatif site=K,+1\|-1\|own=+N] [--retail] [--force count#2=esi \| --force-retail \| --why-retail \| --prio name_#1=+2]`, or a scratch `.cpp` and a function name (rules: `docs/c2-backend.md`) |
| `c2order <function>` | the deciding site of a schedule or operand-order difference: the first divergence's kind (reorder, x87 swap, base and index, register, float copy, frame); for a reorder the scheduler region and nodes, then the real scheduler rerun in retail's input order: INPUT ORDER (the ties and source lines to move) or NOT (the chain, a no-code node on it, the height, or a memory pair retail keeps in order, with the two accesses' alias facts and what would make them depend); for tied head loads, the variable ids retail's order needs (the allocator emits them in ascending id); `triage` prints the kinds only | `python tools/c2order.py 0x6DC490 [--verbose]`, `python tools/c2order.py triage <addr>... \| --group G [--open]` (rules: `docs/c2-backend.md`, "Scheduling") |
| `c2keys <function>` | the symbol keys behind an operand-order wall: the back end's allocation stream for one function (each symbol with its class, creator and phase: reader, inline expansion, optimiser), replayed through the allocator model and checked key for key, each comparison the keys decide with the creation of every leaf, and `--flip` the stream edits (k more allocations at a point, a symbol fewer, a first reference moved) that reverse given sites, replayed, with what else each flips; `--variant` traces a candidate definition | `python tools/c2keys.py 0x5B88E0 [--flip S21[,S26]] [--site TEXT] [--stream] [--retail] [--variant FILE]` (rules: `docs/c2-backend.md`, "The symbol keys: the allocator") |
| `schedwant <function>` | the scheduler's inverse: per region whose order differs from retail's, the first diverging pick (what was ready, the two priorities or the earliest cycle) and the smallest change of the traced graph that makes a replay of the scheduler give retail's order, as a class (tie, tie-loads, memory, height, latency, nocode, cut81, cut, registers, input) with its source levers (tie-memory: a tie a memory edge makes); `--probe` checks a tie on the real scheduler, `--trial` traces a variant and says whether the pair now goes in retail's order, `--edges` dumps a region's nodes, edges and latencies (a report: it never edits `src/`) | `python tools/schedwant.py 0x4E75B0 [--region N] [--verbose] [--probe] [--trial v.cpp] [--edges] [--json F]` (rules: `docs/c2-backend.md`, "Scheduling", "The inverse") |
| `branchload <function>` | a read of memory on the other side of a branch: retail's in the block before a conditional jump, ours' in the block after (`retail-above`), or the reverse (`ours-above`); blocks paired by their branch mnemonics; the case the 2026-11-24 ruling closes (`docs/rulings.md`); `--open` runs at the start of every round, in the orchestrator's triage (user, 2026-11-24) | `python tools/branchload.py 0x59A2C0 [...]`, `--open [--min S]` for every DIFF function of the report |
| `missingvalue <function>` | a register wall: the values retail keeps in a callee-saved register that ours has no saved-register value for (and the reverse), each with what sets it, its uses, the calls it lives across, the form it has on the other side and our source lines, from framemap's values and alignment; `--census [--wall W]` runs every open function of a wall and groups the values by signature in `build/missingvalue/census.txt`. A report | `python tools/missingvalue.py 0x53A930` |
| `asmfind` | an instruction shape (a lever key's syntax, with masks) searched in retail's code of the matched functions (`--all` every status, `--ours` our objects): each site with its function, status and unit, and the source line that produces it (from a `/FAsc` side compile, checked byte-identical) | `python tools/asmfind.py "mov dword ptr [r32 + disp], 0x01010101" [--all\|--ours] [--unit U] [--limit N] [--count] [--no-lines]` |
| `declorder <function>` | a frame or register wall decided by declaration order: the function compiled with each run of its local declarations reordered (meaning kept: a dependency, a call or two class objects keep their order), nearest orders first, scored masked through `trial.py`'s fast path, the best given `match`'s verdict; an exact order is honest source (the order is the programmer's choice) | `python tools/declorder.py 0x4AE0C0 [--max 300] [--calls] [--show N]`, `--open [--wall register] [--min S] [--budget MIN] [--apply --skip PATH]` |
| `storescan` | open functions where ours writes a member in place (`or/and/add/sub/xor [mem]`) or once more than retail, which stores it once with a `mov`: a conditional assignment for a `\|=`, one store after a fallback (a lead list) | `python tools/storescan.py [--unit U] [--min S] [--show N] [--json FILE]` |
| `callset` | which inline callees retail and ours disagree on across the open functions: the header bodies to check first | `python tools/callset.py [--min-score N] [--callee NAME\|ADDR]`, `callset.py fn <addr>` |
| `inlinewant` | one inline wall's solution space: records the function's trace afresh, aligns retail's out-of-line calls to our sites (in, out, or "either" where the alignment is ambiguous), checks that the replay reproduces our verdicts, then the windows of own cost, a callee's cost, top-level sites, units spent before the first differing site or a nested share that give retail's verdicts at all sites at once, alone and in pairs, and one line to act on (`docs/levers/inline.md`, "Reading inlinewant's line") | `python tools/inlinewant.py 0x4E60C0 [--no-pairs] [--seconds S]`, `--walls [--only 0xA,0xB] [--cached] [--json F]`, `--case FILE` |
| `evidencefit` | per open function (DIFF and MATCH-PENDING): what retail measurably needed (inlinewant's windows, the cards' `inlinewant:` lines, callset's out-of-line differences, the wall) and the candidates evidence shows existed, each tagged by kind (retail-call, nocall, AnimOnly, sibling, similar; pool: retail copy, matched tree, lineage, DamageTool, SWIG) and by fit (yes, no, unchecked against the number), or "no evidenced candidate"; the summary by wall says which functions have an evidenced answer to try before a lane starts (report only; no compile unless `--refresh`) | `python tools/evidencefit.py <addr>... \| --all [--wall W] [--min-score N] [--fit-only] [--brief] [--summary] [--json F]`, `--history DATE`, `--as-of COMMIT <addr>` |
| `behave` | differential behaviour: retail's bytes and ours run side by side in an x86 emulator on the same seeded inputs and memory; per function `equivalent` (every trial agreed on the writes outside the stack, the calls, the return and the preserved registers), `differs` with the smallest differing trial, `differs?` (only after a call the stub couldn't fill an out-parameter for) or `inconclusive`, an equivalence that reached under half of a body marked weak, boundary-directed follow-up trials after the seeded ones; the summary by wall and score band says which open functions are codegen walls that behave like retail and which compute something else (a report; needs `unicorn`) | `python tools/behave.py <addr>... \| --all [--wall W] [--trials N] [--follow F] [--min-reach R] [--seed S] [--budget B] [--json F] [-v]`, `--matched N`, `--mutate N` |
| `callcost` | over whole-unit inline traces (`c2trace.py <unit> --all`): one shared inline's cost changed at every site against retail's call sets (open functions closer or further, matched ones that move), or each open function's own-cost window for retail's counts | `python tools/callcost.py callee NAME [--deltas=-12..12] [-v]`, `own [--range N] [--callee NAME]`, `units` |
| `sdkdebug` | the SDK's debug NetImmerse 3.1 (AnimOnly.exe): asserts with the original file and line, the original files' function runs, pairs with our functions, our units compiled at /Od against its bodies (an inline's or a statement's spelling the release bytes can't settle) | `python tools/sdkdebug.py [asserts \| files \| map \| fn <addr> \| od \| cmp <addr> \| find <scratch.cpp> \| rtti]` |
| `sibling` | other builds of the same code as siblings (the demo, the SDK's ModelPropertyEditor, DamageTool, STBCExporter): paired functions side by side, call sets that differ, sibling-only helpers; per open function, which siblings side with retail's call set against ours; DamageTool's decorated names against ours, overload sets whole, with the ones retail contradicts apart (`config/damagetool_signatures.txt`); DamageTool's original objects against our units | `python tools/sibling.py [callsets [--open] \| new \| fn <addr>] [--build demo\|mpe\|damagetool\|exporter\|all]`, `open [--strong] [--unit RE]`, `syms [ADDR ...] [--all]`, `objects [--unit RE] [--min N] [--json F]` |
| `ctxscan` | a frame/register flip that moves with the declarations a unit sees: the counts of dummy declarations before the function that give retail's bytes (a report; it never edits `src/`) | `python tools/ctxscan.py 0x554040 [--top] [--range 0 63]` |
| `c2imm` | why a declaration count flips a function: the global allocator's immediate table (64 buckets by value or symbol number), the ids the webs take from its free list, the k at which they change, the web pair tied in the frame list or schedule that decides the bytes, and (`--measure`) every k compiled against the prediction (a report; it never edits `src/`) | `python tools/c2imm.py 0x59D5B0 [--top] [--k K] [--pair A/B] [--probe typedef] [--measure]` |
| `c2memo` | a branch target that flips with the checkout path or a header name: the jcc threading memo of C2 (the last retargeted branch and label, by address, never cleared), each check's verdict (`SKIP` = refused), the same-shape pairs at risk, and (`--force`) whether forcing the coincidence changes a function's bytes (a report; it never edits `src/`) | `python tools/c2memo.py game/ModelHelpers [--force 0x45CD20]`, `--all [--jobs N]` |
| `dupescan` | unmatched functions and gaps whose retail bytes (relocations masked) equal an already-matched function's: free matches | `python tools/dupescan.py [--kind diff\|claimed\|gap] [--tier exact\|shape] [--json F]` |
| `nocall` | retail copies of a unit's own helpers that nothing calls (every caller inlined them), with the unit's open callers whose retail body holds the helper's referents: callers that should call the helper instead of writing it out | `python tools/nocall.py [--unit U] [--all] [--gaps] [--json F]` |
| `c2il` | whether two spellings give identical IL, the same code, or different code (proves a readability edit byte-neutral); `--rev` compares a unit as it compiles at a revision (its headers too) against the working tree, `changed` every unit an edit reaches (a header rename) | `python tools/c2il.py compare <unit\|0xADDR> A [B]`, `compare <unit> --rev REV`, `changed [--rev REV] [-j N]` |
| `rename` | a tree-wide rename of a class's member, method, virtual slot (every override) or a method's parameter: whole tokens scoped to the class family, decorated names in annotations updated, other classes' same names left alone, unsure sites listed; writes `src/` only, then runs `c2il changed --rev HEAD` and undoes its own edits when that fails (`--keep` leaves them) | `python tools/rename.py Class::old new [--dry-run] [-v] [--no-check] [--keep]`, `rename.py "Class::Method(param)" new` |
| `linkcheck` | a link dry-run over the compiled objects: duplicate definitions and unresolved externals (report only) | `python tools/linkcheck.py [--top N] [--all]` |
| `clanglint` | clang-cl as a linter over the game and NetImmerse units (VC6's headers, each unit's defines): a function that falls off its end, an integer used as a pointer, a member hiding a base virtual, delete without a virtual destructor, constructs clang rejects (report only; VC6 compiles the bytes) | `python tools/clanglint.py [UNIT ...] [--module DIR] [--list] [--flag F] [--all] [--json F]` |
| `compiledb` | `build/compile_commands.json` (clanglint's clang-cl commands, one per compiled unit) and a root `.clangd` with diagnostics off, so clangd (an editor, or Claude Code's LSP tool) can go to definitions and find references; per tree, run in each worktree. Navigation only: clang's errors on VC6's dialect are hidden, type findings stay clanglint's | `python tools/compiledb.py [--diagnostics] [--no-upstream] [--check UNIT]` |
| `eaxcheck` | functions declared `void` whose callers read EAX after the call in retail: a return type modelled wrong (report only) | `python tools/eaxcheck.py [--callee ADDR] [--json F]` |
| `funclets` | annotated destructor copies (`??1`) that only bodies call while another copy of the same name is reached only by unwind funclets: a suspect for the destructor's inner callee with identical bytes (`~NiTList` against RemoveAll; report only) | `python tools/funclets.py [--all] [--name TEXT]` |
| `twins` | identities that rest on bytes another function shares: one name reached at two addresses from one unit (funclets named by their parent through the EH tables), one address reached under two names by matched code (`--aliases`, from build/obj), a caller that calls a twin of retail's callee, a funclet into a non-destructor, and every reference to an address with its function (`--who`); report only; `decomp.py build` prints its `--aliases` result and every C++ name annotated at two or more addresses as `IDENTITY WARNING` lines (a warning, never a failure: user's ruling, 2026-11-24) | `python tools/twins.py [--aliases] [--unproven] [--groups] [--name TEXT] [--who ADDR]` |
| `ehcompare` | the EH data of every compiled function against retail's grouped `.text$x` (from 0x870FB6): each unwind funclet, catch block and handler stub placed through the prologue's `push offset handler`, compared with its relocations resolved (a callee by its annotation, else `referent`), and the FuncInfo's states and try blocks; a state whose action or `toState` differs is a local declared in another order or missing, a funclet whose destructor differs a wrong local type. `--names`: what each destructor name of the exact functions' funclets reaches in retail, against its annotation (unannotated targets, disagreeing identities). Funclets are not counted (the user's ruling); report only | `python tools/ehcompare.py [--unit U] [--addr 0xADDR] [--all] [--names]` |
| `typecensus` | type signals counted ours against retail per function: signed/unsigned jumps, sar/shr, movsx/movzx, 16- and 8-bit operands, cdq/idiv, imul, count-down dec, compares with a constant; only the classes that differ are printed (a lead for a misread type; report only) | `python tools/typecensus.py <addr>... \| --open [--min N --max N] [--unit-prefix game/] [--only jsign,juns,w16]` |
| `linkready` | how far a real link of the objects is from retail's layout: each unit's code sections against retail's order and offsets, its `.data`/`.rdata`/`.bss` against retail's placement, the data's object order against the code's, and the externals a link couldn't resolve (report only) | `python tools/linkready.py [--unit U] [--list text\|data\|order\|unresolved] [--json F]` |
| `replay` | record and replay: real inputs of the open functions captured from the source-linked game under Frida (registers, arguments, exactly the pages the emulated runs touch, the live call's callee returns), replayed through retail's bytes and ours with `behave`'s comparison; per function equal / differs / inconclusive over the captured calls (a report; captures stay under build/replay/) | `python tools/replay.py capture [--seconds N] [--esc T ...] [--load SAVE] [--matched N] [--functions A ...]`; `python tools/replay.py run [FILE] [--addr A ...] [--seeded] [-v]` |
| `sourcelink` | the whole tree linked by VC6's LINK.EXE into a runnable stbc.exe under build/link/ (every compiled object, exact or not, in retail's object order; VC6's LIBCMT and system import libraries; generated import libraries for Miles, Bink and DirectInput 7; the tree's DirectX 7 GUIDs), optionally started from a copy of an installed game under `crashprobe` (exceptions named against the link map, OutputDebugString lines, Escape to skip the intro); every link records the commit and uncommitted paths it was built from (`build/link/source.json`, the `linked from` line) | `python tools/sourcelink.py [--no-build] [--require-clean] [--install DIR] [--run SECONDS]` |
| `crashprobe` | a linked stbc.exe started under Frida: every exception with registers, the faulting function from the link map and a fuzzy backtrace, OutputDebugString lines; Escape, screenshots, a save loaded, a lost device and call counts of the open functions at given times, all confined to the spawned process (a report) | `python tools/crashprobe.py [EXE] [--seconds N] [--esc T ...] [--shot T ...] [--load SAVE [--load-at T]] [--lose T ...] [--cover [FILE]] [--map MAP] [--max N]` |
| `dataextent` | annotated data whose extents overlap: a datum inside another's (a member annotated as a global of its own), two data at one address, a datum whose type runs over the next annotated datum; each sized by its type (CodeView, else the decorated name), not by the object's spacing. The gate runs it on its own objects and fails on any finding; one whose outer size is only the object extent is a warning (user's ruling, 2026-11-29) | `python tools/dataextent.py [--kind inside\|same\|over\|unmeasured] [--all] [--no-compile] [--json F]` |
| `layoutcheck` | our class layouts against retail's code: member access widths, signedness and float/integer, member calls by class, allocation sizes, vtable lengths (report only) | `python tools/layoutcheck.py [--class C] [--check member\|size\|vtable] [--weak] [--json FILE]` |
| `vtslots` | each declared virtual against retail's vtable slot by slot: our slots from CodeView and a vcall-thunk probe (`&Class::Method` compiled with the owning unit's flags), retail's slot targets named by the annotations; moved, wrong or missing overrides, classes whose slots differ between units, and unidentified slot targets with the name our slot gives them (report only) | `python tools/vtslots.py [--class C] [--all] [--leads] [--no-probe] [--json F]` |
| `advisory` / `finish` | the readability backlog: advisory findings by rule, unit or class; the finished units it can be cleaned in | `python tools/openwork.py advisory [RULE] [UNIT\|Class]`, `finish [N]` |
| `names` | the evidence a name could come from, for each placeholder of a class or unit (a report; it renames nothing); DamageTool.exe's classes, enums, static members and methods our source doesn't use | `python tools/names.py ShipClass [--direct]`, `--summary [--list direct]`, `--damagetool [Class ...] [--json]` |
| `swonpair` | TG framework name leads from SWON's Placement Tool build (VC7.0, `docs/evidence.md`): the `TG*::Method` names and Hungarian members its strings give, per class or original source file, beside our placeholders (a report; pairs are checked by hand) | `python tools/swonpair.py classes`, `class C`, `members C`, `file TGX.cpp` `[--tsv F]` |
| `vtable_ids` | retail identities read through vtables: slot i of a compiled vtable (build/obj) names the function in slot i of the class's retail vtable (`config/vtables.txt`); unambiguous ones proposed, conflicting annotations listed (writes `config/symbols.txt` only with `--write`) | `python tools/vtable_ids.py [--write]` (after `build`) |
| `od_names` | the /Od frame order of a scope's named locals (VC6's front end orders them by a hash of the name) and the fewest renames that give a target order, for matching AnimOnly's debug frames | `python tools/od_names.py NAME ...`, `--order N1 N2 ...`, `--solve "var:decl=cand,..."`, `--table SPEC` |
| `localpaths` | not a command: the module every tool reads machine paths to evidence outside the repository from (`config/local_paths.json`, overridden by `STBC_PATH_<KEY>`) | `localpaths.get("animonly")` |
| `sensitive` | the declaration-sensitive functions in the last build: status, score, kind of diff, byte state, and whether the list records that state | `python tools/decomp.py sensitive` |
| `toolchain` | `tools/vc6`'s digest (every file's path and content) against `config/toolchain.json`; the gate fails on a difference; `--record` writes the digest (the user's decision, on main) | `python tools/decomp.py toolchain [--record]` |
| `rename_resolve` | the rebase conflicts of a naming lane: each unmerged file under src/ where one side is a rename and nothing else is rebuilt from the other side under the new names and staged; lines holding a name renamed only in places are listed; other files are left unmerged | `python tools/rename_resolve.py [--dry-run] [checkout]` |
| `export_public` | refresh the public export from a private commit: the runtime left out (its functions named in `config/symbols.txt` from the build report), baseline and exceptions pruned, the user's scratch paths scrubbed and refused if any remain; stages only: gate and commit in the export tree, push on the user's word | `python tools/export_public.py [--rev main] [--export C:/Recomp/stbc-export]` |
| `levercheck` | the lever entries whose cited examples disagree with the functions' status, and whether a lever audit is due (every 9 lane merges) | `python tools/levercheck.py [due] [--json F]` |
| `accessorscan` / `idiomscan` | direct member accesses that go round the class's own accessor or setter, plain ones and their variants: lead lists | `python tools/accessorscan.py`, `python tools/idiomscan.py` |
| `c2float` | why a float is copied through the FPU or with integer moves in one function | `python tools/c2float.py game/EngPowerCtrl HandlePowerChange` |
| `flagsweep` | asks whether a function is exact under another compile recipe. Each unit is compiled once per flag recipe (`/G3`-`/G6`, `/GB`, `/Op`, `/Op-`, `/O1`, `/O2 /Os`, `/Oy-`, the `/Ob` level swapped, `/Oa`, `/Ow`, `/Gy`, `/GF` on and off, `/Gf`, `/GX-`, `/Zp4`, `/Zp1`), each alone against the unit's flags. Every annotated function is compared as `match` does (`trial.py`'s `MatchScorer`), with the matches the unit loses or gains under the recipe. Each listed function is also compiled in a scratch copy with one of 12 pragmas around its definition (`optimize`, `inline_depth`, `inline_recursion`, `auto_inline`), against a copy with its standing pragma lines removed. It runs parallel and resumable (`units.jsonl` and `functions.jsonl` in the result folder). `--summary` lists exact recipes and gains, `--open` writes the open list, and `--diff` shows a function under extra flags against the unit's flags or retail (`//Oa` from Git Bash). A hit is a diagnosis, never a match: flags are the user's (findings: "Compilers and flags") | `python tools/flagsweep.py --jobs 6 --list FILE --out DIR`, `--summary DIR [--gain N]`, `--open FILE`, `--diff ADDR //FLAG... [--retail]` |
| `units` | unit boundaries against retail: static runs inside a unit's code, units split by others' code, definition order | `python tools/units.py [boundaries\|scattered\|order] [UNIT]` |
| `comdat <unit>` | where retail kept a unit's inline and template copies, and the unit's emission order against retail's | `python tools/comdat.py <unit> [lo hi]`, `comdat.py layout <unit>`, `comdat.py order <unit>`, `comdat.py census` (the count over every game and engine unit; the merge and a lane's check print it beside main's, with the units where it rose, and never stop on it) |
| `statics` | renumber and place `_$E` static initialisers; the units whose initialisers stand out of retail's `.CRT$XCU` order (the include order), against the list of the known ones | `python tools/statics.py renumber`, `place-all [--write]`, `order [<unit>...] [--check]` |
| `annotate-inlines` | annotate claimed functions already inline in their header | `python tools/annotate_inlines.py [--apply]` |
| `trace` | runtime leads | `python tools/trace.py` |

## Tools in detail

The options and procedures behind `AGENTS.md`'s adapter table.

- **`diff`** (`decomp.py diff <function>... [--list FILE] [--summary] [--size N]`): one function prints its
  side-by-side diff. Several (positional, and one address or name per line of `--list FILE`, `#` starts a comment)
  share one load: the lock is taken once, the units that hold them are compiled once, and each diff follows a
  `=== <function> ===` header (a function that isn't annotated prints its error and the rest go on; the exit code is
  1). `--summary` prints one line per function instead: address, name, status, score, the first differing
  instruction pair (ours `vs` retail, `-` for none) and the wall class `walls.py` reads. A session costs about 7
  seconds of loading and each further function under half a second, so triage lists go through `--list`. The load
  reads `build/scan.pkl` (each file's annotations, kept while its timestamp and size and `decomp.py` are
  unchanged; deleting it is always safe).

- **`packet`** (`tools/packet.py <addr> [<addr>...] [-o build/packets]`): the source, the PARKED note, the card, the
  diagnosed diff, the closest levers, the callees by name, a matched function of the unit, the class declaration and
  Ghidra's decompilation; for a claimed function, its declaration and the retail assembly with names. For an
  address with no annotation and no claim, a gap packet: the extent (Ghidra's function there, else a scan to the
  first return before the next known address), retail's assembly with names, its callers (direct calls, and stored
  pointers outside `.text`: vtable slots), its callees, the annotated functions before and after it with their
  units, the closest matched functions and Ghidra's decompilation. Lever entries whose `{asm: ...}` key occurs in the
  function's diff are quoted first (docs/levers/README.md, "How entries are written"). Several
  addresses in one call share one load (about a second each): write a lane's packets in one go.
- **`c2trace`** (`tools/c2trace.py <unit|0xADDR|scratch.c[pp]> [name] [--regs] [--frame] [--sched] [--temps] [--cost [--worth N]]
  [--operands] [--addr] [--all] [--list] [--raw] [--flags "..."] [--header-override HEADER=FILE ...] [--margin N] [--whatif EDIT ...] [--retail]
  [--recorded JSON] [--force NAME[#K]=REG ... | --force-retail]`): compiles the unit with its own flags under a small Win32 debugger (`tools/c2dbg.py`: int3 bytes written
  into CL.EXE's memory once C2.DLL loads, so `tools/vc6` is never modified) and prints what the back end decided for
  the functions whose undecorated name contains `name` (an address takes its annotation's unit and name). Default:
  the inline driver, one line per call site in the order it visits them (depth first, IL order) with the callee's
  front-end cost, the budget left, the verdict and its reason, and each expansion's nested share
  (`left / sites not yet visited`) and what it consumed; a site's `inline_depth` is shown when it isn't 8. `--regs`
  adds the global register allocator: each candidate as it is popped (its source name when it stands for a local or
  parameter, kind and id, priority, spill cost, references, allowed registers) and the register given with the costs
  the chooser compared; a candidate without a name is the back end's own (an induction variable, a common
  subexpression). `--frame` adds the frame packer: the locals left in memory in the order it visits them (name, size,
  references), the slots it leaves (size, references, sort key, members) and each local's final offset, or "nothing
  to pack" when every local is fixed. `--cost` prints the front end's cost of the function, the IL tuples C1XX
  emitted for it (its opcodes counted, then one line per statement): compare two spellings of a body to see which
  costs more; `--worth N` then lists the statements worth exactly N tuples and the adjacent pairs summing to N (the
  statements are cut at a discard, return, jump, branch or sequence point: a heuristic, the IL has no statement
  marks), the candidates when the trace says a site needs N units. Under a site the inline trace prints what its
  verdict needs to flip (`-> rejected: needs >= N more units here (...)` at every budget rejection, `-> inlined: flips
  with >= N fewer units here (...)` at an expansion whose margin is below `--margin`, default 10): at the top level
  in own-cost units, at a nested level as the share it comes from (`>= X more left at [i/n] above, or K fewer sites
  from there on`; `K more sites after it there`). Every inline trace is recorded in
  `build/c2trace/<unit>--<name>.trace.json`. `--whatif` replays the driver's arithmetic on that record without
  compiling the edit: `site=K,+1[,cost=N]` adds a site before position K (`K.J` inside the expansion of site K; cost
  24, free, unless given), `site=K,-1` removes site K, `own=+N`/`own=-N` changes the function's own cost; it lists
  the sites whose verdict flips (a site that flips to expanded takes its copy's sites from another expansion of the
  same callee in the record, else says they are unknown) and first warns if replaying the record disagrees with the
  compiler. `--retail` (an address target) sets the trace's out-of-line sites against retail's calls per callee from
  `tools/callset.py` (callees paired by decorated name), marks the callees whose counts differ and names the sites of
  ours that can account for the difference (the tightest expansions when retail calls more, the nearest rejections
  when it calls fewer); a callee without an address shows `?`, and retail's calls to code without an identity are
  listed beside them as leads. It reads `build/report.json` and `build/obj`, so `match` the unit first (a count that
  disagrees with the trace is flagged as a stale object). `--recorded JSON` runs `--whatif`/`--retail` on a saved
  record. A `.c`/`.cpp` path is a scratch file compiled with `--flags` (default
  `/O2 /GX`); in Git Bash set `MSYS_NO_PATHCONV=1`, or `--flags "/O2"` is rewritten into a path and the file is
  compiled without optimisation (no register or frame output); write the scratch path `C:/...` (a `/c/...` path
  is converted). `--temps` adds the expression temporaries' registers (`tools/c2temps.py`; rules in
  `docs/c2-backend.md`, "Temporaries"): each regasg pick (`sub_1073C97C`) in walk order with the tuple's index, the
  temporary's id and register, the path (`pref`, `rotation`, `first-fit`, or the fallback routines met), the cursor
  before and after, the preference, the registers whose conflict sets hold it and the map's occupants, and the
  instruction as the allocator left it; then the split pass (`sub_107337EC`) block by block, backwards: each pick of
  `sub_1073A0FD` with its round, the cursor, the live registers, the registers the function doesn't use yet, and the
  operand it split or "no operand split (the cursor moved anyway)". A pick the rules as read would have made
  otherwise is marked `MODEL DISAGREES`. With the environment variable `C2TEMPS_DUMP=1` every tuple of the function
  is listed before and after regasg. `python tools/c2temps.py validate <addr>...` checks the rules and lines the picks
  up with the compiled code of matched functions; `diverge <addr>...` lines our code up with retail's (registers
  masked, a branch's target compared through the line-up) and prints first the earliest difference of any kind (an
  instruction more or fewer, an instruction moved, the same instructions in another order, a float copy through the
  FPU against integer moves, operands swapped, a branch reaching another instruction, a register), then the first
  register difference, marked when it comes after the earliest one (then often its consequence), with the pick
  behind it, the cursor positions that would give retail's register and, for a rotation pick, the lag check: whether
  retail's register is what the pick gives without rotating (first fit, the cursor left in place) or from one cursor
  step back or on, and whether every later rotation pick lined up lags or leads ours by one step. Picks are lined up
  with instructions by position (a longest common subsequence in tuple order; a frame slot is told apart by its
  offset from the entry esp, the stack depth taken out, and a named local's offset is learnt from a first pass), not
  by the instruction's shape alone. `census <addr>... [--json F]` runs `diverge` over a list and counts the functions
  by the earliest difference's kind (a register one by the pick behind it), and lists those whose later picks all lag.
  Tests: `tools/tests/test_c2temps.py`. `--sched` adds the instruction scheduler (`tools/c2sched.py`): per region the input order (each
  instruction's sequence number, height, memory-read bit and priority), then each pick cycle by cycle (U and V slot)
  with the instructions it passed over and why (not ready until a later cycle, and the predecessor that bounds it; no
  V pairing), and what decided it against the next ready instruction behind it (a tie broken by input order, or the
  priority gap in heights), then the output order and the instructions that moved against the input. Under the
  input order it lists the region's memory accesses as the graph builder recorded them (read or write; an indirect
  access's alias class with its points-to bits, the locals it may reach, and the part of a refined class; a
  variable's kind, flags and storage) and each pair the disambiguation was asked about, with its answer (`MAY ALIAS:
  edge` or `independent`); a variable missing from the list is not address-taken and is ordered like a register
  (`docs/c2-backend.md`, "Memory dependences").
  `--operands` adds the global optimiser's commutative operand sort (`tools/c2operands.py`): each distinct comparison
  the sort made in the function, the two operands (a variable by its name and symbol number, anything else by its
  IL opcode) with their weights as height, size and hash, the one that goes first on the left (`=` a tie); the
  heavier operand is computed first, so an x87 operand-order wall reads as which symbol number is higher
  (docs/c2-backend.md, "Operand order of commutative operations", after bw1-decomp's reading).
  `--addr` adds the two-register addresses (`[base+index+disp]`, `tools/c2addr.py`): each one the address matcher
  builds in the function, labelled S1, S2..., with its final registers, the two operands the sort compared (each hash
  taken apart down to its symbol numbers), the nearest symbol-number shifts that reverse them, and a table of the
  shifts at each numbering point that flip which sites (docs/c2-backend.md, "Base and index of a two-register
  address"). An operand rewritten in place by a later pass prints the pass instead.
  `--header-override HEADER=FILE` (repeatable) compiles the unit with a repository header replaced by a scratch copy:
  the header's directory is shadowed in `build/c2trace/override/` and takes its place in the include search (the
  unit's own source too, when it sits there), so a header edit is measured without touching `src/`. SP5 units only;
  about 5-20 s a unit. The rules it reads are in `docs/c2-backend.md`.
  `--force NAME[#K]=REG` (repeatable; an address target) narrows a global-allocator candidate's allowed registers to
  REG when it pops and lets the chooser do the rest (`tools/c2regs.py`; docs/c2-backend.md, "Forcing a register"). A
  candidate is named by its source name, or `const`, `temp`, `var` for the back end's own, and `#K` its pop rank among
  those (no rank: all of them); a register outside its allowed set is refused and the reason printed (not allowed
  from the start, taken by an interfering candidate that popped earlier, or the candidate left in memory). It first
  recompiles build/obj's object, compiles the unit unforced twice into `build/c2dbg/` and checks that the object
  equals build/obj's byte for byte (the COFF timestamp aside) and that the candidates' names, ranks, priorities and
  spill costs agree across the two; when either fails it refuses to report scores. Then it compiles forced, scores
  the function in both objects as `decomp.py match` does (tools/trial.py's MatchScorer, about 7 s to load the units;
  the masked pair, on the old scale, is printed beside it, and a forced compile exact only under the mask is printed
  `masked-exact, but match says ...`), names walls.py's class and the
  residue (address order, registers only, order only, order and registers, instructions) and gives a verdict:
  `exact` (forcing alone closes it: a global-allocation wall, a lead for a later lane), `better`, `unchanged`
  (identical bytes), `same score`, `worse` or `force-refused`. `--force-retail` takes the forces from `framemap`'s
  callee-saved table: every value it names (a local, `this`, `constant N`) is paired with the retail register most of
  its aligned instructions use, and every candidate of that name in our register is forced to it (values named only
  by a source line's text are skipped and listed); when every forced candidate already has its register the verdict
  is `agrees` and no forced compile runs. The record goes to `build/c2trace/<unit>--<name>.force.json`. The forced
  object is never gated and `src/` is never touched.
  `--why-retail` (an address target) answers what the priorities must become for retail's callee-saved registers:
  it compiles unforced under the debugger with each block's contribution to each candidate's priority recorded
  (`sub_10724B25`, per pass: the driver reprioritises after a candidate goes to memory), checks the object against
  build/obj's and that the block sums give every popped priority, takes retail's registers from `framemap`'s pairs
  (a value framemap names no candidate after, such as a reload, goes with the candidates in that register), and
  turns them into pop-order constraints: of two candidates that could each have had the other's register, held
  different registers unforced and whose order no earlier holder or chooser cost decides, the one retail gives the
  earlier register of the order table must pop first. For each constraint it prints the gap (priority, then the
  later last write breaking a tie), a table of the blocks both count in (source lines, weight w, K, each one's
  contribution) and the single changes worth the gap, smallest first (a reference more or fewer, a live range not
  crossing a block, one more or fewer candidate referenced in a block). Then it compiles with the planned priority
  raises written after `sub_10724B25` returns and scores that against retail: `exact` confirms the pop order (the
  source change worth it still needs its evidence), anything else says the constraints are incomplete.
  `--prio NAME#K=+N` (repeatable) is the same compile with priorities given by hand: a delta search, e.g. when the
  constraint rule (which knows interference only through shared registers) proposed a pair that doesn't interfere.
  Records go to `build/c2trace/<unit>--<name>.why.force.json`.
- **`schedwant`** (`tools/schedwant.py <addr> [<addr>...] [--region N] [--verbose] [--probe] [--trial VARIANT]
  [--edges] [--fresh] [--json FILE]`, report only): traces our source once with c2trace's scheduler hooks (cached in
  `build/schedwant/<addr>.json` by the source's time; `--fresh` traces again) and replays every region with a model
  of `sub_1073AF90` (the ready list, the U/V pairing check, unit busy counts, the fmul and after-fxch holds, soft
  edges), checked against the traced picks: the last line says how many regions the replay reproduces, and a region
  it doesn't is reported `unmodelled`, never reasoned about. Each region is placed in our listing and retail's (the
  same instructions at the same offsets); for one in another order it prints the first diverging pick, both nodes'
  longest paths, and every single change that gives retail's order: `seq` (the input order: class tie, checked on
  the real scheduler with `--probe`), `unalias:X/Y` and `alias:X>Y` (memory), `drop:X` (nocode), `lat:X>Y-d`
  (latency), `height:X+k` (height), each also with retail's input order (`with seq`); pairs of the non-height
  changes when no single one works (else class input). A region beside one of 81 tuples is cut81, one whose
  instructions differ is cut or registers. `--trial v.cpp` traces the variant (the definition put in the unit's
  preprocessed text, as trial.py does; not for a function defined in a header) and says, per region, whether the
  first diverging pair now goes in retail's order; trial.py then scores it. A tie whose tied node is lifted into
  it by memory edges on its longest path (the node's memory edges removed, alone, by kind or all together, lower its
  height and the replay then gives retail's order with our input order) is class tie-memory, with the edges printed:
  the disambiguation differs, not the order. `--edges` prints each region's nodes in input order (opcode, latency,
  issue cost, height, priority) with their incoming edges as `#pred:latency/kind` (`s` a soft edge) and the traced
  picks as `#node@cycle`, instead of the analysis. Its classes and their source levers:
  docs/levers/walls.md, "A schedule-only function: schedwant's class". Tests: `tools/tests/test_schedwant.py` (three
  recorded regions, `tools/tests/data/schedwant_regions.json`), `--selftest`.
- **`trial`** (`tools/trial.py <addr> VARIANT [VARIANT ...] [--show] [--masked] [--jobs N]`): spellings of one
  function compiled against retail. A variant is a file holding the function's whole definition as it would stand in
  the source.
  The unit is preprocessed once with its flags (`cl /E`, cached in `build/trial/` by the unit's fingerprint); each
  variant replaces the definition's lines in that text and is compiled with the unit's flags minus `/I`, `/D` and
  `/FI` (0.2 s for ObjectGroup, 0.75 s for ShipClass against 0.3 s and 1.5 s from source). A variant that names an
  identifier the preprocessed text never spells (a macro: `NULL`, `Py_DECREF`) is compiled from a scratch copy of
  the source instead, marked `(from the source)`. A function defined in a header (an inline, a
  class member: its annotation sits in the `.h`) is spliced into the header's own text: from the preprocessed text
  by the header's `#line` markers, or, for a macro or a `/YX` unit, from a scratch include directory holding the
  header with the variant (the directory's other headers hard-linked, searched before the original, the unit's
  source unchanged). A member defined in its class ends at its own closing brace. A unit whose compile is large
  (AppWrap: about 25 s a run, base and variant in parallel) costs what `match` on it costs. The unmodified text is compiled as the base, and a base that differs
  from `build/obj`'s function is warned about. Each object is scored as `match` scores it: the unit's other
  annotations from the variant's object, every other unit from `build/obj` (loaded once a run, about 7 s, while the
  compiles run), a fresh resolver per object, the function's whole extent with its padding and its relocations
  resolved, so the base's `score` and status are the ones `decomp.py match` prints for the unchanged source (when
  `build/obj` is current) and a variant's are what `match` would print with that variant in `src/`. The `masked`
  column is the fast comparison (relocation fields zeroed on both sides, trailing padding stripped, addresses
  normalised), on another scale: 90.4 against `match`'s 86.7 for TGParagraph's 0x732EF0, and as far apart as 60.0
  against 87.5 on a short function, where the padding weighs most. `--masked` prints it alone, without loading the
  units (`permute.py` and `permute_group.py` rank by it). The output ranks the variants by `match`'s score, says
  whether each moved the bytes against the base, and marks `EXACT` only where `match` says MATCH; a variant whose
  masked bytes equal retail's but that `match` doesn't pass (a call or datum resolved to another address, the
  padding) is printed `masked-exact, but match says ...`. An exact one is a clue, not an answer: the change is made
  and matched through `decomp.py match`, where the code rules still decide. Variants are files, hand-written
  or generated, any number a run (user's ruling, 2026-11-23); a file repeating another is refused. After the x87 lane's
  fast-variant script and bw1-decomp's `tiebreak-probe.py`/`variant-sweep.py` (CC0).
- **`declorder`** (`tools/declorder.py <addr> [--max N] [--calls] [--getters] [--top N] [--show N] [--jobs N]`, or
  `--open [--min S] [--max-score S] [--wall W] [--budget MIN] [--resume] [--apply [--apply-gain G] --skip PATH ...]`): VC6 numbers locals in declaration
  order, which breaks ties in the frame packer and the register allocator. A run is a sequence of one-line
  declarations in one block (blank and comment lines stay where they are; `int i, j;` is split into its declarators
  and written back together while they stay adjacent). Pairs that keep their order: one initialiser names the other;
  a call initialiser or constructor arguments (pinned in place by default, `--calls` lets it cross declarations
  without an initialiser or with a constant one); two class objects. `--getters` lets an initialiser whose only calls
  are argument-less `Get*`/`Is*`/`Has*` accessors move like a member read (BridgeObjectClass::ApplyColorTable's
  height before width; read the accessors before keeping such an order). The orders are visited by the number of
  swapped pairs against the source's (every run of the function at once), up to `--max` (300 reach distance 4 or 5 on
  an eight-declaration run). Each compiles through `trial.py`'s fast path and is scored masked (300 in about 45 s for
  Voxelizer, parallel); masked-exact orders and the best `--top` that beat the source get `match`'s verdict
  (`MatchScorer`). `--apply` writes an exact order (match's MATCH only, not in a file a `--skip` substring names) and
  confirms it with `decomp.py match`, reverting when match disagrees; `--apply-gain G` also writes the best order when
  it raises match's score by G or more (a free choice of the programmer that moves the code toward retail's).
  `--resume` skips a function whose result for the same options is newer than its source. `--open` takes build/report.json's DIFF rows
  (wall from the report or the last card), best score first, until the budget is spent. Results:
  `build/declorder/<ADDR>.json`, `summary.json`. A unit whose order is not the programmer's (`game/AppWrap`'s
  generated wrappers, pristine upstream Python and CRT) is no candidate: `--open` leaves those units out unless
  `--every-unit` is given.
- **`storescan`** (`tools/storescan.py [--unit U ...] [--min S] [--show N] [--json FILE]`): one load of the units
  (`decomp.DiffSession`), every open function's instructions and retail's to the next annotated start (trailing
  padding dropped). `rmw`: a memory operand (size, displacement, and the base when that is esp or ebp) that ours
  writes with an arithmetic op more often than retail and retail with a plain `mov` more often than ours.
  `twice`: one object's operand (its base register) that ours writes exactly once more than retail's busiest base for
  that operand (two-register addresses compare with their terms sorted). Frame-slot findings rank last (slots move
  with the frame and push depth). Most findings are the footprint of another wall (an inlined constructor's store, a
  return path retail tail-merges), so read the diff before writing anything. Output `build/storescan.json`.
- **`c2il`** (`tools/c2il.py compare <unit|0xADDR> A [B]`): whether two spellings give the back end the same input.
  `cl /B2 <batch>` runs the batch in place of C2.DLL (the pass's command line in `MSC_CMD_FLAGS`, starting `-il
  <prefix>`); the batch copies the IL files away, so a compile gives its IL and no object. Both sides compile from one
  scratch path with the unit's flags. `identical` (every IL file equal, the code IL's line markers `4F 01 <line>`
  left out, the line one byte below 128, else `80` and a u16, none past 65535: every function of the unit comes out
  the same, inline budgets and all; blank lines and comments), `same code` (the code IL equal, the symbol files
  differ: a renamed local, or lines moved across 128 or 65535, which resizes a marker), `same object` (the code IL
  differs, and the two sides' objects, compiled in full, are equal: byte-identical but for the header's timestamp, or
  equal symbol by symbol and section by section with only names one side alone has paired one to one, the
  compiler-numbered `$L`/`$SG` labels' numbers left out; the IL numbers the front end's symbols, and that numbering
  can follow names and even the scratch folder's path: AppWrap's last functions read other symbol numbers after
  BaseObjectClass's virtual slot 42 was renamed, from some folders and not others, with its object byte-identical; a
  class moved to another header moves the IL's file markers and symbol numbers the same way), `reordered` (the objects
  hold the same sections, bytes, relocations and definitions in another order: only the COMDAT order the front end's
  names decide moved, every function's bytes are the same; not a failure, `comdat.py order` is where order matters),
  `different` (the code IL and the objects differ, with the first differing IL byte and where the objects differ: a
  pair of braces is two tuples). With an address the files are definition variants, as
  `trial` takes them. About a second a side. Use it to show a readability edit is byte-neutral for the whole unit,
  not only for the function it touches. After bw1-decomp's `c2-il.py` (CC0). `c2trace --cost` counts one function's
  tuples under a debugger; this compares whole units without one.
  `compare <unit> --rev REV` and `changed [--rev REV] [-j N]` compare whole trees instead: src/ as it is at the
  revision (`git archive`, into `build/c2il/<pid>/tree/src`), then the working tree laid over the same folder (each
  file that differs copied in, each removed one deleted; uncommitted and untracked edits included), every unit compiled
  in place there, so both sides read their own headers from the same paths. This is what proves a header rename: the
  old spelling no longer compiles against the new headers, which a two-file `compare` needs. `changed` (default
  revision: the merge base of HEAD and main) takes the compiled units whose source, forced includes or any `#include`
  they reach (inside `#if` too, as the object cache's fingerprint walks them) differ, prints one line per unit, a
  summary, and exits 1 when a unit is `different` or `error` (it doesn't compile on a side: an unrenamed use left
  behind reads `error` with the compiler's message); `compare --rev` exits 0 unless the verdict is `different` or
  `error`. Only the units whose code IL differs are then compiled to objects, on a second export of each side. A data member's rename usually reads `identical` (only its offset reaches the IL), a method's or virtual's
  `same code`. A renamed method or static changes its decorated name, which reaches the bytes through relocations,
  not the IL: `same code` plus `decomp.py build -s` (or `match` of the units) is the proof of a rename. Measured on
  this tree with `-j` at the default (one thread per CPU): a member of TGObject (281 units read TGObject.h) 50-60 s,
  a virtual slot reaching 498 units 105 s; about a second per unit and side with the export (3 s).
- **`rename`** (`tools/rename.py Class::old new [--dry-run] [-v] [--no-check] [--force] [-j N]`,
  `"Class::Method(param)" new`, or `Old New --class`): a tree-wide rename of a member, method, virtual slot, nested
  enum constant or parameter that stays inside the class's scope, token level with comments and literals blanked (no C++ parser). The family is the nearest of Class and its bases declaring the name, and
  every class derived from it; a virtual is taken from its topmost declaring base with every override; a data member
  or non-virtual method leaves out a derived class that redeclares the name (a shadow) with its subclasses. A use is
  renamed when it is `X::old` with X in the family, a bare use inside a family class's body or member function (a
  parameter or a local of that name, and the uses after it, are left alone: a declaration is a type word at a
  statement's or a parameter's start, never `a * name`), or `expr->old` / `expr.old` whose object
  type resolves to a family class: `this`, a local, a parameter, a member, a global, a cast `(T *)`, `new T`, a call's
  declared return type, chains of these, through typedefs and class template instances (`TGSortedList<SetClass, char *> sets` is
  TGSortedList's, and its `T *GetItem( KEY )` returns a SetClass; `NiPointer<T>` and `TPtr` read as T; a call the class doesn't declare on a
  container's template argument is a guess, counted `inferred`). An unresolved object type is renamed (`inferred`) only
  when no class outside the family declares the name; otherwise the site is listed as ambiguous for the worker to
  settle. `X::old` in comments and the decorated names of FUNCTION/DATA annotations (`?old@X@@...`) follow; string
  literals never change. Refused when a family class or a base already declares the new name. Only `src/` is written;
  mentions in `config/symbols.txt`, `vtables.txt` and `exceptions.md` are printed for the worker (a lane can't edit
  the protected files: report them). Unless `--dry-run` or `--no-check`, `c2il changed --rev HEAD` runs afterwards
  (edits already uncommitted are compared too, so commit before renaming); an ambiguous site left unrenamed shows
  there as an `error`. When a unit reads `different` or `error`, or the check is interrupted, the failing units are
  listed and every file the rename wrote is restored to its content before it (held in memory; other uncommitted
  edits are untouched), exit 1; `--keep` leaves the failed rename in the tree for inspection. `--no-check` prints
  that the rename was not checked: run `c2il changed` and the gate yourself. A member pointer to a function
  (`void ( X::*name )( int )`, or a typedef's) is a data member, its `( this->*name )( ... )` uses ordinary sites.
  A writing run holds `build/rename.lock` in its worktree (pid, start time, target) through its check, and a second
  run there is refused while the holder is alive (each restores what it wrote, undoing the other); a stale lock is
  taken over, `--dry-run` takes none. `--class` renames a class's own name: every whole token in code and
  comments (refused when the new name is in use anywhere), annotations' decorated names (`??1?$Old@...`, `?f@Old@@`)
  and its header's include guard when it spells the name; the file name and #include lines are printed for the
  worker. Scanning the tree takes about 10 s.
- **`dupescan`** (`tools/dupescan.py [--kind diff|claimed|gap] [--tier exact|shape] [--min-size N] [--twins N]
  [--json FILE]`): retail functions no matched source covers yet (annotated but not MATCH, claimed without source, or
  found in an unwritten gap, split at each return as `openwork gaps` scans them) whose retail bytes, relocations
  masked, equal a matched function's. Relocations are the image's base relocations plus the rel32 of every call or
  branch that leaves the body; an address inside the body counts as its offset. `exact`: every relocation names the
  same target too (the twin's source should match as it stands: another unit's copy, an unfolded duplicate);
  `shape`: the bytes agree and some targets differ (a template for it, its referents changed). Bodies under
  `--min-size` (8) are left out. Retail signatures are cached in `build/dupescan_cache.pkl`; reads
  `build/report.json`, so `build` first. After bw1-decomp's `asm-dupe-scan.py` (CC0). A report only.
- **`dataextent`** (`tools/dataextent.py [--kind inside|same|over|unmeasured] [--all] [--no-compile] [--json F]`): the verifier compares each `DATA` annotation over its own extent and places it on its own, so nothing in the gate
  sees two annotations claiming the same bytes: a member of a global object annotated as a global of its own (an
  input manager's cursor fields) compares equal while both hold retail's bytes, and only a link of the source
  shows it (the game read the cursor at 0,0). The tool binds every annotation as `decomp.py` does (`load_units`
  over `build/obj/`) and sizes each datum by its type: the S_GDATA32/S_LDATA32 record of the unit's /Z7 object in
  `build/types/` (export_types' build; recompiled when older than `build/obj/`, which `--no-compile` skips), else the
  type in the decorated name (VC6 writes no CodeView record for a function-local static), else a communal symbol's
  value, else the object extent (`~N`, an upper bound: in `.bss` our object's order isn't retail's, so the next
  symbol says little). `inside`: one datum wholly inside another; `same`: two at one address; `over`: an extent past
  the next datum's start (a table declared longer than retail's spacing allows). A case that is no defect (an alias
  retail really has, a union) is written down at the annotation. Run `build` first: a stale object binds stale
  names. A report only; `tools/tests/test_dataextent.py`.
- **`nocall`** (`tools/nocall.py [--unit U] [--all] [--gaps] [--limit N] [--json FILE]`): retail out-of-line copies
  of a unit's helpers that nothing calls (no `call`/`jmp`/`jcc` rel32 lands on them, no base-relocated dword holds
  their address), with the unit's open functions. A helper is a header-defined inline or template, a `static` or
  `inline` function of its unit, or (`ob2`) any function of a unit built with `/Ob2` (NetImmerse); deleting
  destructors are left out. VC6 emits the copy for every helper a function names before the back end inlines the
  calls, so an uncalled copy means its callers called it: a caller that writes the body out by hand should call it
  (docs/levers/inline.md). Each open caller is marked `holds its referents` when its retail body reaches every callee
  and global the helper's does (a referent-free helper: every member displacement and vtable slot it reads, stack
  slots aside) and is at least twice its size, and `names it` when its source already spells the call; without
  `--all` a candidate is listed when an open caller that doesn't name it holds its trace (a distinctive referent,
  reached from at most 40 places, or only displacements), or when it is NO-SYMBOL. One distinctive referent or one
  displacement is a weak trace: read both bodies before writing the call. `--gaps` adds the functions of unwritten gaps held the same way: helpers without
  an identity yet. Reads `build/report.json` and the retail signatures dupescan caches. A report only.
- **`framemap`** (`tools/framemap.py <addr|name> [--rev <git rev>] [--source <file>]`): a frame or register wall read
  slot by slot. Retail's frame slots (ESP tracked through pushes, pops and calls, a call popping what its callee's
  `ret N` says; normalised to the entry, so the return address is 0, parameters +4 and up and locals below 0) beside
  ours, ours named from the CodeView records of a `/Z7` diagnosis copy (`S_BPREL32` locals, `.debug$T` types and
  sizes, COFF line numbers). Slots are paired by the instructions that use them (the two functions aligned with frame
  offsets, registers and addresses left out), then by order of first use. The table gives each slot's offsets, our
  variable (`desc+0x24` inside an aggregate), its type and block scope, how each side accesses it (int, byte, float,
  address taken, `this`, argument, writes as float or int) and a note: `ours at`, `swapped with`, `retail has one more
  4-byte slot here`, `ours shares this slot between A and B`, `retail keeps it in X with Y`, `written once from X: a
  copy of it`, `written as float in retail, as int in ours`. The callee-saved registers follow: the push order, each
  value of ours (named from the source line that sets it: the local assigned there, `this`, a constant, a reload of a
  named slot) and the retail register the aligned instructions give it, and the swaps. The first line is a reading
  when the tables show a pattern of `docs/levers/locals.md` or `walls.md` (one extra slot, a slot shared on one side
  only, two slots swapped, unused frame bytes, an FPU copy against an integer one, register roles swapped), else
  "agree": then the wall is in the scratch registers, the schedule or an expression, and declaration order is not the
  lever. `--rev` and `--source` compile the unit's file as it was at a revision, or another file, beside the unit (so
  quoted includes resolve; the headers stay current). `packet.py` includes the map for a register wall up to 0x600
  bytes; `walls.py`'s register note names a frame-size difference. Blind spots: values held only in scratch
  registers, spills VC6 makes for register variables (no CodeView record names them), the order of instructions, and
  a slot whose instructions differ on both sides so that no aligned pair votes for it (it is paired by first use).
- **`asmfind`** (`tools/asmfind.py PATTERN [--all | --ours] [--stubs] [--unit U] [--limit N] [--count]
  [--no-lines] [--time]`; report only): the pattern is a lever key (`{asm: fld1; fpatan}` or its inside; `docs/levers/
  README.md`, "How entries are written") with the same reading as the packet's (numbers by 32-bit value, registers and
  size words compared, other words any operand), extended: an element with a comma compares its operands by position
  (`cmp top, ebx`); class words `r32`, `r16`, `r8`, `reg`, `imm`, `mem`, `disp`; the mnemonic may be `*`, `jcc`, a glob
  (`fst*`) or alternatives (`je|jne`). The corpus is retail's code of the annotated functions without the `_$E`
  stubs (`--stubs` adds them): matched under the rules by default, every status with `--all` (a non-exact function's
  extent is scanned to its end), our compiled code with `--ours`. Each of the first `--limit` sites prints its
  instructions and, where the bytes are ours (MATCH, MATCH-PENDING, any `--ours` hit), the source line: the unit is
  compiled again with `/FAsc` into `build/asmfind/` (never the gated objects), its code sections and relocations
  compared with the cached object of the same fingerprint (`identical`, else the hit falls back to the function's
  source span and the instruction's offset), and the listing's `; N :` marker over the offset gives the line (its
  `; File` markers are unreliable after an inline from a header, so the line's text picks the file). `/FAsc` and
  `/Zd` were both checked byte-identical on 54 units of every module; the listing is used because it carries the
  line's text. Caches: `build/asmfind/retail.pkl` (retail's disassembly by extent), `ours.pkl` (by object stamp),
  `cod/` (listings by unit fingerprint); a query takes about a second over 22,400 functions once they exist (the
  first, 10 s; the first `--ours`, 15 s; a unit's first listing, 1 to 4 s). Not wired into the packet: a query is a
  second of load per packet and the packet has no pattern to ask for. Tests: `tools/tests/test_asmfind.py`.
- **`similar`** (`tools/similar.py <addr> [-k 10] [--source 2]`): any address (annotated, claimed or in a gap);
  normalised opcode n-grams with callee names, clones collapsed. Index `build/similar.pkl`, rebuilt when the matched
  functions or the known names change.
- **`openwork`**: `class <Class>`, `range <lo> <hi>`, `gaps [N]` (unwritten bytes per class before the gap: the
  phase 1 map), `classes`, `parked <score>`, `walls [inline|control-flow|register|referent|structure [MIN]]` (open
  functions by wall class, after `build`), `phases`, `drafts [MIN]` (the phase 2 queue), and `triage [Class]`: a
  Sonnet worker takes near-misses with a spelling wall, ready claimed functions and open functions with no wall
  noted, Opus structural walls, parked spelling walls and large functions; register, x87 and scheduling
  residue is parked until a new lever. `groups [ID]` lists the shared-wall groups the cards name (functions, scores,
  wall, last try). `headers [NAME]` reads the cards' tries for the headers they name (`NiTList.h`, or a
  `hdr-<slug>` group): per header the open functions citing it, the functions with a try that changed or A/B'd it
  ("worked") and with one that only pointed at it ("noted": off-limits, not tried), and the unworked leads; with a
  NAME, every entry. The split reads free text, so judge the entries. The packet prints the same summary for the
  headers a function's card names, with the earliest A/B or compiler-state verdict as "settled". `untried [LO HI] [MIN] [--ignore sonnet,merge_lane] [--since 2026-11-05]` lists the open written
  functions with no try on their card by anyone outside `--ignore` since `--since`. A function whose card's last
  wall is `compiler-state` stays open in every total, but `walls`, `drafts`, `parked` and `triage` (tier `state`)
  list it apart and `phases` counts it on its own line. `range` and `gaps` start the gap after a function that
  doesn't match at retail's end of it (scanned as `ready` scans a claimed body); where no end is found, the gap is
  marked as possibly that function's tail.
  The readability backlog: `advisory` tables the advisory findings (written functions, from the rule cache in
  `build/report.json`, plus the file-level R11/R16) by rule: findings, units, functions, how many sit in finished
  units, what the rule asks and whether a fix is [free] or [checked]; R7 is split by placeholder family
  (`Unknown<ADDR>`, `unknown<OFF>`, `VirtualSlot<NN>`). `advisory R7` ranks the units for one rule; `advisory
  game/ShipClass` or `advisory ShipClass [R7]` prints the findings themselves. `finish [N]` lists the units whose
  written functions all match (nothing open or pending), most findings first: a finishing lane cleans these without
  touching open work. `_$E` initialisers have no source and are never checked.
- **`names`** (`tools/names.py <Class|unit> [--direct]`, `--summary [--list direct|lineage|weak|none]`): the name
  evidence for each placeholder of a class, or of the placeholders a unit uses; a report, it renames nothing. A
  placeholder is a (class, spelling) pair. Sources, read mechanically: a SWIG wrapper whose one game call is the
  placeholder (`direct`), a member wrapper `<Class>_<member>_get/_set`, a one-statement `Get`/`Is`/`Set` accessor
  whose own name a wrapper or a script evidences (`direct`; `weak` otherwise), a string literal of the function's
  body naming `<Class>::<Name>` (`direct`; other log text `weak`), the Gamebryo 1.1.2 headers' member and virtual
  order aligned between names both declarations share (`lineage`), and the BSim run against the Gamebryo libraries
  (`lineage`, the same class, similarity >= 0.8, significance >= 15, no rival within 0.05). The game scripts only
  corroborate (`[scripts: N files]`). A candidate the class or a base already declares is a conflict (`weak`); a
  candidate already spelled in a file that uses the placeholder is flagged, since a local or parameter there would
  shadow the member (`this->ship`). Index cached in `build/names.pkl` by `src/`'s timestamps. The external sources
  are `localpaths` keys (`game_scripts`, `bcsdk`, `gamebryo_sdk`, `gamebryo_appframeworks`, `gamebryo_bsim`, `damagetool`); one
  that isn't there is named on stderr once per run, so its evidence reads as absent, not as none.
  `--damagetool [Class ...] [--json]` goes the other way: what DamageTool.exe's COFF symbols and RTTI name and the game and
  engine source doesn't. Decorated names are undecorated whole (dbghelp) and their types read from that text, templates'
  arguments and nested types included; DamageTool's renamed classes count as ours (`sibling.py`'s `CLASS_RENAMES`). Classes and
  enums are looked for anywhere in the code; static members (as they are, or in the project's style: `ms_uiDefPers` is
  `defPers`) and methods in the class itself, one of ours. A line gives the project's spelling of a static, whether the
  name is `elsewhere` in our code or only `in a comment`, DamageTool.exe's address and the undecorated symbol (for a type, a
  symbol that mentions it). The names of MFC, the C++ library and Windows are left out and counted. A class's own
  report ends with its lines. They are leads: which member or function of ours the name belongs to is shown by a pair
  (`sibling.py syms`, `fn`) or by the data both builds' functions reach.
- **`swonpair`** (`tools/swonpair.py classes | class C | members C | file TGX.cpp [--tsv F]`): name leads for TG
  framework placeholders from SWON's Placement Tool build `Tesla_pt.exe` (VC7.0, 2003; `docs/evidence.md`). It reads
  a Ghidra export of that build, one line per function (entry, size, name, called entries, the strings it
  references joined by ` || `; `--tsv`, else the `localpaths` key `swon_funcs`; it stops with a message naming the
  key when the file is absent), and our headers' placeholders. `classes` lists the TG classes both name, with SWON's
  method count and our placeholder counts; `class C` SWON's functions whose strings name `C::Method` (entry, size,
  methods, source file), the Hungarian members (`m_pTimerQueue`) in that class's functions, and our `Unknown<ADDR>`,
  `VirtualSlotNN` and `unknownNN` names; `members C` the members alone; `file TGX.cpp` every function its asserts
  attribute to that file, with its strings. A report of leads: no byte compares across the compilers, so a pair
  rests on the message text, the function's place in its file and its call structure, checked by hand; a function
  whose messages name no method is invisible to it, and SWON's handler names are its own game's.
- **`localpaths`** (`tools/localpaths.py`, a module): every path to evidence outside the repository comes from
  `config/local_paths.json`, a flat `{key: path}` object, and the environment variable `STBC_PATH_<KEY>` overrides one
  (`STBC_PATH_ANIMONLY`). Keys: `game` (the installed retail stbc.exe: `trace`), `game_scripts` and `bcsdk` (the
  scripts `names` counts), `gamebryo_sdk`, `gamebryo_appframeworks`, `gamebryo_bsim` (`names`' lineage and BSim),
  `animonly` (`sdkdebug`), `mpe`, `damagetool`, `exporter`, `demo`, `v10` (`sibling`'s builds; `mpe` also
  `sdkdebug rtti`), `swon_funcs` (`swonpair`). A tool's own options and older variables (`--exe`, `STBC_ANIMONLY`,
  `STBC_<BUILD>`, `config/project.json`) still come first. `get(key, default)` reads one; `require(key, what)` stops
  with a message naming the key; `warn_missing(key, what, path)` prints one stderr line per key and run.
- **Referent placement** (`tools/decomp.py`, AGENTS.md "Referents"): a unit-local referent takes the address retail
  holds at the first site that places it, and only a site whose instruction is retail's own (the same bytes at the
  same place, the relocation field aside; every site of a function that agrees with retail apart from its fields)
  may place it. A function misaligned against retail reads garbage at ours' offset; its sites still resolve (so it
  compares as before), but what they place, verify or choose is journaled and undone when its relocation ends, so a
  garbage address that happens to hold the same bytes (0.0f) can't fail a matching function of the unit. Within a
  function the agreeing sites are resolved first. One datum still has one address, and a second retail copy is still
  a mismatch.
- **One copy per datum across the tree** (`decomp.py`'s `prepare_copies`, before any function is compared): every
  agreeing site of every annotated function that reads initialised data votes the retail address it reads
  (`collect_reads`, cached per unit in `build/referent_reads.pkl` by the object's stamp and its functions'
  annotations; the gate recomputes it). `decide_copies` then gives each COMDAT data name (`__real@`, `??_C@`, an
  unannotated vtable) the address most functions read it at (ties broken by units; a name whose candidates all hold an
  annotated datum, or that as many functions read at two addresses, has none), and marks a unit-private datum (a file
  static, an unannotated global) read at an annotated datum's address, another name's copy, or another unit's datum.
  In `resolve`, an agreeing site reading a name away from its copy, or a marked datum, is a problem (bytes equal:
  `WRONG-REFERENT`); a site that can't place takes the name's copy instead of its noise address. A literal read only
  once in the tree as a static (or the reverse) has no rival vote and isn't caught. `python tools/decomp.py copies
  [--all]` prints each datum read at more than one address or at another datum's, the chosen copy (`*`) and every
  address's readers with their status in the last report; without `--all`, only the data a MATCH or WRONG-REFERENT
  function misreads. `diff` trusts the same sites `match` does.
- **`callset`** (`tools/callset.py [--min-score N] [--top N] [--callee NAME|ADDR]`, `fn <addr> [--all]`): for every
  open (DIFF) function, the direct call targets (import slots included, virtual calls not) of retail's code against
  ours, read as `walls.py` reads them; a call of ours without an address is placed at the annotated copy retail calls.
  Two tables by callee, ranked by open functions then mean score: what retail calls out of line where ours doesn't
  (ours expands it, or lacks the call), and what ours calls where retail doesn't (retail expands it). A callee wrong
  at many sites is one header body to check against lineage. `--callee` lists its functions with scores; `fn` shows
  one function's differing callees. Loads every unit once (about 15 seconds), then caches in `build/callset.json`
  until `build/report.json` changes.
- **`inlinewant`** (`tools/inlinewant.py <addr> [--no-pairs] [--seconds S] [--cached]`, `--walls [--only A,B]
  [--json F] [-v]`, `--case FILE`): the solution space of an inline-budget wall. It compiles the function's unit under
  c2trace's debugger and keeps exactly that function's inline record (by its decorated name), with retail's call data
  from `callset.py` (counts and code order), in `build/inlinewant/<addr>.case.json`; a c2trace run of any kind
  (`--header-override` included) leaves that file alone, and `--cached` reuses it only while `build/report.json` and the
  unit's source are unchanged. Retail's verdict per site: per callee its out-of-line count (a callee without an
  address counts 0 when retail calls no unidentified code); where our own compiled calls follow the trace's IL order,
  retail's call sequence is embedded into our site tree (a site out of line retail expands borrows another
  expansion's copy) and each site of a differing callee, with its ancestors, is printed in, out or "either" (several
  embeddings fit: ambiguous, not guessed). The replay of the documented rule is checked against every verdict, budget
  and share of the record first; if it disagrees, nothing else is printed. Then it scans own cost, each differing
  callee's (and each expanded ancestor's) cost, free sites added or removed at each top-level position, units spent
  before the first differing top-level site, and each expanded ancestor's nested share, for the values that give
  retail's call sequence (order trusted) or counts; with no single window it samples pairs of them (dense near zero,
  coarser further out), and with no pair it names two callees whose counts contradict, or a callee no budget change
  reaches. The last line, `need:`, is what a card records (`inlinewant: <need>`). `--walls` runs every open function
  whose wall is inline (about 15 s each: the compile, then the search, at most `--seconds`). Tests:
  `tools/tests/test_inlinewant.py` on three recorded cases in `tools/tests/data/inlinewant_*.json`.
- **`evidencefit`** (`tools/evidencefit.py <addr>... | --all [--wall W] [--min-score N] [--fit-only] [--top N]
  [--limit N] [--brief] [--summary] [--similar] [--json F]`, `--as-of COMMIT <addr>...`, `--history DATE`,
  `--refresh`; report only): for each open function, the need (each alternative that would give retail's code on its
  own: `sites`, `spend`, `own`, `cost`, `share` from inlinewant's newest `--walls --json` file in `build/inlinewant/`,
  else the card's last `inlinewant:` line; `callset` differences; `text` for an unquantified need: a pair or
  contradiction, a MATCH-PENDING rule finding, a register or control-flow wall note), then the candidates. *Direct*
  ones are tied to this function's bodies: retail calls X out of line here and nothing of ours has X (the source
  doesn't name it, our code doesn't call it, our trace has no site of it); a nocall helper whose referents this body
  holds; X called by the paired AnimOnly /Od body (a callee named by the map pair, or by od.json when its class is
  one the function touches); X called by a sibling build's paired body (DamageTool by its COFF names, the other
  builds through their pairs back to retail, skipped when retail and ours both call it here); with `--similar`, X
  called by a matched look-alike. *Pool* ones are inline members (from every recorded trace, with their costs) of the
  function's class and bases, the classes its calls and sites name and the classes its source names, kept only with
  evidence: a retail copy (annotated header inline or symbols.txt), a site in a matched function's trace, the
  Gamebryo 1.1.2 declaration, an AnimOnly /Od copy, DamageTool's names, a SWIG wrapper; `absent` ones are methods
  DamageTool, Gamebryo or a SWIG accessor name that no class of ours declares. `dtstatic` ones are the file-local
  `static` functions of one DamageTool object (`sibling.py objects`): the object holding the function's DamageTool
  pair, else the one holding most of its class's functions; the block's `damagetool:` line names the object and its
  static count, and a static paired to nothing in retail is flagged `no retail address` (and `absent` when the source
  doesn't name it): expanded at every retail use, or the pairing missed it. A static that DamageTool's compiler also
  inlined everywhere left no symbol, so an object without statics (the damage, OBB and voxel objects have none)
  proves nothing. Without the executable (`sibling.py`'s path) the line says so and the rest runs. Fit, against the best alternative:
  an inline adds a top-level site for `sites +1..3` (more sites than that is `unchecked`), a charged inline whose cost
  lies in a `spend` window, a nocall helper for a negative `own` window, the callee itself for a `callset` need, an
  overload of a `cost` callee whose cost lies in the window; `no` where the number can't (a free inline for `spend`,
  any candidate for fewer sites or units); `unchecked` without a number. Absence of a copy proves nothing (an inline
  every site expands leaves none). Verdicts per function: `fit-direct`, `fit-pool` (weak: an evidenced accessor of a
  class the function touches, not tied to this body), `unchecked`, `none`. The open set takes about 20 s from the
  caches (`--similar` about a minute more); it never compiles unless `--refresh` (which runs `inlinewant --walls
  --cached` into `build/inlinewant/survey.json` first). `--history DATE` screens each function that reached MATCH
  since DATE by calling a name its source didn't call when its lane started (the lane's base: the first `merge:`
  commit before the card's lane tip), with that base's card and source, and says whether the new callee was a
  candidate; the other inputs are today's, so a hit resting only on tree or copy evidence counts only when the name
  existed in `src/` at the base. Tests: `tools/tests/test_evidencefit.py`.
- **`sdkdebug`** (`tools/sdkdebug.py [--exe PATH] asserts [--file RE] [--expr RE]`, `files [--all] [--objects]`, `map
  [--json F]`, `fn <addr>`, `od [--unit RE]`, `cmp <addr> [--debug <addr>]`, `search <addr> | <unit> <symbol>
  [--file RE | --range LO HI] [--top N]`, `search --all-unpaired [--open-only] [--unit RE]`, `find <scratch.cpp>
  [--flags F] [--only RE]`, `rtti [--prefix RE] [--all]`; `cmp`, `od`, `search` and `find` take `--no-mask-frame`): the BC SDK's `AnimOnly.exe` (`Tools/AnimOnly`, April 2001), a DEBUG
  build of NetImmerse 3.1, read as evidence (never run, never copied; path from `--exe`, `STBC_ANIMONLY`,
  `"animonly"` in `config/project.json`, else `"animonly"` in `config/local_paths.json`; `rtti` without `--exe`
  reads `"mpe"` there). `asserts` lists its 1231 `assert` sites (expression, `__FILE__` path, line,
  containing function); `files` the runs of each original `.cpp` (`--objects` widens a run to its object, from the
  NiRTTI initializers on). `map` pairs AnimOnly's functions with retail's annotated ones (NiRTTI vtables slot by slot,
  CreateObject registrations, unique strings, then calls and definition order to a fixpoint; checked against the
  assert files, no wrong pair seen) and writes `build/sdkdebug/map.json`: each pair's original file, our units against
  the original files, and member names read from asserts. `fn` shows one AnimOnly function with its file, asserts,
  pair and named callees. `od` compiles our units under AnimOnly's debug flags (`/Od /MLd /D_DEBUG`, and again with
  `/GZ`: NiDirect3D and NiSurface were built with it, NiMain, NiAnimation, NiCollision, NiIK without) and finds each
  function, COMDAT inline copies included, byte for byte in AnimOnly with relocated fields masked
  (`build/sdkdebug/od.json`, about 50 seconds). AnimOnly's NiAnimation was built with the VC6 Processor Pack back
  end (its float compares read `test ah, 5; jp` and `and eax, 0x4100`), so a unit paired with NiAnimation files is
  compiled with `pp` as well. An assert's line operand is layout and is masked; a paired function the byte search
  misses (a line under 128 pushed as an imm8, a start the image cut missed, a body under 8 bytes) is compared with
  its pair instruction by instruction (`same_body`). It lists the open paired functions whose /Od body equals the
  original's (their wall is release-only) and those whose /Od body differs (a statement differs from the original's).
  `cmp` prints one such function side by side, ours at /Od beside AnimOnly's, callees named, in the /Od variant
  (`/GZ` or not, each back end) that compares best; `--debug <addr>` compares against a debug function the map
  hasn't paired. Comparisons read listings with callees dropped and **frame slots masked** (the displacement of
  every ebp-based operand: `[ebp - 0x10]`, `[ebp + 8]` read `[ebp X]`, a frame array `[ebp + eax*4 - 0x98]` reads
  `[ebp + eax*4 X]`), and print two ratios: masked (the statements) and with frame slots (the frame order, which the
  names of the locals decide: the Hungarian-name rulings in AGENTS.md), the second counted along the masked
  alignment (the lines it pairs whose slots differ), so moved locals never show as moved statements;
  `--no-mask-frame` ranks and shows with the slots, along the same alignment. A function's listing ends at its
  first jump table, on both sides: AnimOnly's at `jmp [reg*4 + table]`'s run of relocated dwords (a prologue right
  after the tables starts a function the start scan missed), ours at the lowest place the function's own
  relocations point forward to; `od`'s instruction compare checks the tables apart. A constant read from read-only
  data shows its value (`fdiv dword ptr [=90.0]`; the comparison still reads it as an address), and `cmp` lists the
  lines it reads alike whose constants differ, and the jumps it reads alike that go to different places (targets are
  blanked in the ratio, so a block inside an `if` and one after it read 100% alike). `od` sets each differing pair's two ratios in `od.json` (`differs`) and counts the pairs identical
  but for frame slots. `search` compiles one of our functions at /Od (every variant) and ranks every debug function
  of `--file` (a regex over the object runs' files), `--range LO HI` or the whole image against it, printing the best
  `--top` with both ratios, their file, whether that is a file of our unit's pairs, and any pair the debug function
  already has; `--all-unpaired` does it for every NetImmerse function without a map pair that is open or has no
  byte-identical /Od copy (`build/sdkdebug/search.json`; about 1850 functions). The ranking refines upper bounds
  best first (instruction bags over all debug functions at once, then a bit-parallel longest common subsequence,
  then difflib), so its result equals a full scan; about five minutes for all of them. It also writes
  `build/sdkdebug/search_pairs.txt`: the clear hits (95% alike masked or more, 5 points ahead of the next, a debug
  function no pair or other hit holds) and the unpaired functions whose /Od body `od` found at one address only. A hit
  read with `cmp <retail> --debug <addr>` and confirmed goes in `config/sdkdebug_pairs.txt` (`0x<retail> 0x<debug>
  # evidence`); `map` takes those pairs before its own rounds, so they hold against a slot order or a string it would
  pair otherwise, and lists a line that contradicts an earlier one (`map --pairs F` tries another file, with `--json` to keep `map.json`). `calls [--least R] [--top N]` checks what `cmp` and `od` can't: they read any two calls alike, so our `fabsf` where the original calls
  NiAbs shows as 100%. It aligns every paired function (the last `od`'s objects) and lists the debug functions our calls name in two
  ways and our functions called at two debug addresses: one side of each is a wrong callee, a wrong template type or a wrong pair.
  `find` compiles a scratch file under `--flags` and looks for its functions (`#line N` before an assert
  gives the original's line operand); a function with no byte hit is looked up frame-masked, and one identical but
  for frame slots is listed with its addresses. `rtti` reads a `/GR` build's class hierarchy descriptors (`--exe` DamageTool.exe or
  ModelPropertyEditor_s.exe) against our classes. A `/Od` body pins what release bytes can't: the order of
  statements and declarations, the frame order of named locals (the names themselves decide it), every inline call,
  and so the inline cost of a spelling (docs/evidence.md, "The BC SDK's debug NetImmerse"). In Git Bash set
  `MSYS_NO_PATHCONV=1` before passing `--flags "/Od ..."`.
- **`sibling`** (`tools/sibling.py [--build B] [--path PATH] [--refresh]`, `fn <addr>`, `callsets [--open] [--min-score
  N] [--top N]`, `new`, `flips [--all]`, `open [--min-score N] [--top N] [--unit RE] [--strong] [--all]`, `syms [ADDR
  ...] [--all]`, `objects [--unit RE] [--min N] [--json F]`): other builds of the same code read as siblings of retail. `--build` picks one: `demo`
  (`stbcdemo.exe`, 2002-02-09, the DEMO branch, same linker; the default), `mpe` (the SDK's
  `ModelPropertyEditor_s.exe`, February 2002: the TG framework, NetImmerse and its own SWIG App module, no symbols
  and no base relocations), `damagetool` (the SDK's `DamageTool.exe`, April 2001, with its COFF symbol table),
  `exporter` (the SDK's `STBCExporter.dlu`, March 2002, NetImmerse 3), `daoc` (Dark Age of Camelot's launch `game.dll`, September 2001, NetImmerse 3.1), `tms` (Tennis Masters Series, October 2001, NetImmerse 3.1; both in `docs/evidence.md`), or `all`. AnimOnly, the debug build, is
  `sdkdebug`'s. Each path is `--path` (the demo's also `--demo`), else `STBC_<BUILD>`, else `"siblings": {build:
  path}` in `config/project.json` (the demo's also `"sibling"`), else the build's key in `config/local_paths.json`
  (`demo`, `v10`, `mpe`, `damagetool`, `exporter`; see `localpaths`); the images are
  only read, never run or copied into the tree. Every image is cut into functions the same way (entry point, code
  pointers in data and pushed as immediates, call targets, and the code after a `ret`/`jmp` that no earlier branch
  or jump table reaches; retail adds every annotated or listed address), hashed with relocated dwords and outside
  branches masked. An image linked without base relocations (`mpe`) gets them rebuilt from a linear sweep (operand
  dwords that point into the image, the jump tables the sweep finds) and the aligned pointers of `.data`/`.rdata`:
  on DamageTool and the exporter, whose real tables check it, over 99% agree. Pairing starts from names both builds
  give: DamageTool's decorated names against our annotated symbols, and vtables named by NetImmerse's NiRTTI, a
  `/GR` build's MSVC RTTI or DamageTool's `??_7` symbols against retail's NiRTTI and `config/vtables.txt` (slot by
  slot); then unique bytes, references at the same index in paired functions, vtable slots, unique strings, and
  link order between anchors. Once that settles, three passes find what the link order can't, and it settles
  again: `name` (DamageTool) pairs a `Class::Method` both sides give one function, DamageTool's classes renamed as
  ours (`CLASS_RENAMES` in the tool, from the class comments: `BinaryVoxel` is retail's `NiBinaryVoxelData`, its
  nested `Slice`, `Dim3` and `Inside` with it; the other damage classes now carry DamageTool's names; completed by a class whose functions two or
  more pairs found without names put in one class of ours, printed as the cache's `renames`); `neighbour` pairs the
  unpaired callees and callers of a pair with its counterpart's, each the other's single most alike candidate;
  `refs` pairs a function whose bytes and code references (every one paired) are the same and unique on both sides,
  wherever the link order put it. Two functions whose masked bytes differ pair only when their instructions
  (addresses masked) are at least 40% alike, and that similarity is kept and printed; looser where other evidence
  holds (30% in step between anchors holding as many functions on each side, 25% for neighbours whose paired
  references agree, 20% for a name among overloads, 10% for a name unique on each side). An `order` or `neighbour`
  pair is refused where both builds name the two as members of different classes; stronger evidence still pairs
  them and `syms` shows the clash, which is the check on false pairs (and on our class names). With no command it prints coverage by
  status (paired, identical when masked, call set differs). `fn` prints retail and the sibling side by side, both
  sides' addresses named through the pairing (`--build all`: each sibling's pair, similarity and differing calls);
  `callsets` lists annotated functions whose direct call sets (as `callset.py` reads them) differ once the sibling's
  targets are mapped to retail, by function and by callee; `new` lists sibling-only functions that paired functions
  call (with DamageTool's name); `flips` classes the open functions (`--all`: every annotated one) whose sibling copy
  differs: `frame/register` or `schedule` (the same source compiled under other declarations moved only frame
  slots, register picks or one load: evidence for a declaration-sensitive wall), `layout` (member offsets or vtable
  slots changed), or `code`. `open` reads every sibling against the open functions: a summary (per sibling: open
  functions paired, identical or differing, and of those whose call sets differ between retail and ours, how many
  the sibling sides with retail, with ours, or mixed), then the functions where a sibling takes a side, ranked by
  the number of siblings siding with retail, each with retail's and ours' differing callees and, per sibling, its
  pair, how it paired, its similarity, its verdict and the calls only it makes. A sibling sides with retail on a
  callee when it calls it as often as retail does; a side that rests on the sibling *not* calling it is `unknown`
  while the sibling makes calls the pairing can't map. A copy whose masked bytes equal retail's maps its calls by
  position, so it always sides with retail: the evidence is that another build, under other declarations, made
  retail's decision too. Two or more siblings siding with retail (`--strong`) is a strong pointer that the call is
  the source's, not a budget or declaration accident. `syms` (DamageTool) prints, for the open functions (`--all`:
  every annotated one; or the addresses given), DamageTool's decorated name against ours,
  both undecorated (dbghelp). A function is compared with its own overload set (every form of its `Class::Method` in
  each build, DamageTool's classes renamed as ours): the forms both have are settled first, the rest pair by address, then by
  the fewest differences, so an overload pairs without a pair by bytes and a form only ours has (`overloads it lacks`) is no
  difference. A function whose name DamageTool lacks is compared with the names at the address it pairs with. It prints what differs: name (a placeholder of ours named there is `placeholder name`),
  parameter types, `const`, return type, access, virtual/static, calling convention. DamageTool's linker folded
  identical bodies, so an address can carry several names; the closest to ours is shown, and a year of revisions
  lies between the builds, so a difference is a lead for retail's bytes to confirm, never a correction by itself.
  A difference retail contradicts has a line in `config/damagetool_signatures.txt` (the function, our decorated name,
  the retail address that shows it, the reason and where the tree records it) and is printed as such after the others,
  which are open; a line whose decorated name is no longer ours is void: the difference is open again, and named. Add a
  line only with a reason that a comment or a card records.
  `objects` (DamageTool only) reads the COFF table's grouping by original object: each `@comp.id` record starts one
  object, its `.text` records (with their section lengths) are the object's code sections, and a DamageTool function
  belongs to the object whose section holds its address. Per object with code it prints the sections, the units of
  ours the paired retail functions are annotated in (`(headers)` for header inlines), the object's `_$E` numbers
  and its file-local statics (storage class 3, type 0x20) with the retail function each pairs with. Two lists
  follow: objects whose functions our tree spreads over several units, and units whose functions DamageTool keeps in
  several objects. A unit needs `--min` functions (default 2) in an object to count in the lists: a single one is
  usually a folded or inline copy the linker kept in another object. `--unit RE` keeps the objects with a unit
  matching RE, `--json F` writes every row (with the pairs). The pairing is the one `syms` uses, so an object's
  functions the pairing missed are absent; the lists are leads for where the original files lay, never proof.
  First run about two and a half minutes for all four (retail's cut, about 20 seconds, is shared in
  `build/sibling-retail.json`), then cached per sibling in `build/sibling-<build>.json` until its image,
  `build/report.json` or the tool itself changes (`open` about 3 seconds). The demo made the same inlining decisions nearly everywhere:
  its differences are mostly the source revisions between February and April 2002.
- **`ctxscan`** (`tools/ctxscan.py <addr> [<addr>...] [--top] [--range LO HI] [--jobs N]`, report only): whether a
  function's code depends on the count of declarations before it (docs/levers/walls.md, "decided by a count, modulo
  64"). For each k in the range (default 0 63) it compiles a scratch copy of the function's unit with k lines
  `extern int ctxScanProbe<i>;` directly above the function's annotation stack (`--top`: at the top of the file; a
  function annotated in a header is always probed at the top of its unit's file), and compares the function's bytes
  with retail's, relocation fields masked on both sides. It prints the k windows where the bytes are exact and each
  distinct byte state with its k and its kind against retail (`decomp.flip_kind`: `frame/register`, `schedule`, or
  `other`). The copies are compiled under `build/ctxscan/` with the source's directory first on the include path,
  and deleted afterwards; `src/` is never edited; k = 0 is checked against the unit's object in `build/obj` and a
  difference printed as a warning. About 5 to 20 seconds per function. A dummy declaration is never a fix: a count
  that lands in the window is a lead to the original's own declarations.
- **`c2imm`** (`tools/c2imm.py <addr|scratch.cpp [function]> [--k K] [--top] [--probe extern|typedef] [--pair A/B]
  [--measure] [--range LO HI] [--jobs N] [--pops] [--flags F]`, report only): the mechanism behind `ctxscan`'s windows
  (docs/c2-backend.md, "Candidate ids and the declaration count"). It compiles the function's unit (a scratch copy with
  k dummy declarations, placed as `ctxscan` places them) under `c2dbg` twice, at k and k + 1, and prints the immediate
  table at the bucket walk (an immediate whose symbol number grew by one moves with the count), the free order, the
  ids each web took, the tied pops, the frame list with its size/reference ties, and the predicted edges of the walk
  for k .. k + 63 with the web pairs each edge swaps. `--pair A/B` prints the k at which web A's id is below web B's:
  with the pair that decides the function, that is its exact window. `--measure` compiles every k (about 30 seconds
  for a game unit) and prints where the walk, the ids, the pops, the frame list and the bytes really change, the exact
  k and the pairs whose order flips only at byte edges. Scratch files: `--flags` (in Git Bash with
  `MSYS_NO_PATHCONV=1`), the probes at the top of the file.
- **`c2memo`** (`tools/c2memo.py <unit> | --source <file> [--flags "..."] [--force <addr|name substring>]`, `--all
  [--jobs N]`): compiles under `c2dbg` with breakpoints at C2.DLL's jcc threading check (`0x1073CE83`) and memo
  write (`0x1073CE98`) and prints each chain retarget: the function, its branch and label tuples, the memo it met,
  `retarget` or `SKIP`, `first` and `same-shape` (the function's first check with the previous retarget's
  branch-label distance). `--force` writes the function's own pair into the memo at its first check, recompiles and
  says whether its bytes change; `--all` scans every unit in parallel and lists SKIPs and same-shape pairs. Objects go
  to build/c2memo/. The mechanism: docs/c2-backend.md, "The threading memo and the path's length".
- **`units`** (`tools/units.py [boundaries|scattered|order] [UNIT]`): unit boundaries read from retail addresses and
  the annotations, a unit's own `.cpp` definitions only. `boundaries`: a static-initialiser run with `<iostream>`
  quads (a call of `ios_base::Init::Init` or `_Winit::_Winit`) or a locale guard between two of a unit's functions,
  with no other unit's code between them: a candidate for two retail units, `quads` first, `locale` (a guard only)
  after; confirm by the `.bss` stores (docs/levers/statics.md). `scattered`: units that other units' code splits
  into several runs. `order`: units whose definition order differs from retail's address order, the functions
  outside the longest ordered run listed, ranked by how many are open (docs/levers/walls.md, the EH-state entry;
  moving a definition only to move codegen is a fakematch).
- **`cards`** (`tools/cards.py show|add|tag`): `add <addr> --by <model> --how "<what changed, what it showed>"
  [--wall <class>] [--group <id>]`, committed with the work. `add --rename` writes a naming lane's entry (kind
  `rename`: the function's names changed and its score didn't; it refuses a moved score). A rename entry satisfies
  the merge's card check, isn't counted among the tries, and `show` and the packet count such entries on one
  closing line (`show --renames` prints them). `--wall compiler-state` records a wall proven bounded
  (several spellings A/B'd, retail's own sites contradicting each other). `--group` puts the function in a
  shared-wall group, a short slug naming one fix that would close or fail them together; `tag <addr>... --group <id>
  --by <model> --how "<why>"` does so without a try. `merge_lane.py check` stops on a changed open function without an
  entry.
- **`merge_lane.py`**: `check` in a worker's slot runs everything the merge will (build, prune, regress, the lane's
  [match] findings, the gate) and lists the lane's new PARKED, BUG, LINEAGE and RULE-EXCEPTION notes, its removed MATCH-PENDING notes and every added line whose comment says `invented` (`(invented)` helpers, names, text), grouped by file and cut after 40 with a count; `merge <slot> -m "..."
  [--accept <addr>...] [--allow-tooling]` rebases, gates, lists what the reviewer reads (the notes, the includes and names added, the ledgers, a unit newly out
  of retail's include order by `statics.py order --check`, which never stops it), fast-forwards main, builds main for its own report (a declaration-sensitive function may
  compile differently at main's path), updates the baseline, cards and progress numbers, and refreshes the Ghidra
  exports. Its subject must start with `merge: `, and an `--accept` address that lost nothing is a regression
  (a mistyped or stale acceptance). A symbols.txt conflict is settled per name against the common ancestor: a
  claim one side removed or moved while the other left it alone follows that side. The orchestrator reads every listed note before accepting.
  - **Declaration-sensitive flips.** `config/declaration_sensitive.txt` lists the functions ruled declaration-
    sensitive (address, name, allowed kinds: `frame/register`, `schedule`). For a listed function whose diff
    walls.py classes `register`, `build` and `match` store in its row (`"flip"`) whether the two disassemblies differ
    only in registers and frame offsets (`frame/register`), or hold the same such instructions with one run of
    them moved (`schedule`: one schedule shift; any other reordering is not a flip). `build` and `match` also store the function's byte state (`"state"`: a digest of its compiled bytes as
    the comparison relocated them). `regress` accepts a listed function's lost match by itself when its source is
    unchanged and its state is one its line records (`states=<hash>[,<hash>]`), on a `declaration-sensitive <addr> ...`
    line; in any other state the loss is a regression, named on a `new state` line, that goes to the user.
    `python tools/decomp.py sensitive` prints each listed function's status, kind and state in the last build and
    whether the state is recorded. `check` and `merge` print those under "declaration-sensitive flips accepted", write each one's card
    entry (once per lane) and commit the cards. The summary of `build`, `match` and `gate` prints the listed
    functions' state on a line of its own (`declaration-sensitive (listed): N of M matched`); the headline counts them
    as it counts every function, and the line is there to explain the headline's jitter. Only the user adds a
    function to the list. The merge judges a lane with main's tools, flags and baseline: after the rebase it stops when the lane changes `config/baseline.json` (only the merge writes it), leaves ignored files under `tools/` other than the compiler junction and bytecode caches, or changes what judges it (`tools/`, `config/project.json`, `upstream/`, `config/declaration_sensitive.txt`, `.claude/`, `AGENTS.md`, `docs/rulings.md`) without `--allow-tooling`, which the orchestrator passes only after reviewing that diff (a lane that needs a per-unit flag is such a case). `check` warns the worker of the same, and stops, after its gate, when regress finds a regression. Both echo regress's `pending` lines (a counted match that became MATCH-PENDING) and `dip` lines, list the added `BUG`, `LINEAGE`, `RULE-EXCEPTION`, `ORIGINAL-ASM`, `PATCHED` and `volatile:` notes, and say how many lines the lane added to and removed from `config/symbols.txt`, `config/vtables.txt` and `config/exceptions.md`; `merge` stops, like `check`, on an open function changed without a card entry.
- **`comdat`** (`tools/comdat.py <unit> [lo hi]`): candidate `@unit` annotations with their decorated names;
  `layout <unit> [lo hi]` lists the unit's code sections in link order and fits them against retail (relocation
  targets checked); `order <unit> [--all] [--statics] [--search]` reads the unit's code sections in object order with
  the retail address each one's annotation gives (its own file's entries and the `@unit` copies naming it; with
  `--search` a COMDAT without one is found by its bytes, a single hit only), takes the longest rising run of those
  addresses as the order both agree on, and prints every other section with the run's neighbours retail places it
  between, its COMDAT selection (`nodup` out-of-line, `any` inline or template copy) beside it. Functions and `_$E`
  stubs are ordered as two groups (the stubs trail the unit's code; `--statics` lists theirs). An out-of-order
  out-of-line function is a definition order that differs from retail's (SetManager's constructor is defined after
  Update and the others in ours, first in retail); an out-of-order copy is an inline emitted after another function
  than retail's, or one whose annotation is another unit's copy. The emission rules are in docs/c2-backend.md, "What a
  unit's object holds, and in which order". After bw1-decomp's `comdat-scan.py order` (CC0).
- **`statics`**: see "Static initialisers" below.
- **`annotate-inlines`** (`tools/annotate_inlines.py [--apply]`): `--apply` annotates claimed functions whose body is
  already inline in their class header, drops their claims, builds, keeps what matches and commits it (no model).
  Run it whenever new claims land in `config/symbols.txt`, before planning lanes.
- **`permute`** (`tools/permute.py <addr> [<addr> ...] [--minutes M] [--beam N] [--depth D] [--jobs N] [--list]
  [--write DIR] [--mode auto|full] [--no-witness] [--json FILE]`, and `--group G` / `--shared HEADER[:NAME]` for a
  shared header definition): a permuter restricted to rewrites a programmer could have typed (user's ruling,
  2026-11-23). **v2** narrows the search in four ways before it compiles anything:
  - *the diagnosis* (`tools/permute_guide.py <addr>` prints it alone): the wall class from the report, then for the
    register class c2order's first divergence, picks a mode and its focus. `schedule` (a reorder window: the source
    lines of the nodes c2order names, for either verdict), `operands` (x87 or base/index swap: the first differing
    instruction's line, and the variables on it, whose first-reference order numbers their symbols), `register`
    (`c2trace --why-retail`'s pop-order candidates and the lines of the changes worth each gap), `site` (any other first
    divergence: its line and variables), `inline` (the call multiset differs: only rewrites that can move the own IL
    cost, i.e. not a comparison's sides, a commuted operand, `++i` for `i++` or a moved plain declaration, and swaps or
    inverted `if`s that reorder a call), `control-flow` (rewrites that change branches, and swaps of statements that
    hold one). A rewrite is compiled only when it touches the focus (its replaced or written lines, a moved statement
    by both places) or, for `operands`/`site`, changes the focus variables' first-reference order; a chain's own new
    lines join its focus. A focus that admits nothing falls back to v1's set (`full`, also `--mode full`), and the
    first line names the mode, its reason and the counts cut;
  - *witnesses* (`tools/permute_witness.py <addr> variant.cpp ...` alone) for every exact candidate: a NetImmerse
    function with an AnimOnly pair is compiled at /Od, base and candidate, and a candidate that reads AnimOnly's copy
    worse than the base (`sdkdebug cmp`'s masked ratio, then the jumps that go elsewhere) is refuted; a sibling build (demo, 1.0, DamageTool, MPE) whose
    paired copy is the base's code and not retail's refutes it too (that build compiled the base's spelling into ours'
    code: the difference is outside the text). Refuted candidates are printed and the search goes on. The first check
    after a `build` or `match` re-pairs the siblings (`sibling.py` caches against build/report.json): minutes, once;
  - *habits*: `tools/habits.py`'s per-module counts (cached in build/permute/habits.json) give each rewrite a log
    prior toward or away from the module's spelling; candidates compile in prior order and equal scores rank by it;
  - *internal consistency*: a variant that makes one of several parallel constructs the function spells alike (loop
    conditions' variable side, a constant's side, pointer tests, increments, compound assignments) differ from the
    rest is rejected before compiling (CameraMode::UnSerialize's lone `0 <= i`, ruled MATCH-PENDING 2026-11-23).
  `--group G` (`tools/permute_group.py`) takes a card group's members (or the addresses given) and the headers its
  cards name (or `--shared`), and permutes each definition of those headers that two members call, once: every
  variant compiles in each member unit (the preprocessed unit with the header's lines replaced; a scratch header for
  a `/YX` unit), scored on every member and on the units' other matched functions that call it, and counts only if
  no member drops; they rank by the group's total. Pruning variants by equal IL (`c2il`) before compiling was
  measured and not adopted: a front-end-only capture costs 0.31 s against 0.41 s for the whole trial compile, so it
  pays only above 75% IL-identical variants, which the rewrites never reach. It
  parses the function's definition from `src/` with a token-level statement parser of its own (the function's text
  only, so VC6's dialect never stops it; a body with a preprocessor line or a braceless `__asm` is refused) and
  generates variants from these rewrites, each meaning-preserving: early exit (`if ( c ) { body }` ending a void
  function's or a loop's block against `if ( !c ) { return; }` / `continue;` and the body), dropping or adding an
  `else` after a branch that ends in a jump, inverting an `if`/`else`, merging or splitting nested `if`s (`&&`),
  swapping two adjacent independent statements, moving a declaration without initialiser (to its first use, to its
  block's top, into or out of the nested block that holds every use, when the first use there assigns it), splitting
  or joining a scalar's declaration and initialisation, `for` against `while` (no `continue` in the body), a
  comparison's sides, `p != NULL` / `x != 0` against the implicit test (the reverse only for a pointer local), `x = x
  + e` against `x += e`, `i++` against `++i` as a statement, a commutative operator's operands as a whole right-hand
  side, `x = c ? a : b` / `return c ? a : b` against `if`/`else`, and a `for`'s loop variable declared in its init against before the loop. Nothing else: no new local, cast, `volatile`,
  dummy statement or helper, and only the parentheses the grammar needs. **Independence**: neither statement writes a
  local the other reads or writes, neither declares a name the other mentions, neither is a jump, label, `__asm` or
  `try`, and no memory one writes may be memory the other touches. Memory is keyed by the member or object a location
  belongs to (the name after an access path's last `->`, else its base: `p->box.min` is `box`, `pt.x` the class-typed
  local `pt`, an unqualified member or global its own name); two different names never alias (unions aside), and a
  call, `new`/`delete`, `*p`, a subscript, an address-taken local's store and a class object's declaration (its
  constructor) are ANY, which conflicts with every access. The search compiles every single rewrite (breadth), then
  carries the best `--beam` (default 8) results with distinct code, and a spread of half as many neutral ones (the base's code: a rewrite can matter only in combination, through a symbol's number or the input order), into the next level and applies every rewrite to
  each, for `--depth` (default 3) levels or `--minutes` (default 10); it stops after a level that found an exact one
  and prints every exact chain with its diff, else the five best. Compiles go through `trial`'s machinery (the
  preprocessed unit, the unit's flags, 16 in parallel): 400 to 900 a minute for a game unit, about 30 for a `/YX`
  unit, which compiles from the source. `--list` prints the single rewrites without compiling. An exact variant is a
  clue like any trial's: make the change in `src/`, confirm it with `decomp.py match`, and count it only when it passes
  the [match] rules and the reader test. Tests: `tools/tests/test_permute.py`. Read `c2trace` first where it says
  what the deciding site needs (the `c2-residue` skill): a statement order the scheduler ties on, a symbol numbered
  earlier or later.
- **`trace`** (`tools/trace.py targets`, then `run` while the user plays, then `report`, which prints
  (send it to a file); Frida, `pip install frida`): the class of `this`, the callers and the argument classes
  of unidentified functions in the running game (the game: `--game`, else `"game"` in `config/project.json`, else in
  `config/local_paths.json`). Leads to check against the disassembly, not evidence on their own:
  a `this` seen in a derived class names the owner only up to the common base.
- **`linkcheck`** (`tools/linkcheck.py [--top N] [--all]`, after `build`): a link dry-run over build/obj with
  tools/coff.py, no exe produced. It counts duplicate definitions (an external defined, not as a COMDAT or common
  symbol, in more than one object: a function or datum in two units, which the byte gate can't see) and unresolved
  externals (referenced, defined by no object, named by no annotation and claimed by no symbols.txt line: what the
  source still lacks), then lists the top units and names of each. A weak external (storage class 105: a
  vftable's slot 0 names a weak `??_E` that falls back to the class's `??_G`, and VC6 emits a `??_E` body only where a
  unit deletes an array of the class) resolves when its fallback does; one that doesn't is listed with its fallback. A
  name defined only by a unit and the units that `#include` its file (crt0.c in wincrt0.c) is counted apart as a
  variant, and so is a name only such a unit references (crt0's `_main`); `__imp_` imports no claim names are counted
  apart too, since an import library resolves them. A line before the counts gives the names only a symbols.txt claim
  resolves (imports, and the CRT, system-library or not-yet-written code and data a real link must still get from a
  library or the source). A report only: nothing gates on it.
- **`clanglint`** (`tools/clanglint.py [UNIT ...] [--module DIR] [--list] [--flag F] [--sign] [--all] [--json FILE]`;
  about 20 s for the tree): clang-cl (LLVM, `C:/Program Files/LLVM/bin`) parses each unit with its include paths,
  defines and forced includes, `_MSC_VER` 1200 and VC6's headers, and reports the findings in src/ (a header's once):
  `-Wreturn-type`, the pointer/integer casts, `-Wreorder-ctor`, the non-virtual destructor deletes,
  `-Woverloaded-virtual`, and the constructs clang rejects (mostly VC6's dialect). VC6's for-scope is filtered out.
  The few lines of VC6's C++ headers clang rejects are patched in copies under build/clanglint/include/ (the list
  is in the tool's docstring); the originals are untouched. Units of modules with an upstream text are left out
  unless `--all`. A report only: a finding is a lead about a type or a signature, and the gate still decides.
- **`eaxcheck`** (`tools/eaxcheck.py [--callee ADDR] [--json FILE]`, after `build`; about 10 s): the callees whose
  decorated name declares `void` (the report's symbols and config/symbols.txt's claims), and the direct call sites in
  annotated functions' retail bodies where the same block reads EAX, AX or AL before writing it. VC6 never reads EAX
  after a call without writing it, so each site says the callee returns a value (or the claimed callee is the wrong
  one). Virtual and tail calls are not seen. A report only.
- **`linkready`** (`tools/linkready.py [--unit U] [--list text|data|order|unresolved] [--top N] [--json FILE]`, after
  `build`; about 15 s): what a real LINK 6 run of build/obj would lay out differently from retail, which the gate
  (exact functions spliced into retail, data placed at retail's addresses) can't see. Code: each unit's sections in
  object order against retail's addresses (`comdat.py order` for every unit; own functions and inline copies counted
  apart), and the base each function implies over the object's `.text` sections laid end to end (one base: the unit
  would link where retail has it, sizes included; a copy annotated to another unit is dropped, as LINK keeps one).
  Data: the base each `.data`, `.rdata` and `.bss` datum an exact function reaches implies (retail's relocated dword
  less the addend, against the datum's offset), and the units whose data falls out of their code's object order.
  Unresolved: linkcheck's count (the same weak-external, variant and import rules), except that a name an
  annotation gives but no object defines counts here, where linkcheck lists it on a line of its own. Not measured:
  COMDAT selection and folding, padding between objects, imports, resources.
- **`sourcelink`** (`tools/sourcelink.py [--no-build] [--require-clean] [--install DIR] [--run SECONDS] [--original]`; a build, then about 20 s of LINK): the source link. The flags come from retail's PE header (subsystem Windows 4.00, base 0x400000, 4 KB alignment, relocations kept, entry WinMainCRTStartup, /DEBUG with a PDB plus an explicit /OPT:REF, /NODEFAULTLIB:LIBC since the CRT is the multithreaded one); the module docstring gives the evidence for each. Objects are every unit `decomp.py` compiles but crt/crt0 (the console variant wincrt0.c includes), in retail's object order: LINK runs `.CRT$XCU` initialisers in object order, and the game's global pools, registries and TGObject IDs (a save names objects by ID) depend on it. The units with an annotated initialiser in retail's table (_cinit's `_initterm( 0x8BB000, 0x8D84D0 )`) come in the order its entries first name them; every other unit sits at the lowest retail address of the functions annotated in its own source file (a header's inline or template annotation bound to the unit doesn't count: retail kept that COMDAT where the first object emitting it sits). What the tree lacks comes from libraries, never from src/: LIBCMT (the ORIGINAL-ASM routines and unwritten CRT functions), VC6's system import libraries, import libraries generated from retail's import table for mss32, binkw32 and DINPUT's DirectInputCreateEx (each short import's name type patched so the imported name is retail's), and an object compiled from the tree's own DEFINE_GUID lines for the DirectX 7 GUIDs VC6's dxguid.lib lacks. Everything it writes is under build/link/ (ignored; never committed: executables, the game copy, retail's names). `--install DIR` copies an installed game's data into build/link/game/ once (windowed, its Game Path on the copy; the install is only read). After LINK, retail's binary patches (the `PATCHED` functions: the 1.1 disc-check crack) are written into the linked exe from retail's bytes outside the relocation fields, as the patch was applied to the original's build, so the game doesn't ask for the CD; the source stays the original, and `--original` leaves them out. With them, the 0x4F bytes CDCheckWindow::RunCheck reads at file offset 0x2D0 of the program (zeros fail the check; retail 1.1 passes because its longer DOS stub and five section headers reach there) are copied from retail into our header padding, which the loader never reads. `--run` starts the exe there under `crashprobe` (below), pressing Escape at 12, 18, 24 and 30 seconds.
  Every link records its source: the commit (`git rev-parse HEAD`), the paths under `src/`, `config/` and `tools/`
  with uncommitted changes (untracked files included), the time and whether the objects were built for this link
  (`"built": false` with `--no-build`) go to `build/link/source.json` and, beside the copied exe,
  `build/link/game/source.json`. The last line printed (also appended to `link.log`) is `linked from <rev> (clean)`,
  or `linked from <rev> + N uncommitted file(s): ...` framed in asterisks: a playtest of a dirty link tests code no
  commit holds. Linking a dirty tree is allowed (fixes are tried before they are committed); `--require-clean`
  refuses to link while `src/` or `config/` has uncommitted changes (`tools/` only is listed, not refused).
- **`crashprobe`** (`tools/crashprobe.py [EXE] [--cwd DIR] [--seconds N] [--map MAP] [--max N] [--esc T ...]
  [--shot T ...] [--shot-dir DIR] [--load SAVE [--load-at T]] [--lose T ...] [--cover [FILE]]`; Frida, as `trace`):
  spawns EXE (default `build/link/game/stbc_source.exe`) in DIR (default the exe's folder) and stops it after N
  seconds (default 20), killed by its PID. Each exception (at most `--max`, default 8) is printed with its type,
  address, registers, the faulting function from MAP (default `build/link/stbc.map`) and a fuzzy backtrace, then
  passed on to the program's own handlers; every OutputDebugString line is printed. Input and screenshots touch only
  the spawned process (the machine may be running another game): `--esc` posts Escape to its own windows and appends
  it to its DirectInput keyboard buffer, `--shot` saves PrintWindow of its own window as `shot_<seconds>.png` in
  `--shot-dir` (default `build/link`). `--load SAVE [--load-at T]` loads a save game (`saves/C-E1M3-Gaunt.BCS`, from
  the game's folder) with no input: at T seconds (default 20) the agent hands the name to
  UtopiaModule::SetLoadFromFileName from inside ProcessLoadFromFile's own call, on the game thread, as the load
  dialog does. `--lose T ...` makes DDFramebuffer::IsLost answer true from each time on, as after Alt-Tab, until
  NiD3DRender::LostSurfaceRestore has run once: the renderer's lost-surface restore is exercised. `--cover [FILE]`
  counts the calls of every function not yet matched under the rules (DIFF, and exact ones a [match] rule holds back;
  from build/report.json, placed by the link map) and writes them to `build/link/coverage.json` (or FILE) with the
  top 25 printed: which open functions a play session runs, and how often (a hot function stops being counted at
  1,000,000). When EXE is retail's own image (its SHA-1 is `orig/stbc.exe.sha1`'s) the link map names nothing in
  it: `--load` hooks the two load functions at their annotated retail addresses, exceptions are named only against
  an explicit `--map`, and `--cover` is refused. A crash in a matched function usually means memory a non-exact
  function corrupted earlier: trace the pool or object it read (a Frida hook on the allocator recording each
  allocation's callers names the last writer) and compare the culprit's retail code, as `behave` does.
- **`layoutcheck`** (`tools/layoutcheck.py [--class C] [--check member|size|vtable] [--weak] [--top N] [--json FILE]
  [--fresh]`, after `build`; about 30 s warm): our class layouts against what retail's code does with them, to find
  wrong types in the headers. Our side is the compiler's: `tools/ghidra/export_types.py`'s `/Z7` build into build/types/
  (`build_objects(stale_only=True)`: a unit is compiled again only when its build/obj/ object is newer; `--fresh`
  rebuilds all, about a minute) and its CodeView reader, the merged types cached in build/layoutcheck_types.pkl.
  Three checks: **member** follows, by a must-analysis over each annotated function's retail blocks, the registers
  that hold `this` or a pointer whose type our source gives (a pointer member, a signature parameter, a typed global,
  a typed return), resolves each `[reg+disp]` to its leaf member and judges width, signedness and float against
  integer, and judges direct member calls on a subobject by the callee's class; **size** reads the pushed size of
  each allocation (operator new, TGPoolManager::GetPool, AllocateObject) whose result reaches a constructor;
  **vtable** counts retail's vtable (from the matched functions' `??_7` relocations and config/vtables.txt) up to the
  next code-referenced address and names the slots that differ. Each finding line gives the class, member and
  offset, our type, retail's evidence by reason with counts, the matched/open split and two sites; `--json` keeps
  every site. A contradiction in a matched function counts one grade lower (our source compiled to those bytes, so a
  cast there explains it), and the weak grade (casts to derived classes, array walks past sizeof) shows only with
  `--weak`. The module docstring lists what is never a finding (VC6's narrowing of masks, narrow destinations,
  struct copies, __int64 halves, bitfields, virtual bases). It can't see casts or accessor return types in the
  source: read a finding's sites before changing a type. A report only.
- **`vtslots`** (`tools/vtslots.py [--class C ...] [--all] [--leads] [--no-probe] [--fresh] [--top N] [--json FILE]`,
  after `build`; about a minute warm, the probes cached in build/vtslots/): every declared virtual against retail's
  vtables slot by slot, which layoutcheck's length check and the byte gate don't see when no matched function makes
  the call. Our slots come from two readings of the compiler. CodeView: the `/Z7` objects layoutcheck builds give
  each class's methods (access, virtual mode, an introducing virtual's offset); a class's slots are its primary
  base's plus its own introductions, with its overrides (same name and parameters) replacing the base's entries.
  VC6's CodeView is wrong for overloads: every member of an overload group with a virtual introduction is recorded
  as introducing, at the group's last offset, non-virtual members included. The probe resolves them: per owning unit
  (a unit named after the class, else the unit defining most of the classes) one source `#include`s the unit's .cpp
  (its flags, defines and include path; `private`/`protected` defined as `public`, dropped if the unit's own code
  then fails) and passes `&Class::Method` of every virtual to an undefined `template<class T> void vtslots_take(T)`;
  an overload goes through a cast to its own member pointer type, spelled from CodeView in each `bool`/`unsigned
  char` reading (CodeView records `bool` as `unsigned char`). VC6 emits a virtual's address as the vcall thunk
  `??_9@$B<offset>AE` (the offset in the decorated-name number encoding: `3` is 4, `CE@` is 0x24, `A@` is 0), and the
  instantiated `vtslots_take`'s decorated parameter `P8<owner>@@<cv>E<signature>` names the final overrider's class
  and its exact decorated name. A probe that doesn't compile is dropped by its error line. The thunk offsets are set
  against the CodeView slots (`tool:` lines report a disagreement). Retail: the `??_7` vtables layoutcheck discovers
  (matched functions' relocations, config/vtables.txt) and symbols.txt's claims, length as layoutcheck reads it;
  each slot's target is named by the annotations and claims at that address. Verdicts: `moved` (our method is
  annotated at the address retail holds in another slot of this vtable), `wrong` (annotated elsewhere), `name`
  (retail holds another method of the chain), `override` (retail's class has its own function where ours inherits
  the base's, or the other way round, read against the primary base's retail vtable; identical bodies are flagged:
  a second kept copy of an inline looks the same), `pure`, `retail-only`/`ours-only`, `agree`, `agree-name` and
  `unknown` (no identity on either side; `--leads` lists those retail targets with the method our slot names there,
  candidates for annotation). It also reports `inconsistent` classes whose slots differ between two units that
  define them (one class, two definitions; a `<windows.h>` A/W macro renaming a virtual is the usual cause), for
  every polymorphic class. Out of scope: secondary vtables of multiple inheritance (only the vtable at offset 0,
  `??_7C@@6B<base>@@@`, is checked) and classes with virtual bases. A report only.
- **`c2keys`** (`tools/c2keys.py <0xADDR|unit|scratch.cpp> [name] [--flip S<n>[,S<m>]] [--site TEXT] [--stream
  [--full]] [--all-sites] [--retail] [--variant FILE] [--flags "..."] [--header-override H=F]`): compiles the unit
  under `c2dbg` with breakpoints on the back end's symbol allocator (SymInit `0x1071B9B0`, SymAlloc `0x107017EB`,
  SymAllocPool `0x107079C3`, SymFree `0x10706247`, SymMakeUserVar `0x1071DB20`, SymMakeEquiv `0x10703BA0`), the inline
  driver's copy and return and the commutative sort's comparator, and prints per traced function: the counts by
  class, `replay: N of N keys reproduced` (the allocator model of `docs/c2-backend.md`, "The symbol keys", run over
  the recorded allocations and frees; a miss names the first symbol), `hash: N of M` (each stored weight recomputed
  from the keys), then each sorted comparison whose two weights share height and size (the ones keys decide; all with
  `--all-sites`, those containing TEXT with `--site`), heavier first, with every leaf's key traced to its creation
  (class, name, phase). `--stream` prints the allocations of the reader and the expansions (and the optimiser's that a
  site reads; all with `--full`) and the splice frees. `--flip` searches the single edits that reverse every named
  site at once: 1-4 more frame or temp allocations at each named allocation or expansion start before the sites
  (and 1-4 more value-numbering temporaries before each of the optimiser's, when a site's leaf is one)
  (runs of points with the same effect as one line), one named symbol fewer, a site's own local first referenced at
  an earlier point (never before the reader's parameters); each is replayed and the other key-decided sites it
  flips are listed. A site whose operands differ in height or size is reported as not movable by keys. `--retail`
  lists ours' `fld A; fop B` against retail's `fld B; fop A` with our source line (`c2order`'s listings).
  `--variant FILE` (an address target) compiles a copy of the unit, in `build/c2trace/variant/`, with the function's
  definition replaced by the file's (as `trial.py` takes one), so a spelling's keys are read without touching `src/`.
  About 5-60 s a function. Tests: `tools/tests/test_c2keys.py` (the model, and live scratch compiles: every key
  replayed, the reader's order, the splice reuse, and an inserted local's predicted keys against a compile of it).
- **`c2dbg`** (`tools/c2dbg.py <unit> | --source <file> [--flags "..."]`, then `--bp <addr> [--args N] [--regs
  ecx,edx] [--ret] [--max-hits N] [--stop-after N]`, `--where`, `--function <substring>`, `--warnings`,
  `--functions`, `--cl-output`, `--undecorate`): a debugger harness over the Win32 debug API that compiles one unit
  with CL.EXE exactly as `build` does (the unit's flags, compiler and environment; the object goes to build/c2dbg/,
  never build/obj) and stops the back end, C2.DLL, at the given addresses: int3 bytes written into the live process
  once the DLL loads, so tools/vc6 is never touched. An address is a Ghidra address of C2.DLL (relocated by the load
  base) or an RVA written `+0x...`; `--module` names another DLL. Each hit prints the address, its hit number, the
  stack arguments and registers asked for, and with `--ret` the return value; at the end, the hit counts and the
  module's load base and timestamp (SP5's C2.DLL is 39A4A91A, build 8966). For SP5 only: `--where` names the
  function the back end is compiling at each hit, `--function` keeps the hits inside matching functions,
  `--warnings` prints its warning calls (C4710/C4711 with the function name), `--functions` lists the functions it
  compiles in order. As a library (tools/c2trace.py): `@c2dbg.probe(address)` registers a `handler(dbg, ctx)`,
  `install(dbg)` arms the registry, and `ctx` gives the registers, memory readers (`u32`, `cstr`, `struct` by a
  layout), `arg(i)` and `on_return(cb)`; the module docstring has the contract. Child processes are followed, and the
  compiler is terminated when a handler raises or the run is interrupted. In Git Bash, set `MSYS_NO_PATHCONV=1` so
  `--flags "/O2"` isn't rewritten as a path.
- **`behave`** (`tools/behave.py <addr>... | --all [--wall W] [--trials N] [--follow F] [--min-reach R] [--seed S] [--budget B] [--fpcw CW]
  [--json F] [-v] | --matched N | --mutate N`): a differential behaviour checker (user's ruling of 2026-11-27,
  `docs/rulings.md` "Process"). Needs the `unicorn` package (2.1.4: `python -m pip install unicorn` into the tools'
  Python 3.10; `numpy` and `capstone` are already there). Retail's image is mapped at its base with its initial
  sections; ours is the function's bytes from its object, relocated by `decomp.py`'s own `Resolver.relocate` (the
  agreeing sites trusted as in the compare), placed in a scratch region with its relative calls and own jump tables
  rebased. A referent of ours read at a site misaligned against retail (where retail's dword at ours' offset is
  no address) is placed from what the tree knows: a `DATA` annotation or a placement the unit's agreeing sites
  make (the unit's other functions are relocated once first: a .bss datum, a function-local static, a section's
  base, checked against retail's bytes), a vtable of `config/vtables.txt`, read-only data (`static const`, a
  vtable) where retail's .rdata holds its bytes (its pointers resolved), a datum only such sites read (a static
  guard) from the instructions' shape (the address retail's instructions of the same bytes hold, one left over
  every site), a string literal or float constant at a retail copy with the same bytes, or one retail holds
  nowhere in a region of the tool's own. Anything else is a poison address: a run that touches, stores, passes or
  returns it is inconclusive (the reason names the referent), never a difference. Each of N trials (default 24) gives both runs the same registers, `this`, 16
  stack argument dwords and memory: a 1 MB heap that random pointers point into, the allocator's blocks and .bss
  (zero in even trials, seeded in odd ones) are refilled per trial, any other page is mapped on first touch with
  seeded content, and in a quarter of the trials the low 64 KB reads as memory instead of faulting (so a chain
  through a NULL field goes on the same way in both). Values come from a structured mix (0, 1, -1, small integers,
  powers of two, heap pointers, float bit patterns) and from the constants the two codes compare against. Every call
  is a boundary: recorded (target; `this` only for a thiscall: a member by its decorated name, or an indirect call
  whose site sets ecx just before it and isn't `call [ecx+N]` (a COM vtable), `call [esp+N]` or followed by `add
  esp` (a __cdecl pointer); the stack arguments, each at the declared width of the callee's parameter, so a bool or
  short compares its low bits only; the memory changed since the previous call) and answered by a stub with values
  drawn from (trial, callee, how many times it was called before), so a call one side makes and the other doesn't
  shifts no later answer (a virtual call answers in 40% of the calls one of
  the RTTI objects the two codes name, so an inline NiIsKindOf loop or a NiDynamicCast passes); st0 for a float return (the callee's name, its code, or the caller's use of st0). These
  run for real, at any depth: an annotated function a header defines (an inline or template member, which one
  compilation may expand where the other calls it), a leaf callee up to 256 bytes at a known entry (an annotated or
  listed start, or a direct call's target: a seeded pointer into retail's .text is stubbed; a constructor, a copy, an
  operator=, an accessor: a stub wouldn't write its object), the callees the two call sets disagree on, and the
  CRT's pure helpers (and what they call); operator new/malloc are a bump allocator. A stub pops what retail's
  callee pops (its `ret N`), an import's `@N`, or for a virtual call what the pushes before it estimate; a run whose
  esp or callee-saved registers come back wrong is rerun with the other candidates. A stub fills an out-parameter or
  a returned class's buffer it is passed when the callee's signature says what it points to (the primitives, the
  math classes of `VALUE_SIZES` and `NiPointer`; a C callee's prototype is read from its definition); a stack byte
  nothing wrote reads 0 on both sides (the frames differ). A difference after a call that was passed a stack pointer
  the stub couldn't fill is `differs?`: the two frames may hold different stale bytes there. Compared per trial: the
  outcome (ok, fault, budget), the calls in order, the memory state at each call and at the end outside the stack,
  esp and the callee-saved registers, and the return as the function's type reads it (al for bool, st0 for float).
  A direct call from the function into a leaf callee that runs for real and isn't a header inline (one side may
  expand those at some sites) is recorded like a stubbed one (`real:0x...`: the size a scalar deleting destructor
  passes its pool), and a function with an EH frame has its state (the slot its frame setup's `push -1` wrote)
  compared at each call, renumbered by first appearance (-1 stays -1: two compilations may number the same states
  differently); a trial that agrees but for an EH state is `differs?` (only an exception thrown at that call would
  behave differently).
  Float values written by an x87 store, passed as such or returned in st0 also match within relative 1e-4 (float) or
  1e-9 (double), and as an overflow when both are beyond 1e15 or one side is an infinity or a NaN (a spill to
  float32 rounds or overflows where an 80-bit register doesn't): such a trial is `same~` and the function
  `equivalent~`. When both runs fault or run out of budget only the calls up to there are compared; when one side
  runs out of budget and the other doesn't, the side that ran out runs again with four times the budget, and if it
  still runs out both are compared as out of budget (an inline loop one side expands costs blocks the other side's
  stub doesn't; a loop that never ends on one side only is then missed). Two copies of one string literal passed as
  arguments compare equal, and in the trials where the low 64 KB reads as memory its stores aren't compared (two
  NULL objects' fields alias there). The FPU runs at control word 0x027F. `--budget` is in basic blocks (default
  10000). After the N trials come up to `--follow F` follow-up trials (default 16; 0: none), boundary-directed
  ("input-to-state", value matching, no taint tracking): retail's runs record each compare of the function and its
  real callees that a conditional jump reads (`cmp`, `test`, `sub` for flags, x87 `fcom*` read through
  `fnstsw`/`sahf`), its operand values and, for the varying one, where its value came from (a memory operand the
  run didn't write is its own input; a register's value is matched against the last read of it outside the stack,
  the stubs' answers, the stack arguments and `this`). A compare whose jump has gone one way only gets a follow-up
  with that input set to the other operand, and one above and below it (for floats the value and its neighbouring
  floats); a switch lowered to subtractions or a bounded jump table gets each unreached case (the subtractions are
  added back, and the case values join the constant pool); a run that stops on a NULL or small pointer in its first
  64 blocks gets the faulting base register's input set to a heap pointer; a compare that ran more than 32 times
  in one run against an unchanging input (a loop's bound) gets that input clamped to 2 and 1 (a pointer walk's
  next pointer to 0). Follow-ups build on each other over up to six rounds, are the same for a seed, and are
  counted apart: `follow-ups N (...)` after the trials' tally, `"follow": {"trials", "tally"}` in the JSON, and a
  difference found by one names its inputs (`; follow-up [0x10012340]=0x7 arg1=0x2`). An equivalence whose reach on
  either side (the share of the function's instruction bytes the trials executed) is under `--min-reach R` (default
  0.5) is weak: printed `equivalent (weak, N%)`, counted in a `weak` column of its own (the last) in the summary
  tables and as `equivalent (weak)` on the closing line, and `"weak": true, "reach": N` in its JSON entry (whose
  verdict stays `equivalent`); the JSON's top level also has `follow`, `min_reach` and the `summary` counts.
  `--matched N` runs N exact functions (ours = retail's bytes: any `differs` there is the tool's bug);
  `--mutate N` flips the first branches and changes the first immediates of N exact functions, and each mutant
  should differ (one on an unreached path or in the stack can't). What it doesn't see: a callee's own behaviour,
  reads, the order of stores between two calls, and paths the inputs don't reach; each function's `reached` gives
  the share of each side's bytes the trials executed. Most functions take under a second; loops that run to the
  budget and the stack search cost more: `--all` (530 functions, 24 trials) takes about 35 minutes, `--matched 400`
  about 2. Code addresses inside the function compare as one value (`self`), and a call to our own code through memory is a call to
  the function's retail address, and a compiler constant (string
  literal, float) goes where retail holds its bytes: the tree's address for it (`decide_copies`) when retail's bytes
  are there, else the first copy with those bytes, also at a site whose instruction agrees with retail's but pushes
  another referent.
- **`replay`** (`tools/replay.py capture ... | run ...`; its docstring has the design): `behave` on real inputs. `capture`
  spawns build/link/game/stbc_source.exe under Frida as `crashprobe` does (its exception and OutputDebugString report,
  keys only through its own windows and DirectInput buffer (`--esc`, `--key T:DIK`), `--shot`, `--load SAVE` as
  `crashprobe --load`, killed by its PID) and hooks every open function (crashprobe's cover set), plus `--matched N` exact
  ones as the false-positive check, or only `--functions`. A call whose ordinal is on the schedule (1st, 2nd, 5th, 20th,
  100th; `--per`, `--schedule`) blocks the game thread at entry while this process runs both sides in behave's emulator on
  the live memory, each page read from the process when Unicorn first faults on it (those pages are the capture: exact
  and bounded); retail's .data/.bss pages are retail's initial bytes with every datum both sides name replaced by our live
  one. From the 2nd call on (`--follow-first` for the 1st: startup calls ran for seconds under Stalker and an abandoned
  one broke the game), the live call is then followed by Stalker with callouts only at its own call sites, recording each
  callee's target and eax/edx; at its return the two sides run again with the stubs answering those returns, reading the
  pages that reaches (after the call). The emulator's regions move into a block the agent reserves in the game
  (`behave.set_regions`). Pointers into our image (in pages, registers, arguments and returns) are translated to retail's
  by the link map's symbol and the tree's address for the same name; a value inside a function, a string literal's or
  float constant's bytes, and a symbol without a retail address are left alone. `run` replays a capture (build/replay/
  capture.pkl.gz by default) through `behave.Checker` (`--seeded`: behave's seeded stub answers instead of the recorded
  ones) and writes build/replay/result.json; a call whose replay reads a page the capture didn't is inconclusive ("page
  not captured": our code changed its path since). Not recorded: a callee's writes (out-parameters, the object a
  stubbed constructor builds) and float returns; a float a function copies with `mov` after an x87 store is compared
  exactly. Captures hold memory derived from retail: they stay under build/ and are never committed. A capture may end
  early when D3D's windowed front buffer can't be created (seen while another game ran fullscreen): rerun it.
- **Import claims**: `build`, `match` and the gate check every `__imp_` entry of `config/symbols.txt` against the
  image's import table, and report a slot that imports another name as a `DATA:` problem.

## Ghidra sync (`ghidra names`)

`merge_lane.py` refreshes the exports at every merge, the types only when a header changed (by hand, after `build`: `python tools/ghidra/export_types.py`,
`export_names.py`, `export_data.py`); then run `ApplyStbcAll.java` in Ghidra's Script Manager and save. It runs, in
this order, `ApplyStbcTypes.java` on `build/ghidra_types.json` (every class, struct, union and enum from the
compiler's own `/Z7` type records: flattened members, typed `<Class>_vftable` structures), `ApplyStbcNames.java` on
`build/ghidra_names.csv` (function names, and signatures from the decorated names; it creates functions Ghidra's
analysis missed) and `ApplyStbcData.java` on `build/ghidra_data.csv` (globals, typed through their decorated
names); then save. Workers may also rename single matched functions through the MCP `rename_function_by_address`.

## Static initialisers (`statics.py`)

The commands read `build/report.json` and `build/obj`, so run a `build` (or `match` of the units) first. `match`
refreshes its units' rows in the report (when a report exists); `diff` compiles without refreshing them, so `renumber`
leaves any unit whose object is newer than the report and says to `match` it.

- `python tools/statics.py renumber` rewrites `_$E` annotations whose compiled numbers shifted (a header the unit
  includes gained a static). `merge_lane.py check` and `merge` run it. It settles each failing address that exactly
  one of the unit's initialisers fits, bytes and relocation targets, then one shift per unit (or one per block of
  the unit's annotations, in text order, when the rows agree block by block), then names every `jmp` stub of a
  renumbered unit after the body it enters (the stub is not told apart by its bytes). A row that was already failing
  in `config/baseline.json` doesn't vote: it takes its block's shift and is printed `LEFT ... left failing: <addr>`,
  and the unit is renumbered anyway. A shift keeps a run's internal order whatever it is: a failing row whose bytes
  fit its own name and a twin's (byte-identical exit destructors, numbered in either address order) votes with its
  allowed shifts when the other rows alone leave more than one (MetaSurfacePolygonizer's 0x4B5620 `_$E435` and
  0x4B5630 `_$E434`, both +1). An address settled alone whose number another annotation ends with (its targets
  were read from the stale annotations) joins the shift instead. An annotation that no initialiser of its unit fits
  is a source problem, not a shift, and is left alone. A unit whose rows really disagree ("no single shift fits"),
  or whose renumbering would still give one number to two annotations, is left as it was, and printed. One row out by
  one more than the rest is enough for that (the locale-id exit behind a unit's own objects): pair the unit's
  initialisers with the annotations by the object each one builds, and set the numbers by hand.
- `python tools/statics.py place-all [--write] [--evict] [--units <unit>... | --changed [<base>]]` places the NetImmerse registration stubs
  (NiStreamMacros.h: a `call NiXxx::Register; mov [static], eax; ret` body and the `jmp` stub entering it) in their
  units. The linker lays out `.text` and `.bss` in the same object order, so the bodies cut into blocks wherever every
  earlier store lies below every later one; between two such cuts the stores interleave, and the block is one unit's.
  A block goes to the one unit with `.bss` data among its stores (its DATA annotations, the statics its matched
  functions reach and those its own non-registration `_$E` initialisers write, `<iostream>` quads excepted), else the
  one unit with annotated code among its stubs, else the one unit with data between the block's last store and the
  next block's first that registers something there (a unit's own statics follow its registration stores), else the
  unit whose blocks surround it. A unit that owns a block by data inside it owns no other block by code or gap data.
  An annotated stub moves only when that evidence places it elsewhere and the numbers it needs are free; one it can't
  re-home stays, and `--evict` drops it instead (a lost match, for `regress --accept`). Stubs nobody holds then go to
  the unit of the code right before the block, or to the next unit when unannotated code comes first. A unit takes a
  stub only when its object fits it, bytes and Register target, each initialiser once. Without `--write` it prints the
  units it would change; it is idempotent, so regenerate its commit after a rebase by rerunning it. Rerun it when a
  unit gets its first annotated function or new matched functions that reach its `.bss`.
  - A unit whose registration annotations don't all match (its numbers shifted) is left as it is and printed: run
    `renumber` first. Placing around stale numbers adds stubs under the wrong ones.
  - `--units` limits what changes to the named units, and `--changed [<base>]` to the units whose `.c`/`.cpp` the
    branch changed against `<base>`'s merge base (default `main`), working tree included. The evidence still comes
    from every unit, but a stub moves only between units of the scope, and only they are written: a lane places its
    own units' stubs without touching the units other lanes work on. A stub another unit holds stays there; name
    both units to move it. `merge_lane.py` doesn't run `place-all`: placing is an ownership decision, made in a lane
    and reviewed with it.
- `python tools/statics.py place <unit> <lo> <hi> [--write]` annotates one unit's registration stubs in a range, when
  the caller has the evidence of ownership.
- `python tools/statics.py order [<unit>...] [--json] [--lines]` compares the order of each unit's own `.CRT$XCU`
  entries with retail's table (0x8BB000 to 0x8D84D0): the initialisers its headers and its own statics register, in
  the order the unit meets them, so the table shows the original's `#include` order as far as headers register
  something (`docs/levers/statics.md`). Each `_$E` takes its annotated address's index in the table; the entries off
  the longest rising run are out of place, each printed with the class or static it registers, the entries retail puts
  it between and its cause: `header` (an include read too early or too late) or `own static` (an object the unit
  defines, which no include order moves). When two entries are swapped the run keeps one of them, so either can be the
  misplaced one. Without units it prints the ones out of order; a named unit also gets its entries
  without a place in the table (their `_$E` isn't annotated) and the count of retail entries within its span that it lacks.
  - `order --check` fails (exit 1) only on a unit out of order that `config/include_order.txt` lacks: run it after a
    lane that changes headers or include lists, on a tree that is built and renumbered. A listed unit now in order, or with
    other entries out of place, is mentioned and doesn't fail. A unit with failing `_$E` rows or without an object is
    `not judged` (exit 2). `order --lines` prints the units as lines of that file. No other tool runs the check.
  - `comdat.py order` is another comparison: the addresses of one unit's code sections in `.text` against its object
    order (function definitions, inline copies, and with `--statics` the stubs' code), not the order the initialisers run in.

The tool's rules have tests: `python -m unittest discover -s tools/tests`.
