# Lineage source and compilers

What the Gamebryo 1.1.2 SDK headers and 1.2.2 source give, and which compiler builds which units. Read `README.md` for
how entries are written.

## Gamebryo lineage source (1.1.2 SDK headers, 1.2.2 source)

- **A helper invented for a behaviour may exist in the lineage under another owner:** search Gamebryo for the verb
  (Swap*, Copy*, Set*) over the types involved, not only the invented name. GlowAccumulator's invented SwapProperties
  was 1.1.2's `NiPropertyState::SwapProperties( NiPropertyList & )` (NIPROPERTYSTATE.INL). A header member added on
  lineage evidence can flip declaration-sensitive functions: run `build -s` before committing and list the flips.
- **Gamebryo 1.2.2's DX8 renderer (`CoreLibs/NiDX8Renderer/`) is lineage for BC's NiD3D renderer:**
  NiDX8LightManager's local flags (`bAttenuation`, `bChanged`) produce retail's shared blocks, the compiler threading
  the constant flag into a jump to the shared SetLight or attenuation code, and its constants settle referents
  (`GetDimmer() < 0.01f`: D3DLightState::LightObj::Update, now MATCH, and D3DLightState::UpdateLights, with
  its `NiColorA` ambient accumulator (alpha never read: retail's 4 extra frame bytes) and the LightEntry
  `GetIndex()`/`GetD3DLight()` accessors). NiDX8VBManager::GenerateVertexParameters' single stride accumulator moved
  D3DVBManager::PackUntransformedVB. Coverage ends there: 1.1.2 ships no DX7 renderer (DX8/DX9 headers only),
  and the texture manager, texture pipeline, NiDDImage and DDDeviceObject have no DX8 counterpart.
- **More lineage than the headers:** Gamebryo 1.2.2's `CoreLibs/NiAudio` Miles classes (NiMilesListener,
  NiMilesSource) are the text of BC's NiListener and NiSource (`Update`'s velocity divided per component: walls.md,
  "Processor Pack reciprocal"); 1.1.2's `AppFrameworks` ships NIAPPLICATION, NIAPPWINDOW, NIEVENTHANDLER and
  NIFRAMERATE .CPP, the lineage for NiApplication and its helpers. Read them before inventing a statement there.
- **Moving an out-of-line body into its header as an inline** keeps its matched copy when `comdat.py layout` places the
  address in a unit's template run; annotate it with that `@unit` (SetFromDDPixelFormat 0x7C7830 @NiDDImage).
- **A 1.2.2 assert can be live code in BC's older NetImmerse:** NiTriIntersect's parallel-edge tests end in
  `else if ( fabsf( m.Dot( diff0 ) ) <= epsilon ) contactPoint = ...;` in retail, an assert plus an unconditional tail
  in 1.2.2 (PEdgeQFaceIntersect, PFaceQEdgeIntersect).
- **A frame copy of a member passed to a `const &` setter** is `SetX( GetX() )` through a by-value lineage getter
  (NiParticleSystemController::CopyMembers with GetInitialNormal).
- **Copy the lineage's statement split literally, declarations included:** a variable declared at its block's top
  and then assigned, divided and rooted in separate statements (`x = a - b; x /= n; x = sqrt( x );`) schedules
  differently from the same arithmetic as one initialised expression (`double x = sqrt( ( a - b ) / n );` or
  `double x = a - b;` followed by the rest): NiFrameRate::GetStats takes retail's store-first order only in
  1.2.2's form, without the single-use locals that had imitated it. Didn't help in: game code without lineage
  (STMenu::GetDesiredSize, ImpulseEngineSubsystem::GetMaxAccel, CreateBoxShape, TacticalControlWindow::Update).
- **Restore header and `.INL` bodies from the lineage literally:** a header inline that differs from its lineage body
  moves every caller's inline budget, so check the SDK's `.INL` files before calling a wall "budget". The 1.1.2 `.INL`
  headers are as useful as the 1.2.2 `.cpp`: closer to 2002 for templates and accessors. UnitizeVector's explicit
  `x*x + y*y + z*z` instead of SqrLength() closed NiTriShapeData's CalculateNormals, and its locals in the lineage's declaration order
  NiTriStripData::CalculateNormals; restoring `SetAnimType`'s `SetActive( type == APP_TIME )` (NITIMECONTROLLER.INL) and dropping the callers'
  explicit calls closed ViewScreenNode::SetStaticTextureIconGroup and TGAnimBlender::AddNode; NiPlane::WhichSide from
  NIPLANE.INL (int, explicit components, else-if), NiMatrix3's column constructor through SetCol, and
  `GetCenter()`/`GetRadius()` in NiBound's code. A fewer-site spelling isn't always closer: NiTArray::Add taking
  `const T &` (Gamebryo 1.1.2) breaks the five NiPointer Add copies and six callers; NiTArray::Add is `void Add( T )`
  in this version (copy 0x7E60C0). 1.2.2's `GetCol( i, NiPoint3 & )` loses NiCamera::UpdateWorldData (GetCol: below).
- **Gamebryo 1.1.2 property types:** `virtual int Type()` plus an inline `static int GetType()`; indexing with
  `X::GetType()` spends the budget as retail does (NiPropertyState::Reset). Viewer strings read through the lineage
  accessors (`GetStencilOn()`, `GetSourceMode()`), and `NiBool` (unsigned char) picks another NiGetViewerString
  overload.
- **Setters that add a lineage level.** NiLight-family setters call `IncRevisionID()` (NILIGHT.INL, NIPOINTLIGHT.INL,
  NISPOTLIGHT.INL), not `revision++`; the extra inline level moves callers' budgets (PhaserGraphic::Start moved
  toward retail with it). NiMaterialProperty's setters call `SetChanged( true )` (NIMATERIALPROPERTY.INL; the user's ruling takes the
  lineage over the declaration-sensitive match it flipped): it matched TGAnimNode::UseWhiteMaterial and
  MetaVolumePolygonizer::SetUpSceneGraph (MATCH-PENDING on its invented SetDebugNode) and moved
  CharacterClass::ReplaceBodyProperties toward retail (SetBit out of line); Editor::HighlightNode, which it lost,
  matched again from its own NiPointer tests. Didn't help in: WarpTrail::WarpTrail (IncRevisionID;
  BridgeObjectClass::SetupLighting matched later from its own NiPointer test), and it dipped
  LightObjectClass::CreateNiSpotLight, PhaserBeam::PhaserBeam and MetaNebula::CreateExterior with their source
  unchanged.
- **Stream reads go through the lineage templates.** `NiStreamLoadBinary(stream, T&)` calls
  `NiBinaryStreamLoad(binstream, T*, count)`, whose empty `if ( count == 0 ) { }` (beside a release-dead `assert`) is
  the original text and makes VC6 form the value's address before it loads the input stream: it closed the LoadBinary
  family (NiFloatController::LoadBinary). Enums go through `NiStreamLoadEnum` (an `int` temporary, then a cast), read
  straight into the destination element (NiAnimBlender::LoadBinary); saves through `NiBinaryStreamSave`.
- **"Retail rebuilds the element's address for each argument"** is the per-index accessors ( `data->GetKeys( i )`,
  `GetNumKeys( i )`; NiMorpherController::GenMorphInterp).
- **Member layout from 1.2.2:** separate `NiPoint3` members instead of an array remove an
  `eh vector constructor iterator` retail lacks; local `float[3]` arrays instead of a struct wrapper change VC6's
  auto-inline choice (NiTriIntersect's constructor; NiTriIntersect::Find, MATCH). Its `Triangle` pointer members
  as 1.1.2's arrays: inline.md, "A member reached through a nested struct".
- **Open-coded loops, early returns and `result == TERMINATE_COLLISIONS` shapes** replace invented helpers (NiOBBNode,
  NiOBBLeaf); a centroid `/ 3.0f` through NiPoint3::operator/ matches (NiOBBNode constructor).
- **Braces change codegen, line breaks don't:** 1.2.2's braceless `if ( x < lower.x ) lower.x = x; else if ...`
  matches and the braced form doesn't (NiOBBNode::ComputeOBB, `RULE-EXCEPTION: R35`).
- **A saved pointer read as a "has data" flag**, the local then reused for the created object, explains a slot shared
  by two meanings (NiAVObject::LoadBinary).
- **Retail can be a subset of 1.2.2:** NiOBBox::TestIntersection lacks 1.2.2's motion axes (MATCH without them). 1.2.2 does not
  help pure x87 walls where its expression equals ours (its NiOBBox world accessors and `operator*` dot product
  compile like ours in TestRay), inline-budget walls (GetViewerStrings, CreateFromStream), or bodies whose algorithm
  changed (QLAlgorithm, Slerp, the particle modifiers).
- **Gamebryo 1.2.2's NiOptimize tool functions (`ToolLibs/NiOptimization`) and the NiGeometryData index sort were
  NiTriShape members in NetImmerse 3.1** (the weld family: IndexSort, IndexQSort, ChoosePivot, CollapseVertices).
  Win32/NiSystem.cpp's function order (NiRotr, NiStandardizeFilePath, NiGetFileSize) settled the NiSystem/NiFile
  unit boundary.

- **`NiPoint3::Length` is `NiSqrt( x*x + y*y + z*z )`,** Gamebryo 1.1.2's `float( sqrt( value ) )` from NiMath.h
  (NIMATH.INL), not `sqrtf`: the inline's float parameter rounds the sum and stores the root straight off `fsqrt`
  (`fst` before the pops) as retail does (_wrap_NiPoint3_Perpendicular, SetClass::GetDistance,
  CollisionEvent::WriteToNetStream, NiCamera::ScreenSpaceBoundBound). NiPoint3.h includes NiMath.h, as Gamebryo's
  does. `VectorLength( NiPoint3 & )` writes its sum out (through `SqrLength()` the caller called SqrLength out of line:
  OptimizedFireScript::TargetVisible). `x * scalar` and `scalar * x` compile identically (VC6 orders a commutative
  float multiply itself); the text follows Gamebryo. UnitCross is the exception (below).

- **An inline's body text can decide its callers' budget where its placement doesn't:** moving the NiObject-family
  and math accessors after their classes as Gamebryo's .INL files place them (NiCamera, NiAVObject, NiNode,
  NiTimeController, NiProperty, NiGeometryData, NiTriShapeData, NiPoint2/3, NiMatrix3, NiColor, NiPlane) moved no real
  match, only the declaration-count functions (walls.md). Writing NiNode::GetAt as NINODE.INL does (`if ( size <= i )
  return 0; else return ...;`) closed PulseWeaponProperty::UpdateAxisLines and TractorBeamProperty::UpdateAxisLines.
  A lineage type can settle an identity: NiCamera::SetScene( NiNode * ) made 0x416FA0 NiPointer<NiNode>::operator=.
- **Where BC's NetImmerse differs from the 1.1.2 text** (the bytes win, by the user's ruling, with a comment at the code
  naming the deciding functions): UnitCross keeps its early return without 1.1.2's `else` (the `else` loses
  _wrap_NiPoint3_Perpendicular: retail tail-merges the zero result and calls Length out of line); NiACos has one
  `else` (Gamebryo's two lose PlaceByDirectionMode::Update, the form without one loses NiQuaternion::Squad);
  NiMatrix3::GetCol( col, f0, f1, f2 ) once read through GetEntry for NiCamera::UpdateWorldData; no caller is left and it
  reads the entries directly, as Gamebryo's;
  NiPoint2::Length keeps `sqrtf` (NiSqrt loses DisableGlossMaps' loop branch target); NiSymmetricRandom has the
  debug build's statement, which folds to a multiply by 2/RAND_MAX; NiRect's viewer string uses `%f`; NiMatrix3::MakeZero and MakeRotation( angle, axis ) and the
  NiQuaternion members are out of line in retail. NiTArray::SetSize stores the new maximum before it saves the old
  block (the store and the copy tie in the scheduler: TGIconGroup::TGIconGroup, TGUIModule::RegisterClasses,
  OTREventHandlerModule::Initialize) and writes its early return without braces (two tuples of inline cost:
  NiTransparentProperty::GetViewerStrings expands its third Add's SetAt, LODModel::AddGlowPassTexture keeps SetSize out
  of line). The same saving in SetAtGrow is not taken (user's ruling): it would match NiGeometryData::GetViewerStrings,
  NiRawImageData::GetViewerStrings and NiMultiTextureProperty's constructor, and lose LODModel::AddGlowPassTexture,
  NiImage::GetViewerStrings, _NiMultiTexturePropertyInit and NiMultiTextureProperty::CreateClone. NiTList::Get tests
  its position (`pos ? element : T()`, as GetNextPos does; 1.1.2's Get only asserts): the walk shapes it gives are in
  control-flow.md, "NiTList walks".

- **A brace pair costs two tuples of inline cost, so a lineage body's unbraced `if`/`else` is the bytes' evidence, one
  body at a time.** NiTList::RemoveHead and RemoveTail are unbraced as in NiTPointerListBase (four units less:
  ConditionalAI's destructor expands NiTMap::RemoveAll after four RemoveHead sites). AddHead's and AddTail's if/else, the
  one-statement tests of InsertBefore, InsertAfter, FindPos and RemovePos and NiTMap::GetFirstPos's are unbraced too. Each
  first cost matches when tried alone (RemovePos lost D3DLightState::RemoveLight, AddTail left ShipClass::SetAlertLevel at
  49.1); the losers' own sources were at fault, or another helper had to change with it. So a lineage form that costs a
  match is first an open question about that caller. A compiled-out `assert` still costs
  two units (`((void)0)`), and a dead local costs its declaration and uses. Gamebryo's `const` on NiTMap's getters and
  hooks adds one unit each and moves nothing. NiTMap::SetAt is bounded at 195-196 units by LODModelManager::
  UnSerialize (out of line at its second site) and SetClass::UnSerialize (TGPointerMap's sites); Gamebryo's
  uiDepth counter and assert give 200 *(open)*.

- **NiMath.h and NiPoint2.h carry Gamebryo 1.1.2's members** (NiAbs, NiSin, NiCos, NiExp, NiATan2, NiSqr, NiMin/NiMax...;
  NiPoint2's `-=`, `/=`, `/`, unary `-`, dot `*`, ComponentProduct). An open-coded `(float)exp( ... )` or `fabs` whose
  retail code copies through an inline's float parameter is the wrapper (NiGravity::Apply matched with NiExp); it is
  an inline level, so it also moves the caller's budget: the float-parameter copy in retail's code is the evidence,
  not the score.

- **The stock 3.1 engine in another game dates a difference** (`sibling.py --build tms`, Tennis Masters Series,
  built like retail; `--build daoc`, Camelot, other flags; `docs/evidence.md`). Where tms's copy differs from
  retail's at one statement, Totally Games may have changed that statement, or another
  header's cost moves the schedule around the stock text (NiParticleSystemController::UpdateParticles' speed scaling
  looked regrouped and matched on the stock text);
  NiObject::DecRefCount keeps a copy of the count (it returns it) where stock's is `dec; mov; jne`, which is what
  NiRender::NiRender shows; D3DLRUTextureManager has one more 4-byte member from 0xA0 on
  (FindTextureToEvict); retail calls NiPoint3's constructor and `operator=` out of line where stock expands
  them (NiTriStripData::CalculateNormals, NiSphericalCollider::Apply, both ExceedsFlatnessTolerance *(open)*). Where
  tms and retail agree against ours (a two-register address order, a loop's shape), the statements are confirmed
  and the wall is the compile context. A function identical in tms is the stock compile and gives no second view.

## Compilers

- **SP5** builds everything except: the C and C++ runtimes (RTM, `"compiler": "rtm"`), and the four sound units
  NiListener, NiSoundSystem, NiSource, NiProvider_Info, which take the Processor Pack back end (
  `"unit_compiler": "pp"`: EH tables with the unwind map first, tail jumps, NaN-aware float compares).
- **Processor Pack units** (NiListener, NiSoundSystem, NiSource, NiProvider_Info): retail reuses one set of float
  locals across groups ( `RULE-EXCEPTION` R30); a Miles out-parameter is filled straight into an NiPoint3; bool
  results are `if ( !x ) return false; return true;`; a named float result in one branch blocks tail merging.
- **Precompiled headers:** game units build without one, NetImmerse units with VC6's automatic `/YX` (user's ruling); a
  game unit takes `/YX` alone (`"auto_pch_units"`) only when both its matches and its section order improve with it,
  or when its own EH states show deferred inline copies and it gains with nothing lost (docs/rulings.md, "Build flags
  and precompiled headers"; walls.md, the EH-state entry).
- **SP4 is a dead end:** SP4, SP5 and RTM generate identical code for the game units.
- **The GameSpy SDK C module is `/O2 /G6`:** without `/G6` darray matched 5 of 19 functions, with it 19 of 19
  (trivial functions whose only residue was schedule). A third-party C library can carry its own CPU-tuning flag.
- **VC6 emits a file's static functions where they first become needed,** so retail's order inside an object isn't
  the definition order: use the order for object boundaries only (gserverlist).

## The SDK's debug NetImmerse 3.1 (AnimOnly.exe) statement by statement

- **Two tables a function uses in different `switch` cases are two block-scoped arrays, not a union:** the debug
  copy gives each its own slot, release shares one (retail's frame holds only the larger). The debug copy's `shr` on a
  widened byte channel is an `(unsigned int)` cast, the constant `0xFF` included, and its rows are `bits + pitch * y`,
  not a stepped row pointer (NiRawImageData::ConvertToFormattedData, from AnimOnly 0x40BC86).
- **An exact engine function can still have the wrong statements: compare it at /Od.** `sdkdebug.py od` lists the pairs that differ,
  `cmp` shows where. Of the rows read, two thirds and more had a real difference, and nearly all of those stayed exact in the debug
  copy's text at the first try: an early return for a nest, an accessor for a member, a helper written out by hand
  (NiDDImage::WriteFormattedData calls GetNextMipmapLevel), NiSqrt for `(float)sqrt`, `weight * v` for `v * weight`, a case order,
  a missing assert, an invented helper the original doesn't have. Not a difference: /GZ's frame fill, the Processor Pack's float compares, an
  assert's line. AnimOnly is of April 2001: where retail's bytes refuse its text (NiD3DRender::SetCameraData's far plane product,
  NiParticleBomb::Apply's clamp), retail's stays, with a comment.
- **Check the pair before the difference when a class's vtable grew.** The map pairs virtuals slot by slot. Retail's NiD3DRender has three
  virtuals the debug build lacks, so 36 of its functions sat beside a neighbour, at 1 to 60% alike. A run of low ratios in one class is
  the sign; the right copy shows at once in `sdkdebug.py search`. A pair in `config/sdkdebug_pairs.txt` holds against the slot order.
- **100% alike doesn't check the callees: `sdkdebug.py calls` does.** A linked image gives an address one name and a function one
  address, so our two names at one debug address, or our one name at two, is a wrong callee, a wrong template type or a wrong pair. One
  caller against many in a body that isn't fully alike is usually the alignment.
- **A stream template's debug copies give the types of what it reads.** /Od has one copy of NiStreamLoadBinary per type: the saved links that
  all read as `unsigned int` go through some twenty copies, one per pointer type (0x418920 `NiNode *`, 0x4171C0 `NiProperty *`, 0x446AD0
  `NiImage *`). Read a copy's callers together: the one type that fits them all is the member's (NiCamera's, NiDynamicEffect's
  and the controllers' link records). DamageTool's symbols name the arrays (`NiTArray<NiProperty *>`), and retail's separate array vtables agree.
- **Write the debug copy's statements first, then read the release diff.** `sdkdebug.py cmp <retail> --debug <addr>`
  with the copy's listing beside it (callees and constants read from AnimOnly) closed release walls that looked like
  register, x87 or loop residue, because a statement the release bytes can't see moves the inline costs and the
  operand numbering after it: NiBezierPatch::CreateSets' `unknown11C |= SETS_TEXTURES` after `= 0` (an imul's
  operand order), NiMatrix3::QLAlgorithm's NiAbs/NiSqrt and tqli's `cs *= ( sn = 1.0f / r )` (the x87 stack),
  NiTriShape's Collapse/ReallocateVertexArrays reading `this`'s NiGeometry accessors instead of a data local, the
  loop test folded into the `for` (CollapseVertices), D3DLightState::UpdateLights' `pos = 0; if ( effects )`,
  D3DLRUTextureManager::GetDestinationTextureSurface's first eviction through ReplaceExistingTextureSurfaces (expanded there, called for the second)
  and FindCooptableTextureSurface's `? true : false` for a comparison returned as `bool` (control-flow.md, "Bool results").
  Transcribe the whole body before judging it: NiParticleSystemController::UpdateParticles matched only
  with every statement in (a first batch had moved it away): the class's own accessors where it read
  bits, NiParticles' GetSizes/SetRadius wrappers, NiUnitRandom (AnimOnly 0x4A3720) for every `rand() * ( 1.0f /
  RAND_MAX )`, NiSin/NiCos/NiAbs wrappers for the CRT calls, one loop index and one force pointer reused across the
  loops, the copy's operand order of the vector sums and a dead nested test the release drops.
- **A test repeated at every caller of an engine inline belongs to the inline:** AnimOnly's NiAVObject::SetScale
  (0x4042D0) is `assert( scale > 0.0f ); if ( scale > 0.0f ) localScale = scale; else localScale = -scale;`, and every
  retail caller with a non-constant scale shows that test, so the callers' own copies of it are ours, not the original's.
- **A statement in the debug copy that retail's bytes contradict is another revision; one they are silent on is the
  original's.** When the debug copy has statements retail lacks and adding them changes the release bytes (NiBox::
  CreateFromData's fabs and covariance difference, NiD3DRender::SetCurrentFramebuffer without the restore),
  the copy is another revision there: compare the release call set before adopting one. A redundant statement the
  debug copy proves and the release build drops without a byte of difference stays, with its `// BUG: redundant:`
  note naming the debug copy as its instruction (user's ruling: NiBezierCylinder::RefineStrip's second `split =
  true`, AnimOnly 0x4F40A1); the label still never excuses a statement no build shows.
- **A search hit ranked low can still be the debug copy:** `sdkdebug search` ranks our /Od body against the copies,
  so a body whose statements differ ranks its own copy at 50%. Read the file's assert run and its neighbours before
  dismissing it: NiVisibilityMatrix::ComputeMatrix's copy (AnimOnly 0x466DD2, 49% in the search, between the
  constructor's and the resize's NiVisibilityMatrix.cpp asserts) gave a local copy of the items pointer, the diagonal as
  `i * ( count + 1 )` and named pair locals, and closed the release match (a register wall on four cards).
- **A debug-copy body that is cheaper than ours can move a caller's /Ob2 decision:** NiMultiTextureProperty::Map::
  IsEqual in one condition, as AnimOnly 0x4462FE has it, keeps its own bytes but expands into NiMultiTextureProperty::
  IsEqual (0x802ED0), which retail calls it from: compare the callers' call sets (`build -s`) before keeping a
  matched function's debug spelling. Likewise a lineage inline added to a shared header for one call
  (NiAVObject::DetachAllProperties, AnimOnly 0x417890) can flip a declaration-count function elsewhere: walls.md, "Header
  changes that each cost".
- **Header inlines have debug copies too: check the ones `od` doesn't find.** /Od emits every inline out of line, so a
  header helper whose COMDAT copy in `build/sdkdebug/od/` has no byte-identical body in AnimOnly (`od.json`'s `found`)
  either differs in statements, carries an assert ours leaves out, or reads a member at another offset; rank it with
  `search` and read the best copy beside ours (callers through the incremental-link thunks: the copy's neighbours are
  the header's other inlines). It gave NiAVObject::Get/SetAppCulled through GetBit/SetBit (AnimOnly 0x4174D0,
  0x417450), NiTArray's constructor asserting first (0x5143F0), NiTMap::RemoveAt's separate walk local (0x491B40) and
  NiTSimpleList::IsInList/Remove's loop-condition walks (0x418700, 0x418830). All were byte-neutral in release: a
  helper's /Od statements are evidence for its text, not a lever on its callers' scores. Didn't help in:
  NiTSimpleList::AddHead (the debug shape loses the NiPointer copy 0x416DE0, a dip).
- **Slot differences alone don't reach /O2.** When our /Od slots map one to one onto the copy's (same census), only
  local names and declaration order differ, and the release build sees neither (D3DLightState::LightObj::Update, now MATCH on
  other levers); for the names the /Od order narrows, class-model.md, "Under `/Od` a local's frame slot order".
