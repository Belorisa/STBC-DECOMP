# Static initialisers and unit layout

`_$E` numbering, registration stubs, guard bytes, and what the static layout says about unit boundaries. Read
`README.md` for how entries are written; `tools/units.py` and `tools/comdat.py layout` read the layout this file
describes.

## Static initialisers and unit layout

### Static initialisers and unit layout: shapes and numbering

- **The shapes of `_$E` functions.** A unit including `<iostream>` gets eight, the `ios_base::Init` quad then the
  `_Winit` quad, each laid out (hi, body, atexit thunk, exit destructor) in object order and usually numbered body n,
  exit n+1, thunk n+2, hi n+3. A handler table's four are (hi, body, atexit thunk, exit), numbered body n, exit n+1,
  thunk n+3, hi n+4 when no `_$S` sits between; a `.cpp`-scope `classHandlers` gives four, the fourth a 0x30-byte
  guard variant (Episode, Game, Mission). `static float X = NI_INFINITY;` is a pair (body n, `jmp` hi n+1), 0x20
  apart. Every unit including `<string>` or `<iostream>` also carries the locale-id pair: a 32-byte test-and-set (`mov
  cl, [0x9B3E34]`) and a 16-byte atexit (`push 0x402330`), sharing the guard byte of `std::ctype<unsigned short>::id`.
  Dynamic initialisers of the unit's own globals are annotated with the names its `.obj` gives them (`_$E173`,
  ArtificialIntelligence's aiMap): the higher number of a body/`jmp` pair is the `jmp`.
- **Runs of `jmp; call NiXxx::RegisterLoader; mov [static], eax; ret` are the NetImmerse headers' class registrations**
  (`NiRegisterStream` in NiStreamMacros.h, a header static per streamable class; Gamebryo 1.1.2 keeps the form in
  NiAnimationKeyMacros.h). A unit's run is the post-order of its NetImmerse includes; NiMain.h gives the
  full set (140 slots), alphabetical but for NiTriShape. The stubs are byte-identical and `.bss` resolves at retail's address, so a byte match doesn't
  prove placement. Registration runs give header include order: NiNode.h includes NiDynamicEffect.h; NiCamera.h
  includes NiRender.h, NiNode.h, then NiScreenPolygon.h (Gamebryo 1.2.2 agrees).
- **NiAVObject.h includes no property headers** (Gamebryo 1.1.2's declares NiPropertyState and NiRenderer): a unit
  that includes NiAVObject.h without NiMain.h registers only the property classes it includes for itself. A property
  registration in such a unit's retail run that its code doesn't explain is an include of its own, written with the
  run's address beside it (DamageVoxelGrid's NiAlphaProperty, TorpedoGraphic's NiFogProperty, NiSoundSystem's
  NiMaterialProperty, TGPhonemeSequence's NiImage and NiTextureProperty).
- **NiPropertyState.h declares the fifteen property classes and includes none of them** (Gamebryo 1.1.2's does the
  same, with the type numbers in NiProperty's enum). NiRender.h and NiScreenPolygon.h include it, so a unit that reaches
  one of them without NiMain.h registers no property class by that; DamageTool.exe's symbol table shows it too (36 of its
  52 objects that register NiRender or NiScreenPolygon register none of the fifteen).
- **Run sizes name the headers:** a 70-stub NetImmerse run is NiMain.h; 73 adds NiListener/NiSoundSystem/NiSource;
  117-120 add NiAnimation.h. A run the unit's `.bss` owns but its object fits only in part means the unit lacks one
  of those includes. A UI or ST unit whose registration run has holes
  is missing `#include "NiMain.h"`; add it where the run's first classes put it ("NiMain.h comes before the game headers" below) and run `statics.py place-all --units ...`. The
  NiListener / NiSoundSystem / NiSource triple follows the NiMain run, so those headers go after NiMain.h; included
  earlier, the triple lands on the neighbouring unit's (ModalDialogWindow 0x5040F0). A class's parameter types can
  explain a small registration block: `NiRotKey::KeyType` parameters in TGAnimationEntry.h give
  TGAnimationManagerClass its three key registrations, while the NiMain run before it is TGAnimBlender's (its rtti and
  `<iostream>` bytes lie among the stores).
- **The `<iostream>` run's shape names the inline flag** (docs/toolchain.md). Under `/Ob2` each `<iostream>`
  initialiser is one function (`mov ecx; call Init; push exit; call atexit`), the locale pair one 0x20 function and
  the NiMain registrations have no `jmp` stubs: a NetImmerse run is five functions, the locale guard plus two init/exit
  pairs, against ten under `/Ob1`. About 151 NetImmerse units carry one, and about 35 (keys, controllers,
  NiListener/NiSoundSystem/NiSource, particles) have the quads in their `.bss`; no Gamebryo header explains it
  *(open: a shared header including `<iostream>`?)*. A game unit with the `/Ob2` shape is built with `/Ob2` on /YX's
  terms (user's ruling): an `overrides` entry only when both its matches and its retail section order (`comdat.py
  order`) improve, the evidence recorded beside it (TGFontGroup, the only one). Single registration stubs alone don't
  show the flag: under `/Ob1` their bodies match too, and the `jmp` stubs are left without a retail address.
- **A quad packed without alignment, its exit guard tested with `test byte ptr [guard], 1`,** is a definition
  compiled favouring size, `#pragma optimize( "s", on )` around it (HullClass::classHandlers, 0x560400): `/O2` gives
  16-byte slots and `mov cl, [guard]`. The evidence is the bytes alone, so the initialisers it closes are
  MATCH-PENDING (user's ruling; `config/exceptions.md`).
- **`??_H` (vector constructor iterator) is emitted wherever a local array or `new[]` of a class with a constructor
  and no destructor is compiled, even when the empty constructor's loop is inlined away** (CameraMode's
  `NiPoint3 points[4]` in IdealControlledCameraMode::SweepToIdealPosition; the inline
  constructors of NiOBBox.h and TextureAnimManager.h's TextureAnimTrack): the object retail kept it from had such
  code (ChangeRenderedSetAction's copy at 0x401DC0, which nothing in that unit now explains).
- **`_$E` numbers count every static initialiser a unit sees, its headers' included,** so they shift whenever a header
  the unit includes gains one: a static data member (a class-scope `classHandlers` table; ProximityCheck's list; a
  NetImmerse header's static data member, such as NiBound's two, shifted every includer by +2), a class-scope `static
  const float` with an out-of-class definition (PhaserBank's three damage factors moved every includer by 3), or an
  inline function definition (eight NetImmerse accessors moved AppWrap by 8). A namespace-scope `extern`, an
  out-of-line declaration, member functions, enums and operators don't. Removing a static member's declaration shifts
  them the other way, except the stubs emitted before it (the `<iostream>` quads; TGObject::loadSizes made
  file-scope). A static added to the unit before an initialiser shifts it too (MetaVolumePolygonizer's `mesh`). Shifts
  stack across lanes. Run `statics.py renumber` after the build (`merge_lane.py` runs it); `regress` reports a missed
  shift as a lost match with unchanged source. Read a number from the unit's `.obj`, never guess, never order includes
  to keep a number, and never move data out of its class to avoid a renumber.

### Static initialisers and unit layout: guard bytes

- **A unit's statics share one `$S` guard byte until a function definition separates them:** Backdrop's handler
  table (guard 0x98D804) is defined first, then AddToSet..Cast, then the array and the map (their own guard,
  0x98D80C), in retail's `.text` order; defining the three together packed all guards in one byte. Two class statics
  separated by a function definition get separate bytes (WeaponSystem: classHandlers, Cast, visibleTargets), and two
  class statics whose quads sit apart with code between them are defined with that function between them
  (SensorSubsystem::sensorData). An inline function defined in the `.cpp` separates guard bytes too, without code in
  place: CameraMode's registry map took a guard byte of its own (bit 1 at 0x97EE18) once `CameraModeRegistration`,
  whose constructor is inline, was defined before `CameraMode::creators` rather than after; the stubs stay contiguous in
  `.text`. A guard byte apart from the NiRTTIs' means a function definition separates them (NiDDImage, NiImage). After
  such a move, check each `_$E` against `statics.candidates`: the stub of a group is its body's number plus the group
  size.
- **An exit-time destructor's guard bit is its definition order among the unit's guarded statics:** moving the
  registry map after the handler tables fixed 9 exit destructors (CameraMode); a missing earlier static shifts every
  later bit.
- **Several classes' handler tables sharing one guard byte** (bits 1, 2, 4, 8) are defined in one unit in retail's
  order (TopWindow.cpp holds MainWindow's, ConsoleWindow's and OptionsWindow's; DamageDisplay and DamageIcon at
  0x98A4B0, bits 1 and 2).
- **Guarded or not tells the kind of static.** A file-scope static's exit destructor has no `$S` guard; a class
  static's has one: an unguarded retail exit destructor means the original declared a file-scope `static` (LensFlare's
  list at 0x9861E0), and a guarded exit for a `NiPointer` static means a class static (NiDDImage, NiImage). An
  unguarded exit beside guarded ones in one constant group means namespace-scope globals mixed with class statics
  (TGPoint3's MODEL_* are `extern const` globals, ZERO and UNIT_X..UNIT_Z class statics on guard 0x980E00).
- **A file static is copied to an inlined call's `this`, a class static is loaded straight into it:** retail's `mov ecx,
  [s]; ...; mov edi, ecx` where ours has `mov edi, [s]` means the original declared a file static (TGEvent's
  objectEventMap: AddObjectReference, RemoveObjectReference and RemoveObjectReferences; the class's eventTable loads
  straight). Suspect it for a class static only its own unit uses.
  The reverse holds too: file statics of ours that DamageTool.exe's symbols name `ms_*` are the class's
  (NiD3DSelect::Callback and CreateRenderer).
- **`.bss` order tells zero-initialised statics:** VC6 lays the statics written `= NULL` or `= 0` out in definition order
  at the end of the unit's `.bss` (function statics after them) and scatters the uninitialised ones. An ordered tail in
  retail gives both the kind and the order (MetaVolumePolygonizer's shared buffers, 0x984504-0x98454C: Terminate).
- **The default-property init object:** a file-scope object whose constructor runs `new` and whose unguarded exit
  releases it (the 15 properties' `_<X>PropertyInit`, NiSoundSystem).
- **A unit's registration objects are defined before its handler table and module;** `.text` follows definition order
  (OptimizedSelectTarget).

### Static initialisers and unit layout: which unit owns a run

- **A stub's owner is the unit whose `.bss` its stores land in.** A unit's `.bss` follows object order, and its own
  `.bss` follows its registration stores: data in the gap after a block's last store places that block (every
  block its data decides agrees), unless the next unit registers nothing of its own (MSJExceptionHandler's data
  follows the run at 0x716130, which is the previous unit's). A block's registration stores are a `.bss` range apart
  from its quad bytes: the data among or just past the stores names the owner (FloatRangeWatcher::RID_INVALID,
  g_kVarManager, UITreeDialog's 0x98B7C4, WeaponPayload's nextID between two runs' store ranges), and so do the
  `<iostream>` bytes the stores surround. Two runs in a row are two units, even with the same include list (WarpSet
  0x4D6D80 and WarpTrail 0x4D8030; TGTraceStream and TGTraceOutput); two classHandlers in one store block are one unit
  (Planet's and Sun's at 0x98E308-0x98E45C). Without such data, the unit with code inside the block owns it, else the
  code before it. `statics.py place-all --write` after a build applies this, the surrounding `<iostream>` bytes
  included; rerun it whenever a unit gets its first annotated function or its includes change. An include added only
  for a misplaced stub shows up when the unit fits its corrected run exactly once the include is gone.
- **An `<iostream>` or handler quad belongs to the unit whose DATA range holds its `mov ecx, imm` variable,** even
  after another unit's code (LensFlare's run held 18 PhaserGraphic annotations); read the compiled numbers from the
  `.obj` (hi n+3, body n, thunk n+2, exit n+1). `place-all` doesn't move quads: move them by their `.bss` variable.
- **A class's NiRTTI can sit just before its unit's stores; its `$S` guard byte, among those stores, is the reliable
  evidence** (BoneStateController's rtti 0x9916E0 after BoneState's stores, its guard 0x991704 in its own run).
- **Header copies bound to a unit (`@unit`) are weak evidence of where its code is:** `.bss` data outranks them
  across blocks (Game's TGObjPtrEvent copies at 0x403290, TGSortedList at 0x44B980 pulled runs into the wrong unit).

- **An unreferenced vector constructor iterator (`??_H`) shows an array the optimiser removed.** An array of a class
  with an empty inline constructor and no destructor (`NiPoint3 points[4]`) is constructed by nothing at /O2, but the
  object still defines `??_H@YGXPAXIHP6EX0@Z@Z` with no caller. Retail's copy at 0x401DC0, in ChangeRenderedSetAction's
  run, says that unit had such an array (a local or a `new[]`); ours has none, and no header among those tried emits it.

### Static initialisers and unit layout: unit boundaries

- **A unit's code is contiguous:** its functions, the COMDATs of the classes it constructs (UtopiaModule's object
  holds the class factories and inline copies such as the PowerSubsystem getters and MainWindow's destructor) and the
  static initialisers of the NetImmerse headers it includes; that tells you which unit to annotate a copy in. A
  factory registration followed by NiTMap SetAt calls is `<X>Module::RegisterClasses` (TGNetworkModule).
  NiXxx::RegisterLoader static initialisers sit between a unit's functions at 16-byte slots (0x69EF60): not unit boundaries.
  Template copies the first object emits sit after that unit's run: TGAction's inline virtuals at 0x402770 place
  0x401450-0x40276F in ChangeRenderedSetAction. A template whose members retail keeps all out of line, unreferenced
  ones included, among one unit's code is an explicit instantiation in that unit: `template class
  TGSortedList<TGNetPlayer, int>;` in ChangeRenderedSetAction.cpp (0x401630-0x401DB2; user's ruling), the placement
  evidence stated in a comment at the line, the original file that held it unknown.
- **A registration retail lacks is a wrong include, and it can be proved class by class.** Retail's NiMultiTextureProperty unit
  registers nine classes and no NiStencilProperty; ours had it from `NiMultiTextureProperty.h`. The include taken out, CreateClone went from 99.4 to
  exact and nothing was lost. Compare the unit's run with retail's, take out the include that brings the extra class, give the
  units that use the class their own include, and `statics.py renumber`. The registrations are the evidence; a match gained is not.
- **NiMain.h comes before the game headers in most units:** 322 of the 341 retail runs of its size begin NiObject,
  NiAccumulator, NiExtraData, the order NiMain.h itself gives; a run that begins otherwise names the NetImmerse header the
  unit reaches first. In Nebula.cpp the order decided two reloads (Nebula::CreateOverlay).
- **A unit's `#include` order can be read off retail's `.CRT$XCU` run and put right without a score.** List the unit's own
  `.CRT$XCU` relocations, give each `_$E` its annotated address and that address its index in retail's table: an index lower
  than the one before it marks a header read too late or too early. Sort the units by cause first, since a few causes explain
  most: `<iostream>` or NiMain.h not first; a property or NiAVObject header after the class's own; a header's own includes
  in the wrong order (the controllers' headers, which Gamebryo 1.1.2 orders as retail does). `<string>` does not bring the `<iostream>`
  initialisers, so a simulation that lets it promises NiMain.h where `<iostream>` alone is enough. Keep a unit's change only
  when the whole unit is in order. An entry of the unit's own statics out of place (DisplayModelExtraData, GameSpy,
  TGDialogWindow) is no include. The table shows only headers that register something: where the others stand stays ours to choose.
- **A static object retail gives no initialiser has a class without a constructor.** The game's NiFrustum at 0x97EFE8 has none, and
  the debug engine's NiCamera constructor calls none (AnimOnly 0x42571E): NiFrustum has neither a default nor a six-float
  constructor, and its users fill a named object. An empty `NiFrustum() {}` of ours made an initialiser retail lacks.
- **A `NiPointer<T>` vector deleting destructor (`??_E`) with its `~NiPointer<T>` in a unit's tail shows a header the
  unit includes, and its order among the unit's other template copies:** a unit that compiles an inline building or deleting an `NiTArray<NiPointer<T> >` emits
  the pair, and it lands among the unit's `_$E` initialisers and header copies in the order the headers came in. Game
  keeps NiPointer<NiImage>'s pair (0x407CD0, 0x407D40; LODModel.h's inline constructors build the glow images'
  array) between NiCamera.h's copies and MetaVolume.h's pair (0x407D60, 0x407DD0), with `_$E` stubs before and
  after: LODModel.h came in on Game's include path there. The pair proves the header, not the includer:
  DamageableObject.h includes LODModel.h as a best guess at the host, with a comment at the include saying so, kept by
  the user's ruling until the real includer is found ("An include that retail's COMDAT order proves"). Read an
  unexplained `??_E`/`~NiPointer` pair in a unit's run as a missing include before annotating it to another unit.
  Its place among the `_$E` registration stubs proves nothing: a template copy falls at other places of the same run from unit to unit
  (the locale id pair at about 40). ChangeRenderedSetAction's NiPointer<NiTextureProperty> pair (0x401FB0, 0x402020) stood inside
  NiGeometry.h's stretch and came from TGIconGroup.h: read who uses the array's vtable instead.
  *Evidence required:* retail's pair in the unit's run and the header's own users; two worked examples (Game, ChangeRenderedSetAction).
- **A unit's run sits either before its code or after it; read which from the evidence, not from the layout.** Both
  orders occur among game units: run first (SetClass, Episode, ModelHelpers' neighbours in the property units) and
  code first, the run after the last function or before the last few (ScriptObject, SetObjectTable, TGNetPlayer, whose
  Copy follows its run, TGModelProperty's WriteScript). A NetImmerse unit is laid out code, then its `<iostream>` run,
  registrations and inline copies, often with its class's rtti quad just before its code (NiTextKeyExtraData 0x796BF0,
  NiMaterialColorController 0x7ABFC0, NiRollController 0x7B3CB0). Where a region's units are code first, a run
  annotated in the unit after it belongs to the unit before it, and the error runs on as a chain to an invented
  stub-only unit at its end: VisibleDamage 0x4B2070 and DamageMesh 0x4B3510 (StaticsUnit4B3510); TGPlayerEvent
  0x6BB8E0 and TGPlayerList 0x6BBC30; TGGameSpyEvent 0x6C1910 and TGSocket 0x6C25D0; TGModelPropertyInstance 0x6ED680
  and TGModelPropertyList 0x6EE0D0; ImageUtils 0x459390 through BezierCurve 0x461120 (StreamInitUnit);
  TGSystemWrapperClass 0x71BD20 and TGConfigMapping 0x71DCE0 (TGConfigUnit); TGModule 0x71E4E0. What decides it, in
  order: data among a block's stores (TGPoint3's constants inside the 0x45EC70 run's stores; TGSystemWrapperClass's
  handler object 0x99C6B0 inside 0x71BD20's), stores that interleave around one unit's `<iostream>` bytes (NiBezRotKey,
  NiEulerRotKey, NiMorpherController, NiParticleSystemController, D3DMaterialState), the registered classes the unit's
  code uses (ImageUtils' NiRender and NiImage, ModelHelpers' keyframe and visibility classes, NiEulerRotKey's float
  keys, the particle controller's forces and colliders; DamageMesh uses no streamable class), then the retail
  `.CRT$XCU` order below. A unit's include list padded with headers its code never uses is the mark of a run fitted
  one unit off (TGPoint3 had 70 of them; DamageMesh, TGMatrix3, NiMtlColorController, NiRollController,
  NiTextKeyExtraData): move the headers with the run, to the unit whose run registers them.
- **Retail's `.CRT$XCU` table (0x8BB000-0x8D84D0, `_cinit`'s `_initterm`) lists each object's initialisers together,
  in object order, and every object's list ends with its locale-id pair.** Cut the table at its locale pairs and each
  segment is one unit's: a pair annotated in the unit after the segment's is a shift (eight chains ran one unit late,
  MapWindow to TopWindow, STFileDialog to STNumericBar, STStylizedWindow to STToggle, PhaserBank to PhaserSystem,
  TGEventModule to TGBroadcastHandler, TGAttrTable to PyEmbedModule, TGPhonemeSequence to TGSoundModule; the last pair
  of each chain was left unannotated). One exception is systematic: a class-static or global-object quad defined in
  the `.cpp` can be listed after the next object's run, and its `.bss` object and guard byte land among the next
  object's stores, though its code sits in its own unit's text (GameSpy::classHandlers 0x69BF50 in
  GameSpyServerList's segment and stores; TGModelPropertyModule 0x6E9530; DisplayModelExtraData 0x680FA0). So the
  table proves ownership for locale pairs and registrations, and for a quad only together with its text.
- **Some retail objects hold several classes' `.cpp` code:** one `.CRT$XCU` list closed by one locale-id pair, with
  two classes' initialisers in it (their NiRTTIs, handler tables) or one class's code between the other's code and
  the pair, is one object, written as one `.cpp` in retail's definition order: SparkParticleController.cpp
  (with TexturedSparksController, 0x4D1C60-0x4D4120), TriShapeParticles.cpp (with TriShapeOrientedParticles),
  Planet.cpp (with Sun), TGMouseEvent.cpp (with TGKeyboardEvent and TGGamepadEvent), TGPhonemeSequence.cpp (with
  TGOverlayAction). Two locale pairs are two objects, whatever their classes: GameSpy and GameSpyServerList stay
  apart, GameSpy::classHandlers' quad being the class-static exception above.
- **An `<iostream>` quad is not always at the head of its unit's stub run:** it can sit inside the unit's code
  (STTopLevelMenu 0x53CDC0), trail it (STTargetMenuSubPane, STTiledIcon, STToggle) or come before it (STWarpButton,
  DamageDisplay). An `<iostream>` pair right after one unit's code and right before a registration run is usually the
  next unit's head (AnimatedTriShapeParticles 0x4D8D90); a pair after a unit's last function with no run after it
  stays the unit's own (STLoadDialog, STSaveDialog). A unit's handler-table initialiser can open it before its
  registration run: `mov ecx, <classHandlers>` at 0x539A70 started STTargetMenuSubPane's unit, ahead of the run at
  0x539D80. An `<iostream>` quad followed by NiMain registrations in a unit's `.text` tail means the unit includes
  `<iostream>` and NiMain.h.
- **A quad/guard pair bounds a unit** (ShipClass.cpp spans three retail units by its pairs). A unit whose run sits
  apart from its code is two units (TGIconGroupRegistration at 0x747A60 was inside TGIconManager.cpp). A second run
  after a unit's code means the `.cpp` is two retail units (NiAVObject, NiBound, NiTriShapeData and NiTriStripsData,
  split into `_Win32.cpp` halves; NiApplication, D3DTextureManager, NiPropertyState and others not split yet). Gamebryo
  1.2.2's `CoreLibs/NiMain/Win32/*_Win32.cpp` name the platform halves of split NetImmerse units (UpdateWorldData,
  CalculateNormals, Merge/Update). A run in the middle of a `.cpp`'s code is a unit boundary only when functions follow
  it before the next unit's own quads. Two COMDAT copies of one destructor don't prove two units: check that each unit
  would still be contiguous and carry its own locale pair before splitting (TGTrace, 0x720B50 against 0x720E20).
- **The locale-id pair closes a unit's trailing run:** a pair inside the run after a unit's code makes that run the
  unit's own, not the next unit's leading one (StartFiringEvent, 0x5B8440).
- **Stub-only units.** A run with its own quads and no code beside either neighbour is a stub-only unit. A unit can be
  only its `<iostream>` bytes: a locale pair plus quads whose `.bss` is just the two `<iostream>` bytes, between two
  units' blocks, is usually the unit before it (DamageMesh's 0x4B3510, BezierCurve's 0x461120). A stub-only NiMain unit is
  a 2,416-byte gap of an `<iostream>` quad, a locale pair and 70 stub pairs whose `<iostream>` bytes lie inside its own
  stores (StaticsUnit5BA010, after WeaponPayload's run, whose nextID follows its stores). Functions that sit between two
  runs, each run closed by its own locale-id pair in `.CRT$XCU`, are an object of their own with the run after them:
  a unit keeps its functions together on one side of its run (the compiler emits them together, under /YX before the
  header initialisers, the locale pair inside the run as in retail), so SetObjectTypeList's four functions at 0x40BF40,
  after SetObjectTable's run and before 0x40C020's, are SetObjectTypeList.cpp with that run. An unowned statics-only run belongs to the unit whose NiMain.h
  include places it whole (OBBRoot); a stub that fits only with one more include is evidence for that include
  (TGFuzzyTriShape's NiNode.h).
- **A class's vtable places its constructor:** the vtable sits in the `.rdata` of the first unit that emits it; one
  lying after a unit's own `.rdata` tables puts the constructor in that unit (MetaSurfacePolygonizer 0x88C698).
- **Funclets (`.text$x`) are grouped at the end of `.text`**, from 0x870FC0 (after the CRT's import thunks) to the end:
  the game units' EH unwind funclets (`lea ecx,[ebp-x]; jmp dtor`), nothing to write there. Their `jmp ~X` targets name
  which destructor copy each one calls. `python tools/comdat.py layout <unit> [lo hi]` lists a unit's sections in link
  order and fits them against retail.

### Static initialisers and unit layout: the statics tool

- **`statics.py place` for what `place-all` won't do:** `place-all` skips a unit without annotated code, so place a
  statics-only unit with `statics.py place <unit> lo hi --write` (StaticsUnit5BA010); the same fixes a block
  `place-all`'s default order gives to the wrong unit (strip the wrong unit's stubs first so their numbers are free),
  and annotates a run `place-all` leaves (Backdrop: 84 stubs). `place-all` keeps annotations that sit one unit late but
  match ("kept"); to re-home them, drop the stale annotations of the units concerned first, so their numbers are free,
  then run `place-all --units` (the ST units' runs).
- **`statics.py renumber` and failing rows:** it refreshes units with a failing `_$E` row before reading, shifts such a
  unit with its neighbours and prints it as "left failing" (CameraMode's 0x41DFB0); a `jmp` stub its stale targets
  settled wrongly joins the shift (TGObject's 0x6F08B0). It still refuses rows that really disagree ("no single shift
  fits"): shift those by hand, then `match`. Build before renumbering, since renumber reads only non-MATCH rows.
