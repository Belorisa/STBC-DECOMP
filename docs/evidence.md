# Reference sources and trust

Read this before naming a class, member or function, claiming an identity, or adopting code from a lineage source.
`AGENTS.md` is the project guide; this file holds the evidence sources and how far each is trusted.

- **Python 1.5.2** (`src/python`, from the upstream tarball): surviving original source, presumed authentic. A
  difference from upstream is a Totally Games modification and needs evidence (a `// TG: <evidence>` comment).
- **VC6 CRT** source in `tools/vc6/VC98/CRT/SRC`: surviving source for the CRT module. The game overrides
  `malloc`/`free` with its own allocator (`0x718D60`/`0x718DC0`). Retail links the service-pack CRT: where its code
  follows the SP heap (`__active_heap`, `__try` around the small-block heap), the SP4/SP5 source is the original
  (`C:\Recomp\installers\sp5\x\cabs\vc98\crt\src`, identical to `ref/dl/vs6sp4/.../vc98/crt/src` for
  `realloc.c`), not the RTM text in `upstream/vc6-crt` (realloc's unused `origSize` is the SP source's own).
- **SWIG `App` wrappers**: each string `Class_Method` (for example `ShipClass_GetAlertLevel`) names the C++
  class and method that the wrapper calls. This is the main naming evidence for game classes.
- **SWIG 1.3.6's `Lib/python/embed15.i`** (user's ruling, 2026-11-15): the same distribution as the runtime templates
  in `upstream/swig-1.3.6-r1429/`, mirrored there unchanged and adopted the same way. It is the Python inittab code
  in AppWrap: `swig_add_module`, `swig_add_builtin`, the replacement `main` that sets `PyImport_Inittab`
  (0x5BC190-0x5BC220), `swig_inittab` (config.c's table included again, 0x8E6388) and `_SwigImport_Inittab`
  (0x98F098).
- **Game scripts** (`C:\Recomp\Star Trek Bridge Commander\scripts\*.pyc`): show how the engine API is used. The
  BC SDK 1.1 (`C:\Recomp\bcsdk-1.1`, April 2002) ships most of them as `.py` source with comments, and four TG
  tools built from the same code base (AnimOnly, DamageTool, ModelPropertyEditor, STBCExporter).
  `Build/scripts/AI/Preprocessors.py` is the script the Optimized* AI classes were ported from, statement for
  statement: its `AvoidObstacles`, `FireScript`, `SelectTarget` and `ManagePower` are the Optimized* classes of those
  names, and `Build/scripts/Conditions/ConditionTorpsReady.py` is OptimizedTorpsReady. The ports' methods take the
  scripts' method names (OptimizedAvoidObstacles::NeedToAvoid, whose quadratic is WillCollide, exact as the script's),
  their members the scripts' attribute names in the project's style. Follow its statements, locals and term order
  before anything else there.
- **The demo's `stbcdemo.exe`** (`C:\Recomp\bcdemo\stbcdemo.exe`, the folder's only file, 6,168,647 bytes, built 2002-02-09 from `C:\UTOPIA\BRANCHES\DEMO\CODE`, no
  PDB shipped): a second build of the same code base two months before retail, with the same toolchain (identical
  Rich header except 24 more C objects). Its `nt` module still has `getcwd`, `putenv`, `popen`, `spawnv`,
  `execve` and the unconfined file functions, and it lacks the ban list, `\scripts\Custom` and dedicated-server
  strings: the 1.1 patch's custom-mission sandbox and multiplayer changes are what the retail build adds. Evidence
  for `// TG:` notes and for which retail code is new in 1.1; the project's internal name was "Utopia".
  As a second compile it settles a helper only where the two builds differ: every MATCH-PENDING function pairs
  byte-identical (relocations masked), its only demo-only functions are three `_$E` stubs, and call sets differ in
  three open functions (`sibling.py callsets --open`). So it can't show an inline helper both builds expand the same
  way; use it for call-set and `// TG:` questions, not for a spelling both builds share.
- **GameSpy SDK** (the 2001-era C SDK: `goaceng` server list, query and reporting, `darray`, `hashtable`,
  `gutil` crypt; retail 0x6A9930-0x6AD5B0, about 90 functions): lineage source like Python and the CRT (user's
  ruling, 2026-11-03), compiled as its own C module; a difference from the chosen lineage version needs evidence
  and a `// TG:` comment. Copies checked on 2026-11-15:
  - IGN's 2011 open-source GameSpy SDK (`github.com/nitrocaster/GameSpy`, BSD-3; common code 2.06.00, 2007) is the
    closest found. Its `darray`, `hashtable`, `nonport` and `md5` changed little and are candidates for adoption,
    while its server list and reporting code is the later generation (`serverbrowsing`, `qr2`): names and structure for
    retail's `goaceng`/`qr`, fitted to retail and proved by the gate.
  - `github.com/0xdefea7ed/nightfirespy` (GPL-2) reimplements a 2002 master server with the `enctype`/`gsmsalg`
    algorithms: leads only, never copied.
  - Croteam's official Serious Engine repository has no GameSpy code (it replaced it with its own GameAgent).
  - **The 2001 `goaceng` source, as remembered** (no copy on disk) (user's ruling, 2026-11-16): lineage for the names
    and structure of retail's server-list helpers, which IGN's 2011 SDK no longer has. Never pasted, every body fitted
    to retail and proved by the gate; a name not recalled with confidence stays marked invented.
- **Matt Pietrek's `MSJExceptionHandler`** (Microsoft Systems Journal, "Under the Hood", 1997-1998): lineage
  source for `game/MSJExceptionHandler` (retail 0x716A10-0x7177C0), the crash reporter that writes `<exe>.RPT`. Its
  banner and format strings, the `.RPT` extension and the static members agree with retail; no string in the binary
  names the class, so its names come from the article (user's ruling, 2026-11-15). Totally Games' additions
  (`TGSymbolEngine`, loading DBGHELP.DLL at run time) are named from the binary's strings.
- **Alexander Pukall's PC1 cipher**: lineage source for `TGEncrypt`, identified by its multipliers 0x15A and 0x4E35
  and its key schedule; member names follow the PC1 reference code (user's ruling, 2026-11-15).
- **The later Visual Studio CRT source** (VS .NET and on; no copy on disk, read from memory) (user's ruling,
  2026-11-15): lineage evidence for the parts VC6 ships no source for, the C++ EH runtime and the floating-point
  library (cv.h, cvt, intrncvt, strgtold, x10fout and the rest). Names, structure and layout only, as with the Gamebryo
  1.2.2 source: never pasted, every body fitted to retail and proved by the gate. The names in VC6's own LIBCMT objects'
  symbol tables come first.
- **The 1.0 retail CD's `stbc.exe`** (`C:\Recomp\bc-1.0-cd\Setup\stbc.exe`, extracted from the user's CD image;
  SHA-1 `46b75f50eba7538fb9dfadbc549102b14278f8e0`, 6,172,746 bytes, built 2002-01-29 from
  `C:\Utopia\current\code\Utopia___Win32_CDChecking`, no PDB shipped; `sibling.py --build v10`): the release build
  ten weeks before the 1.1 patch, not copy-protected. 90,679 of its functions equal retail's with addresses masked;
  35 annotated functions differ, which is what the 1.1 patch changed. It holds the three functions retail has
  binary-patched as the compiler emitted them, so their original bytes are known, not reconstructed from the dead
  body: FindDiscWithContents returns `0x115` for a NULL argument, CheckDisc's result is `neg eax; sbb al, al;
  and eax, 3`, and CDCheckWindow::RunCheck has `setne cl`. Evidence only, like the demo: never run, copied or
  committed.
- **Secret Weapons Over Normandy's PC demo** (Totally Games/LucasArts, 2003; installer `swondemo1_0.exe`, no longer on disk, SHA-1
  `e72089d818b59e358cb3421d2142b795b74368d0`; its executable carved from the InstallShield cabinet without running it:
  `C:\Recomp\swon-demo\pe\SWONDemo.exe_3fb55170.bin`, 3,035,136 bytes, built 2003-11-14 from
  `c:\Tesla\Current\Code\Tesla___Win32_Final`, PDB `Tesla_f.pdb` not shipped, no COFF symbols, no RTTI). Built with
  VC7.0 (linker 7.00, comp ids 28/29.9466), so no byte of it compares with ours: evidence for names and structure
  only. It shares only the TG framework's core: the event classes (TGEvent, TGBoolEvent ... TGObjPtrEvent,
  TGEventHandlerObject), TGObject, TGString, TGBufferStream, TGTimer, TGTrace, TGSound/TGSoundManager, TGMusic and
  the `.tgl` localisation. No NetImmerse, Python, SWIG, UI panes, model manager or GameSpy. Its handler names
  (`Class::Method` strings) are its own game's. Read like the demo: never run, copied or committed.
- **Secret Weapons Over Normandy's retail PC discs and their Placement Tool build** (the user's CD images in
  `C:\Recomp\Secret Weapon`; files read from the install disc's `GameData\GameData`, nothing run). `Tesla.exe` is the
  demo's build again (VC7.0, no symbols). `Tesla_pt.exe` (11,653,120 bytes, 2003-10-29, PDB path
  `c:\Tesla\Current\Code\Tesla___Win32_Placement_Tool\Tesla_pt.pdb`, not shipped) is an internal tool build with its
  asserts and trace strings kept: 380 original source paths (`c:\tesla\current\code\{common,ui,graphics,ai,...}`),
  341 assert strings with the original member names in Hungarian (`!ms_kCreators.GetAt(m_pcName, pAssertTest)`),
  128 `TG*::Method` names. Of its TG framework files, 30 have a unit of ours with the same name (TGObject,
  TGEventHandlerObject, TGEventHandlerTable, TGEventManager, TGTimerManager, TGString, TGStream, TGBufferStream,
  TGLocalizationDatabase, TGSoundManager, TGUIObject, TGButton, TGIcon, TGParagraph, TGApplication, ...), and it
  names 39 of our 175 TG classes. VC7.0 code: no byte comparison; evidence for the framework's names, members, file
  names and assert-visible statements, and for the statement shape of the templates and inlines it shares with ours (docs/rulings-cases.md, 2026-12-27);
  where retail's bytes decide a spelling, they win. Read like the demo: never run, copied
  or committed.
- **The BC SDK's debug NetImmerse** (`C:/Recomp/bcsdk-1.1/Tools/AnimOnly/AnimOnly.exe`, VC6 linker, April 2001;
  `tools/sdkdebug.py`): the SDK's animation viewer, linked against a DEBUG build of "NetImmerse Version 3.1" from
  Totally Games' shared tree (`C:\TGSharedExternal\NDL3\Src\{NiMain,NiAnimation,NiCollision,NiSurface,NiDirect3D,...}`).
  Freely distributed under the SDK's EULA: evidence only, read like the demo executable, never run, copied or pasted.
  Its 1231 asserts give the original file of the function they sit in, the line, and member names in the original's
  Hungarian (`m_pBase`; written in the project's style, `base`); its link order gives each original file's functions
  in definition order. Its code is /Od (NiDirect3D and NiSurface with /GZ), which VC6 SP5 reproduces byte for byte
  from the same source, so it settles spellings that compile to the same release bytes: statement and declaration
  order, the frame order of named locals (the lineage's local names reproduce it, ours may not), every inline call,
  and so an inline's cost. A difference from it needs evidence from retail's bytes (BC's engine is the same version,
  built a year later), and the source cites it at the code (`AnimOnly.exe 0x426171 (NiCamera.cpp)`).
  Not covered: TG's own NetImmerse additions (NiTriIntersect, the OBB classes, the Miles sound units) are not in it.
- **The SDK's `/GR` tools** (`DamageTool.exe`, `ModelPropertyEditor_s.exe`; `sdkdebug.py --exe ... rtti`): their RTTI
  names classes and direct bases. ModelPropertyEditor's is MFC and the C++ library apart from `TGStreamException`;
  DamageTool's names TG's damage-tool classes (`MetaVolumePolygonizer`, `BinaryVoxelizer`, `OBBForest`, ...) and
  template instances (`NiTMap<__int64, unsigned short>`): leads for our placeholders where retail's code is the same.
  DamageTool.exe (April 2001) also keeps its COFF symbol table (18,456 symbols: `PointerToSymbolTable` in the PE
  header, values are RVAs): the decorated name of every function, static member and function-local static of the
  damage, OBB, voxelizer and overlay code (`?ProcessTri@MetaSurfacePolygonizer@@...`). It is an earlier build of
  the same code: a retail function whose instructions match a DamageTool function's (masked addresses), or whose
  vtable slot, parameter list and role match one, takes its name; layouts and signatures that differ stay fitted
  to retail. The source cites the DamageTool address (`DamageTool.exe 0x41A5A0`). `sibling.py --build damagetool`
  pairs its functions with retail's (its names against our symbols, RTTI vtables, masked bytes, calls), and
  `sibling.py syms` prints a pair's decorated name against ours with what differs. A pair `syms` reports as
  `rtti` (vtable position) holds only where the two vtables have the same slots: DamageTool's NiRender and
  NiD3DRender have 52, retail's 55 (retail adds slots 16, 21 and 37), so the renderer's slot names come from
  NiD3DRender's byte-identical bodies, and NiRender's `ret` stubs take the name of the NiD3DRender slot they share.
  The DirectX 7 renderer's helper classes are DamageTool's (DDDeviceObject, DDFramebuffer, D3DRenderState,
  D3DLightState, D3DMaterialState, D3DTexturePipeline, D3DVBManager, D3DTextureManager, D3DLRUTextureManager and
  their nested classes); AnimOnly.exe's assert paths name the same files (`NiDirect3D\DDDevice.cpp`, ...).
  The same table is grouped by original object: each `@comp.id` record starts one object's static symbols (365
  objects, 143 with code), and an object's `.text` records give the addresses of its code sections, so 2,704 of the
  3,833 named functions fall in a known object. That gives, for the code DamageTool shares with retail, which
  functions one original file held (OBBNode, OBBLeaf and OBBRoot are one object), each object's `_$E` numbers as
  the original compiler counted them (what the numbers prove about header lists: `docs/levers/statics.md`, "A `_$E` number counts
  every static data member"), and the names and signatures of file-local `static` functions, which no other
  source has (`$T` numbers besides, which weigh each object's headers: `docs/levers/statics.md`; the TGA reader's `GetPixel24( NiFile &, unsigned char *, int )`, the SGI reader's `GetBytePixel`,
  `GetWordPixel`, `ProcessNormalRow` and `ProcessRLERow`, the texture manager's `Find*TextureFormatCallback`,
  `D3DDeviceEnumCallback`, `GetNextMipmapLevel`, `EnumZBufferCallback`). `sibling.py objects` reads the grouping. It has no
  line numbers and no `.file` records.
- **The SDK tools as sibling builds** (`sibling.py --build mpe|damagetool|exporter`, `sibling.py open`): release
  compiles of the TG framework and NetImmerse under other projects' declarations. Where retail's and ours' call sets
  disagree, a sibling that calls what retail calls (its masked bytes equal to retail's, or not) shows retail's
  decision made in another build too: evidence that the call is the source's, not an inline budget or a
  declaration count. A sibling's revisions (DamageTool is a year older, the exporter's NetImmerse is another
  version) make a disagreement with retail evidence of nothing by itself. The exporter (`STBCExporter.dlu`, a 3ds max
  plug-in, 1.3 MB, linker 6.0, built 2002-03-13) has no PDB path, no COFF symbols, no MSVC RTTI and no NetImmerse
  asserts (`sdkdebug.py --exe ... asserts|files|rtti` find none); what it names is 122 `Ni*` class-name strings (the
  NiRTTI names of the NetImmerse it links), one original path (`C:\tgsharedexternal\NDL3\PlugIns\MaxImmerse\
  NiMAXIKConverter.cpp`), the registry keys `Software\Numerical Design, Limited\MaxImmerse Paths` and
  `SOFTWARE\Activision\Star Trek: Bridge Commander\V1.0`, and the 3ds max SDK's decorated names (`ClassDesc2`,
  `CStr`: the plug-in's imports, not game code). So it is a function-level sibling only: `sibling.py --build exporter`
  pairs 6,008 of its 14,482 functions with retail's (5,394 identical masked) and 23 open functions, of which 6 have a
  call set that differs from ours and take retail's side (NiBezierTriangle::Refine, NiBezierRectangle::Refine,
  NiBezierCylinder::RefineStrip, NiKeyframeManager::Sequence::~Sequence, NiCamera::~NiCamera,
  NiGeometryData::GetViewerStrings). The pairs leave out what it shows best: its own code calls engine inlines retail never
  calls, so the setters are expanded there. Find a paired function its code calls next to them (the callers of
  NiMultiTextureProperty::Map's constructor, 0x1002F450) and read what follows: SetDarkMap (0x1002AC3D), SetGlowMap (0x1002B50A),
  Map::SetL and SetK, each with its flag (0x1002CDC5, 0x1002D9F5), and SetDecalMap with its count at 0x30 (0x1002B0CE). Its engine is not
  quite retail's: it has no glow alpha map, so its decal maps start at 4, and its NiTimeController seems 4 bytes shorter (the keyframe data
  at 0x38, retail's at 0x3C). The plug-in's own functions that call paired engine code (below 0x10048C50) have been read: the functions they
  prove carry the exporter's address in our headers. What counts: a write or read of a protected member from outside the
  engine went through a public function; where the lineage no longer has the class in that form (NiTextureModeProperty, NiImage,
  NiSkinController, the Bezier classes), that the member is protected is assumed. A public member (NiColor, NiPoint3) proves nothing.
- **Dark Age of Camelot's launch client as a NetImmerse 3.1 sibling** (`sibling.py --build daoc`; the user's own
  disc image, `C:/Recomp/dark age`, `game.dll` extracted beside it, stamp 2001-09-05, linker 6.0). Another studio's
  release build with the same engine version linked in: its strings name NiMain, NiSystem, NiAnimation, NiCollision,
  NiDirect3D, NiClod, NiPortal and NiSurface at "NetImmerse Version 3.1" and "NetImmerse File Format, Version 3.1".
  No symbols, no assert text, no RTTI for the engine classes; its PDB path (`C:\isiaze3d\mage3d\Release_DLL\game.pdb`)
  names a file the disc doesn't hold. What it is evidence of: the unmodified 3.1 engine, where retail's is Totally
  Games' modified copy (NiParticleSystemController's members sit 4 bytes lower there: `[esi + 0x144]` against
  retail's `[esi + 0x148]`), so a statement retail has and the Gamebryo 1.1.2 text lacks can be dated (in 3.1 already,
  or TG's). What it is not: a build with retail's flags. Its engine functions use `_EH_prolog` and ebp frames and
  keep calls retail expands (UpdateParticles calls `operator=` and `fabs` out of line), so a difference in the call
  set says nothing about retail's source by itself; a helper it calls out of line does show that the helper is a
  function of the source. Pairing is weak on large functions (by neighbour, about 30% alike): read the side-by-side
  (`sibling.py --build daoc fn <addr>`) before relying on a pair. Equal functions share one address there (0x50C05F serves three
  controllers), so an address is not one name: take the class from the callers. Header functions retail never calls stand
  out of line in it: NiColor's `+`, `/` and product with a colour (0x444CED, 0x444D34, 0x45EBA0), NiMultiTextureProperty's
  map setters (0x43538A to 0x4353F3), a NiGeometry function that marks the model data changed (0x43948B). A header's copies stand behind their first
  caller in definition order, which shows the header's own order (NiMaterialProperty's SetChanged behind the colour setters).
- **Tennis Masters Series as a NetImmerse 3.1 sibling** (`sibling.py --build tms`; the user's own disc image,
  `C:/Recomp/Tenis`, the game program cut out of its InstallShield cabinet into `extracted/tms.exe`, stamp 2001-10-04,
  linker 6.0, with base relocations). Microids' release build with NiMain, NiSystem, NiAnimation, NiCollision,
  NiDirect3D and NiSurface at "NetImmerse Version 3.1"; its data are NIFs of 3.0, 3.03 and 3.1, like the game's. No
  engine symbols, asserts or paths (its own code names `P:\Common\...` files). Unlike Camelot's, its engine code is
  built like retail's (inline SEH prologues): about 6,600 functions pair and 5,400 are identical when masked, among
  them functions that were long open here (NiBezierTriangle::Refine, NiBezierRectangle::Refine, NiBezierCylinder::RefineStrip,
  NiRawImageData::GetViewerStrings, NiGeometryData::GetViewerStrings, NiReadTGA, ProcessRLERow). A function identical
  there is the stock engine's own compile, untouched by Totally Games: its shape comes from the engine's source and
  build, not from anything the game added, and the sibling gives no second set of inputs for it (as the exporter).
  A function that pairs and differs is where Totally Games changed the engine, or where the two programs' inlining
  contexts differ: read the side-by-side (`sibling.py --build tms fn <addr>`). Its own code expands engine accessors as the exporter's does
  (NiImage's preferred format, 0x54CB75).
- **What none of the three shows** (the exporter, Camelot, Tennis Masters): NiAVObject's GetRotate by angle and SetRotateAboutCenter,
  NiMultiTextureProperty::Map's SetClampMode, SetFilterMode and SetTextureIndex, most of Gamebryo's other NiColor operators, and
  whether NiMain.h reads NiPick.h. Objects reached through globals were mostly not followed. The glow alpha map is in none of
  them: it is Totally Games' addition.
- **The SDK's TGL exporter** (`C:/Recomp/bcsdk-1.1/Tools/TglWordExport/tgl.dot`, a Word 2000 template, April 2002
  copy; the SDK page `tglexporter.html`). It is the writer of the `.tgl` format `TGLocalizationDatabase::Load` (0x6D17E0)
  reads, in VBA ("Confidential and Proprietary, Copyright 2000 by Totally Games"). The macro text is stored
  compressed (MS-OVBA) in the OLE streams `Macros/VBA/*`: modules `Main` (AutoExec, ExportTGL, ExportScript, which
  writes a screenplay-style document for outside writers, Prevalidate), `TGLBuilder` (the writer), `TGLString`,
  `StringHasher`, `frmExportPrepare`, `frmExportProgress`, `frmHelp`, an empty `ScriptBuilder`. Read with the
  standard library only (a compound-file walker and the OVBA decompressor); nothing from it is kept in the tree.
  - Format, from `TGLBuilder.OutputPackage` (`MAGIC_NUMBER = &H1701`, `MAJOR_VER_NUM = 1`, `MINOR_VER_NUM = 0`,
    `PACKAGE_EXTENSION = "tgl"`): a 16-byte header (magic, major, minor, string count, little-endian longs); one
    12-byte record per string (offset into the key block, offset into the text block, offset into the media block;
    the first two in characters, the third counting the same way, "irrespective of character width"); then three
    blocks, each led by its size: the key block (ASCII, the "String Name" column, NUL-terminated), the text block
    (UTF-16LE, NUL-terminated, the Unicode TextStream's BOM dropped; its size is in 16-bit units though the macro's
    comment says bytes) and the media file name block (ASCII, NUL-terminated: the "File Name" column, default
    `<String Name>.wav`, with the dialog's "Media Path" prepended unless the name starts with `/`; `\` becomes `/`).
    The optional "Speaker" column is prefixed to the text as `<speaker>: ` when asked for. Word's smart quotes and
    dashes, the ellipsis, vertical tab and the vulgar fractions are replaced by ASCII before writing.
  - Order and keys: the writer drops a row whose hash repeats ("Name conflict with ...", error 457) and sorts the
    records by the hash as 8 hex digits, which is the unsigned hash in numeric order (`StringHasher` puts the first
    table's byte first). `StringHasher` is a VBA copy of "the string hashing function that is used in TG games to
    speed lookup of strings by name. The original implementation was in C" (aaz 2-28-01); its four 256-byte tables are
    byte-for-byte `hashTable0..3` of `src/game/TGHashString.cpp`. The three sample files of the SDK
    (`Build/Data/TGL/Tutorial/Tutorial.tgl`, `Episode/Episode.tgl`, `Episode/M3Gameflow.tgl`: 1, 1 and 8 strings) read
    with this layout to their last byte and are sorted by `TGHashString`.
  - Against the source: `TGLocalizationDatabase::ReadHeader`, `LoadBuffers` and `WriteSample` have every field the
    writer has, in its order. The writer's names for them: the magic (WriteSample's `version`), `MajorVersion` and
    `MinorVersion` (WriteSample's `unknown1` and `unknown2`; the header already names them `majorVersion` and
    `minorVersion`), per record `StringName`, `StringData` and `MediaFileName` offsets (`TGLString`'s members, with
    `StringHash` and `Speaker`), and the third block is the media file block (ours: file name block; the SWIG
    `GetFilename` is the same string). The loader needs no sorted input (`BuildEntries` inserts), but a file the
    exporter wrote always takes `BuildEntries`' append branch: only a hand-made file reaches `FindInsertIndex`. Nothing
    in the source is wrong; the macro gives no lead on `BuildEntries`' register wall. Cite as `tgl.dot, TGLBuilder.OutputPackage`.
- **The SDK's AI editor** (`C:/Recomp/bcsdk-1.1/Tools/AIEditor/*.py`, with `AI manual.htm` and the sample scripts
  in `AI Manual/`): a Tkinter flow-chart editor (`AIEditor.py`, `ActionEntities.py`, `ActionUtils.py`,
  `CanvasUtils.py`, `ConfigUtils.py`) that reads and writes the AI scripts of `scripts/AI` as text, so what it emits
  is the Python API of the AI classes as the developers used it: `App.ConditionalAI_Create` with `SetContainedAI`,
  `AddCondition`, `SetEvaluationFunction` and `SetInterruptable`; `PlainAI_Create` with `SetScriptModule`;
  `PreprocessingAI_Create` with `SetPreprocessingFunction` or `SetPreprocessingMethod( instance, "method" )` and
  `SetContainedAI`; `PriorityListAI_Create` and `AddAI( ai, priority )` (priorities from 1); `SequenceAI_Create` with
  `SetLoopCount` ("-1 = infinite"), `SetResetIfInterrupted`, `SetDoubleCheckAllDone` and `SetSkipDormant`;
  `RandomAI_Create`; the evaluation function's `ACTIVE`, `DORMANT` and `DONE` are `App.ArtificialIntelligence.US_*`.
  `MakeBuilderAI.py` (5/24/2001, KDeus) rewrites a compound AI script into a BuilderAI one: `App.BuilderAI_Create(
  pShip, "<name> Builder", __name__ )`, `AddAIBlock( blockName, functionName )` (one `BuilderCreateN` function per
  block), `AddDependency( blockName, dependencyBlockName )` and `AddDependencyObject( blockName, objectName, object )`;
  the editor's "AI Distributes Building" is that: the game "will take a little longer to create your AI, distributing
  its work across several frames, so that it doesn't hitch the framerate". `AILogging.py` is the log protocol:
  port 61257, a message is `"%d*" % len( pickle ) + cPickle.dumps( tree )` where the tree is a list of `( depth,
  text )` tuples whose first text names the root; `AIActiveLogView.py` is the viewer. This is the other end of
  `AILog::CloseRoot` and `AILogScope::Report` (they import the module `AILogging`, call its `Log` and pass that list);
  the module is in no script folder of the retail install (only in the SDK's tools), so retail's import fails and reporting stays off unless it is added. It names no
  field or state of the AI classes beyond the above; every Python method it calls is in `AppWrap.cpp`.
- **The SDK's prose** (`C:/Recomp/bcsdk-1.1`: `AI manual.htm`, `Working with Characters.htm`, `MissionLib.htm`,
  `lipsync.html`, `damagetool.html`, `artinfo.htm`, `modelpropertyeditor.html`, `ingame.html`, `basics.html`,
  `apibasics.html`, `makingamission.html`, `tglexporter.html`, `animonly.html`, `requirements.html`; the `.doc` files
  are the same text). Script-level documentation by the developers; it gives the vocabulary the scripts use and the
  parameter lists of the SWIG methods, never a C++ member. What it settles:
  - `Working with Characters.htm`: the Python API of CharacterClass and CharacterAction. `CharacterAction_Create(
    pCharacter, ActionType, "DetailString", "To", bTurnBack, pDatabase )`: the fifth argument is the developers'
    `bTurnBack` ("AT_SAY_LINE ... 'To' is who to turn to, 1 to turn back"), and `AT_SAY_LINE_AFTER_TURN` "waits
    until they are done turning". Its list has `AT_SET_LOCATION`, `AT_MOVE`, `AT_TURN`, `AT_TURN_BACK(_NOW)`,
    `AT_DEFAULT` ("resets their limbs"), `AT_BREATHE`, `AT_SPEAK_LINE`, `AT_SAY_LINE`, `AT_PLAY_ANIMATION(_FILE)`,
    `AT_LOOK_AT_ME(_NOW)`, `AT_WATCH_ME`, `AT_STOP_WATCHING_ME`, `AT_MENU_UP/DOWN`, `AT_(EN|DIS)ABLE_RANDOM_ANIMATIONS`,
    `AT_GLANCE_AT/AWAY`, `AT_BECOME_(IN)ACTIVE`, `AT_(EN|DIS)ABLE_MENU`, `AT_(EN|DIS)ABLE_INITIATIVE` and
    `AT_SET_STATUS`; it does not have `AT_SET_LOCATION_NAME`, `AT_TURN_NOW`, `AT_FORCE_BREATHE`,
    `AT_SPEAK_LINE_NO_FLAP_LIPS` or `AT_SET_AUDIO_MODE`, which the binary's enum and its "Force Breathe" type name
    do. The class's terms (`YesSir`, `Initiative`, `RandomAnimationChance`, `BlinkChance`, `AudioMode` with
    `CAM_*`, `WalkOnChance` of "Extras", `CSP_SPONTANEOUS/NORMAL/MISSION_CRITICAL` line types, `Frankensteining`
    of head and body in `artinfo.htm`) are the names the header already has.
  - `lipsync.html`: a `.LIP` file beside the sound gives the phonemes, else "random phonemes"; made with Microsoft's
    LISET ("linguistically enhanced wave file", `.LWV`) and `App.CharacterAction_ConvertFolderLWVs( path )` from the
    `-TestMode` console. That is `CharacterAction::ConvertFolderLWVs` and the `.LIP` paths of `Play`. `artinfo.htm`
    adds three lip-sync head textures ("a", "e", "u"), three eye-blink textures, and a ponytail bone as the mouth
    bone for "pseudo lip-syncing".
  - `artinfo.htm` (ship art, damage): `_glow` and `_specular` texture-name matching and the ship script's
    `SpecularCoef`, `DamageRadMod`, `DamageStrMod` (loadspacehelper's `SetSpecularKs`, `SetVisibleDamageRadiusModifier`,
    `SetVisibleDamageStrengthModifier`); "the burn value and the hole value" of the damage, which the ship scripts'
    `AddLOD` comment lists as "File Name, PickLeafSize, SwitchOut Distance, Surface Damage Res, Internal Damage Res,
    Burn Value, Hole Value, Search String for Glow, Search string for Specular, Suffix for specular" (LODModelPart's
    `obbLeafSize`, `distance`, `surfaceDamageRes`, `voxelCellSize`, `surfaceScorchLevel`, `surfaceDamageLevel`,
    `glowSuffix`, `specularFilter`, `specularSuffix`); and the voxel file: "a `_vox.nif` file is created in the same
    directory as the original .nif to keep track of the structure of the ship" the first time a ship loads, to be
    thrown away when the geometry changes. `damagetool.html` calls the tool's output the "damage script"
    (`DamageShip.py`, `DamageShip.AddDamage( pShip )`) and its clicks "damage spheres", with "polys added" to the
    model; it uses neither "voxel" nor "visible damage".
  - `modelpropertyeditor.html`: the property fields by their editor labels (Hit points, Repair complexity, "Disabled
    at (%)", Radius, Critical/Targetable/Primary flags, 3D and 2D overlay position; Ship genus and species, Mass,
    Rotational inertia, Stationary, AI String, Death explosion sound; Normal power/second; Sensor base range, Max #
    of probes; Max speed, acceleration, angular velocity and acceleration, Engine sound name; Power output, Main and
    Backup battery limit and conduit capacity; Maximum repair points, Repair teams; Glow color, Shield strength,
    Charge rate; Single fire only, Slow weapon, Firing chain string; Weapon ID, Dumb-fire capable, Groups, Damage
    radius factor, Icon number, Icon above ship, Icon position; Max charge, Max damage, Max damage distance, Min.
    firing charge, Normal discharge rate, Recharge rate, Fire sound, Firing arc icon number, Icon offset; Immediate
    delay, Reload delay, Maximum ready; Cooldown time). Each label names the same-named SWIG getter or setter, so it
    is evidence for member names behind them. Also: `data/TGL/Subsystems.tgl` holds the localised subsystem names of
    the target menu, and a script's `HardpointFile` entry points a ship script at its hardpoint script.
  - `AI manual.htm`: the editor's tutorial vocabulary (Conditional, Scripted (plain), Preprocessing, Priority list,
    Sequence, Random, Compound, Special), "ACTIVE" and "DORMANT" as the conditional's results, "1 km = 5.71428 game
    units". `ingame.html`: the placement editor's button names ("Chase", "Togl Plcmnts", "Insert Object", "Attach
    Waypoint", "Switch Sets", "Edit Name"), already the strings of `PlacementEditor`. `MissionLib.htm`, `basics.html`,
    `apibasics.html` and `makingamission.html` are mission-script documentation (MissionLib's function list, the
    Game/Episode/Mission hierarchy, the globals `g_kSetManager`, `g_kEventManager`, `g_kTimerManager`,
    `g_kIconManager`, `g_kUtopiaModule`): no C++ placeholder is named by them.
- **The model property editor's `App.py` and `GlobalPropertyTemplates.py`** (`C:/Recomp/bcsdk-1.1/Tools/
  ModelPropertyEditor/`): the editor build's SWIG shadow module is a subset of the game's `Build/scripts/App.py`:
  104 shadow classes (52 with their `Ptr` twins) against 630 (the TG framework core, `TGModelProperty*` and the property classes), 940 `Appc`
  names against 5,711, every one of them in the game's. No class or method exists only in the editor's; the two
  differences are the shadow style: `TGPoint3` has no `NiPoint3` base (the editor's module has no `NiPoint3`), and
  `SubsystemProperty.GetPosition` is bound straight to `Appc.SubsystemProperty_GetPosition` where the game's
  `App.py` wraps the result in a `TGPoint3Ptr`. The signatures are the same, so it adds nothing to `AppWrap.cpp`.
  `GlobalPropertyTemplates.py` is byte-identical to the game's script: twelve `App.ShipProperty_Create` templates
  setting `SetGenus`, `SetSpecies`, `SetMass`, `SetRotationalInertia`, `SetShipName`, `SetModelFilename`,
  `SetDamageResolution` and `SetAffiliation`, then `App.g_kModelPropertyManager.RegisterGlobalTemplate`; those are
  `ShipProperty`'s members `genus`, `species`, `mass`, `rotationalInertia`, `shipName`, `modelFilename`,
  `damageResolution` and `affiliation`, the lines `ShipProperty::WriteScript` writes.
- **The SDK's sample data** (`C:/Recomp/bcsdk-1.1`), as inputs for `behave.py` and `replay.py`:
  `Art/Marauder/MarauderLow.NIF` (13,254 bytes, "NetImmerse File Format, Version 3.1": NiNode, NiTriShape(Data),
  NiTextureProperty, NiImage, NiMaterialProperty, NiZBufferProperty, NiTextureModeProperty,
  NiVertexColorProperty) is read by `NiStream` and the `LoadBinary` of those classes in `src/netimmerse`;
  `MarauderLow_vox.nif` (10,820 bytes: NiNode, NiBinaryVoxelExtraData and NiBinaryVoxelData) is the voxel file
  `LODModelPart::GetVoxelFileName` names and `NiBinaryVoxelData::LoadBinary` reads; the `.tga` files beside it (RGB 24 or
  32-bit, 16 by 4 and larger) go through `NiTGAReader`; the `.max` files (the Marauder and the three skeletons) are
  3ds max scenes no loader of the game reads. `Build/Data/TGL/Tutorial/**/*.tgl` (three files) are read by
  `TGLocalizationManager::Load` and `TGLocalizationDatabase::Load`. `Tools/DamageTool/ConfigFile.txt` (15 bytes,
  `Data/Galaxy.nif`) is read by `DamageTool.exe` only, and its `Data/Galaxy.nif` is not in the SDK;
  `DamageTool/Damage.tga` (128 by 128 RGBA) and `Data/Damage1..4.tga` (64 by 64 RGB) are the damage textures
  `LODModelPart` names (`damageTexture`, `damageMap`). `Art/Skeletons` and the Marauder `.max` files are for the art
  pipeline; `AI Manual/*.bmp` are screenshots of the AI editor.
- **NetImmerse 3.1**: class names come from strings and later public Gamebryo material; trust is decided case by
  case.
- **Gamebryo 1.1.2 SDK** (`C:\Recomp\gamebryo-1.1.2`, April 2004, the closest surviving engine release): headers,
  `.inl` files and static libraries with CodeView debug information, and in `AppFrameworks`, `Samples` and `Tools`
  the source of NiApplication, NiAppWindow, NiFrameRate, NiCursor, NiFont, NiInput, the samples and the tools (the
  evaluation's timelock lives in NiSystem's `timelock`/`NiSystemTimelock` objects); six NiMain variants are built with the VC6
  Processor Pack back end (`@comp.id` 49.9044). It is lineage evidence two years newer than the game's engine:
  names, signatures, member order, vtable order and inline helpers are strong evidence once retail's bytes agree,
  and a source comment cites them (`// Gamebryo 1.1.2: NiNode::AttachChild`). Layouts and vtables are always
  fitted to retail, never taken as they are. The SDK itself (headers, libraries) is never committed and never
  pasted into `src/`; an `.inl` body may be the base of a helper whose behaviour retail confirms, and it then goes
  through the gate like any reconstruction (user's ruling, 2026-11-03).
- **Gamebryo 1.2.2 source** (`C:\Recomp\gamebryo-1.2.2`, `NiVersion.h` 1.2.2.6, 2005): the full engine source
  (`CoreLibs\NiMain`, `NiCollision`, `NiAnimation`, `NiOldParticle`, `NiDX8Renderer`, ...) under the same policy as
  the 1.1.2 SDK: lineage evidence three years newer than the game's engine, read for names, control structure,
  helpers and member order, never pasted into `src/` and never committed. A reconstruction is written in the
  project's style, fitted to retail and proved by the gate, and cites its source (`// Gamebryo 1.2.2:
  NiOBBNode::DivideTriangles`). The headers differ little from 1.1.2's (user's ruling, 2026-11-03).
- **NifTools `nif.xml`** (`C:\Recomp\nifxml`, from `https://github.com/niftools/nifxml`, GPLv3): the NIF file
  format by version, and it names Bridge Commander for versions 3.0 and 3.1 (the game's `.nif` files are 3.0 and
  3.1). It gives each class's inheritance and the order, types and names of its streamed fields: evidence for the
  `LoadBinary`/`SaveBinary` bodies and for member order and names, cited in a comment
  (`// nif.xml: NiAVObject.Translation`). Under the same policy as the Gamebryo SDK: never committed, and no code is
  generated from it.
