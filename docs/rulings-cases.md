# The cases behind the rulings

The decisions the user's rules in `docs/rulings.md` came from, by the same topics, each with its date: single functions,
headers and units, and the reasons in full. For a rule, `docs/rulings.md` decides; for what a function counts as today,
`config/exceptions.md` and the build do. A verdict here is the one given on its date, and isn't a rule for another function.
Only the user adds or changes a ruling; one that a later one replaces is removed or says so.

## Merge acceptance: lost matches and dips

- **A change with strong evidence goes in, the matches it costs included** (user's ruling, 2026-12-28, replacing the rule
  that every lost match waits for the user). The evidence decides:

  | evidence | what happens |
  |---|---|
  | strong: retail itself (its instructions, its tables such as `.CRT$XCU`), or an original build that retail doesn't contradict (DamageTool.exe's symbols, the SDK debug build's statements) | the change goes in; its lost matches and dips are accepted at merge (`--accept`) |
  | medium: the Gamebryo text alone, or two sources that disagree | the user decides |
  | weak: only the inline budget, the registers or the schedule fit it | it never costs a match |

  Its limits:
  - Retail's bytes win. The debug build is older than retail: where a function can't match in any reasonable form with the
    change, the evidence doesn't apply to it.
  - A lost function goes back on the open list with a `// PARKED:` note and a card entry naming the change that cost it. It
    is worked again on the new base; the change is never undone, and no header tuned, to get it back.
  - One commit per cause. The user sees every loss in a table, after the merge.
  - **The brake:** a cause that costs more than five exact functions (pending ones count) stops and goes to the user first.
  - A lost match without such a change behind it goes to the user as before, under the rulings below.
- **A declaration-sensitive lost match of a function not yet on the list goes to the user** (user's rulings,
  2026-11-11 and 2026-11-26). Some functions' frame-slot order flips with the declarations their unit sees. For a
  function that `config/declaration_sensitive.txt` doesn't list, the user decides: the loss is accepted with
  `merge_lane.py merge --accept <addr>` when all three hold (the function's source is unchanged, its diff is only
  frame slots or register picks, and the trigger is an evidence-backed header addition the lane needs), the function
  gets a `// PARKED:` note naming the wall and a card entry, and the merge report lists it. Never tune headers to hold
  such a function. Any other lost match still goes to the user. A listed function follows the next paragraph
  instead: no `--accept`, no `PARKED` note (the 2026-11-16 text stands where the two disagreed; user's ruling,
  2026-11-26).
- **The functions ruled declaration-sensitive are listed in `config/declaration_sensitive.txt`** (user's ruling,
  2026-11-16). `merge_lane.py` accepts a listed function's lost match by itself when its source is unchanged and its
  bytes are one of the known states its line records (`states=<hash>`, user's ruling, 2026-12-01: "between its known
  byte states" is checked, where before any frame, register or schedule-only diff passed); it writes the card entry
  and lists the flip. A listed function in a state not yet recorded is a regression that `regress` names as a new
  state: it goes to the user, and with their OK its hash joins the line (`decomp.py sensitive` prints the states).
  The kinds on a line (frame/register, schedule) describe the flip; one schedule shift is one run of instructions
  moved, and WeaponSystem_GetTargetList (0x585F40) was the first so marked (user's ruling, 2026-11-15). The
  summary prints the listed functions' state on a line of their own, which explains
  the headline's moves when they flip (they stay counted in it; a frame-size change is still a regression). Only the
  user adds a function to the list.
- **Evidence-backed dips in drafts are accepted at merge** (user's ruling, 2026-11-11). A score dip in an edited,
  non-matching function is accepted with `merge_lane.py merge --accept <addr>` when the change is an evidence-backed
  correction (a signature, a type, a structure) recorded on the function's card; the merge report lists it. A
  dip from a spelling experiment is not covered, and lost matches stay under the rules above.
  Applied on 2026-12-05, on the user's word for each: NiBoundingVolume's lineage signatures (two callers' dips),
  TractorBeamShape's middle side index, NiParticleSystemController::UpdateParticles' grouping (taken
  out again on 2026-12-23: the stock text matches),
  NiD3DSelect::Callback's lineage text, ShipClass::SetupProperty's TGPoint3 temporaries and TGObject::ResetNextID's
  statement order. While the user is away such a correction is kept on a `lane/held-<what>` branch in a commit of
  its own and not merged; a correction that makes an exact function disappear (a COMDAT copy the unit stops
  emitting) is a lost match and stays held (MetaVolumePolygonizer::GetEdgePoint's parameter order: it drops
  NiTMap<__int64, VertexInfo>::GetAt's copy).
  Applied on 2026-12-24, on the user's word: MetaVolumePolygonizer::FloodGroup's row variables shared by its eight rows
  (63.3 -> 57.5; retail's first four frame slots have their read and write counts). PhaserGraphic::UpdateChargeUp's
  correction waited on the build mode and is in since the shared header list.
  Applied on 2026-12-06, on the user's word for each: ShipClass::UpdateAcceleration through GetAngularVelocity (71.6 ->
  69.0), TGAnimationEntry::AddNode's key time through GetTime (79.6 -> 78.6), AtmosphereStreaks' triangle count in the
  unit's own spelling (93.1 -> 91.2, against the 12-04 lane's verdict); and GraphicsMenu::ChangeDisplayMode's new
  declaration-sensitive state (NiPropertyState::GetMaterial out of line, as DamageTool's symbol names it).
  Later the same day: SetClass::LookAtObject's `right` initialised from the first UnitCross (69.9 -> 53.6): retail
  writes that call's result straight into right's slot, with no operator=.
  And: OptimizedSelectTarget's constructor (0x4888A0) listed as declaration-sensitive with its state under NiApplication's
  GetWindowReference and GetRenderWindowReference (Gamebryo 1.1.2's NIAPPLICATION.INL), which close four functions.
- `MATCH` on an fld/fst copy for an accessor nothing names (user's ruling, 2026-12-06): AsteroidTile::CreateAsteroid's
  `float width = GetTileSize();` through an invented two-level getter (`float size = tileSize; return size;`): retail's
  `fld; fst` copy is an instruction of its own that only the second level gives, the copy-level row above; the getter
  and its name (after AsteroidField::GetTileSize) are marked `(invented)` and listed at merge.
- `MATCH-PENDING` on x87 input order alone (user's ruling, 2026-12-06): TGNetPlayer::UpdateProfile's
  `float received = sampleBytesReceived;`, read before `sampled` is computed, puts retail's `fild` of the count before
  the `fld 1; fsub`; the local stores no copy of its own, so it is a carrier like the others: the compiler-rule row
  (branches and joins) does not extend to the order of independent x87 loads.
- `/YX` for game/ShieldPatchParticles (user's ruling, 2026-12-06): AtmosphereShockWave's constructor stores EH state 3
  inside the inlined NiVertexColorProperty constructor (SetBit judged possibly throwing), the EH-state proof of the
  six units admitted before; the unit goes 35 -> 36 matched, nothing lost.
  NiBezierHash's pointer is a static (user's ruling, 2026-12-06): the SDK debug build's NiBezierPatch.cpp
  constructor (AnimOnly 0x4D49C0) stores `new NiBezierHash` to an absolute address (0x6FAC48), apart from the empty
  owner object at 0x6FAC3C, and every Get call loads it from there. Our `vertexCache.cache` member is corrected to
  that static. The dips this causes on the three Refines (0x835D90, 0x842D50, 0x84DF60) are accepted with
  `--accept`, recorded on their cards. A lost match from it (the TessellateUniform callers of the same Get/Add)
  still goes to the user.

## Moved to pending, 2026-12-28

The user moved to `MATCH-PENDING` every function that counted only by a ruling on it, not by a general rule. This replaces the
`MATCH` verdicts below for:

- the eight accepted by name for a named local: SetClass::Update, WeaponSystem_GetTargetList, ReplaceTextureImages,
  NiApplication::CreateRenderer, BinaryVoxelizer::InsideData::operator==, PyEmbed::SaveModules,
  TGSoundManager::OpenReservedProviders and TopWindow::ForceBridgeVisible;
- the twelve that lose their match without the parentheses of `GetRight()` and `GetBottom()`: EngPowerCtrl::RebuildBars,
  PlacementEditor::CreateSaveDialog and ConfigureLight, STButton::Layout, STMissionLog's constructor, STRepairButton::Layout,
  and WrapFrame, TileFrame and StretchFrame of TGFrame and TGTextButton;
- the three that need MultiplayerPlayer's invented `GetShipID()`: MultiplayerGame::SendShipUpdates and DeletePlayerHandler,
  PhysicsObjectClass::IsUpdateDue.

NewPlayerHandler (`GetPlayerID()`, which DeletePlayerHandler's folded comparison shows) and NiD3DRender::CreateDeviceAndBuffers
(an ordinary spelling) stay `MATCH`. The source is unchanged.

## Declaration-sensitive and declaration-count functions

- **Declaration-count functions** (user's rulings, 2026-11-17; mechanism in `docs/levers/walls.md`, probe
  `tools/ctxscan.py`). A function under 1000 bytes is never parked as declaration-sensitive without a `ctxscan` run or a
  header-only A/B that flips it. A listed function's lost match is accepted only between its known byte states. A
  count-decided function may be restored by a REAL declaration or include only: a header the original plausibly
  included, or a declaration that exists in the lineage or the tree, with its evidence in a comment; each use is
  listed at merge like an invented helper. Dummy declarations stay a fakematch.
- **An include that retail's COMDAT order proves, at a host header that is a best guess, is kept** (user's ruling,
  2026-11-30). DamageableObject.h includes LODModel.h: Game keeps NiPointer<NiImage>'s `??_E` and destructor
  (0x407CD0, 0x407D40) between NiCamera.h's and MetaVolume.h's copies, which proves LODModel.h came in there, though
  not through which header. The comment at the include says so; a later find of the real includer moves it.
- **DisableGlossMaps stays on the list, for a cause that is not a declaration count** (user's rulings, 2026-11-19 and
  2026-11-26). Its loop's back edge skips the inlined GetAt's bounds check or stays on the check's own branch. The
  2026-11-19 reading (flipped by NiDynamicEffectState.h's lineage Get/SetCachedState with NiPropertyState.h's
  SwapProperties) is explained by C2's jcc threading memo: the retarget is refused when the branch and label reuse,
  by address, the last pair retargeted in EnableGlossMaps, which the names and inline functions the back end keeps
  before the function decide (docs/c2-backend.md, "The threading memo and the path's length"; `tools/c2memo.py`).
  Unused externs and typedefs never move it, and no source spelling holds it; 0x45CD20 keeps its line in
  `config/declaration_sensitive.txt`.
- **PyEmbed::SaveModuleState is declaration-sensitive** (user's ruling, 2026-11-29, replacing the 2026-11-26 one
  that took it off the list). Its immediate table is exact only in windows of the declaration count above the
  definition; game/PyEmbed.cpp reaches NiClusterSorter.h through NiMain.h, and the four NiClusterSorter static
  members DamageTool proved moved it out of a window (DIFF 97.2, frame slots only). The loss is accepted, no dummy
  declaration restores it, and 0x6FA560 is back in `config/declaration_sensitive.txt`. The unit's definitions still
  follow retail's address order, as every unit's do.
- **WeaponSystem_GetTargetList's loss to NiColor.h's lineage operator is accepted** (user's ruling, 2026-12-03).
  Gamebryo 1.1.2's `friend NiColor operator*( float, const NiColor & )`, which closes
  LightObjectClass::CreateNiPointLight, moves 0x585F40 (source unchanged, already listed) to DIFF 99.5; ctxscan
  finds no count of extra declarations that restores it. The state's hash joins its line.
- **NiMorphController::CreateFromStream is declaration-sensitive** (user's ruling, 2026-11-20; the function was
  named CreateObject then): exact only at some
  declaration counts (ctxscan: 13, 26-33, 39-60), at the edge of a window, so NetImmerse header additions flip it;
  0x7A8DD0 joins `config/declaration_sensitive.txt` (frame/register).
- **The checkout path's length flips DisableGlossMaps, and no path is fixed for it** (user's ruling, 2026-11-25). A
  sweep of path lengths 12 to 50 moves no other function: 0x45CD20 is 99.9 at lengths 20, 21 and 40 and exact at
  12-19, 22-30 and 50, so a slot's build and main's differ from one commit. The function stays declaration-sensitive
  with the path noted beside its line; the baseline and the README are main's own build's.
- **A member declaration order that only the function's own bytes show is MATCH-PENDING** (user's ruling,
  2026-12-07). BinaryVoxelizer::SliceData::GetSize (0x4AE660) is exact only with CountBoundarySliceRanges declared
  before CountInsideSliceRanges in Voxelizer.h: the back end orders two same-shaped calls of one sum by their symbol
  numbers, which follow the declaration order (a header-only A/B flips them). The two are real declarations, moved,
  not added; but no other evidence shows the order, and retail defines the two the other way round (0x4AE0A0,
  0x4AE0B0). The order is kept, with its comment at the declaration, and the function is listed MATCH-PENDING until
  other evidence (another caller's order, a sibling build) decides it.

## Invented helpers and invented text

One test, stated from the user's rulings of 2026-11-16, 2026-11-18, 2026-11-21, 2026-11-22, 2026-11-24, 2026-11-25
and 2026-11-26 (the table's rows for the compiler rule and the EH state, which the cases below already used). An inline helper,
accessor or macro that nothing in retail names is marked `(invented)` in a comment at the code, and `merge_lane.py`
lists every new one beside the BUG and RULE-EXCEPTION notes. Whether the function it closes counts depends on what
proves that the helper *existed*; the name may be invented in every row, and stays marked.

(The table of evidence is in `docs/rulings.md`, "Invented helpers and invented text".)

Invented text follows the same marking: string literals nothing in retail shows (the arguments of a compiled-out
trace) are marked `(invented)` and listed at merge.

The cases ruled so far:

- `MATCH` on a sibling: NiBinaryVoxelData::Slice's (then VoxelSlice's) solid and surface count accessors (retail re-extends the word at each use;
  DamageTool shows the class had such accessors) close GetSpan, IsSolid and CreateSolidLines (2026-11-21, confirmed
  after a correction).
- `MATCH` on the widening idiom alone: SimpleFeatureCollector's GetVertexCount and GetTriangleCount close
  MetaSurfacePolygonizer::CollectFeatures (2026-11-22).
- `MATCH` on the copy level (2026-11-22, replacing the 2026-11-18 verdict for these accessors): the fpu-copy
  two-level accessors GetCondition, GetConditionPercentage, GetMainBatteryPower, GetBackupBatteryPower,
  GetPowerPercentageWanted, GetLastUpdateLength, ImpulseEngineProperty::GetMaxSpeed, GetCurMaxSpeed,
  TGIconManager's GetScreenWidth and GetScreenHeight, EnergyWeapon::GetChargeLevel, and the 20 callers they close.
- `MATCH` on a copy retail shows as its own instruction (2026-11-22): GetPowerPercentage's third copy level
  (ImpulseEngineSubsystem::Update's four spills), and a member read into a named local before the call
  (STTopLevelMenu::VirtualSlot114 and TGParagraph::PlaceChars (then VirtualSlot92), both `top`). A local that only moves a load, with
  no copy of its own in retail, is still a carrier and stays MATCH-PENDING (STMenu::GetDesiredSize,
  ReticleWindow::ReticleWindow; TorpedoController::Update left this list on 2026-11-24, below).
- `MATCH` on a proven compiler rule (2026-11-24): a member read into a local before a branch, where retail's load
  sits in the block before the branch: VC6's scheduler never moves a load above a branch (docs/c2-backend.md), so the
  original read it there. TGUIObject::Move, TGUIObject::SetPosition and TGIcon::SetPosition (`parentPane`, read
  before the visibility test), TorpedoController::Update (`pulse`, read before the scale's sign test), and MetaNebula::CreateExterior
  (`exteriorObject`, read before the scale's sign test; 0x59A2C0, found by tools/branchload.py; `MATCH-PENDING` again since
  2026-12-23, through NiAVObject::SetScale's sign test, below). A load ordered only by the scheduler's input-order tie is not this case and stays a
  carrier (STMenu::GetDesiredSize, ReticleWindow::ReticleWindow).
  Widened (user's ruling, 2026-11-24, same day): any instruction, not only a member read. C2's scheduler reorders
  only inside a region, and a region ends at every label and branch (docs/c2-backend.md, "Regions": sub_10737A43;
  a call doesn't end one), so an instruction retail places on the other side of a branch or a join from ours (a
  store, a `setne`, a computation) sits where the code generator emitted it: the source's statement order. The rule
  decides the statement's place, not its spelling. It doesn't apply where the region was cut by its 81-tuple limit
  instead of a branch or label: that cut follows the tuple count, not the source.
  GraphicsMenu::UpdateToggles (0x5548D0, 94.4 -> 100): retail's colour-depth `setne` sits before the toggle's NULL
  test; the state written as an if/else (as the function's windowed arm sets it) is emitted there, where
  `state = depth != 16` was sunk below the test.
- `MATCH` on a compiler rule that shows an inline level (user's ruling, 2026-12-06): the top-level inline budget
  never rises, so a callee called out of line at an earlier top-level site and expanded at a later one was wrapped
  by an inline level at the earlier site (docs/levers/inline.md). That proves a helper existed there, as the
  copy level does. Its name, its extent and its use at other sites stay unproven and are marked `(invented)`.
  EdgeMap::AddEdge around the corners' SetAt in MetaSurfacePolygonizer::ProcessDamageAndHoleTri (0x4B79C0) and
  ProcessDamageTri (0x4B8420); both stay MATCH-PENDING on EdgeKey, which only the budget shows.
- `MATCH` on the copy level (2026-11-24): PhaserProperty::GetMainRadius's second level, from PhaserGraphic's
  fld/fstp radius copies across the glow getters' calls (0x4E6E90, 96.0 -> 98.7).
- `MATCH` (user's ruling, 2026-12-25, replacing the `MATCH-PENDING` of 2026-11-24): ProximityManager::ProximityManager
  (0x5A7420) sets its axes through two inline setters, SetAxis for 0, 1, 2 and then SetOwner for 0, 1, 2. The later TG
  build keeps both out of line (Tesla_pt.exe 0xADD4D0, 0xADD520) and its constructor calls them in that order (0xADD2DD to
  0xADD351), retail's stores (0x5A74D6 to 0x5A74EF). Our three axis pointer locals are gone; the names are invented.
- Identity warnings in the build (2026-11-24): `decomp.py build` warns, without failing, on a C++ name annotated at
  two or more addresses and on one retail address matched code reaches under two names (tools/twins.py). Three wrong
  identities (RemoveAll as ~NiTList, TGBufferedFileStream's overrides, NiColor's copy constructor) hid that way.
- Kept out (2026-11-24): GetBottom's named local in TGUIObject.h and TGRect.h (group `hdr-tguiobject-getbottom`):
  retail has no fld/fstp copy there, only the schedule asks for it.
- `MATCH` on the file's habit (2026-11-23): a call's result held in a named local, where the register priorities
  need one more candidate in that block (`c2trace --why-retail`) and the same file spells the same call that way
  elsewhere: TGSoundManager::OpenReservedProviders (`soundSystem`, as six other functions of the file) and
  TopWindow::ForceBridgeVisible (`cinematicWindow`, as ToggleCinematicWindow). REPLACED on 2026-12-28: the habit alone is
  `MATCH-PENDING` (docs/rulings.md, "Invented helpers and invented text"). Without such a habit the priorities
  alone don't show which reference the original had, and the local stays MATCH-PENDING (SetFloatVarEvent::SetName
  and ExplodeParticleController::SetSceneRoot's `length`, RestorePersistentTarget's `object` until 2026-12-25,
  TacticalControlWindow::Update's `target`).
- `MATCH-PENDING`, evidence-free (2026-11-18, 2026-11-22): GraphicsModeInfo's setters,
  StartFiringEvent::GetTargetID, DamagePolygonizer's debugNode accessor, the Property::Copy
  axis-copy wrapper, TGObject's sprintf wrappers, TGModelManager's AddUser.
- `MATCH-PENDING` on the count of locals (user's ruling, 2026-12-01, replacing the 2026-11-18 `MATCH`):
  PhaserBank::Fire (0x570FE0), whose named `WeaponSystem *system` follows another file's idiom
  (TractorBeamProjector::UpdateTarget) where the bytes fix only how many locals the function has. A habit counts
  only inside its own file, and only with the register priorities beside it (the weakest row above). (The function
  counts since 2026-12-22 without the local, written as PulseWeapon::Fire and TorpedoTube::Fire.)
- `MATCH-PENDING` on a local that only stops a tail call (user's ruling, 2026-11-29):
  TractorBeamSystem::GetNormalPowerWanted (0x582260) and PulseWeapon::GetPowerScaled (0x575230) hold a call's
  `float` result in a local before the return so VC6 emits retail's `call; ret`; no fld/fstp copy shows the local.
- `MATCH-PENDING` on a merged variable only the frame shows (user's ruling, 2026-11-29): Torpedo::HitPlanet
  (0x5791D0), the hit normal held in the start point's local.
- `MATCH-PENDING` on a permuter's spelling (user's ruling, 2026-11-23): CameraMode::UnSerialize (0x41F350), one
  loop of four written `0 <= i`; the compare is the same either way and only the symbol numbering moves.
- `MATCH-PENDING` through an invented helper (2026-11-25): MetaVolume::GetSampleAt (0x4BAED0), whose out-of-line
  copy needs the invented `SumStrengths`.
- `MATCH` on evidence found later (user's ruling, 2026-11-25): TGRootPane's by-value accessor (SetMouseCursor's x is
  copied through fld/fstp, 0x727B39/0x727B42: a copy instruction of retail's own) and OptimizedFireScript::
  IsLineOfFireBlocked's `&TGPoint3( point )` (retail ends the temporary's EH state once, before the test's branch,
  0x4851D5, where a named copy ends it at the block's exits; the tree's idiom for a TGPoint3 * of a value).
- `MATCH-PENDING` without other evidence (user's ruling, 2026-11-25): ShipSubsystems::Unknown5B6170 and
  Unknown5B6560's `int checksum` returned as `*(float *)&checksum` (the int's `= 0` gives the zero register's
  spill cost; the checksum helper and the sibling 0x5B5EB0 treat it as an int, but nothing shows the float return
  was spelt through the int). Kept on 2026-12-02 (user's ruling): the third getter, GetWeaponSystemChecksum
  0x5B6330, also matches written the same way, but one idiom across siblings is still only the bytes.
- `MATCH-PENDING`, a body written out where the evidence points at a call: ViewScreenObject's GetRemoteCam
  (2026-11-21).
- Read directly: TGEventHandlerObject's `classTables`; the invented `GetClassTables()` accessor went (2026-11-18).
- `MATCH-PENDING` on a bare scope block (user's ruling, 2026-11-26): PhaserBank::FindFiringPosition (0x5714A0), whose
  angle computation sits in a block so its three NiPoint3 locals give their slots to the planet tests' temporaries
  (retail's 0x50 frame, 0x5C without), as OBBRoot's BuildVolume and CollisionTestDisplay's CreateBoxShape.
- `MATCH` on an invented class retail's own code shows (user's ruling, 2026-12-02): TGTraceOptions::logFileName
  (0x720B50) is `TGTraceFileName : public std::string`, name invented. Retail's own destructor copy for the class
  proves it exists; whether it derives from or holds the string rests on inline-budget arithmetic, a type shape the
  bytes don't decide, so it doesn't hold the match back.
- `MATCH` on a later TG build's statement shape (user's ruling, 2026-12-27): TGSortedList's early returns for an empty array, as Tesla_pt.exe's
  copies of the template have them (0x87A380, 0x87A410, 0x87A4E0, 0x87A6D0, 0x87A7B0); DeleteAt and Delete( KEY ), which it lacks, follow by
  analogy. They close the TGNetGroup_Validate wrapper (0x5E6B50).
- `MATCH` through a later TG build's out-of-line helper (user's ruling, 2026-12-02): Tesla_pt.exe, SWON's Placement
  Tool build of Totally Games' later TG framework, counts as "a sibling or debug build shows it" when the same header
  keeps the helper out of line and its own caller has retail's call pattern. ProximityManager::RemoveObject
  (0x5A7720): proximitymanager.h's pair-count getter and clear (0xADE700, 0xADE7E0), called by SWON's RemoveObject
  (0xADDF80) as retail's: get, test against 3, clear. Names stay marked invented; where SWON's design differs
  (AIManager, icon groups) it shows nothing.
- A type taken from layout and idiom (user's ruling, 2026-12-02): TGWinsockNetwork 0x198-0x1A7 is a `sockaddr_in`
  (16 bytes, only `sin_addr` at +4 used, copied from a resolved host and passed to `inet_ntoa`), kept until contrary
  evidence appears.
- **An attested helper and the number of functions it helps** (user's ruling, 2026-12-03): a helper with evidence of
  its own (a DamageTool name, a SWIG accessor, a call in AnimOnly or a sibling build) is `MATCH` when it closes or
  clearly raises at least two independent functions, and `MATCH-PENDING` when the functions it helps are of one
  family (twins, sibling classes with the same body: the three weapon properties' CreateArcLines, the two
  IsTriangle...OutsideGrid), which count as one piece of evidence.
- **An idiom attested in other classes is not evidence for the helper** (user's ruling, 2026-12-03): a two-output
  `GetOrientation` on PhaserProperty and TractorBeamProperty, after TractorBeamProjector's and TGSound's, may be kept
  in the tree marked `(invented)`; the functions it closes are `MATCH-PENDING`.
  The inline-level rule of 2026-12-06 overrides this and the other rulings by name of that day where its proof holds
  (user's ruling, 2026-12-25): PhaserProperty::Copy (0x686500: operator=, 57, called at 0x68654F and 0x68655F, then
  SetOrientation, 76, expanded) and LightObjectClass::CreateNiDirectionalLight (0x4332F0: Dot, 54, called at 0x4333C8,
  then operator==, 60, expanded at 0x4333E1) are `MATCH`. TractorBeamProperty::Copy (0x697360) has no such pair found,
  and CreateNiSpotLight (0x432F90) still rests on its bare block: both stay pending.
- `MATCH` on an instruction only one access gives (user's ruling, 2026-12-03): DamageableObject::TestCollisionWith
  calls the stack test's slot 0 through its base type. Retail's `call [0x893F04]` is the binary's only call through
  a constant vtable slot, and a call on the object itself is direct and expanded; whether the base was reached by a
  pointer local, a reference or a cast is a free choice (all three are exact).
- `MATCH-PENDING` (user's ruling, 2026-12-03): GraphicsModeInfo::operator= and UpdateCurrentMode stay pending. The
  class's two out-of-line setters (0x462890, 0x4628F0) show it had setters, not the five inline ones invented.
- A bare block only the schedule asks for is `MATCH-PENDING` (user's ruling, 2026-12-03, on
  ViewScreenObject::MenuEventHandler, which has since become exact without one and counts): NiPoint3 has no destructor,
  so no EH state shows such a block.
- `MATCH` with a `RULE-EXCEPTION` (user's ruling, 2026-12-03): the braceless parity loop of the three weapon
  properties' CreateArcLines. The braced form tips the inline budget in two of them, and the family's matched
  PhaserProperty::CreateAxisLines writes the same loop braceless.
- Kept as ruled (2026-12-03): GetBottom's named local stays out (the 2026-11-24 entry above stands); its four
  functions wait for a spelling the temporaries or the schedule prove.
- **Float accessors that return `( x )`** (user's rulings, 2026-12-22, replacing the 2026-12-08 one that kept TGRect's
  out; group `hdr-float-parens`): every bounds accessor of TGRect and TGUIObject, and the accessors of PhaserProperty,
  BlinkingLightProperty, TractorBeamProperty, SubsystemProperty, TGFloatEvent, TGFontGroup, ShieldClass and others marked
  `(invented)` in their headers. The parentheses leave a tuple without code between the load and the store, so a copy
  stays on the FPU (docs/c2-backend.md, "Float copies").
  - Retail has the `fld`/`fstp` copy of that accessor's value, in the function or in another of its callers: `MATCH`.
  - TGRect's and TGUIObject's `GetRight()` and `GetBottom()` count too: `MATCH` (user's ruling, 2026-12-22, later the same
    day). Only the schedule shows their parentheses, but SWIG names all four accessors, they close nine functions in five
    independent places (the ruling of 2026-12-03 on attested helpers), and the other accessors of both classes have
    retail's copies.
  - Only the schedule or the registers show it, in one function (GetCurShields, GetMaxShields, GetNormalPowerPerSecond):
    `MATCH-PENDING`.
  - Parentheses inside a caller's own expression that only the schedule shows: `MATCH-PENDING`.
  - It is no general habit: TGApplication::GetGameTime, TGSystemWrapperClass::GetTimeInSeconds and others have integer
    moves in retail. An accessor is switched only when a full build loses no match.
- **Exact bytes with sensible source beat an open function** (user's ruling, 2026-12-22): a spelling a programmer
  would type is kept as `MATCH-PENDING` when only the bytes support it, instead of leaving the function open. It is
  no licence for tricks, and it doesn't overturn a ruling that kept a named change out.
- `MATCH` on another caller's copy (user's ruling, 2026-12-22, replacing the 2026-12-08 one):
  ShipClass::SetLimitedAngularAcceleration, through ImpulseEngineSubsystem's `GetCurMaxAngularAccel` with a named local.
  ShipClass::UpdateAcceleration copies the same value through `fld`/`fstp` in retail (0x5ADECE, 0x5ADED4), so the second
  copy level existed; the local's spelling stays marked `(invented)`.
- `MATCH` through an accessor whose copy retail shows elsewhere (user's ruling, 2026-12-23): the CanFire of PulseWeapon,
  TorpedoTube and TractorBeamProjector and PhaserBank::CalculateDamage, on ShipSubsystem::GetConditionPercentage returning
  `( x )` (retail's copy: IsDisabled). `MATCH` too for CharacterClass::ReplaceBodyProperties on the engine's `GetType()`.
- `MATCH-PENDING` (user's ruling, 2026-12-23): PyEmbed.h's `strcpy( entry->className = new char[...], className )`, for
  UtopiaModule::AddStateFunctions; the form is used nowhere else. (Since 2026-12-24 the ordinary two statements are exact, on
  NiTList::AddTail unbraced, so the form is gone and the function counts.)
- `MATCH` (user's ruling, 2026-12-23): initialiser lists in place of separate assignments, as an ordinary spelling with
  nothing added (OBBLeaf::FindRoughOBBIntersections); a value written out twice where retail stores it twice from the FPU
  and loads it back (TGFuzzyTriShape::OnPreDisplay, `fst; fstp; fld` at 0x456C37); six pending functions that the engine
  headers' new costs leave exact without their locals, empty elses or parentheses.
- `MATCH-PENDING` (user's ruling, 2026-12-23): getters invented on ShipSubsystems under ShipClass's SWIG names
  (GetChecksum, in place of eight locals). (ChooseTorpType's `(float)` counts since 2026-12-25, "An ordinary spelling".)
- `MATCH` for TorpedoTubeProperty::UpdateDisplayModel through an inline `MarkModelDataChanged` (then a free helper of
  ours, now NiGeometry's member, which Dark Age of Camelot's game.dll has out of line at 0x43948B, name invented; user's ruling,
  2026-12-24, replacing the 2026-12-23 one that kept it pending): retail calls IncRevisionID and
  then expands a release of the same cost, which only a call one level deeper gives, so the inline level existed (the
  compiler rule of 2026-12-06 above). WarpTrail's constructor, where the index's type also rests on the budget, stays
  `MATCH-PENDING`. The helper isn't applied to the callers that match without it. The voxel bit
  helpers' locals are marked `(invented)`, and the helpers' own out-of-line copies keep counting (same day).
- `MATCH-PENDING` (user's ruling, 2026-12-23): exact only through the place of a declaration among otherwise unchanged
  statements (UtopiaApp::CreateRenderer). It counts when retail's own instructions show the order: CharacterAction::Play's
  two pointers are cleared by two stores, speakerName's first (0x66FF94, 0x66FF98).
  Also when the order decides whether retail's store exists (user's ruling, 2026-12-25): Planet::GetEnvironmentalDamage
  (0x5A3F30) stores its copy of the radius (0x5A3FA0) only with `innerRadius` set after `outerRadius`; set before it, the
  copy stays on the FPU and has no store (73.8). An order that only moves registers, slots or operands stays pending.
- `MATCH` (user's ruling, 2026-12-23): a switch case moved to the place retail's layout shows, with nothing added
  (NiEventHandler::WinProc: WM_MOUSEMOVE last before `default`, its handled-return kept apart at 0x7BAAB4).
- `MATCH` (user's ruling, 2026-12-23): a return value retail holds in eax on every path to the `ret`, though no caller
  confirms it (TGObject::ResetNextID returns nextID; the statement order accepted on 2026-12-05 stays).
- NiAVObject::SetScale carries the debug build's sign test (AnimOnly 0x4042D0; user's ruling, 2026-12-23), one plain call at
  each caller. MetaNebula::CreateExterior and PhaserGraphic::Start stay exact and became `MATCH-PENDING` (AddClonedModel
  too, until the ruling of 2026-12-24 on ordinary spellings);
  the dips of Nebula::CreateOverlay and TorpedoGraphic's constructor are accepted.
- `MATCH-PENDING` (user's ruling, 2026-12-24, replacing the refusals of 2026-12-23): ShipClass::UpdateBox through
  `OBBForest::GetBox`, LODModelPart::BuildModel through `OBBForest::SetCallback` and Damage::CloneGrid through
  `MetaVolumePool::GetVolumes` and `MetaSurfacePolygonizer::SetGrid`, all invented. Any two of the three header changes cost
  OptimizedSelectTarget's constructor (0x4888A0, declaration-sensitive) its match; the three together keep it.
- Kept `MATCH-PENDING` (user's ruling, 2026-12-24): PyEmbed::FindNoCase's helper, which compares the first characters apart
  from its loop. Left open, as BinaryVoxelizer::SetUp's four parentheses: PhysicsObjectClass::ReadNetState with its four
  quaternion reads parenthesised, which only steers the schedule (it counts since, through the lineage setters).
- Left open (user's ruling, 2026-12-26): SpaceCamera::UpdateSpaceDust (0x42EEC0), byte-exact only with each of its five
  `Distance` calls in parentheses: like SetUp's four, they do nothing a reader could see. The text is on its card.
- Refused (user's ruling, 2026-12-24): a condition tested a second time right after the arms that tested it, only to steer
  the block order (UtopiaApp::Initialize's second `hostMode == HOST_MODE_LISTENER`; refused in that form). A flag
  the arms really set and one later test of it is `MATCH-PENDING` (STMenu::PlaceTitleRow; UtopiaApp::Initialize's `dedicated`, user's
  ruling, 2026-12-25).
- `MATCH-PENDING` (user's ruling, 2026-12-25): one condition tested once for each kind of data, each test guarding its own
  call and its own local, when no retail instruction shows the later tests (TGAnimationEntry::BlendAnimation's three
  `useDefault` tests).
- Refused (user's ruling, 2026-12-23): a struct member nothing reads or writes, added to give the frame retail's size
  (SaveTGAFile, TGAFileHeader): padding, so the function stays open.
- `MATCH-PENDING` (user's ruling, 2026-12-27): VoxelPackedBsp::IsTriangleInside with one form per direction for its crossings, the same in
  all three edges, and parentheses round the first dot in all six. The refusals of BinaryVoxelizer::SetUp's four parentheses and
  SpaceCamera::UpdateSpaceDust's five stand.
- Refused (user's ruling, 2026-12-27): a spelling put in some copies of a repeated block and not in the others, chosen by the
  bytes, with nothing in retail that sets those copies apart (NiBinaryVoxelData::VoxelPackedBsp::IsTriangleInside, the numerator
  copied into `t` in four of its six crossings; the text is on its card).
- `MATCH-PENDING` (user's ruling, 2026-12-27): invented accessors and tests inside a family of helpers, written alike in all of
  them (NiBinaryVoxelData's three Clear helpers through `IsInGrid` and the size accessors, BuildBits), though the family beside
  it keeps another form; VertPool's four array accessors in FeatureCollector::PushVert, for MetaVolumePolygonizer::Polygonize
  (PushVert itself stays `MATCH`); `MultiplayerPlayer::IsInUse` at the one site whose bytes show it.
- Refused (user's ruling, 2026-12-23): BinaryVoxelizer::SetUp's four parentheses, TriShapeParticles::RemoveAllParticles for
  FlareController::CreateTarget (its twin loses), MultiplayerPlayer::GetShipID (BuildMissionMenu lost then; allowed on 2026-12-24, when it no longer did, and
  counted the same day, below).
- **An ordinary spelling chosen on budget arithmetic is a MATCH** (user's ruling, 2026-12-04, on the orchestrator's
  judgement): MapWindow::UpdateStalks tests its pointers plainly (`!playerShip`, `if ( stalkLines )`) and sums the
  squares itself, which keeps the stalk list's RemoveAll out of line (107 units against the 106 left). No helper, local
  or statement is added: either spelling is one a programmer types, so the function counts. An added helper, local or
  block on the same arithmetic stays MATCH-PENDING as above.
  Applied on 2026-12-24 (user's ruling), whether the budget, the schedule or the registers choose between the spellings:
  CameraObjectClass::StartTurn and DamageableObject::AddClonedModel (separate early returns for one `||` test),
  AsteroidFieldPlacement::CreateFieldModel (a value computed in three statements), OptimizedAvoidObstacles::TestCourseOverride
  (unbraced one-statement ifs, a conditional expression) and TGDialogWindow::MouseHandler (one shared `SetHandled()`).
  Applied on 2026-12-25 (user's ruling, replacing two rulings by name of 2026-12-22 and 2026-12-23):
  TargetCameraMode::GetIdealPosition (0x422E20: nested ifs for `&&`, a value computed in two statements),
  VisitTextureProperties (0x66D830: a `while` walk stepping with `GetNext()` for a `for`) and
  OptimizedFireScript::ChooseTorpType (0x483E50: an explicit `(float)` on a product the AI script spells the same way); and,
  replacing a ruling by name of 2026-11-21, ChaseCameraMode's constructor (0x421E00: two constant points written
  `TGPoint3( NiPoint3( ... ) )`, as the unit's other constructors write theirs); and, replacing the ruling of 2026-11-23,
  STTargetMenu::RestorePersistentTarget (0x538FC0: the object goes into `target` and is cast on the next line, as the function does
  for its subsystem; the extra local `object` is gone); and PulseWeapon::CreateNetPulse (0x5762B0: the ship through
  `GetParentShip()`, which the file uses elsewhere, and two early returns as plain tests) and PulseWeapon::CanHitTarget
  (0x575610, 2026-12-26: `GetLaunchSpeed()` for the member, in place of a one-use `distance` local) and
  DamageableObject::BreakOffPiece (0x591EE0, 2026-12-26: `GetRadius()` for `GetWorldBound().radius`, as the game reads a radius elsewhere);
  and SpecularPass::Display (0x4EDDE0, 2026-12-27: the normals' dot product written out by component in both colour loops for `Dot`) and
  TriShapeOrientedParticles::UpdateQuads (0x4FA960, 2026-12-27: nested ifs for `&&` in both of its blocks, `side /= sideLength`);
  and TractorBeamProjector::DockTarget (0x580910, 2026-12-27: one `step` declared above the two arms and set in each, its neighbour
  TowTarget's text) and MetaNebula::CanSee (0x59B2D0, 2026-12-27: two offsets declared and then set, as `inside` is in the same loop).
- `MATCH` (user's ruling, 2026-12-27): NiD3DRender::CreateDeviceAndBuffers (0x7C3480) with `goto failed` to its one `return
  false`, two locals declared ahead of the gotos, in place of the `do { } while ( 0 )` kept pending since 2026-12-06. The debug
  copy (AnimOnly.exe 0x511517) jumps to one shared exit too; both spellings compile alike, so that doesn't prove the `goto`.
- `MATCH-PENDING` for now (user's ruling, 2026-12-26): STNumericBar::HandleMouse's `( point - barPosition ).x`, an ordinary spelling
  that adds nothing, but one no other code of the tree uses. The user looks at such cases again once every function is matched
  or pending. The same for OptimizedAvoidObstacles::CalculateDirectionAppeal: one term added directly where the function's other
  four go through a local.
- `MATCH` for four functions by name (user's ruling, 2026-12-25): a value is named, tested and then used, where the only other
  spelling writes the call twice and doesn't match retail: SetClass::Update (0x40FFB0, the phaser and tractor systems; 98.7),
  WeaponSystem_GetTargetList (0x585F40, the parent ship; 99.5), ReplaceTextureImages (0x45D340, each image's `url`; 94.2) and
  NiApplication::CreateRenderer (0x7B77B0, the created renderer). It is given for these four, not as a rule: another function
  with such a local stays `MATCH-PENDING` until the user names it.
- `MATCH` for two functions by name on the file's habit (user's ruling, 2026-12-25), without the register count the table's row asks
  for; the row is not widened: BinaryVoxelizer::InsideData::operator== (0x4AD3F0, `int blocks = count / 8;`, the line six other
  functions of the class have) and PyEmbed::SaveModules (0x6FAA90, `PyObject *key = PyList_GetItem( keys, i );`, the line of
  SaveModuleState).
- `MATCH` on the getters of MultiplayerPlayer (user's ruling, 2026-12-24): `GetPlayerID` and `GetShipID`, both `(invented)`.
  Nothing outside the code names them, but functions of two files need them independently, and DeletePlayerHandler's folded
  comparison (0x6A0CD4) is an instruction the bare member doesn't give. NewPlayerHandler, DeletePlayerHandler,
  PhysicsObjectClass::IsUpdateDue and SendShipUpdates count; ReceiveCreateObjectMessage stays pending on its other local. It is
  no general licence: a helper shown by several functions but by no instruction of its own goes to the user.
- `MATCH-PENDING` on a body written out where the frame refutes the helper (user's ruling, 2026-12-24, replacing the choice of
  2026-12-22 to keep the helper calls): ShipClass::UpdateSubsystems writes the warp engines' and the cloak's time slices out as its
  own loop does. Retail gives both the same two frame slots, which the invented inline TimeSlicedUpdate can't.
- `MATCH` on an array two builds show (user's ruling, 2026-12-24): NiD3DRender::GetCompatibleDeviceDesc's `found[4]`. Retail keeps
  16 bytes of frame for four values of which two live in registers, and AnimOnly stores the four in a row (0x50DB40).
- **A loop counter declared before the loop on budget arithmetic stays MATCH-PENDING** (user's ruling, 2026-12-05):
  PositionOrientationProperty::CreateAxisLines's `int i;` ahead of its loop is not cleared by the 2026-12-04 ruling
  on MapWindow::UpdateStalks, although nothing is added and the family's CreateArcLines declare the counter the
  same way. It waits for other evidence of the declaration's place. (The function itself counts since 2026-12-22, with
  the counter in the `for` and the bound read through the existing `GetModelBound()`.)
- **An accessor called again beside a local that holds its value is MATCH-PENDING for now** (user's ruling,
  2026-12-05, on the orchestrator's doubt): GraphicsMenu::ResolutionChangePreHandler looks its dialog up through
  `TopWindow::GetTopWindow()` although `topWindow`, declared on the line above, holds it. Nothing is added and the
  unit's other dialog lookup is spelled that way, but here only the registers show it. It counts once more than the
  registers supports the spelling.
- `MATCH` (user's ruling, 2026-12-27, settling the question left open on 2026-11-22): NiReadTGA (0x824C70) with its static
  `ReadHeader` (NiTGAReader.cpp). The debug engine has that function on its own (AnimOnly.exe 0x4661D2, called by its NiReadTGA,
  0x465CE0); only its name is invented.
- `MATCH` (user's ruling, 2026-12-28): ProcessRLERow (0x824590, NiSGIReader.cpp) with its local copy of `dest`, which only the
  frame and the registers show in retail: the debug engine's copy (AnimOnly.exe 0x465054) stores the parameter into a local as its
  first statement.

- **A loop whose body compiles to nothing is a release-empty trace macro** (user's ruling, 2026-11-16): one invented,
  marked macro in a shared game header that expands to nothing in the release build, used as the original's
  statement (ProximityManager::DumpCollisions, SetClass::PostFixUp). An empty loop body without it stays R17 fake code.

## Names

- **Behaviour-derived names are allowed now, with guards** (user's ruling, 2026-11-30; it replaces the 2026-11-22
  ruling that made them wait until the tree matched, since the evidence-backed names are used up and about 1,400
  placeholders remained, and, by the ruling of 2026-12-01, the 2026-11-16 one that kept a unit with open functions
  to evidence-backed names: a class is named whole, open functions included). A placeholder (member, local, function, virtual slot) may take a name derived from what
  the code does: its callers and callees, its data flow, the strings and script calls around it. Each such name is
  marked `(name invented)` at its definition (one comment may mark a block of declarations it stands directly
  above), proven byte-neutral (`tools/c2il.py compare`, then the gate, since a
  name reaches the bytes through stringizing and decorated names), and given by one Opus lane per class, so a
  class's names stay consistent: several naming lanes may run at once on disjoint classes. An open function a
  rename touches gets a `rename` card entry (`cards.py add --rename`), not a try, and a naming lane's commits
  read `names: <what>`. Direct evidence and lineage still come first and replace an invented name whenever
  they turn up. The 2026-11-22 pilot's 21 names stay.
- **A name a tool's false objection forced goes back to the first choice** (user's ruling, 2026-12-02): GetNodeRotate,
  hasLastBox and Move*Lines were picked on 2026-12-01 only to pass rename.py's faulty check; once the check is
  fixed they return to GetNodeRotation, lastBoxValid and Update*Lines. A tool's objection never chooses a name.
- **Taken from evidence (user's ruling, 2026-12-02):** SortedArray is TGSortedList (the SWON debug build,
  Tesla_pt.exe, names its header `c:\tgshared\tgmisc\tgsortedlist.h`); NiBezierVertexCache is NiBezierHash
  (AnimOnly's assert `NiSurface\NiBezierHash.inl:21`, `m_pHashTable`), and NiSurface's NiTSet uses are
  NiTSimpleArray.
- **A NetImmerse local keeps its original Hungarian name where the debug copy's frame order proves it** (user's
  ruling, 2026-11-20): `uiWidth`, `pSaveBase`, `bResult` where AnimOnly's /Od slot order needs that name; every other
  local and every member stays in the project's style. Asserts are restored with `<assert.h>`'s `assert()`.
  A name chosen only because its hash puts the /Od frame slots in AnimOnly's order (the slot order follows a hash
  of the names, so it narrows a name without proving it) is kept, marked `(name invented; fits the /Od frame order)`
  (user's ruling, 2026-11-20). The same holds for a name chosen to fit the frame order of a function retail itself
  built at /Od (NiProcessorSpecificCode's Transform*Basic `r`; user's ruling, 2026-11-21).
- **Names from the scripts a class was ported from** (user's ruling, 2026-12-04): the SDK's `AI/Preprocessors.py`
  and `Conditions/ConditionTorpsReady.py` are the source of the Optimized* classes (`docs/evidence.md`). A method takes
  the script's name as it is spelt (`TestCourseOverride`, `AvoidObjects`, `CalculateDirectionAppeal`): it is direct
  evidence, not an invented name. A member, field or constant takes the script's name converted to the project's
  style, without the Hungarian prefix (`lTargetSubsystems` is `targetSubsystems`, `fBlockedDot` is `blockedDot`),
  with the script's spelling in a comment at its declaration. A SWIG string for the C++ class outranks the script.
- **A naming lane may take a subsystem of many small classes** (user's ruling, 2026-12-04): with two or three
  placeholders left per class, one Opus lane names a whole subsystem (the damage classes, the weapons, the UI), so
  related classes stay consistent. A class family that shares virtual slots is still one lane's, never split.

## Listed apart: neither matched nor open

- **A function binary-patched in retail is written as the original and listed apart as PATCHED** (user's ruling,
  2026-11-16). FindDiscWithContents (0x460880) reads `test; nop; nop; return 0` with the original body left dead after
  the return; no compiler emits that. Its source is the original function, reconstructed from the dead body, under a
  `// PATCHED: <what retail's bytes show instead>` note below the annotation. It is recorded in `config/exceptions.md`
  with status PATCHED and counted neither matched nor open, like ORIGINAL-ASM.
- **PATCHED functions stay listed apart, whatever the 1.0 executable proves** (user's ruling, 2026-11-22). The 1.0
  retail executable holds the three disc-check functions as the compiler emitted them (`docs/evidence.md`), so their
  source is corrected to that original; they are still counted neither matched nor open, and the verifier keeps one
  reference, retail 1.1. The disc check's removal is the state the game ships in today; the original functions are
  kept in the source for preservation, and a card records whether each compiles to 1.0's instructions.
- **CRT routines written wholly in assembly are listed as ORIGINAL-ASM, not written** (user's ruling, 2026-11-15).
  memcpy, strlen, _ftol, the ll* helpers, chkstk, exsup and the like come from VC6's own `.asm` sources: each is
  recorded in `config/exceptions.md` (address, name, the VC6 `.asm` file) with status ORIGINAL-ASM, keeps its
  `config/symbols.txt` identity, and is counted neither matched nor open. No assembler is added to the toolchain.
- **The original's assembly doesn't count** (user's ruling, 2026-11-26: "the asm doesn't count, we don't modify
  them"). A function under `// ORIGINAL-ASM` (written in assembly, or C with an inline `__asm` block of the
  original's) is still compared and spliced by the gate, but it is counted on the ORIGINAL-ASM line with the CRT's
  routines: not in the headline, not in the source bytes, not in the README's table. Each has a row in
  `config/exceptions.md`.
- **Import thunks are listed apart as IMPORT-THUNK** (user's ruling, 2026-11-16). The 6-byte `jmp [__imp_X]` stubs come
  from the import libraries, not from source: each keeps its `config/symbols.txt` identity, is recorded in
  `config/exceptions.md` with status IMPORT-THUNK, and is counted neither matched nor open, like ORIGINAL-ASM. CRT
  math routines with a C source in VC6's CRT are written; the assembly-only ones are ORIGINAL-ASM.
- **Library data linked into `.text` is listed apart as LIBRARY-DATA** (user's ruling, 2026-11-18). TGUIBatch's
  0x78B830 and 0x78C8B0 are `dinput.lib`'s DIOBJECTDATAFORMAT tables, not source: each is recorded in
  `config/exceptions.md` (address, the library object, byte count) with status LIBRARY-DATA and counted neither
  matched nor open, like IMPORT-THUNK.

## Build flags and precompiled headers

- **SUPERSEDED for most game units on 2026-12-30 and 31 ("One shared header list for 224 game files", below): game units build
  without a precompiled header; NetImmerse keeps /YX** (user's ruling, 2026-11-20, replacing the
  2026-11-18 ruling that put both on /YX): `auto_pch` off for src/game, on for src/netimmerse. Over the tree it puts 344 more
  game sections in retail's order and regains GetArcPosition, ServerListCallBack and DisableGlossMaps; the five
  functions it lost came back through their units' own /YX, below. A game unit may build with /YX on its own
  (`"auto_pch_units"` in config/project.json) only when BOTH its matches and its retail section order
  (`comdat.py order`) improve with it (user's ruling, 2026-11-20). game/DamagePolygonizer is the one unit admitted
  on those two (2026-11-20). The evidence for every per-unit flag is recorded in `docs/toolchain.md`, under the
  key's entry in "config/project.json" (the JSON file holds no comments): no entry without its evidence there.
- **A second proof for a game unit's /YX: retail's own EH states** (user's ruling, 2026-11-25, with a doubt kept
  open). Where section order can't place a PCH boundary (the inline copies retail kept come from other units, so
  `comdat.py order` counts the same either way), a unit may take /YX when retail's EH states show the header inlines'
  copies were deferred: a later function of the unit keeps a state for an inline an earlier function calls out of
  line, which no source order reaches without a PCH (docs/levers/walls.md, "A missing EH-state store or EH frame"),
  AND /YX on the unit alone gains matches and loses none. Admitted on it: game/Nebula (MetaNebula::CreateExterior),
  game/PhaserProperty (Unknown686C80, Unknown687730, Unknown687A60), game/PositionOrientationProperty
  (UpdateAxisLines), game/ViewScreenNode (SetOffTexture): +6, nothing lost. **The doubt stays recorded:** the proof
  shows the inline copies were deferred, not that a PCH did it, nor where the original boundary sat; the build mode
  is inferred from a mechanism measured on scratch files. **It is not generalised:** each further unit needs both
  proofs of its own, named here; never /YX on a unit because a neighbour has it, or to move a score. MapWindow,
  GameSpyServerList (joined into GameSpy on 2026-12-29) and PhaserBank stay without (their states, or a loss, say so; all three have it since, behind the shared list).
  Admitted on the same two proofs, with the same doubt (user's ruling, 2026-11-27): game/PhaserGraphic
  (PhaserGlow::PhaserGlow 0x4E60C0) and game/TractorBeamGraphic (TractorBeamGlow::TractorBeamGlow 0x4F7BA0). Without
  /YX each constructor differs from retail only in EH state numbers: retail keeps a state for the body of each
  inlined property constructor (NiZBufferProperty, NiAlphaProperty, NiTextureModeProperty: states 8, 0xA, 0xB,
  0xD and 0xE where ours count 7 to 0xB), which our unit drops because an earlier function compiled those inline
  copies. /YX on the unit alone makes each exact and loses nothing (+1 each).
- **Nebula and MetaNebula are one unit** (user's ruling, 2026-11-25): MetaNebula's functions are compiled in
  game/Nebula: retail holds their code, static initialisers and `.bss` contiguously.
- **A game unit may build with /Ob2 on its own on the same terms as /YX** (user's ruling, 2026-11-22): an `"overrides"`
  entry in config/project.json only when both its matches and its retail section order (`comdat.py order`) improve, the
  evidence recorded in `docs/toolchain.md` (TGFontGroup: the only game unit whose `<iostream>` quads have /Ob2's merged shape; 75/75 initialisers,
  order 52/75 against 47/140). HullClass's size-optimisation pragma around its handler table (0x560400) is kept as
  MATCH-PENDING (bytes-only evidence), recorded in config/exceptions.md.
- `/YX` for game/TGModelPropertySet (user's ruling, 2026-12-23): its constructor, defined first in the unit as retail places
  it, is exact only under it; 16 of 16 functions, 15 instead of 14 in retail's order. Refused the same day for CameraMode, which has it since with the shared list
  (TorpCameraMode::GetIdealDirection): the order gets worse and the precompiled block needed a dummy typedef to end it.
- **SUPERSEDED on 2026-12-30 and 31 by the rulings below ("One shared header list for 224 game files"): the build mode stays as it is
  although the original's units probably shared one precompiled block** (user's ruling, 2026-12-24). Retail interleaves a unit's `_$E` stubs with its functions, which neither of our two modes does; one shared
  `/YX` block that ends partway through each include list (`<iostream>`, NiMain.h, the audio headers, UtopiaApp and some
  framework headers) puts about 1,700 of 4,616 such stubs at retail's exact place, against 10 today. Over 234 units it gains
  one function (TorpCameraMode::GetIdealDirection 0x427550) and loses six (PhaserGlow's, TractorBeamGlow's and MetaNebula::
  CreateExterior's EH states, ServerListCallBack, SelectServerHandler, SaveModuleState), four of which come back when the
  units' include lists are moved toward retail's stub places. So it costs matches until those lists are corrected, and it
  explains almost none of the open functions. GetIdealDirection and PhaserGraphic::UpdateChargeUp
  waited on it; both are exact since the switch.
  Kept again on a second measurement (user's ruling, 2026-12-27; study buildmode-170). One block fits 235 of the 396 game units: with it
  about 2,300 of 6,244 stubs between functions stand at retail's exact place, 40 today; 90 units show no block at all, so it was not
  one mode for the whole game. GetIdealDirection is exact with its source unchanged and UpdateChargeUp with the held text; ServerListCallBack,
  SelectServerHandler, DisableGlossMaps, UpdateAI and MetaNebula::CreateExterior are lost, or held only by includes nothing supports:
  22,665 matches against 22,666, and none of 12 pending functions became exact without its element. A switch would rewrite 235
  include lists and renumber some 39,000 `_$E` annotations. To be looked at again if the inline code the original NetImmerse headers held
  between NiAVObject.h and NiRawImageData.h is found.
- `/YX` for game/VisibleDamageBuilder (user's ruling, 2026-12-25): MetaSurfacePolygonizer::SubdivideTri is byte-exact only
  under it, and stays `MATCH-PENDING` for its bare block; the unit's other functions keep their results. Functions in
  retail's order stay 54 of 63, static initialisers go from 46 to 48 of 60. Admitted on a pending match and the
  initialisers' order: it is not a precedent for a unit without a proof of its own.
- `/YX` for game/NiBinaryVoxelData (user's ruling, 2026-12-26): NiBinaryVoxelData::CreateEdgeLines (0x4A9A40) is exact with its
  source unchanged only under it, a full `MATCH`; 79 of 81 functions instead of 78, none lost. Static initialisers in
  retail's order go from 34 to 38 of 52, functions stay 60 of 63.
- **Own `/YX` for 36 TG framework units** (user's ruling, 2026-12-30; study buildstudy-232). Retail shows one setting per framework library: none
  for Movie, App, Localization, Event, Input, Object, Action and UI; a precompiled header for Network, Model and Animation, ModelProperty,
  Python, Sound and System. The user took it for these six libraries though it gains no match; it was applied to the 36 of their units whose own include list puts most of
  their initialisers at retail's exact place (1 of the libraries' 2,912 stood there before). Left without it: 14 units whose own list
  doesn't (the six TGMessage kinds' do under one shared list; TGNetworkModule and TGSoundModule would have functions put out of order)
  and five without header initialisers, which show nothing. TGModelPropertySet keeps the flag it had by its own proof.
- **One shared header list for 224 game files** (the user's ruling with the merge; studies 223 and 232). Retail's header initialisers and
  the header copies among them stand where one agreed list, in one precompiled header, puts them: the engine, framework and audio
  headers in one order, ended before the file's own headers. `src/game/GameHeaders.h` holds the list (whether the original had it
  in a header is not known; the name is invented). TorpCameraMode::GetIdealDirection shows it apart from the order: its EH state wants
  NiPoint3's out-of-line constructor not yet compiled, which no spelling gave. Lost: PhaserGlow's and TractorBeamGlow's constructors
  and, pending, MetaNebula::CreateExterior (EH states: probably header code NetImmerse had and ours lacks), SelectServerHandler (a
  declaration count). Three short-list files, four with one initialiser and 14 framework units stay as they were.
- **`<windows.h>` in NiSystem.h** (user's ruling, 2026-12-31; lanes 245 to 249). DamageTool.exe's symbol numbers show that NiMain's files
  read the whole of it and NiFile's and NiMemStream's don't; that NiSystem.h holds it is inferred from Gamebryo. NiTMap.h, NiTList.h and
  NiTArray.h read NiSystem.h, chosen before the count of matches: TGObject.h reading it instead would have kept D3DMaterialState's
  constructor and shows no more. Gained PhaserGlow's constructor and NiMultiTextureProperty::CreateClone; accepted losses
  Nebula::CreateOverlay (pending), TGAnimationEntry::AddNode and D3DMaterialState's constructor. 211 to 195 functions out of retail's order.
- **Own `/YX` for 20 game files with short include lists** (user's ruling, 2026-12-30): ImageManagerClass, TGDimmerController, TGFuzzyTriShape,
  TGOverlayController, ImageUtils, ModelHelpers, GraphicsModeInfo, ModelMerge, Voxelizer, VisibleDamage, MetaVolume, DamageVoxelGrid,
  DisruptorGraphic, Glow, GlowPass, TextureAnimManager, BoneState, BoneStateController, RotateBonesController and DisplayModelExtraData. No
  match is gained; 583 of their 647 initialisers stand at retail's exact place with it, none without. Left without it: TGGeomUtils,
  BezierCurve, DistanceModifier and DamageMesh, whose one initialiser can't tell, and OBBRoot, TorpedoGraphic and
  TriShapeParticles, where most initialisers stay out of place and functions are put wrong (their include lists come
  first). DisableGlossMaps, in ModelHelpers, may stand in its other known state.
- **SpecularPass stays without /YX** (user's ruling, 2026-12-04): under it CreateShape reaches 99.6, not exact, so the
  unit gains no match to justify the flag.
- **NiPointer.h's `operator=( T * )` takes the reference through the member** (user's ruling, 2026-12-23, replacing the
  2026-12-04 one that kept it out): the form of the SDK's debug build and of Gamebryo. With one-statement tests unbraced
  there, in DecRefCount and in NiTArray's RemoveAt, it makes six functions exact and loses none (2026-12-04: +4, -14); the
  dips it causes in open functions are accepted (VisitTextureProperties 89.4 to 75.6; group `hdr-nipointer-assign-member`).

## NetImmerse: the debug build and the Gamebryo lineage

- **The SDK's debug NetImmerse 3.1 is evidence for NetImmerse names, files and statements** (user's rulings, 2026-11-20;
  `tools/sdkdebug.py`, `docs/evidence.md`). Members named by its asserts take the original name in the project's
  style (`m_pVertex` -> `vertex`, `m_pChunk` -> `chunk`; NiDDImage's `unknown58` -> `formatted`), in a rename lane run
  alone. Units take the original file names (NiD3DRender -> NiDirect3D, NiTextureManager -> D3DTextureManager,
  NiAutoNormalParticles -> NiAutoParticles...); class names stay as the engine's strings give them. NiTArray::Compact
  takes the text its debug copy proves (Gamebryo's shape, locals `j` and `pSaveBase`); TGIconManager::DeleteIconGroup
  (0x72A210), lost to its inline cost, matches again since NiTList's change below.
  NiObject::DecRefCount likewise carries its proven `assert( count >= 0 )` (retail's costs need it: Terminate and
  RenderPass); SetClass's and BridgeObjectClass's destructors and ~NiTMap 0x417270 are accepted losses whose source
  differs from the original somewhere. The proven asserts of NiTList RemoveHead/RemovePos are in, with the one-statement
  tests of InsertBefore, InsertAfter, FindPos, RemovePos and NiTMap::GetFirstPos unbraced as in Gamebryo (user's ruling,
  2026-12-23, replacing the one that kept the asserts out). AddHead and AddTail are unbraced too (user's ruling, 2026-12-24,
  replacing the one that kept their braces): ShipClass::SetAlertLevel needs it, with its locals typed as their getters' classes. Those of NiTArray SetSize/SetAt are in, with SetAtGrow returning `int` as DamageTool.exe's symbol and the
  one-statement bodies unbraced (user's ruling, 2026-12-23, replacing the one that kept them and the brace trade out):
  three GetViewerStrings match and nothing is lost.
- **NiFrustum has no constructor** (user's ruling, 2026-12-28): the debug engine calls none (AnimOnly 0x42571E) and retail has no
  initialiser for the game's static one (0x97EFE8), so its users fill a named frustum. SetClass::Render (pending when exact),
  MapWindow::CreateStalkLines and PyEmbed::SaveModuleState were accepted losses (the last two are exact again). The Bezier array templates (NiTSimpleArray.h,
  NiTSimpleMultArray.h) return early and assert as their debug copies, and they and NiBezierHash have unbraced one-statement
  tests like NiTArray and NiTList; NiBezierCylinder::RefineStrip counts with four unbraced bodies of its own under a
  `RULE-EXCEPTION` (R35).
- **A statement the debug build proves keeps its `// BUG: redundant:` label even where release drops it** (user's
  ruling, 2026-11-22): NiBezierCylinder::VirtualSlot49's second `split = true` (AnimOnly 0x4F40A1) stays, its note naming
  the debug copy as the instruction of its own; the label still never excuses a statement no build shows.
- **The bytes win over the Gamebryo 1.1.2 text where they disagree** (user's ruling, 2026-11-17). BC's NetImmerse is
  older than 1.1.2: a body that must differ from the lineage text to match (NiACos's single `else`, NiPoint2::Length's
  `sqrtf`, UnitCross without `else`) keeps retail's form with a comment at the code naming the functions that decide
  it; `docs/levers/lineage.md` lists them. Missing lineage members (NiPoint2's operators, NiMath's functions) are added
  as Gamebryo writes them; one whose BC spelling the text can't settle (NiUnitRandom) waits for the bytes.
- **Gamebryo lineage over a declaration-sensitive match** (user's ruling, 2026-11-16): the NiMaterialProperty setters
  call `SetChanged( true )` as NIMATERIALPROPERTY.INL does, and Editor::HighlightNode's resulting NiPointer-copy
  flip is accepted at merge like the declaration-sensitive losses above.
- **NiQuaternion's SetX, SetY and SetZ are taken from Gamebryo 1.1.2** (user's ruling, 2026-12-24), declared in the class and
  defined below it as NIQUATERNION.INL does; SetW and the getters stay where they were (all eight below the class cost two more
  functions). PhysicsObjectClass::ReadNetState and SaveBMPFile became `MATCH` with them (later headers cost SaveBMPFile again); the listed NiMorphController::CreateFromStream
  goes to its other known state. MultiplayerWindow::SelectServerHandler loads its database in a statement of its own, as the
  file's six other loads of Multiplayer.tgl, and keeps its match.
- **Gamebryo's NiTimeController::GetStartTime is added** (user's ruling, 2026-11-18): NiMultiTextureProperty::CreateClone's
  resulting flip joins `config/declaration_sensitive.txt`. A NiColor copy constructor is not taken. WarpEvent is header-only, its copies annotated `@game/UtopiaModule`. TGDirectory's 0x280-byte find data
  is `WIN32_FIND_DATA data[2]` in Exists and Scan, both `MATCH-PENDING` (user's ruling, 2026-12-22, replacing the
  identity-TODO): the size is retail's, the type a guess.

- **A statement the engine's own text has is kept under a LINEAGE note** (user's ruling, 2026-11-26). Where the
  Gamebryo lineage source or the SDK's debug build shows a statement that compiles to nothing in retail, the
  statement stays and carries `// LINEAGE: <source, file, what it shows>` on its line or in the comment block directly
  above it; R17 then doesn't count it as fake code, and the function stays `MATCH`. The first three:
  NiBinaryStreamLoad's empty `if ( count == 0 ) { }` (Gamebryo 1.1.2, NiBinaryLoadSave.h, above its assert; six
  copies), NiTriStripsData::CalculateNormals' `base[j - 0]` (Gamebryo 1.2.2, `pStripLists[jj - 0]`), and
  D3DTexturePipeline::ValidateMultitexturing's unused `alphaFormat` (AnimOnly.exe 0x5279AC computes it). An empty
  note excuses nothing, and `merge_lane.py` lists every new note. The note is for NetImmerse: game and TG code has
  no engine text to cite. The upstream sources of other modules (Python, the CRT, SWIG's runtime, GameSpy's SDK)
  are covered by the upstream exemption, not by this note.

## Source shape and placement

- **Source is never shaped to avoid a `_$E` renumber** (user's ruling, 2026-11-16). A static moved out of its class,
  an include left out, a cast on a forward-declared type: none is justified by the renumber it saves. The renumber
  is tooling work (`statics.py renumber`); a lane that can't run one reports the change for a lane that can.
- **Helpers retail places at their definition lose `static`** (user's ruling, 2026-11-20): a function retail emits
  at its definition, before its first caller, had external linkage in the original (`docs/c2-backend.md`,
  "Held-back statics"), so it is written without `static`; NiOBBLeaf's four are Gamebryo 1.1.2's protected static
  members under their lineage names. Which class owns each game helper stays an identity question.
- **`@unit` names the unit whose copy retail kept, strictly** (user's ruling, 2026-11-18 night): a header inline is never
  annotated to another unit's byte-identical copy (NiD3DPixelFormatEntry::Register 0x7CAFD0 stays NO-SYMBOL until its
  frame-buffer caller calls it out of line).
- **Definitions follow retail's order** (user's rulings, 2026-11-19). A unit's own definitions are placed in retail's
  address order (`tools/linkready.py`, `tools/comdat.py order`), which is the original file's definition order and
  the order a real link needs; the file-scope declarations they use (`#define`, `static` helpers and tables, enums)
  move with them within the `.cpp`. A move is kept only when no function loses its match and no open function's
  score drops; inline copies, `_$E` stubs and headers are not moved by hand.
- **Static-initialiser runs are placed by the `.bss` they write** (user's ruling, 2026-11-15). A run of `_$E`
  stubs held by annotations its `.bss` stores contradict, or held by no unit, is re-placed in its owning unit
  (`statics.py place-all --evict`), with a stub-only unit under an invented, marked name where the owner has no
  source yet. Stub losses this causes are accepted at merge and listed; written functions are never moved this way.
- **SortedArray<TGNetPlayer, int>'s explicit instantiation is written in ChangeRenderedSetAction.cpp** (user's ruling,
  2026-11-22): retail keeps all its members out of line, unreferenced ones included, among that unit's initialisers
  (0x401630-0x401DB2), which only an explicit instantiation emits; retail keeping this unit's copies is the placement
  evidence, stated in a comment at the line. The original file that held it stays unknown.
- **The SortedArray::Get trade is taken** (user's ruling, 2026-11-18): Get with its early return (+4); a lane chases
  _wrap_TGNetGroup_Validate's operand order, and if it can't be recovered its loss is accepted and recorded on its card.

## Referents and upstream text

- **A constant retail keeps in two copies is two spellings** (user's ruling, 2026-11-17): the linker folds one name
  to one copy, so a site reading the other copy is chased as a source spelling (a named `const float`, a double
  literal), not accepted by relaxing the referent rule.
- **The service-pack CRT is the pristine for the files retail took from it** (user's ruling, 2026-11-19): retail's heap
  follows VC6 SP5, so `upstream/vc6-crt/` holds the SP5 text (`vc98/crt/src`) of the ten files SP5 changed (calloc.c,
  free.c, heapinit.c, malloc.c, msize.c, realloc.c, sbheap.c, strftime.c, tzset.c, winheap.h) and the RTM text of the
  rest; a `src/crt` unit of those files is written from the SP5 text (realloc.c).

- **One address, one name: VC6's linker didn't fold identical COMDATs** (user's ruling, 2026-11-25). Retail keeps
  64 byte-identical 27-byte `~NiPointer<T>` copies at distinct addresses (`tools/twins.py --groups --name NiPointer`),
  so no `/OPT:ICF` folding happened. An address that compiled code reaches under two names (`tools/ehcompare.py
  --names`, `tools/twins.py --who ADDR`) means one name is wrong in our source: a wrong local or member type at the
  caller, or a wrong annotation. The callers' evidence (Ghidra, vtables, the SDK debug build, the lineage) decides
  which side is fixed; neither is relaxed to keep a match.

## Process

- **The goal is readable source and a working game** (user's ruling, 2026-11-27, replacing "byte matching only" of
  2026-11-03): "the goal right now should be to make the code readable and have a working game". Byte matching, the
  gate, the counts, the [match] rules and the reader test stay exactly as they are. On top of them, behaviour checking
  (retail's function and ours run side by side in an emulator, `tools/behave.py`), lanes that fix the semantic
  differences it finds, and later a link of the tree into a runnable executable and playtests are in scope. A
  behaviour fix is honest code like any other; the original's bugs stay and are labelled `// BUG:`, never fixed on
  this branch.

- **Variant trials and permuters** (user's ruling, 2026-11-23, replacing the 2026-11-18 bounds and the 2026-11-05 /
  2026-11-19 permuter ban): "at this stage anything is worth taking as long as it is reliable". Variants may be
  generated as well as hand-written, in any number, and a permuter may be built and run. Reliability is what it
  always was: the byte gate decides, and a result counts only when it also passes the [match] rules (R17 fake code
  included) and the reader test; whatever produced it, a fakematch is MATCH-PENDING.
- **A lane can't change the verifier** (user's ruling, 2026-11-19). A PreToolUse hook (`.claude/settings.json`,
  `tools/hooks/protect_verifier.py`) refuses, inside a slot worktree, any write to `config/baseline.json`,
  `config/declaration_sensitive.txt`, `config/toolchain.json`, `tools/decomp.py` and what it imports (`coff.py`,
  `pe.py`, `walls.py`, `vc6.py`, `dataextent.py`, `funcsource.py`, `twins.py`), `tools/rules.py`,
  `tools/merge_lane.py`, the hook and its registration (`.claude/settings.json`, `settings.local.json`),
  `tools/vc6/`, `orig/` or `build/gate/`, and `decomp.py report --update-baseline`. Since 2026-12-01 it also refuses
  any write outside the slot's own worktree (temp files aside), `git apply`, `git am` and `patch`, and it refuses
  when it fails. A lane that needs one changed reports it; the main checkout is not covered.
- **The toolchain is pinned** (user's ruling, 2026-12-01). `tools/vc6` is outside version control and every slot
  reaches main's through a junction, so the gate compares a digest of the whole folder with
  `config/toolchain.json` and fails on a difference. Only the user's decision records a new digest
  (`decomp.py toolchain --record`, on main).
- **The gate refuses annotated data that overlap** (user's ruling, 2026-11-29; `tools/dataextent.py`). A global that
  is really another object's member compares equal at its address and would get storage of its own in a link: one
  annotated datum lying inside, over or at another's bytes fails the gate.
- **An annotated datum with an unrecorded referent doesn't hold** (user's ruling, 2026-12-01). A pointer whose
  target has no recorded identity carries retail's own value through the comparison, so it is equal by
  construction; a function in that state is `REFERENT` and uncounted, and a datum fails until the referent is
  recorded.
- **Every merge leaves its record in a commit** (user's ruling, 2026-12-01). `merge_lane.py merge` always writes
  the `merge:` commit, an empty one when the baseline didn't move, and its body holds what the merge listed for
  review: the lane's commits, what regress accepted, the declaration-sensitive flips, the BUG, LINEAGE,
  RULE-EXCEPTION and invented notes, the includes added and the ledgers' line counts.
- **A change to `src/` on main is gated like a lane's** (user's ruling, 2026-12-01). The orchestrator applies a
  ruling or reverts a mistake through a slot and the merge, or, for a change of a few lines, on main with `gate`
  and `regress` run on the committed tree and their closing lines quoted in the commit body.
- **Commit subjects** (user's ruling, 2026-12-01): `names:` for a naming lane's commit (names only, bytes
  unchanged) and `baseline:` for one that only refreshes `config/baseline.json` and the README counts join
  `match:`, `cards:`, `tools:`, `rules:`, `docs:` and `merge:`. `merge_lane.py check` names a lane commit with
  another subject.
- **Lane workers** (user's rulings, 2026-11-11 and 2026-11-16): a lane is never run on Fable; Opus takes structure,
  naming and hard walls, Sonnet plain matching. A worker spawns no agents, forks or workflows, writes only inside
  its slot, and never uses `git stash` (the stash list is shared across worktrees).
- **A register-only residue is worked under the lane's ordinary cap** (user's ruling, 2026-12-24, replacing the one of
  2026-12-05 that allowed one trace and two trials). When a function's body is complete and only a register, a frame slot or
  the order of independent instructions differs, a worker compares it with matched relatives, traces the deciding site and
  tries up to the cap of its lane prompt: 15 compiled variants, 5 more when a trace names a definite target. What was tried
  and what retail needs go on the card. Decided after rounds 76 and 77 closed five such functions in 3 to 12 variants.
- **A third number, "behaves as retail"** (user's ruling, 2026-12-05). Beside "matched under the rules" and "bytes
  matched", the README reports how many open functions pass `tools/behave.py` (retail's bytes and ours run side by
  side) with at least half of their code exercised (`--min-reach`, default 0.5); weaker passes, differences and
  inconclusive runs are given apart. It is never counted as matched and changes nothing in the gate. It is
  refreshed on request (a full run takes about 45 minutes), with the run's date, not at every merge.
- **A difference in exception-handling state alone stays "differs?"** in the behaviour checker (user's ruling,
  2026-12-05): the behaviour is the same unless an exception is thrown at that call, and the cases met were inline
  boundaries or the tool's own misreads. "differs" keeps meaning a computed difference.
- **The campaign has three phases** (user's ruling, 2026-11-09): draft everything, refine in groups, then the walls
  (the orchestrator skill, "Phases").
- **The levers are audited every 9 lane merges** (user's ruling, 2026-11-21): `tools/levercheck.py due` counts the
  merges since the last `docs: lever audit` commit. The orchestrator then checks every entry's claims against the
  functions' current status and the rulings, removes score snapshots and diary text, merges duplicates, and archives
  stale entries to `docs/levers-archive.md` with a reason; the commit subject starts `docs: lever audit`.
- **Cards** (`cards/<addr>.jsonl`) are a data record like `config/baseline.json`, not documentation, so the
  rule against logs in docs doesn't apply to them (user's ruling, 2026-11-09). The merge writes their score entries;
  workers append their tries with `tools/cards.py add`, never by hand-editing old lines.
  A try that changes or A/B's a shared header carries a `--group hdr-<slug>` (`hdr-nitlistblock-ctor`) on every card it
  moved, and names the header file; `openwork.py headers` and the packet then show other lanes that the header
  question was settled, or that no lane has taken it (2026-11-21).

## The first rulings (2026-10-26 to 2026-11-17)

AGENTS.md states these in full where they apply; they are listed here so every ruling it cites has its line.

- **Naming and layout style** (2026-10-26): game and TG code follows `style-defaults.md` Table 2, evidence first;
  NetImmerse keeps the engine's class names and takes the game's style for the rest (AGENTS.md, "Project profile").
- **Surviving upstream source is exempt from R2, R4 and R17 line by line** (2026-10-26/27): a finding on a line
  identical to the committed pristine upstream is skipped; changed lines stay checked ("Project profile", rule
  changes).
- **The original's bugs are kept and labelled, not fixed** (2026-10-30): this branch is the byte-exact
  preservation build; `// BUG:` marks each, and fixes belong on a separate branch.
- **A function written in assembly, or C with the original's inline `__asm` block, keeps it** (2026-11-03): the
  block stays in the source and the function is listed apart as ORIGINAL-ASM.
- **Redundant code of the original is kept** (2026-11-08): a statement whose own instruction retail has carries
  `// BUG: redundant: <what it repeats>`; one that only steers the compiler stays R17 fake code.
- **`_$E` static initialisers are counted apart** (2026-11-09), on a line of their own; `.text` from source
  includes their bytes.
- **Header comments** (2026-11-17): compiler-generated members and members defined on one line inside their class
  need none.
- **The `.text` percentage follows the rules** (2026-11-26): the headline's leaves out the bytes of the functions a
  [match] rule holds back, and the bytes-matched percentage is printed beside it.
- **Definition order against a match**: a unit's definitions follow retail's address order (2026-11-19); a move
  that would cost a match waits, and the function is chased first, since the order is the original's and the
  spelling that loses to it is the open question.
