# Tried and settled

What the project has already worked out, swept or refused, so that nobody does it again. One line a subject: what was
asked, what came out, and what would reopen it. A function's own tries are on its card (`tools/cards.py show <addr>`);
how a spelling works is in `docs/levers/`; the user's decisions are in `docs/rulings.md`. Read this page before
proposing a lane, a sweep, a source to read or a header theory, and add to it when a lane settles something.

**A verdict expires when what it rests on changes.** A text refused because of the headers, the build setting or a
shared helper of its day can be exact later (PhaserGraphic::UpdateChargeUp was, a week after its text was written). So
reopen a line only by naming what changed since. "Nobody has tried it lately" is not a reason.

## How the original was built: settled

| question | answer | still open |
|---|---|---|
| compiler and flags | VC6 SP5, one recipe a module. No unit flag and no per-function pragma explains an open function (`docs/toolchain.md`, "The flag sweep"); SP4 and RTM give the same code | |
| precompiled header | `/YX`. Most game files read one shared header list, ended before their own headers; ours is `src/game/GameHeaders.h`. `/Yu` is ruled out: it drops the header initialisers retail has in each file | whether a few more headers belong to it. Its order was compared pair by pair with retail's copies: nothing moves |
| which files share the list | 224 game files; 20 with short lists and 36 framework units have `/YX` over their own; the rest build without | 14 framework units (Network, Model, Sound and kin) and 7 game files whose lists fit nothing yet |
| `<windows.h>` | the engine's main library read all of it, NiFile and NiMemStream didn't (DamageTool.exe's symbol numbers) | in: NiSystem.h holds it (inferred from Gamebryo), read by the containers so that no #undef is needed; TGObject.h reading it fits as well and shows nothing more |
| did a file reuse the `.pch` or make its own | makes no difference to code, order or `.bss` | |
| link order and unit boundaries | from retail's `.CRT$XCU` table, applied; `tools/statics.py order --check` knows the exceptions | |

## Header theories that were wrong or can't be proved

- **DamageableObject.h brings too much code:** no. The fit that said so finds a surplus on our own objects too. Test a fit on our own
  objects before believing it.
- **One faulty header makes files too heavy:** no single header explains it better than chance. Each file's own list differs.
- **Our comments make the headers heavy** (statements from line 128 on weigh more): true and small, some 10 units in a file.
- **Lighter includes bring a file nearer to retail:** not as a rule; as many go further away. An include goes out because the text
  doesn't need it, for no other reason.
- **The code missing ahead of NiPointLight and NiRawImageData holds the effect functions back:** no. they needed code ahead of NiProperty.h, or less in their
  own files; `<windows.h>` gave PhaserGlow's its share, MetaNebula::CreateExterior is still short.
- **NiPick.h belongs in NiMain.h:** undecided. The fits favour it, no copy or symbol shows it. It stays out without proof of its own.
- **Functions of Gamebryo's headers that no 3.1 build shows** (NiAVObject::GetRotate by angle, SetRotateAboutCenter, Map::SetClampMode,
  SetFilterMode, SetTextureIndex, 17 NiColor operators): looked for in three programs, not found. They stay out.
- **`classHandlers`, the name of 151 classes' static table:** no common name in any tried form keeps the `.bss` order; the original form is unknown.
- **Functions that flip with declaration counts:** never tuned. Adding real declarations at one shared place for all of them was
  checked and refuted (CreateStalkLines, SaveModuleState and UpdateAI read no common header the others lack).

## Evidence sources already read

| source | read for | left unread |
|---|---|---|
| DamageTool.exe | symbols, signatures, statics, file-local names, `_$E` and `$T` numbers: used throughout | the `$T` numbers file by file for the engine's other headers |
| AnimOnly.exe | asserts, files and lines, debug bodies | |
| STBCExporter.dlu | its own code's calls into the engine: every class | |
| Dark Age of Camelot, Tennis Masters | header inlines kept or expanded: NiAVObject, NiColor, images, properties, camera, lights, geometry | NiStream, keys, NiKeyframeManager, particle forces, objects reached through globals |
| Tesla_pt.exe (the later TG build) | every counterpart of a pending or open function | nothing: it has no NetImmerse, UI, icons, network or animation |
| the demo and 1.0 builds | the open functions' pairs, context flips | |
| Gamebryo 1.1.2 and 1.2.2 | the text behind the engine's functions and headers | it has no voxel, polygonizer, Bezier surface or keyframe-controller text |
| the game's and SDK's scripts | the Optimized* classes, SWIG names | |
| other NetImmerse games (Simon 3D, Freedom Force, Tetris Worlds, NDL's tools) | versions only: 2.3 or 4.x, no use for 3.1 | |
| the web | NetImmerse 3 headers and other builds: none found. Other VC6 projects: bw1-decomp is the one close to ours | |

## Sweeps that are used up

Each went over every function it applied to; none is worth running again on the same source.

| sweep | result |
|---|---|
| saved texts of older lanes under the shared list (2,300 compiled, open and pending) | none exact without an unproven element |
| pending functions with their plain text (all of them once, 123 again on later headers) | none exact |
| pointer tests, `p` against `p != NULL` | plain saves 2 tuples a test; what it closes is closed |
| accessor against member read, one at a time | same code almost everywhere |
| ordinary spellings and groupings of the pending functions | used up |
| one register priority changed at a time; one local reused or written out | none exact |
| conditionals, lists, `a * b` order, small arrays as initialiser lists | used up |
| inline levels proved by a neighbouring call | used up |
| functions of the wrong visibility, constness, signature or overload | used up |
| blind looks at the open functions, by Opus or Haiku | the fresh reading ends at the card's verdict |
| definitions in address order, template copies by first use, members inside or behind the class | applied |
| declaration counts over the open functions (`ctxscan`) | only the functions listed below flip |

What still pays: **one mechanism traced to its cause, then every function that has it.** Picking by score, by class or by age of the
verdict stopped paying long ago.

## The open functions, by what would move them

- **Flip with header changes, their source is right:** AIManager::UpdateAI, SaveBMPFile, SunEffect::CreateSphere, Nebula::CreateOverlay,
  TGAnimationEntry::AddNode, probably D3DMaterialState's constructor;
  exact today and of the same kind: MapWindow::CreateStalkLines, MultiplayerWindow::SelectServerHandler,
  NiMultiTextureProperty::CreateClone, AtmosphereShockWave's constructor, OptimizedSelectTarget's constructor. Report where they stand; nothing else.
- **Waits on the header list:** MetaNebula::CreateExterior.
- **Exact text known, refused or left by the user:** BinaryVoxelizer::SetUp, SaveTGAFile, SpaceCamera::UpdateSpaceDust,
  DamageableObject::ApplySplashDamage, ShipClass::SetupProperty. Not proposed again without new evidence.
- **Traced to one decision of the back end, no spelling found:** the others. The PARKED note states the decision in numbers. The nine
  of them in shared-list files that were compared have retail's exception states, so the build is no longer a reason there.

## Refused, and not proposed again

- Dummy declarations, padding members, filler functions, unused locals, bare tests: whatever they close. Other projects use them (bw1-decomp's
  precompiled header holds filler code); here they are fakematches.
- The `Create` that passes file and line (retail's 0x718CD0 has no caller); one spelling in some copies of a repeated block and another in the rest.
- Swarms of small models on the open functions: 96 texts, none better than ours.
