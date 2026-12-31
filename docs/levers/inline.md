# The inline and call set

Which calls VC6 expands and which it leaves out of line. A wall reported as `inline` starts here; the order to check
things in is [triage.md](triage.md). Read `README.md` for how entries are written.

## Spelling that changes the inline and call set

### Spelling that changes the inline and call set: accessors

- **Short of budget by N: first replay taking one late site away,** above all an invented one-line setter of ours, before looking for N
  tuples. Nebula::CreateOverlay looked 13 tuples short; storing the member directly was worth 26.
- **An accessor given up because it moved the inlining may need a few tuples back,** not to go: replay `whatif own=+N`. GetRadius() at six
  sites of SetClass::Render *(open)* flipped one verdict, which one `&&` as nested ifs (7 tuples) restored.
- **In interface builders the class's own `Create` and `InsertChild( BIGGEST_POSITIVE_INT, ... )` are candidates for `new` and AddChild,**
  one rule per class and per group of children, never site by site: a `Create` costs about 20 own tuples less than its `new`, an
  InsertChild 3 more than AddChild, a charge of 45 less and one site fewer (PlayerReticleWindow::PlayerReticleWindow,
  TacWeaponsCtrl::CreateTorpedoesPane; MATCH-PENDING, no other game C++ calls Create).
- **An inline that wraps an operator adds no net site at the caller's level** (the operator's site moves inside); a bare accessor returning
  a reference adds one (EmitterController::EmitParticle).
- **What the ordinary rewrites cost,** in own tuples and reader temporaries: a reused value written out at each use, 2 to 3 tuples a
  temporary, no code (the squared alpha of TractorBeamShape::OnPreDisplay: `( a * b ) * ( a * b )`); an accessor, 3 to 4 a temporary;
  a named local, tuples and a frame symbol but no temporary; `int i; for ( i = 0;` for `for ( int i = 0;`, 3 tuples fewer; one pair
  of float parentheses, 1; `x * 2.0f` for `x + x`, 1 fewer and the same `fadd st(0), st(0)` (PhaserBeam::OnPreDisplay).
- **An accessor can take a one-use float local's place** where the budget is a few tuples short (PulseWeapon::CanHitTarget,
  `GetLaunchSpeed()`): read the local's operand-order reason again first, it may no longer hold.
- **An accessor on an x87 memory operand can force an `fld` of its own,** which tells it from the bare member (`GetNearDistance()`,
  refuted at PhaserBeam::OnPreDisplay's `edge`).
- **An accessor rejected on budget alone can be paid for with plain pointer tests.** `GetParentShip()` for `parentShip` costs 4 own tuples
  and each `if ( !p )` for `p == NULL` gives 2 back, so own cost stays and the operand order the accessor's temporary turns is kept
  (PulseWeapon::CreateNetPulse). Its twin or the file's habit must show the tests.
- **A member read from outside its class where the class has an inline accessor: try the accessor first**
  (`python tools/accessorscan.py <unit> --open`, `--clean` for the safe sites). The accessor computes the same value
  but adds an inline site, so the budget, load order, fld/fstp copies and registers move; cards had read those
  symptoms as register or inline walls. Cases: TractorBeamProjector::UpdateBeam
  (`TractorBeamSystem::Cast( GetParentSubsystem() )`), LightObjectClass::UnSerialize (`GetName()`),
  CloakingSubsystem::SetFadeAlpha (`GetParentShip()`), STTiledIcon::Layout (four accessors
  together; any one alone does nothing), TGUIModule::PixelAlignRect (TGRect's four getters together). Not
  universal: matched code reads ShipSubsystem::parentShip directly
  93 times, and TGFrame, TGParagraph::PlaceChar and STButton::Layout drop with the accessor, so the bytes decide
  each site; try all the sites together as well as one at a time. A virtual accessor is a real call (never a
  spelling of a member read), and a float getter adds an fld/fstp copy.
  NetImmerse's habit (a lineage sweep over 358 sites): the engine reads its own and its base
  classes' members directly, through `this` and through a same-class pointer (`other->worldVelocity`); it calls an
  accessor only when it crosses into another class or reaches an owner through a contained object (NiOBBox to its
  NiOBBRoot, a reader to NiRawImageData). Follow the debug build's calls there, not the scan.
  Inside the class's own methods the yield is lower (3 of 64 functions; swapping every site of a much-used member
  spends the budget and drops the score): try one to three sites in a near-miss and read what is left of the diff
  (WarpEngineSubsystem::TransitionToState, exact with `GetWarpState() == state`). Public members read from
  outside pay like the protected ones (4 of 16 exact: GetResolutionMenu, AttachRenderer, SetCurrentFramebuffer).
  An exact NetImmerse result is checked with `tools/sdkdebug.py od` first: NiParticleSystemController::LoadBinary went
  exact through two getters its /Od copy reads directly, and was reverted.
  What it changes: spelling a member read through its inline accessor ( `GetTargetID()`,
  `GetParentSubsystem()`, `GetNumReady()`, `GetTime()`, `GetValue()`) changes register choice, argument width and
  whether a copy goes through the FPU. Closed TorpedoTube::Update, ShipClass::Update, NiKeyframeController::
  ResetTimeExtrema, NiTCBFloatKey::Interpolate, NiLinFloatKey::Interpolate. Try it per comparison on 16-bit flags. A
  base member read as `GetName()` gave retail's reload register (ObjectClass::GetAffiliationColor). A float member
  compared with `fld; fld; fcompp` instead of `fcomp [mem]` is read through its accessor (TGAnimNode::FindBlender;
  `NiPick::Record::GetDistance()` in OBBForest::SortPick; `GetTime()` on key times in TGAnimationEntry's three key
  blenders), and the converse, `fcom [mem]`, is a direct member read (MetaVolume's radiusSquared in
  MetaSurfacePolygonizer). An int converted through an inline accessor (`(float)GetLineLength()`) is copied through a
  register and a stack temporary before `fild`; a member read directly converts with `fild [mem]`
  (GridClass::CreateLines). `member` against `Accessor()` also changes where a call argument is evaluated: reaching
  the set through `GetContainingSet()` at both uses fixed the argument order (Waypoint::UpdateCurve, BridgeObjectClass::CreateEffectHandler). Two `and`s on one
  flags byte are two accessor round-trips: VC6 folds `x &= ~A; x &= ~B;` into one `and`; retail's two came from
  `SetCollisionFlags( GetCollisionFlags() & ~... )` twice (ProximityCheck constructors). Twin functions differ: the
  Phaser property builders use accessors, the updaters members. Not a blanket fix: a sweep putting accessors in place
  of member reads over 86 open functions matched none. {asm: fld; fld; fcompp}
- **A nested inline wrapper the lineage has and our header lacks** (an accessor that calls another accessor:
  Gamebryo 1.1.2's `NiApplication::GetWindowReference()`, `m_pkAppWindow->GetWindowReference()`): retail gives the inner
  call's result a temporary of its own (`c2trace --temps`) and one more inline level. Declaring it as the lineage's
  .INL has it closed TGMovieManager::OpenBuffer, SwitchToMovieMode, SwitchOutOfMovieMode and TGSystemModule::Initialize
  (via GetRenderWindowReference). Each added declaration counts for declaration-sensitive functions downstream: define
  it where the fewest units see it (here at the end of NiAppWindow.h) and expect a listed flip.

- **An NiTSimpleArray's elements through its `GetAt`, not its raw block** (`GetBase()[i]`): the accessor changes the load
  order of the base and the index (NiBezierMesh::AddQuarticTriangle, MATCH with `edges->GetAt( i + k )`).
- **`shr eax, N; test al, 1` on a flags word is the class's bit accessor** (`IsOpenable()`, `IsOpened()`), not
  `flags & MASK`: the raw test scored lower (SortedRegionMenu::ArrangeChildren). {asm: shr eax; test al, 1}
- **Open-coded hit tests are TGUIObject's `IsWithin`** (TGButtonBase::MouseHandler; STTopLevelMenu::MouseHandler kept
  it without a change in score). Didn't help in: STMenu::MouseHandler (retail compares `width < point.x`, the
  open-coded form), TGDialogWindow::MouseHandler.
- **A table-sqrt length is `NiPoint3::VectorLength`** (OptimizedSelectTarget::GetTargetRating).
- **An out-of-line `UtopiaApp::GetApp` plus `TGApplication::GetGameTime` pair** is `UtopiaApp::GetApp()->GetGameTime()`,
  not `g_kUtopiaModule.GetGameTime()`.
- **A handler that passes the event on through its destination** is `event->GetDestination()->CallNextHandler( event )`:
  retail's tell is `mov ecx, [esi+0xC]; push esi; call 0x6D90E0` with `this` unused (SortedRegionMenu's handlers).
  {asm: push esi; call 0x6d90e0}
- **Qualified calls** ( `pane->TGPane::GetNthChild()`) give the direct, non-virtual call retail uses
  (STMissionLog's closing `TGPane::SetNotVisible`).
- **"N more top-level sites" can be an accessor the class already has:** `table->GetObject( i )` for
  `table->entries[i].object` at four sites put AllocNode, `_Buynode` and `_Construct` out of line as retail's
  (ProximityAxis::AddExtent), and `character->IsStanding()` for `IsStateSet( CS_STANDING )` did it for a
  DecRefCount (BridgeObjectClass::DoCrewReactions). Look for the class's own accessor before any other site.
- **`list.GetNext( pos )` and `pos = list.GetNextPos( pos )` advance an iterator at different costs:** GetNext is 57
  units against GetNextPos's free 31, and retail keeps GetNext's own `test pos; je` inside the loop where
  GetNextPos's folds away. A pointer null test that ought to fold inside an index walk says the walk is GetNext; its
  cost moves the inline verdicts after it (OptimizedFireScript::ChooseRatedSubsystem).
- **A nested copy constructor retail leaves out of line can want more top-level accessor sites after it:** the nested
  site's share is what is left of the budget divided by the top-level sites not yet visited, so a rectangle grown
  through `SetWidth()` / `GetTop()` instead of its members lowers it (TGParagraph::PlaceChar: PixelAlignPoint's NiPoint2 copy). The
  compares there read the size in place, `rect->GetRight() > GetBounds().width`: `GetWidth()` would load it first.

### Spelling that changes the inline and call set: vector expressions

- **The shape of a NiPoint3 expression decides which operators stay out of line.** Componentwise spellings and
  in-place updates keep the code inline: `NiPoint3( r * f.x + p.x, ... )` by components expands the constructor where
  `r * f + p` calls it out of line (0x414540); `v *= k; v += p;` for a ray end or a push-out stays expanded where
  `v * k + p` calls the constructor (ShipSubsystem::UpdateDamagePoint); `v = outward * extend; v += cut;` expands where
  `cut + outward * extend` doesn't (PhaserBeam's and TractorBeamShape's OnPreDisplay, MATCH-PENDING); `position *= s; position += p;`
  keeps retail's order where `p + position * s` did not (ChaseCameraMode::GetIdealPosition); quad vertex arrays are
  `vertices[i] = NiPoint3( x, y, z )`, not per-member stores (BlinkingLightUnit.cpp's CreateLightSprite). The reverse
  also occurs: in NetImmerse-style code the whole expression written at once (`*direction = a / d * k + -v * f`)
  gave retail's call set where a named temporary moved the scalar multiply's constructor out of line
  (Planet::GetEnvironmentalDamage). Pick the spelling by the shape retail shows.
- **Member against friend `operator*`.** An accessor written `member * scalar` brings retail's out-of-line
  `NiPoint3::operator*( float )` into every caller that expands it; `scalar * member` (the friend) doesn't
  (PhysicsObjectClass::GetAngularVelocity, in ShipClass::TurnTowardDifference). `forward * scalar` (the member) copies
  the scalar before the call, the friend `scalar * forward` loads it after (a warp-speed velocity,
  WarpEngineSubsystem::Update). Didn't help in: ExplosionPlumeController::UpdateEmitPosition (the friend form scored
  lower).
- **`SetTranslate( <NiPoint3 temporary> )` binds the TGPoint3& overload (slot 31) and adds an EH frame;** retail's
  slot 30 takes a NiPoint3 by pointer, `SetTranslate( &( position - step ) )`
  (TractorBeamProjector::DockTarget).
- **Assign a returned TGPoint3 into the zero-initialised result and reuse it** (`point = e->GetPosition(); point = R *
  ( s * point ) + T;`): a TGPoint3 temporary inside the expression adds an EH frame
  (TractorBeamSystem::GetDockingPoint).
- **An out-of-line NiPoint3 constructor blocks CSE:** retail evaluates a cross product's length twice when the
  constructor is a call (CameraObjectClass::StartTurn).
- **Matrix columns set with `SetCol` keep the matrix inline;** the `NiMatrix3( col, col, col )` constructor is called
  out of line (TGModelContainer::ExtractModel's camera). SetCol by components (`rotation.SetCol( 0, d.x, d.y, d.z )`)
  costs less than by point and gives retail's call set where the point form spends too much budget
  (TriShapeOrientedParticles::UpdateQuads). Didn't help in: NiCamera::LookAtWorldPoint (SetCol is
  then called out of line).
- **`fabs` in C++.** `fabs( x ) < K` compares a double and pulls an extended-precision constant; retail's dword
  compare is `(float)fabs( x ) < K` with `K` a file-static `const float` (MetaVolumePolygonizer, 0x88B9C8) or `fabsf( x )`
  (VC6's math.h has no float overload of `fabs`; `fmodf` likewise). `fabsf` is itself an inline wrapper in VC6 C++
  (`(float)fabs((double)x)`), one level more: when retail stores an integer before the `fabs`, write `(float)fabs( x )`
  (BinaryVoxelizer::BuildBSPNode, FindOppositePlane). Didn't help in: BinaryVoxelizer::VoxelBspNode::Clip, MetaNebula::CreateExterior (the
  pointer load moves first as in retail, but `fabs` is emitted), nor in eight other game units where the swap was
  tried.
- **A TGPoint3 copied into a NiPoint3 frame temporary before a `const NiPoint3 &` call** is an inline overload taking
  `const TGPoint3 &` that passes `(NiPoint3)point` on: TGPoint3 arguments pick it, NiPoint3 rvalues
  ( `-GetModelForward()`) bind the out-of-line method directly. A float argument copied to a local first is the
  overload's parameter. It closed NetworkAI::Update, the SWIG ShipClass SetImpulse/SetSpeed/
  SetTargetAngularVelocityDirect/TurnTowardLocation/TurnTowardDirection wrappers,
  TractorBeamProperty/PulseWeaponProperty::SetOrientation, AlignToVectors and _wrap_ProximityManager_GetNearObjects. A
  C++ caller that casts `(TGPoint3 *)&point` shows the real method takes `NiPoint3 *`: the TG-typed form is an inline
  overload for the scripts, copying (`NiPoint3 point = *p; F( &point );`: ShipClass::SetTargetAngularVelocityFraction,
  TurnTowardDifference) or not (SetClass::IsLocationEmptyTG over IsLocationEmpty; CameraObjectClass::LookToward, whose
  float argument goes through the FPU as an inline's parameter does). Check every in-tree caller that passes a TGPoint3
  before adding one: a caller binding a `*location` TGPoint3 to the NiPoint3 method directly needs the pointer method
  under its own name (SetClass::IsLocationEmptyTG against ProximityManager::GetNearObjects's overload). Not a by-value
  inline: see the by-value entry below.

### Spelling that changes the inline and call set: helpers

- **An `||` chain in a function 25 to 100 own tuples short can be an else-if chain that sets a flag** tested once below: about 15
  tuples a test, no inline site and no code (OBBLeaf::FindSphereIntersections). `bool x = a || b || c;` gives the plain chain's
  bytes, an own cost under 500 doesn't move the budget (its floor is 1000), and only the budget shows the flag.
- **An engine accessor can be the inline sites that invented setters stood in for:** the key copy functions through
  `NiRotKey::GetCopyFunction( type )` (NiFloatKey's is in AnimOnly.exe, 0x47E030) in place of the array, and four invented setters went at the same call set
  (TGAnimationEntry::AddNode). Look for the class's own accessor before inventing a wrapper.
- **An existing helper that is exact only with parentheses round its call is not a helper site:** the written-out body stays.
  `NiUnitRandom()` replaces `rand() * ( 1.0f / RAND_MAX )` byte for byte at most draws; in TorpedoController::UpdateFlares it
  needs `( NiUnitRandom() )`, where the product's own parentheses are ordinary. Several swaps neutral one by one can move the
  bytes together (TractorBeamShape::OnPreDisplay's five getters): measure the set.
- **Naming an argument's source before a call moves its accessor behind the call's other inlines** in the site order, and a by-value result
  passed straight to a `const &` parameter leaves its frame slot to later temporaries (TractorBeamProjector::Fire).
- **A `bool` accessor that answers the callers' test frees the register candidate** a returned pointer takes even where the code
  folds it into `cmp [mem], reg`. SetClass::Serialize is exact with one, and also without: the type test's result named does the same
  (locals.md, "A call's result named in a local"), which adds no helper.

- **Game code that copies a NetImmerse algorithm takes the matched engine copy's text whole:** its math wrappers,
  compound assignments, fetch locals and last lines, which often pay only together. TGMatrix3::QLAlgorithm closed on
  NiMatrix3::QLAlgorithm's NiSqrt plus `cs *= ( sn = 1.0f / tmp1 )` (each alone 97.2 / 99.1); OBBLeaf::OBBLeaf on
  NiOBBLeaf::NiOBBLeaf's index-local vertex fetch and `center += ...` line plus NiOBBNode's `int triangle =
  indices[i]` (the fetch alone 84.0). Both MATCH, the twin named in the header comment. `tools/similar.py` finds the
  pairs; a scan of every open game function (2026-12-08) found no other engine copy outside the OBB family.
- **The NiMath wrappers lower own cost:** NiSqrt, NiAbs, NiCos and the like compile as their CRT call and add one free
  top-level site each, so they help where a site is needed after a point (UpdateAcceleration), not where own cost
  must rise (IsTriangleInside, TargetCameraMode::GetIdealPosition: -2 each).
- **`NiSqrt( v.SqrLength() )` is one top-level inline site more than `sqrt( v.SqrLength() )`,** placed after the
  earlier sites: enough to push an earlier nested constructor out of line (ShipClass::UpdateAcceleration's two
  limits, 87.3 -> 94.9 with the angular difference's NiPoint3 out as retail; MATCH since).
- **`NiUnitRandom() * k` for an open-coded `rand() * ( k / RAND_MAX )`** is Gamebryo's NiMath.inl helper and one inline site
  a call (CloakingSubsystem::SetFadeAlpha).
- **`new X` costs the caller own tuples that the class's own `X::Create()` doesn't** (about 20 a site, from the
  constructor's EH cleanup). The sign is retail's missing EH states around each allocation and a frame the size of
  retail's: ShipClass::SetupProperty's subsystems from their Create helpers (frame 0xD8 as retail; *(open)*).
  The game's own code never calls the Create family of TGParagraph, STToggle and TGIcon, so there the difference is a clue only.
- **A helper's cost decides out-of-line copies two levels away; check where a header inline's copy comes from
  before trusting its MATCH.** An `unsigned char mask` local costs 5 more units in DamageBitArray::IsSet and 7 in
  MarkGroupCell (0x4C4C70), and through the budget that flips which sibling sites MetaVolumePolygonizer::FloodRun expands:
  with both, its call set is retail's, DamageVoxelGrid::Intersect is exact, and Clear 0x4C4BE0 loses the copy that a
  wrong schedule elsewhere had been emitting (retail emits it from the two Polygonize functions).

- **A repeated expression or test is an inline helper the original called.** Retail's bare `fistp` sequence is an
  inline float-to-int helper; the saved-ID lookups are `TGObject::GetSavedID`/ `GetSavedObject`,
  `TGEvent::GetSavedEvent`; group walks go through `TGSound::IsInGroup`; the pixel rounding is `RoundToPixels`. Two
  script float calls sharing one frame slot are one `static inline` helper with an early `return defaultValue`
  (GetTacticalFloat in ReticleWindow and MultiplayerWindow). TopWindow::ResolutionChangeHandler's two copies of the
  resolution menu's mode test, as a file `static inline` helper, left the renderer temporary's DecRefCount out of line
  as retail does (the same test in GraphicsMenu::GetResolutionMenu doesn't move with it). A repeated out-parameter call
  with its own locals is one too: retail's frame fits only with the five stats locals inside the helper
  (SetClass::Render, 20 bytes over with function-scope locals). A helper wrapping a repeated pair of counter
  updates is an inline site that moves the budget ( `AddBytesSent`, TGNetwork::SendMessages).
- **/Ob2 marks only bodies under 175 IL tuples as automatic inline candidates.** A `.cpp` function (not declared
  `inline`) that retail calls out of line at every site with budget to spare has source of 175 tuples or more;
  `callset.py fn <addr>` finds them (retail calls, ours expands) and `c2trace --cost` gives the callee's cost.
  It is a diagnostic, not a spelling: padding a body to cross the limit (helpers written out by hand where the class
  calls them, `else { return 0; }` arms added only for tuples) is a fakematch. The SDK debug copy
  (`tools/sdkdebug.py`) is where the longer spelling comes from: D3DTexturePipeline's ValidateMultipassMode through
  D3DRenderState's blend-mode getters, and ConfigureStage2's and ConfigureStage0's stage operations, as AnimOnly writes
  them, cost over 175 and stay calls as retail's (all three, their caller SetupRenderingPass and
  D3DTexturePipeline::ValidateMultitexturing, whose frame closed with the rest of the debug copy's statements: MATCH).
- **A Gamebryo inline written out by hand is a budget wall:** a four-arm `fabs(x) < fabs(y)` UnitCross ladder was
  `direction.Perpendicular()`, and per-entry matrix stores `m[r][0..2] = p.x/y/z` were `SetRow( r, p )`; restoring
  the calls changed the call set and the nested shares (EmitterController::SetEmitPositionAndDirection matched).
  A function whose code equals two existing functions inlined calls them: NiAVObject::CullShow is its two culling
  halves, CullAgainstPlanes and ResetPlanes, defined above it and expanded by /Ob2 (MATCH once the halves read their
  locals as the SDK debug copies do).
- **A SWIG wrapper that loads the object into a callee-saved register before evaluating an argument call** wraps an
  inline member taking the object as `this`, not the expression written out in the wrapper
  (_wrap_ScriptObject_LoadDatabaseSound: exact with an inline `LoadDatabaseSound`, which needs TGLocalizationDatabase
  complete in ScriptObject.h; _wrap_Game_LoadDatabaseSoundInGroup the same). A store in a wrapper's inline copy that
  the header inline lacks belongs to the inline's body (SetManager::DeleteAllSets also clears `renderedSet`).
- **An `a || b` test that only matches as `bool t = a; if ( !t ) t = b; if ( t )`** is an inline `bool` helper
  returning the `||`: VC6 materialises the helper's result, which keeps retail's separate returns, and the x87 order
  of the rest of the function follows. SWIG's `Class_IsX` names list such helpers ( `TGRect::IsEmpty`, whose wrapper
  inlines `width == 0 || height == 0`, closed TGRect::GetContainment). A single-flag helper (
  `int IsEnabled() { return flags & TGUIO_ENABLED; }`) compiles exactly like the open-coded test: write it for the
  name, not for the bytes.
- **Written out flat, not through a helper.** Some repeated blocks only fit retail open-coded: a flood fill written as eight
  near-identical inline blocks can't come from a helper per row (a header helper stops expanding after about three
  rows and `__forceinline` isn't honoured; MetaVolumePolygonizer::FloodGroup *(open)*); loop or clip blocks retail expands fully
  were written out flat, where inline helpers push their nested NiPoint3 operators out of line (BinaryVoxelizer::Build);
  destructors that repeat a free loop instead of calling it (calling the helper left an EH frame and an out-of-line
  destructor; DamageMesh), with explicit stores and unrolled `delete a[i]; a[i] = NULL;` where Reset() or a loop
  didn't match. Check such a spelling against the reader test before it counts.
- **An invented helper over 40 tuples is charged at every site.** A one-line helper costing 41 or more is no longer
  free: each of its sites spends its cost from the top-level budget, and its own nested call gets only a share.
  VoxelBsp::ClipedPoly's invented `Add( v ) { vertices[count++] = v; }` (42) left the last of ClipPosNeg's twelve `operator=`
  8 short and pushed ClipNeg's point operators out of line; the store written out at each site (no helper) gave
  retail's call set (NiBinaryVoxelData::VoxelPackedBsp::ClipPosNeg and ClipNeg). When `c2trace` shows a repeated helper of cost 41-60
  whose nested call retail expands, try the body written out before any budget arithmetic.
- **A braced body is a scope: two IL tuples of own cost, no code.** `{ }` around a single statement adds a
  scope/end-scope pair to the front end's count, so it moves the budget (2 x own) and, in a header inline, the
  callee's cost, without changing the code. When `c2trace --whatif own=-N` (or a callee `N` over its share) is the
  whole gap, count the single-statement bodies: BridgeObjectClass::Update needed 16 fewer own tuples, its eight
  braced single-statement bodies (MATCH); SwitchToMovieMode's nine gave its DecRefCount out of line (MATCH);
  NetFileNameList's destructor loop without braces costs 94, not 96, the share ReceiveScriptChecksums gives it
  (MATCH); TGTraceOptions::ReadOptions took braceless arms (lineage.md has 1.2.2's braceless ifs). A braced if/else
  costs 4 more than the braceless form. One pair alone changes nothing visible: test the whole set at once.
  Measured beside it: an NDEBUG `assert` costs 2, a cast 1; `T(0)` against `0`, pre- against post-increment,
  operand order, `this->`, `--x` against `x -= 1` cost 0. A budget that needs an odd delta of one tuple points at a
  conversion in the original text, not a brace or an assert (NiTArray's SetSize/SetAt, the Bezier hash's Get sites:
  both open, no evidence-backed spelling yet).
  Sweep: count the function's single-statement bodies (n), run `--whatif own=-2n`, and keep the edit only when the
  verdicts that flip are the ones `callset.py fn` says retail wants. Unbracing every one closed
  CharacterClass::~CharacterClass (nine, the overlay release's DecRefCount) and NiTriIntersect::Find (Gamebryo 1.2.2
  writes `if ( !FindN() ) return false;` there), and gave retail's call set to BridgeObjectClass::CollectTextures and
  DoCrewReactions, BinaryVoxelizer::VoxelBspNode::Clip, NiBezierRectangle::IsSideSegmentSplit, NiParticleSystemController::UpdateParticles
  and FlareController::CreateTarget. Unbrace all of a function's single-statement bodies, not a
  chosen few: which pairs go is not evidence, only their count is. Plain pointer tests are worth the same two tuples each
  (docs/c2-backend.md): with them and a plain `for`, CollectTextures needed no guarded do-while. A loop form nobody would write is a
  sign the function's cost is off, so try the ordinary spellings of the whole function before keeping it. A function-local static's decorated name numbers
  its scope (`?BH@`), so the braces before it are fixed by the DATA annotation (MetaSurfacePolygonizer::SubdivideTri
  keeps them).
- **A member reached through a nested struct costs two IL tuples more per use than a member array:**
  `*triangle1.vertex[0]` (a `Triangle` struct member) is `this constant member constant member`, `*q[0]` (a
  `NiPoint3 *q[3]` member) `this constant member`, with the same code. When the own-cost gap is twice the number of
  uses of one nested member, check the class layout against the lineage and the decorated names: NiTriIntersect's
  `Triangle` members as Gamebryo 1.1.2's `m_apkP[3]`/`m_apkQ[3]` (DamageTool's constructor takes `NiPoint3 **`,
  copied with 1.2.2's `memcpy`) closed PEdgeQFaceIntersect, PFaceQEdgeIntersect and PFaceQFaceIntersect (14
  tuples less own cost against a need of 12-16) and, with 1.2.2's trailing `else { assert( 0 ); }`, LocateIntersection (MATCH);
  the constructor and the callers in OBBNode and NiTriBasedGeom stayed exact.
- **Statics retail reads at absolute addresses and never indexes can be separate variables, not an array:** a constant element
  access costs its caller more tuples than a plain static, with the same code (VisibleDamageBuilder.h's three feature meshes, 0x983BC4
  to 0x983BCC, which DamageTool names ms_pBaseFeatures, ms_pDamageFeatures and ms_pHoleFeatures). *Evidence required:* the names; the budget alone
  doesn't tell the two apart.
- **A header constructor's body decides its callers' budgets: one constructor with a default argument, not two.**
  `DamageBitArray() { count = 0; bits = NULL; }` costs 34 (free); the count constructor called with a default `0`
  costs 88 and folds to the same two stores. MetaVolumePolygonizer's constructor, whose two arrays sit before the grid
  list, needed exactly that spend to call the list constructor out of line as retail (MATCH). Where retail
  spent 150-200 units more before a site, look at the header constructors of the members built before it.
- **A NULL test only on a find loop's found path**, the exhausted loop jumping straight to the "make one" code, is an
  inline find helper returning the element or NULL ( `TriCollection::Find`); a find-or-make helper with `new` inside
  is not expanded.
- **A cheap inline called out of line where the budget left is far above its cost sits inside a helper.** A site
  called straight from the function fails only when its cost exceeds the budget left; inside a helper it gets the
  helper's share (`budget left / sites left` at the helper's site); one callee out of line early and expanded later is
  the wrapper case below. Read the helper's boundary from the share retail needs (what must fit before the first
  failure, what must fail after it): MetaSurfacePolygonizer::ProcessDamageTri's edge cut needs a share of 273-317 and its corner
  SetAt fails at 157 against a cost of 192 (the invented CutEdge and EdgeMap::AddEdge gave ProcessTri and
  ProcessDamageTri retail's call set). The boundary comes from arithmetic, not
  evidence: such a helper is marked `(invented)`, and a match it closes is MATCH-PENDING.
- **Out-of-line operator calls at the top of a small function can come from an inline helper, not the budget:**
  DamageVoxelGrid::GetBox (`origin + NiPoint3( ... )`) moved MetaSurfacePolygonizer::CopyPiecesInGrid, which then
  closed on its bound read through a shape local (locals.md, "A reference local to a member struct").
- **A helper returning NiPoint3 by value stops expanding where the same helper writing through an out-parameter
  expands** (MetaVolumePolygonizer::Polygonize).
- **A cheaper callee out of line while a dearer one after it expands can't come from one falling budget:** once a
  site fails, every later dearer site at the same level fails too, so retail visits the sites in another order, or
  the cheaper one sits at another level (next entry). Count calls per callee, not their layout, before believing it: a
  run of identical blocks ends in one shared call (cross-jumping), so a `Get` with no `Add` after it in the layout is a
  tail jump, not an expanded `Add`, and the object's call count can be one below the out-of-line site count.
  NiBezierTriangle::Refine's tail reads `Get Add x5, Get, jmp, Get Add x3` on both sides: retail only has its
  site [65] Get out of line as well, which one falling budget gives at own cost -15..-50 (`--whatif own=-43` gives
  exactly retail's call set). It and NiBezierRectangle::Refine (own -191..-227 for 198 uses)
  fit about one tuple less per vertex-cache use than the owner's member form; NiBezierCylinder::RefineStrip does not
  (own -45 already flips an Add); AnimOnly's plain static pointer is two less and overshoots
  (`hdr-bezier-cache`). IL probes (`c2trace --cost` on a scratch file): a static member, `this->` on it, and a const,
  volatile or array pointer cost what the plain global does, a base-class call through a derived pointer what the
  member form does; only a global reference to the pointer sits between (+1, no evidence for it).
- **A site retail calls out of line where a top-level share would expand it sits one inline level lower,** in a
  wrapper where it fails on the nested share. A cost-47 `NiPoint3( x, y, z )` called at depth 1 while later sites of
  cost 57 or more expand is a lineage float overload (`NiBound::SetCenter( x, y, z )`: TGUIBatch::TGUIBatch MATCH;
  `NiAVObject::SetTranslate( x, y, z )`) or another by-value wrapper. A unit where retail seems to expand less
  everywhere is the same per-function budget, not flags or a depth pragma: in PhaserGraphic no /Ob, /O or
  `inline_depth`/`auto_inline` setting reproduces retail's call set, and `c2trace` shows every site retail calls there
  costs over 40 and fails on its nested share (retail's shares ran 40-49 where ours ran 59); matched functions expand
  the same callees at depth 3-4. When ours expands nested sites retail calls, look for sites retail has and ours
  lacks: point and colour temporaries spelled as constructors, locals, wrapper overloads; each extra site lowers every
  earlier share. The PhaserGlow::PhaserGlow and TractorBeamGlow::TractorBeamGlow outer corners looked like this
  case and were not: the corners are the unit square scaled, `NiPoint3( 1.0f, 1.0f, 0.0f ) * 0.75f`, whose
  operator* supplies the sites. A `TGPoint3( x, y, z ) : NiPoint3( x, y, z )`
  wrapper fits by the shares but loses TGPoint3::UnitCross 0x581E60 in its cross's construction (y kept on the x87
  stack): don't add it. NiPoint3::operator= out of line at a top-level site with a budget near
  1000 is the same case ("NiPoint3::operator= called out of line" below).
- **Leading calls of one helper out of line and the trailing ones expanded is a free inline wrapper around it** (the
  budget only falls, so two top-level sites of one callee can't do it): the wrapper (cost 40 or less) is a top-level
  site, and its nested call gets `budget left / sites left`, which grows as the sites run out, so only the last few
  fit. The camera mode constructors set their attributes through
  `CameraMode::SetAttrFloat` and `SetAttrPoint`, virtual setters defined in the class (each with its out-of-line
  copy, 0x41E9F0 and 0x41EA80, emitted next to each other as COMDATs) and called directly in a constructor: five
  constructors matched at once and ChaseCameraMode's came out exact, where spelling `floatAttrs.SetAt( ... )` expanded the first sites instead. The
  same holds for `GetAttrFloat` in CameraMode::GetLaggedPosition. A wrapper's pointer argument passed as
  `&TGPoint3( ... )` (VC6 takes a temporary's address) expands the TGPoint3 conversion that a by-value
  `pointAttrs.SetAt( attr, TGPoint3( ... ) )` keeps out of line (LockedPositionMode, PlaceByDirectionMode).
- **An inline returning a UDT with a destructor is never expanded under /GX, but its cost is charged.** A TGPoint3
  returned by value goes through `___$ReturnUdt`, and c2trace prints "expansion undone (late check)" after the cost
  has been charged to the budget like an expanded site's. Where retail copies the point inline into a 12-byte
  temporary, the original passed the NiPoint3 member to a `const TGPoint3 &` parameter, and the conversion built the
  temporary: `warpEvent->SetExitPoint( exitPoint )` with `SetExitPoint( const TGPoint3 & )` (WarpSequence::Play:
  MATCH), where `SetExitPoint( GetExitPoint() )` is late-rejected. The charge is a budget lever of its own: a header
  inline such as GetPositionTG spends it at each call (ShipSubsystem::GetWorldLocation, below), and so did
  TGPoint3::UnitCross with its own body, 224 a call, until it only forwarded to NiPoint3's (66).
- **A class's own accessor read at each use adds the sites a share needs:** `device->GetName()` (Ni3DDeviceDesc's,
  AnimOnly 0x513C20) at both uses in SetClass::CanGlowBeEnabled put the first renderer release's DecRefCount out of
  line (914/15 < 68) and the name load in retail's place (MATCH with one shared `return false` after positive
  nesting).
- **A base call is written as the base call once the base member is inline:** `CameraMode::SetAttrPoint( attr,
  point )` matches ChaseCameraMode::SetAttrPoint, CameraMode's being defined in the class.
- **Default-constructed locals declared before a run of charged sites lower the run's divisor:** NiQuaternion
  `from` and `to` declared before IdealControlledCameraMode::PlaceWithLimitedUpTurn's two UnitCross calls (their free
  constructors become earlier sites) give the first UnitCross a share of 118 and retail's expanded Length.
- **A class's own virtual called through the vtable inside its constructor** ( `call [eax+0x100]` on `this`) means an
  inline helper made the call; VC6 calls it directly otherwise (NamedReticleWindow's `PrependChild`, MapWindow's
  `AddChild`).
- **`NiTList::Remove( element )` rather than FindPos then RemovePos** gives retail's inline FindPos with an
  out-of-line RemovePos (ShipClass::DamageSubsystemsNear); it is also what makes the out-of-line RemovePos copy appear
  (TGEvent::RemoveObjectReference, NiTList<TGEvent*>::RemovePos, NiTList<int>::RemovePos for
  ProximityAxis::AddExtent).

- **Game code open-codes the TGModelUtils transforms:** `node->GetWorldRotate() * ( p * node->GetWorldScale() ) +
  node->GetWorldTranslate()` and its inverse/vector forms are `TGModelUtils::LocalToWorldPoint`/`WorldToLocalPoint`/
  `LocalToWorldVector`/`WorldToLocalVector`. Signature in retail: the out-of-line triple `operator*( float )`
  0x41CBD0, `NiMatrix3 * NiPoint3` 0x813A40, `operator+` 0x426C30 (inverse: `operator-` 0x4695F0, then 0x41CBD0). The
  helper adds an inline level, so budget walls move (PhaserBank::Fire, PulseWeapon::Fire, LockedPositionMode::Update
  and CollisionEvent::WriteToNetStream matched; ReticleWindow::PlaceOnObject, AsteroidField::IsShipNearSlot,
  TractorBeamProjector::Fire and TractorBeamSystem::GetDockingPoint). Pass the node as `object->GetNode()` at each call: a cached local missed
  DamageCollisionTest::TestTriangles's match.
- **A transform whose sum constructor sits one level deeper than LocalToWorldPoint's is a budget, not always a helper.**
  `point * scale` (constructor expanded), `rotate * that` (0x813A40), `translate + rotated` (constructor called) needs
  LocalToWorldPoint's share in [201, 223). ShipSubsystem::GetWorldLocation gets it from GetPositionTG as a header
  inline, whose late-rejected UDT return is still charged (above), here 56 at each of two calls (871 / 4 = 217):
  MATCH.
  ShipClass::RecordDamageCells (both constructors called, the damage point read in place) needs [129, 176): three or four
  more sites after the transform, which no evidenced accessor gives yet; the Nebula/MetaNebula texture loops' {scale,
  NiMatrix3, NiPoint3} transform stays an identity-TODO *(open)*. The glow constructors' outer corners are a level
  case: see "A site retail calls out of line where a top-level share would expand it" above.
- **A by-value result reaches the return slot the way the source spells it: VC6 has no NRVO.** A named local
  returned is copied into the slot (a NiPoint3 local through the FPU, fld/fstp; a TGPoint3 by its copy constructor,
  0x581F20, a site that moves every earlier share); `operator=` into a local followed by a copy into the slot is
  `first = second * first; return first;`, with no third local (GetTurnBetweenFrames: MATCH). Retail building an
  out-of-line operator's result in a frame temporary and copying it into the slot with integer moves (`mov edx,
  [eax]; mov [ecx], edx` ... `mov eax, ecx`) is the result converted explicitly, `return NiPoint3(
  node->GetWorldRotate() * g_kModelForward );`; the bare `return expr;` constructs in place, and a `?:` shares the copy
  with the other arm (BaseObjectClass::GetWorldForward, GetWorldUp, GetWorldRight: MATCH). The same holds for a
  TGPoint3 result, `return TGPoint3( GetParentShip()->GetWorldRotation() * TGPoint3( direction ) );`, with
  `sinf`/`cosf` (each a free inline site, which `(float)sin` is not), each sum written as one expression and the
  class's `GetParentShip()` adding the last site a share needed (PulseWeapon::CalculateRoughDirection and
  PhaserBank::CalculateRoughDirection: MATCH; TractorBeamProjector::CalculateRoughDirection returns
  `TGPoint3( ... * direction )` and names its cross product `NiPoint3 right`: MATCH). A named result is still right where retail's copy keeps part of the point on the FPU
  (TractorBeamProjector::GetBeamOrigin).
- **The helper often closes the gap outright where the open-coded form caches the node** (GetDockingPoint,
  DamageableObject::AddDamageVolume, ShipClass::ApplyWeaponHit and ApplyCollisionDamage matched). `( 1/s2 ) * ( ( R1 * ( p *
  s1 ) + T1 - T2 ) * R2 )` is `TGModelUtils::LocalToLocalPoint( from, to, p )`: a repeated `Outer( a, Inner( b, p ) )`
  whose inner body retail calls out of line is that composite (its nested WorldToLocalPoint fails the budget and is
  called: OBBNode::BoxIntersectsBox's call set, OBBLeaf::FindRoughOBBIntersections' corners;
  0x4358F0 and 0x435960 are LocalToWorldPoint's and WorldToLocalPoint's out-of-line copies kept from ObjectClass,
  annotated `@game/ObjectClass`; ObjectClass::GetLocalRandomPointAndNormalOnModel goes through LocalToLocalPoint and
  LocalToLocalUnitVector). When retail copies a point before
  transforming it, keep the copy and transform in place (`point = LocalToWorldPoint( node, point );`). The helper is
  not universal: where retail builds the point through the constructor 0x414540 plus 0x813A40 with no 0x41CBD0/0x426C30,
  the open-coded form is right (ExplosionPlumeController::UpdateEmitPosition, MetaSurfacePolygonizer::AddVolume): read
  retail's call set first. `array[i]->` read at each use, not through a cached element, gives retail's reloads through
  a pointer register (AsteroidTile::IsAsteroidPlaceFree).
- **An out-of-line NiPoint3 constructor (0x414540) at a sum, difference or scale means an operator was written
  there** (its nested constructor goes out of line when the budget runs out). 0x4234A0 is the friend
  `operator*( float, const NiPoint3 & )`: `0.5f * ( a + b )`. Dot products are `NiPoint3::operator*( const NiPoint3 & )`,
  and operand order matters (`forward * offset` came closer than `offset * forward`; PulseWeapon::IsInArc is MATCH with it).
  `torque.x = added.x + torque.x` code is `operator+=` (Force::operator-=).

- **A copy retail makes of a `TGPoint3` return before a call taking `const NiPoint3 &`** can be the class's inline
  TGPoint3 overload casting `(NiPoint3)`: pass the temporary straight to the call
  (`SetImpulse( 0.0f, TGPoint3::GetModelForward(), 0 )`, ShipClass::StopInSystemWarp).

- **`rand() * ( 2.0f / RAND_MAX ) - 1.0f` is NiSymmetricRandom (NiMath.inl):** it gives retail's y, x, z argument
  order in a constructor (TGFuzzyClusterInnerController::Update, MetaNebula::AddSphere), and VC6 then reads a
  `static const float` factor from memory as retail does (Nebula::CreateOverlay). It is an inline level, so it can cost
  budget elsewhere (ExplosionPlumeController::UpdateEmitPosition stays open-coded).
- **`position += x; return position;` rather than `return position + x;`** expands retail's sum into the return and
  moves `operator*=` out of line (ZoomTargetMode::GetIdealPosition: its call set agreed before the body took retail's
  branch structure, which then expanded `operator*=` again; the pointer tests written as truth tests closed it, "A
  test's spelling is inline cost").

- **Two-component maths on NiPoint2 is its operators even where retail shows copy-constructor calls:** `a = b - c`
  gives copy(*this), fsub x/y, copy(return): two NiPoint2 copy calls (0x46C2A0) per result, VC6 having no named return
  value optimisation. `x -= pt.x` (fld x; fsub pt.x) is `operator-=`, `fld pt.x; fadd x` is `operator+=`
  (TGIconPoly::SetClipRect, exact with NiPoint2.h's Gamebryo `operator-=`).
- **Constructor arguments evaluated before the allocation are an inline static factory's parameters:** a plain
  `new T( a, f() )` allocates first and evaluates the arguments after; where retail calls `f()` before `operator new`,
  the object is made through the class's evidenced inline `Create`: `TGSoundAction::Create( name, flags, "bridge",
  CharacterClass::GetVolumeForLineType( priority ) )` (CharacterAction::Play).
- **A string temporary destroyed right after the call that takes it, before its scope's other locals, belongs to an
  inline overload:** `speaker->AppendString( ": ", true )`, the `char *` overload building the TGString as its own
  local, not `TGString separator( ": " ); AppendString( &separator, true )`, whose destructor waits for the scope's
  end (CharacterAction::Play).
- **A sum retail computes before an inline body's first statement was an argument, added at the call site:**
  `player->AddBytesSent( size, size + GetIPPacketHeaderSize() )` with the body adding `bytesWithHeaders`, not the
  body adding `bytes + headerSize`. Where two independent adds tie in the scheduler their source order decides
  (`c2trace --sched`), and no order inside the body puts the sum first (TGNetwork::SendMessages,
  TGNetwork::ReceiveMessages).
- **A callee's nested copies called out of line while the next top-level call expands its own copy can't come from
  one inline level:** the expression went through one more level, where each nested call's share is smaller. A
  scaled colour is the lineage's `friend operator*( float, const NiColor & )`, `0.25f * NiColor( red, green, blue )`,
  which puts the member `operator*` one level down and both NiColor copies out of line
  (LightObjectClass::CreateNiPointLight). A group of calls with some out of line and some expanded in an order one
  level can't give (UnitCross, Dot, NiACos) points to a helper holding them; without evidence for it the helper is
  invented (LightObjectClass::CreateNiSpotLight).
- **A function short of budget may hide its code in a helper the reconstruction invented:** the budget grows with the
  function's own cost, so a search or a loop written out at each site, where retail has it, raises the budget and
  brings the later calls in. Removing the invented `TriCollection::Find` and searching the lists in place at both
  sites closed OBBLeaf::FindBoxIntersections and kept OBBNode::FindSphereIntersections exact
  (OBBLeaf::FindSphereIntersections).
- **`v * ( 1.0f / d )` and `v / d` on a NiPoint3 reach different operators**, and so different call sets: where
  retail calls the constructor out of line after a division, write the division
  (MetaSurfacePolygonizer::IsTriangleOutsideGrid, IsTrianglePartlyOutsideGrid). An absolute value
  is `NiAbs( ... )` where a sibling of the unit writes it so, not `(float)fabs( ... )`: the two cost differently
  (OBBLeaf::FindSphereIntersections).
- **A lineage constructor that delegates to its base adds one inline level to what the base copies:** Gamebryo's
  `NiLinColorKey( t, c ) : NiColorKey( t, c )` puts the colour's `operator=` one level down and out of line, where
  retail expands it, so retail's NiLinColorKey has the single-level body here, unlike the Pos and Rot keys
  (EffectController::AddColorKey: the bytes win over the lineage text).

- **One helper's inline cost can hold several large functions at once: read it as a number.** The three Bezier
  Refines (NiBezierTriangle, NiBezierRectangle, NiBezierCylinder::RefineStrip) all follow
  `NiBezierHash::Get`'s cost: 72 tuples here, and probes at 73 to 75 bring Triangle to one load-order swap and raise
  the other two, while 76 gives Rectangle retail's call counts and breaks the others; `NiTSimpleArray::Add`'s 81 is
  pinned by the three matched TessellateUniform. In NiMain, NiRawImageData, NiGeometryData and
  NiTextureEffect::GetViewerStrings needed `NiTArray::SetAtGrow` at 68 or less and the matched
  NiImage::GetViewerStrings at 68 or more: exactly 68, which the debug build's text gave ("NiTArray's SetAtGrow, SetSize and SetAt",
  below). The Bezier pair's spelling is not found (card groups
  `hdr-bezierhash-get-cost`, `hdr-nitsimplearray-realloc`): the debug copies' asserts cost tuples retail's release
  helpers don't have, and switching /YX off for the module moves nothing, so it is the helper's text, not the
  library's build. `c2trace --cost --worth N` lists the statements worth the missing units.

### Spelling that changes the inline and call set: where an inline is defined

- **Header inline for a function emitted beside other inline copies.** A function retail keeps as a COMDAT copy in
  several units (GetObjType, IsTypeOf, class-name getters, `??_G`) is an inline in the header, annotated with
  `@<unit>` naming the unit whose copy retail kept ( `tools/comdat.py <unit>` finds them). A header-inline constructor
  can be expanded in one unit and kept out of line in another (TGStringEvent, `@game/Game`, expanded in Episode). The
  out-of-line copy of an inline (SetModelABV 0x7DCD60, NiD3DPixelFormat 0x7CAF40) exists because one caller didn't
  inline it: keep the inline; the copy is annotated where a unit still emits it, or parked.
- **A function defined in the `.cpp` without `inline` is expanded inside its own unit under `/Ob2` and called out of
  line from the others,** and its out-of-line copy appears in that unit: a function written `inline` in a .cpp whose
  copy retail keeps is a plain definition (NiStream::InsertHashObject, RemoveAllObjects); small getters defined in the
  `.cpp` stay out of line in other units, as retail calls them (TriShapeParticles); a constructor game units call out
  of line whose retail copy lies inside its own class's unit was defined in the `.cpp`, not the header
  (NiTextureProperty, 0x809FE0; NiRawImageData's 3-argument constructor, expanded in MergeColorAndAlpha, where moving it to
  the header loses its out-of-line copy). Definition order inside the unit doesn't stop it: `/Ob2` expands functions
  defined later in the unit too, file-`static` and member alike (checked on a scratch unit), so an out-of-line copy in
  retail (the TGA reader's GetPixel24) is the inline budget, not definition order or linkage.
- **/Ob2 expands a non-inline function defined earlier in the unit at some call sites and not others** (GetRemoteCam
  in ViewScreenObject). Writing its body out by hand matches but fails the reader test: a function closed that way is
  MATCH-PENDING.
- **Game units inline only header bodies across classes:** a member defined in the .cpp (CameraMode::IsTypeOf) isn't
  expanded in a derived class's chain, so retail's inlined parent chain means a header inline whose out-of-line copy
  still fills the vtable slot.
- **By-value classes block expansion.** VC6 SP5 never expands a function taking a class with a user copy constructor
  by value, even `__forceinline` (only the Processor Pack c2 does). A header inline that returns a class by value
  ( `NiPointer`) stays out of line in a game unit under `/GX` (UtopiaApp::GetRenderer, TGIconManager::GetCamera), and
  so does an inline taking a `TGPoint3` (which has a destructor) by value. In AppWrap, an inline that returns or takes
  by value a class with a user-declared destructor (TGPoint3, TGRect, TGString, TGColorA, NiPointer) is called through
  an out-of-line COMDAT retail keeps from AppWrap (Cross, UnitCross, GetExitPoint, SetFillColor). An inline `new` of a
  class with a constructor under global `new` likewise (the AI `Create`s); pool-allocated (TGPOOL) Creates are
  expanded.
- **Event constructors inside a `new` stay out of line** even when declared inline (TGBoolEvent, TGIntEvent); their
  COMDAT copies verify, which is expected. The inline budget decides per function: the same `new` can be expanded in
  one function and called out of line in another of the same unit (TGIntEvent).
- **`inline` on template members doesn't matter:** VC6 /Ob2 treats NiTArray and NiTList template members the same
  either way, and `/Ob1` didn't move the template copies behind `Ni3DDeviceDesc::operator=` either.
- **A nested class's member in a class template is expanded only when defined inside the nested class.** Written out of
  class (`template <class T> inline NiTList<T>::Block::Block( unsigned int size )`), VC6 calls the constructor out of
  line from every AllocNode; the same body inside `class Block` expands as retail has it (NiTList<T>::Block,
  DamageTool.exe's nesting). A top-level template's out-of-class `inline` member is expanded either way.
- **Implicit conversions at call sites are own cost.** Passing an `NiPointer<T>` to a `const T *` parameter costs one
  tuple more per site than to a `T *` one, and passing a derived-class pointer to a base-class pointer parameter costs
  one too; each unit of own cost raises the budget by two. Under NiRawImageData::Halve's const parameter
  (DamageTool.exe's signature) CopyExtRawDataToDDSurface (0x7C5330) expanded a destructor retail calls, until its
  file-local CopyToSurface took the caller's own `const NiDDPixelDesc *` instead of `const NiPixelDesc *`.
- ** `#include <new>`** gives `operator delete` a `throw()` declaration: it removes a spurious EH state store at the
  end of destructors (NiFile, NiProvider_Info, TGFontManager).
- **A game unit that calls the CRT `_iswspace` (0x85C816) includes `<ctype.h>` before `<iostream>`/`<wchar.h>`:**
  otherwise wchar.h's C++ inline expands it to `iswctype` (TGParagraph).

## The inline budget

VC6 stops expanding inline functions after a per-function budget. The rules are read from the compiler itself and
written in `docs/c2-backend.md`; `tools/c2trace.py <addr>` prints them at work on one function (each site's cost,
the budget left and the verdict; `--cost` prices a spelling in IL tuples). In short: a callee's cost is its IL tuple
count; 40 or less is free and 128 or more never expands; the budget is max(1000, 2 x the function's own cost); sites
are visited depth first in source order; a nested level gets `budget left / sites not yet visited`, free sites
counted. The entries below are what was measured from outside before the tool existed: read them as examples.

- **Scalars that are an array in the debug copy raise the function's own cost.** When a function's /Od body equals its
  debug copy but for frame slots and retail spends more budget, look for a group of the debug copy's locals in
  contiguous ascending slots: an array, which the slot-masked compare hides. An array element costs about 2 more own
  tuples per use than a scalar local. NiBezierRectangle2 and NiBezierRectangle3::ExceedsFlatnessTolerance (AnimOnly
  0x4EE6BA, 0x4EFAF1: weights at -0x64/-0x60/-0x5C and -0x80/-0x7C/-0x78/-0x74) went exact with `float weight[3]` and
  `float weight[4]` per branch, as the matched NiBezierTriangle2's `weight[6]`; a per-site fit (+2 per
  `float * NiPoint3` site, checked with `c2trace --whatif`) found it.
- **`if ( c ) { return true; } return false;` costs 6 own tuples less than the if/else form**, and both compile alike
  at /Od: the same two functions needed it.
- **A `for` loop's increment is visited before its body; a `while` with the advance at the end of the body moves it
  after.** The body's nested sites then see one more site still to visit, a smaller share, and the budget left for
  the sites after the loop changes. `c2trace --whatif site=K,+1` predicts the flips before the edit
  (DamageableObject::ApplyCollision's farthest-pair walks: the `b - a` copy constructor out of line and the
  last AddPoint expanded, as retail).
- **A local declared and then assigned adds an `operator=` site to the budget even when the bytes show no copy:** a
  `NiPoint3 up; up = forward.UnitCross( ... ).UnitCross( forward );` still builds the result in place, but the assignment is a site
  that costs its share (SetClass::LookAtObject). A budget lever that leaves that statement's code unchanged.
- **An index stepped in a statement of its own costs more own tuples than one folded into an expression:**
  `flags[vertex] = true; vertex++;` per direction block raised NiBinaryVoxelData::CreateEdgeLines' own cost by 156
  and gave retail's operator= calls: a lever for an inline wall decided at the tail of the budget.

- **Before looking for a spelling worth N units, compile one probe that pays them:** nested empty braces, 2 tuples a pair, never kept as
  source. If a residue remains, `c2keys --variant` on the probe tells whether retail's text made more or fewer symbols than ours, so
  whether a longer or a shorter text is wanted (BinaryVoxelizer::VoxelBspNode::IsSegmentInside *(open)*: a second difference, the
  order of two dots, asks for a longer one).

### Reading inlinewant's line

- **Two callees whose counts contradict under every own cost can be a statement that builds a by-value temporary
  retail doesn't:** `a = b + a` written for `a += b` adds a constructor site. MetaSurfacePolygonizer::SubdivideTri's
  texture steps as `+=` gave retail's ten out-of-line NiPoint2 constructors and turned the contradiction into one own
  cost window (+24..+40).
- **Sibling functions that share inline callees are fitted together:** replaying the budget over each one's
  `c2trace` site list turns several "needs N more" verdicts into one shared quantity (a per-use own-cost delta or a
  callee's cost), and rules out the fixes that help only one. The three NiBezier Refines fitted +1 own tuple
  per vertexCache use, or NiBezierHash::Get at 69.

`python tools/inlinewant.py <addr>` turns an inline wall into the change of numbers that gives retail's verdicts at
every site at once (`docs/toolchain.md`, "inlinewant"). Read its `need:` line, which the cards record as
`inlinewant: <need>`, by its form:

- **`callee X must cost a..b (ours c)`**: one shared inline's cost decides every differing verdict. When several
  functions need the same callee in overlapping windows, one header body is the lead for all of them, and their
  cards share a `hdr-<slug>` group. Check X's body against its evidence (retail's out-of-line copy is its body,
  `tools/twins.py --who`; the lineage text, the SDK debug copy) before touching it, and measure the whole tree
  (`tools/callcost.py callee X`, then a `build -s`): a header is never tuned to hold one caller. A window that only
  says "at most 40" makes the callee free, which a body of that size can't be.
- **`own cost +a..+b tuples`** (or `needs N more units spent before site [k]`): a spelling question in the function's
  own body. Above 500 own cost a tuple is two budget units. `c2trace --cost --worth N` lists the statements worth the
  difference; the spelling still needs its own evidence (an accessor, a truth test, the lineage text).
- **`N more top-level sites after [k]`** / **`N fewer free top-level sites before [k]`**: the divisor of the shares
  before k is off by N: an accessor, a destructor or a helper call retail had at that level, or one ours has too many
  ("A class's own accessor or setter at every use adds one site per use", below).
- **`share of [p] X must be a..b`**: the nested budget of one expanded site: sites or charges inside the level above
  [p], or the callee X's own sites.
- **`no single quantity; a pair: ...`**: two things differ at once; the nearest point and the sampled region are
  printed. Often one half is a header and one the body: read the half with evidence first.
- **`no single quantity or pair: X ... and Y ... contradict`**: the two callees' verdicts can't come from one budget;
  a site order, a missing level or the structure differs (the "in/out pattern constrains its site order" rule in
  `docs/c2-backend.md`). **`no budget change gives retail's count of X`**: X's verdict isn't a budget verdict at all
  (a free callee retail calls: depth or another inline level, a site retail lacks): it is not an inline wall yet.
- **`replay doesn't reproduce our verdicts`**: the documented rule is incomplete for this function; the trace and the
  site printed are a case for `docs/c2-backend.md`.
- **`the out-of-line calls agree with retail's`**: the call sets agree; the wall is elsewhere (the position of an
  expanded copy, registers).

### A callee out at an earlier site and in at a later one sat inside an inline level

The top-level budget only falls as sites are visited, so a callee rejected at a top-level site can't be expanded at
a later top-level site of the same function. When retail calls a callee out of line at an earlier site and expands
it at a later one, the earlier call sat one inline level down (a helper or accessor that wrapped it), whatever the
costs are. This shows that an inline level existed, not its name, its extent or whether the later site used it too:
it places a wrapper, and the wrapper's name still needs its own evidence. Cases: MetaSurfacePolygonizer::
ProcessDamageTri and ProcessDamageAndHoleTri (the corners' `NiTMap::SetAt` out, the cut's in; DamageTool shows the
same), the `SetAt<VertexInfo>`/`SetAt<TriIndex>` pair in MetaVolumePolygonizer::Polygonize 0x4BFE80.

The later callee needn't be the same one: a call to a callee that fits at the top level, followed by the expansion of an inline that
costs at least as much, proves the level too (NiFrameRate::SetupProperties: 47 called at 0x7BBDA6, 93 and 138 expanded after;
PhaserProperty::Copy: 57 called, 76 expanded; LightObjectClass::CreateNiDirectionalLight: 54 called, 60 expanded). It proves nothing for
the last site of a function, for a call that is nested already, or for a callee of cost 40 or less.

Retail's verdicts are aligned to our sites by its call order when our own calls follow the trace's IL order, else by
counts; "either" in the long form marks a site the alignment can't decide (equal calls in a run), and the search then
tests the sequence, not those sites one by one.

The cards carry the line with a group: `hdr-<callee>-cheaper` / `-dearer` for functions whose best single window is
the same callee's cost on the same side of ours and overlapping another's; `inlinewant-own`, `-sites`, `-share`,
`-callee` (a callee window no other function shares), `-pair`, `-contradict`, `-unreachable` and `-agree` for the
other forms. What the groups show:

- **The shared NiPoint3 inlines and DecRefCount are asked both ways.** NiPoint3( x, y, z ), `operator=`, `Length`,
  `Unitize` and DecRefCount each have a `-cheaper` and a `-dearer` group, and their bodies are the lineage's (and
  DecRefCount's the debug copy's, "The shared NetImmerse inlines" below), so no body serves both; each function's
  window is a measure of its own budget, read as its own-cost or sites alternative.
- **NiTArray's SetAtGrow, SetSize and SetAt fit their callers only together** (`hdr-nitarray-setatgrow`): SetAtGrow returns
  `int` (DamageTool.exe's symbol; its conversion is one tuple), SetSize and SetAt carry the debug build's asserts, and the
  one-statement bodies have no braces. Each change alone lost matches; together three GetViewerStrings match and nothing
  is lost. An unbraced one-statement `if` looks like NetImmerse 3.1's own style where Gamebryo braces it.
- **NiTList's asserts and unbraced tests go together too** (`hdr-nitlist-asserts`): RemoveHead's and RemovePos's debug-build
  asserts cost two units a site and the unbraced tests give them back; either alone loses matches, both give
  TGIconManager::DeleteIconGroup with its source unchanged. NiPoint3.h, NiColor.h and NiPointer.h have no statement left that
  differs from AnimOnly.exe's copies: their callers want the same costs moved both ways, so look in the callers.
- **A `-contradict` or `-unreachable` function is not an inline wall yet:** a free callee retail calls (another inline
  level, a depth limit), or two callees no budget orders the same way: the site order or the structure differs first.

- **A class's own accessor or setter at every use adds one site per use:** only the COUNT of sites after a nested site
  moves its share, not their cost, and free sites count in the divisor too, so removing them changes nested shares
  (keep the site count when trimming cost): an accessor written at both uses instead of read into a local adds one
  site and shrinks every earlier share (`unknown0C.GetAt( index )` in both compares,
  NiKeyframeManager::Sequence::RemoveControllers: MATCH). When `c2trace` shows one or two sites missing after a nested
  site, look first for an evidenced accessor beside a raw member access: `GetContainingSet()` in its test and its call
  (SpaceCamera::CreateSpaceDust), `IsStaticOn()` (ViewScreenNode::SetOffTexture), Gamebryo's `SetIndex()` for `index
  =` (NiLODNode::OnPreDisplay; ViewScreenNode::SetOffTexture, exact with `/YX` on its unit, walls.md). A missing lineage inline in our headers can be the missing site (NiAVObject::SetTranslate( x, y,
  z ) closed CameraObjectClass::Init; NiTimeController::SetBeginKeyTime gave WarpFlash::CreateFlash retail's
  call set). When several equal shares straddle a callee's cost, work every site: a site whose nested
  expansion is no longer charged hands its units to the next shares (TacWeaponsCtrl::CreateTractorPane's five NiColorA
  copies at exactly 69).
- **The budget is arithmetic:** in a function above 500 own cost, saving N tuples of its own body lowers the budget by
  2N: a `scale` local for a three-times-written `visibility * 0.8f` saved 6 (MetaNebula::CreateExterior), `if ( gamma
  )` for `gamma != NULL` (operator T * instead of operator!=) saved 2 and put NiLight::SetAmbientColor (cost 42) out
  of line (BridgeObjectClass::SetupLighting). A late-rejected UDT expansion is charged too ("An inline returning a
  UDT" above).

- **Padding doesn't move the budget:** dead statements, dead inline accessor calls, a live store and eight live one-store
  setters ahead of the body left NiApplication::Terminate's NiPointer release inlined; what moves it is which nested
  NiPointer/NiObject sites exist and how they are spelt. A NiPointer test spelt `p == NULL` ( `operator==( T * )`)
  rather than `!p` changed which releases expand and share a tail (NiApplication::CreateRenderer): take
  the spelling from the lineage source.

- **The budget limits how large the function being compiled may grow, not how many expansions it makes:** once the
  function is big even small callees stop fitting while smaller ones still do, and the last sites, dividing what is
  left among fewer sites, keep their deep inlines (AIManager's first TGIntEvent out of line, the second
  inline); sites nested in an inline wrapper that holds the new-expression ( `TGIcon::Create`) forward
  (PlayerReticleWindow's first eight icons inline).
- **A free destructor that retail calls out of line is its nested callee, rejected on its share.** A callee of cost
  40 or less never fails on the budget (`docs/c2-backend.md`, "The decision at each site"), so a call where retail
  leaves scope is not the cheap destructor itself but what that destructor calls, when its body compiles to the same
  bytes: `~NiTList() { RemoveAll(); }` gives RemoveAll's code, and the copy retail calls is RemoveAll's. The unwind
  funclet tells them apart: it jumps to the destructor's own copy (in one object a symbol has one address), so a
  body call to another copy with the same bytes is the inner callee. TGUIObject::GetCommonAncestor's funclet 0x880610
  jumps to 0x728E50 and its body calls 0x731150: ~NiTList expanded at `return this` and RemoveAll (cost 107) out of
  line on a share of 576 / 6; the parent walk written as a `while` through `GetParent()` puts its step after the
  body (a `for` step comes before it in the IL), the two sites after that destructor (MATCH). AIManager::UpdateAI
  (funclet 0x874040 jumps to 0x471BB0, the body calls 0x473600) needs two more sites after its list's destructor
  *(open)*. Before reading such a call as a budget or EH puzzle, check which copy the function's own funclet
  names.
- **The shared NetImmerse inlines have no evidence-free header fix left; their walls are each caller's own budget.**
  `callset.py` shows NiPoint3's constructor and operators, `NiObject::DecRefCount`, the NiPointer members and
  `NiProperty::SetField`/`SetBit` disagreeing with retail in both directions, yet their bodies equal Gamebryo's and
  retail's own out-of-line copies. Freeing one inline site in a function can expand an earlier site rather than the
  nearest one (TGAnimNode::SetExclusiveAnimation). Work such a function through its own inline sites.
  Measured over whole-unit traces (`tools/callcost.py`, 81 units, about 1,400 functions): every top callee's current
  cost is a local optimum: changing one alone loses, but NiPointer's `operator=( T * )`, DecRefCount and RemoveAt changed
  together (evidence for each) gained six and lost none. A cost change of -12..+12 on NiPoint3( x, y, z ), `operator=`, DecRefCount, the NiPointer
  constructor, Length, NiProperty's constructor, NiColorA's `operator=`, `operator*( float )`, SetField or SetBit fixes
  about as many open call sets as it breaks and loses matched callers at almost every delta; real A/B builds agree
  (`operator=` +1 net -4, NiPoint3( x, y, z ) +2 net -25, a float parenthesis in Length -60, mostly through the
  scheduler). The open functions' own-cost windows for retail's call set point both ways (50 of 133 have one inside
  +-150, half above, half below; 83 have none: a site count or order, not a cost), and their differing sites are
  two-thirds nested and evenly split between "retail expands" and "retail calls". The nested ones bunch at the boundary
  on both sides (17 that retail calls where our share equals the cost, 18 that retail expands one unit short): one unit
  of share either way, which is what one site more or fewer at the parent level, or a couple of tuples of the
  function's own body, gives. So there is no shared cause; each is
  the function's own spelling. `callcost.py own` lists each window, the cards (`callset-*` groups) record them. The one header
  source that moved them is the SDK debug copy's text (DecRefCount's assert, below; user's ruling).
  Didn't help in: every header variant A/B'd over the tree, each a net loss (measured before the NetImmerse headers
  took the debug copy's text and DecRefCount its assert):
  - NiPoint3's copy constructor and `operator=` are user-declared in this NetImmerse (Gamebryo declares neither):
    dropping them loses hundreds of matches, since VC6 then copies bitwise and never calls them.
  - In-class against after-class (`.inl`-style) definitions of NiPoint3's inlines change no inline decision.
  - TGPoint3's constructors assign the members; delegating to NiPoint3's loses TGPoint3::UnitCross and the
    0x429650 copy.
  - Where a NiPointer member is defined is a budget lever: defined outside the class it costs the caller more, and
    the `inline` keyword changes nothing. `~NiPointer` or the `T *` constructor out of class matches
    PulseWeaponProperty::UpdateAxisLines and TractorBeamProperty::UpdateAxisLines and loses more; every member out
    (Gamebryo's layout) and both `operator=` in the class are net losses.
  - `operator=( T * )` taking the reference through the member (Gamebryo's body, and the debug copy's: AnimOnly
    0x491790 and 47 more copies are /Od-identical only in that form) costs 97 inline against the argument form's 91.
    Out of line both compile alike (0x46C4E0, 0x4E1230), so retail's copies decide nothing. With DecRefCount's
    assert it matches NiRender::NiRender, LensFlare::UnSerialize, NiBezierRectangle::IsSideSegmentSplit,
    NiParticleSystemController::LinkObject, and NiKeyframeManager::LinkObject in its debug copy's two-read spelling,
    and loses 14 (SetClass's constructor and destructor, NiFrameRate's constructor, Init, Shutdown and Update,
    DDDeviceObject::Create, DDFramebuffer::UseAppBuffers, NiPropertyState::Reset, NiMultiTextureProperty::LoadBinary,
    CombineControllers, SetUpSceneGraph, the copies 0x417270 and 0x7CAF80). In none of them did the loss hide a
    second error: each loser's /Od body already equals its debug copy or was rewritten to equal it (Create,
    UseAppBuffers: still short 5 and 19 units), and the rest are game code or NiFrameRate, which has no debug copy.
    The argument form stays (net -10); the losers sit 1-2 units inside the edge under it (Init's last DecRefCount
    share 69 for 68, LoadBinary's SetAtGrow 70 for 69), so the 6 units are the version difference, not a compensated
    spelling. Cards: `--group hdr-nipointer-assign-member`.
  - `DecRefCount`'s body is settled: `int count = --refCount; if ( count == 0 ) delete this; assert( count >= 0 );
    return count;`, the assert from the debug copy (AnimOnly 0x403780). It costs 68 with the assert (66 without), and
    retail's shares need at least that (RenderPass, Terminate); SetClass's and BridgeObjectClass's destructors and
    ~NiTMap 0x417270 are the accepted losses it costs (user's ruling). Moving `IncRefCount` out of the class is
    budget-neutral.
- **One expression, inline early and out of line late:** in a large function retail expands an inline in the first
  sites and calls it in the later ones, same source, budget spent: the vertex cache's `Get` and `NiTSimpleArray<G>::Add`
  (NiBezierTriangle::Refine and NiBezierRectangle::Refine); NiTArray's `Add`/`SetAtGrow`
  (RotateBonesController::SetTarget); in 2.5-5 KB functions small inline virtuals late in the body
  (`TGBufferedFileStream::WriteID`/`ReadID` in UtopiaModule::ProcessSave and ProcessInternalLoad *(open)*). Match the
  sites in retail's order, not one spelling for all; accessor spellings earlier in the function didn't reproduce the
  late calls.
- **A CreateFromStream that expands its load record's constructors less deeply than ours is missing a record level:**
  the records mirror the object classes, and each empty level adds its (dead) vtable store to the budget. A class of
  its own (NiBoneLoadRecord: the vtable 0x899868 has one reference), a derivation through the parent's record
  (NiFltAnimationNode's from NiSwitchNode's) and a shared level for a family (NiLightLoadRecord under the four lights,
  NiTriBasedGeomLoadRecord under NiParticles/NiTriShape/NiTriStrip(s)/NiTriangles) closed seven CreateObjects. Probe
  with empty levels first, then find the class the depth fits; a level that breaks a matched sibling is the wrong place
  (one under NiDynamicEffectLoadRecord breaks NiPointLight). NiTextureEffect's, which no level explained, closed once
  the NetImmerse headers took the SDK debug copy's text: compare with the debug copy before inventing a level.
- **Accessor calls count against the budget.** `GetMenu()`/ `IsMenuEnabled()` instead of member reads left the nested
  `TGSortedList::GetItem` out of line as in retail (CharacterClass::MenuEventHandler); accessor reads on the source object
  of an `operator=` ( `mode.GetDevice()`, `GetDesc()`) spend it the way retail does, so the NiTList members behind
  `Ni3DDeviceDesc::operator=` stay out of line (GraphicsModeInfo::operator=, exact through invented setters and so
  MATCH-PENDING; unused accessor calls, `const`, `/Ob1` or dropping `inline` change nothing there). The reverse, in budget-limited NetImmerse units: reading fields
  directly (with a `friend` declaration where needed) gave NiOBBLeaf::FindIntersection retail's pattern of which
  constructors are expanded (NiOBBLeaf is a `friend` of NiOBBRoot and NiOBBox for this). *Evidence required:* the
  lineage source reads the fields directly, or the class already declares the friend; a `friend` added only to move
  the budget is R17.
- **The geometry's own accessor is cheaper than the data's:** `shape->GetVertexCount()` where the source had
  `shape->GetShapeData()->GetVertexCount()` left room for the first cast's IsKindOf, as retail expands it
  (SpecularPass::CreateShape). Wall: MotionBlurPass::CreateShape keeps one site on the wrong side, NiProperty's constructor
  (its EH states are retail's);
  retail's choices there (the last of several equal setter calls expanded, the first not) don't fit a budget spent
  in reverse source order alone.
- **Inline setters add a level.** An inline setter instead of a member store inside a header constructor moves the
  budget of every function that expands that constructor: NiAlphaProperty's `SetTestRef( 0 )` closed three functions
  at once. An inline setter wrapping an `NiPointer` assignment makes VC6 call DecRefCount out of line, as retail does
  (Sequence::SetTextKeys); wrapping an inline Find + RemoveAt in an inline `Remove( item )` likewise moves RemoveAt out
  of line (TGNetwork's destructor). Setter/getter pairs ( `dest->SetX( GetX() )`, `SetPathData`-style setters) give
  retail's out-of-line NiPointer assignment and SetBit copies and turn float copies into fld/fstp
  (NiPathController::CopyMembers). A setter whose body calls something under `if ( b )`, called with a constant
  `false`, explains an EH frame without state stores (the NiPathController constructor).
- **`array.Add( x )` is an inline site of its own;** `SetAtGrow( GetSize(), x )` spends the budget differently
  (DamageableObject::BreakOffPiece).
- **AddChild versus `InsertChild( 0x7FFFFFFF, ... )` moves the inline budget in long UI builders:** one group spelt as
  InsertChild matched STSaveDialog::CreateControls. Keep the adds whose float arguments go through fld/fstp as
  AddChild: the inline wrapper is what routes a float global through the FPU. Didn't help in:
  TacWeaponsCtrl::CreatePhasersPane.
- **A temporary NiPointer from GetAt assigned straight to a raw pointer gets no EH state;** a named `NiPointer<T>`
  loop local does (ViewScreenNode::SetStaticTextureIconGroup).
- **A chained getter in a `new X( ... )` + AddTail leaves NiTList::AllocNode out of line:** reading the member into a
  local first (`HullClass *hull = ship->GetHull(); if ( hull != NULL ) ...`) inlined AllocNode as retail does, with the
  NiTListBlock constructor out of line (annotate it `@unit`) (WeaponSystem::StartFiringAtTarget).
- **A "NiTList::AllocNode inline budget" note can hide a structure error:** before parking one, read retail's node
  links. Data at +0, next at +4 and prev at +8 set to 0 with next taking the old head is `AddHead`; the other way is
  `AddTail`. Look too for a membership test on `this` before a parent walk, and for a member read again after the
  first insert (TGRootPane::GainTrueFocusPath matched; TGUIObject::GetCommonAncestor's call set became retail's).
- ** `/Ob1` per unit** when retail calls a same-unit constructor, `SetText` or `ReplaceAnim` out of line that `/Ob2`
  inlines: the animation controllers, the key classes, NiGravity, the colliders, NiListener. Set it in
  `config/project.json` `overrides`; never module-wide. *Evidence required:* the flag is the library's
  (`docs/toolchain.md`, "Compilers and flags": NiAnimation and NiOldParticle are `/Ob1`); a unit whose library is
  `/Ob2` takes `/Ob1` on the outcome alone, which is open. The converse, a game unit built `/Ob2`, is taken on /YX's
  terms (user's ruling): both its matches and its retail section order improve, the evidence recorded beside the
  `overrides` entry (statics.md, "The `<iostream>` run's shape names the inline flag").
- **A dead out-of-line copy beside a caller with the same body in place** is usually a call `/Ob2` expanded: read the
  unit's `<iostream>` run shape before open-coding the body under `/Ob1` (NiOBBLeaf::FaceFaceCollision 0x827930: its
  unit's run has the `/Ob2` shape, and under `/Ob2` FindCollisions' lineage call matches). Under a proven `/Ob1` the
  body is written in place, as the destructor of NiProvider_Info tests its open flag where Close would stay a call.
- **A SWIG wrapper that pushes constants for parsed arguments** means the inline it expands ignores those parameters
  (STButton::Create/CreateW, a `// BUG:`): read the inline's body before calling it a register wall.
- **`c2trace --whatif` turns an inline wall into a window before any spelling is compiled.** `site=N,+1` applied
  several times turns "which inline went out of line" into a count of sites (TractorBeamProjector::Fire,
  DisruptorGraphic, TacWeaponsCtrl); `own=+N` / `own=-N` gives the range of the function's own cost that yields
  retail's call set (DDFramebuffer::CreateBuffers needed 533..568: below it operator='s share misses, above it
  SetAtGrow inlines; PhaserProperty::CreateAxisLines); above 500 own cost the budget is twice the own cost. Run it on
  register-classed walls too: several are inline-budget walls (one callee's call count differs). The window only
  narrows the search: a spelling inside it still needs its own evidence, and one chosen only to land in it, where the
  family writes it otherwise, stays MATCH-PENDING.

- **In a block repeated many times, count the free inline calls per copy first, then read the own-cost window for that count.** Each
  count has its own window: ShipClass::SetupProperty *(open)* needs 1933 to 1965 with three free calls per arc, 2017 to 2054 with four, 2101
  to 2138 with five, 2185 to 2214 with six. A spelling that misses the window of its count can fit the next one's.
- **Small prices measured:** `&&` split into nested ifs adds 7 tuples (UpdateQuads, both tests); a `Create` that allocates with
  `new( file, line )` costs 6 more; a `Dot` written out by component takes its charge of 54 away and adds about 28 to the own cost,
  so it moves the budget by about 80 and seldom replaces a call (MotionBlurPass::Display, VoxelBspNode::Clip, both *(open)*).

- **A cast in a small helper's body can be the unit that decides:** NiStream::HashFunction on an `NiObject *`, as DamageTool types it, casts
  it for the multiplication and costs 45 against a share of 44, and NiStream::LoadStream falls to 84.2; on an `unsigned int`, with the casts
  at its callers, it is exact. A tool built from another day's source can name a type retail's bytes refuse: the bytes win, with a comment.

- **A unit's own non-inline helper is expanded under /Ob2 with its arguments evaluated before its body:** an early
  member load ahead of an inlined memset is that helper's argument (DDFramebuffer::CreateOnscreenFlippingBuffers with
  GetSurfaceDesc); an argument evaluated ahead of the others is an inline call (NiD3DRender::ImageBlt).
- **A base class's inline accessors used in a derived method supply missing inline sites;** a bool passed through a
  stack temporary marks an accessor's return (UtopiaApp::Initialize with NiApplication's GetFullscreen).

- **Every retail caller calling an in-class body that costs under 40 out of line** means it was defined in the .cpp
  (TGBufferedFileStream::ReadID/WriteID): check the xrefs.
- **A ternary argument with a call in one arm** compiles to a float temporary; retail's two push tails are an if/else
  with one call per arm (SensorSubsystem::ScanAllObjects).

- **A destructor or NiPointer release retail runs twice on separate paths** is an early `return` inside the object's
  scope (BridgeObjectClass::CreateAlphaTexture, as CreateTexture).
- **An inline constructor that allocates in its initialiser list is called out of line from an EH context;** the same
  allocation as a body assignment is expanded (TextureAnimTrack::TextureAnimTrack).
- **Retail copying an inlined result from a temporary into a named local** means `T x; x = f();`, not initialisation;
  the operator= site moves the budget (CharacterClass::UpdateWatching; CharacterClass::LookAtMe).
- **NiPoint3.h's copy costs are pinned by the matched tree; never retune the header for a caller.** Over the
  whole-unit traces of every game and NetImmerse unit (`callcost.py callee`), operator= and the copy constructor hold
  only at cost 57 and `NiPoint3( x, y, z )` only at 47: one unit either way loses 10/7, 1/1 and 18/11 matched
  functions, bounded on both sides by clean lineage matches (NiBezierTriangle2::CreateTriangle3,
  NiBezierTriangle4::CreateTriangle2, the NiTriIntersect face/edge tests). Both copies are user-declared in NetImmerse
  3.1, though Gamebryo 1.1.2 leaves them implicit: VC6 emits no function for an implicit trivial copy, yet retail keeps
  0x414560 and 0x423480 and AnimOnly calls its /Od copies 132 times. An open caller that needs another cost is wrong
  at its own site: classify the site as top-level (the copy sits in a wrapper one level down), nested or a budget
  tail.
- **NiPoint3::operator= called out of line at a top-level site with a budget near 1000** can't be a budget decision:
  the copy sits one inline level down in retail, where the share is under 57. Most of `callset.py --callee 0x414560`'s
  functions aren't this case: their differing sites are the last ones of a large function, or follow an out-of-line
  constructor (a budget tail, worked site by site). The real cases, and what decides them:
  - A member store through a setter the class hides: ShipClass's `SetAcceleration( TGPoint3 )` (slot 91) hides
    PhysicsObjectClass's, so ShipClass code stores the acceleration as `PhysicsObjectClass::SetAcceleration( x )`, a
    non-virtual inline whose copy gets a small share (ShipClass::UpdateAcceleration, all three stores).
  - TGPoint3's copy assignment is written out member by member (cost 57, like the constructors), not the implicit
    one that forwards to NiPoint3's (cost 42, with NiPoint3's copy nested under it): ShipClass::SetupProperty calls
    `??4TGPoint3` (0x5B5B40) out of line *(open)*, and OptimizedFireScript::PredictTargetLocation (MATCH) agrees.
  - The axis copies of TractorBeamProperty::Copy and PhaserProperty::Copy: an inline holding both copies reproduces
    retail's calls in a probe (share 1040/39 = 27), and PulseWeaponProperty::Copy's same spelling expands only because its
    13 sites leave a share near 90. TGPoint3 locals give the same calls but an EH frame retail lacks. *(open: no
    evidence names the wrapper)*
  Didn't help: one struct copy of MetaVolumePolygonizer::SetClippingVolume's two corners (share 65, and the expanded
  DecRefCount at [1] needs more budget, not less). One getter for both box copies of ShipClass::UpdateBox puts only the first out of line by
  itself; with the root taken by `sqrtf`, one site more, both are (exact, pending).

- **A retail out-of-line copy of a unit's own helper with no callers and no pointer references** means every caller
  inlined it: the callers' hand-written copies of its body are calls to it, which lowers their own cost and moves the
  budget (DDFramebuffer::UseAppBuffers with GetSurfaceDesc and GetSurfaceDims matched, and with them the
  NiD3DPixelFormat copies). `tools/nocall.py` lists such copies with the open callers that hold their referents.
  Under /Ob2 (all of NetImmerse) an ordinary member's uncalled copy is the same signal. An uncalled *gap* function is
  the best lead of all: an unidentified helper a caller writes out (D3DTexturePipeline::LoadSingleTexture, out of
  SetupRenderingPass's else branch).
- **An out-of-line copy of a non-inline member sitting among a unit's COMDAT copies** means the member was an inline in
  its header: retail expands it where the budget allows and calls the copy where it doesn't (NiD3DPixelFormat::operator=
  0x7CAF80: expanded in DDFramebuffer::CreateBuffers, called from UseAppBuffers). `tools/comdat.py layout` shows
  the run.

- **Statement order moves the budget:** placing `direction.Unitize()` after the head-vertex copy made VC6 expand
  Length inline as retail does (SparkParticleController::UpdateParticle).
- **A test's spelling is inline cost: a truth test `if ( p )` rather than `p != NULL`** (and `if ( !p ) return NULL;`
  rather than the `== NULL` form) saves 2 tuples of own cost, on a NiPointer or a raw pointer alike; above 500 own
  cost that lowers the budget too, and nested budgets tip on it (Editor::HighlightNode, TGSortedList::Delete;
  MultiplayerGame::DeletePlayerHandler). The tuples plain tests give back can pay for locals the operand order needs, where
  either half alone does nothing (TorpedoTube::CreateNetTorpedo). Run
  `c2trace --whatif own=-N` first: when it flips exactly the differing sites, convert the tests
  (MetaSurfacePolygonizer::CopyTextureState, AddGlowPasses); when it doesn't, they don't help
  (CloakingSubsystem::PrepareFade).
- **One test style per function, never a chosen mixture.** Over 488 matched functions, 456 compile the same with all
  pointer tests plain or all explicit, 21 match only plain (every NetImmerse one that reacts, the NiBezier files and
  NiPSysController), 11 only explicit (SetClass, ViewScreenNode), and none needs a mixture. Integer tests keep `!= 0`:
  plain ones broke two functions and closed none. The open functions were swept once; one closed
  (LensFlareNode::OnPreDisplay, with an added `default: break;`, so MATCH-PENDING).
- **The engine's own inline asserts cost 2 each and place its inline sites:** NiBinaryStreamLoad's and
  NiBinaryStreamSave's (AnimOnly 0x40A190, 0x40A1D0; Gamebryo 1.1.2 has both) put LoadBinary's fourteenth read out of
  line (NiParticleSystemController::LoadBinary). A match such a change costs is often held by an invention of ours in
  that caller: InsertObject's early return, where the debug copy nests the work, brought NiStream::LoadStream back.
- **Worked case of the truth-test lever:** `c2trace` asked for "own -6" at site 25 of
  ZoomTargetMode::GetIdealPosition; three pointer tests written as truth tests (2 tuples each) moved
  `NiPoint3::operator*=` out of line and closed it. When the budget is floored at 1000 (own cost under 500), own-cost
  levers move nothing: look for units spent before the site instead (TargetCameraMode::GetIdealDirection).
- **Inline sites follow source order:** when the arithmetic asks for "N more top-level sites after X", look for a
  statement that can follow X. EffectController::AddColorKey's colour replacement written after the insertion
  (`goto found;` out of the search loop, the replacement after Insert) gave retail's inline set and its loop's jump
  straight to the replacement.
- **NiTArray null tests compare against `T( 0 )`:** SetSize compares `base[i] != T( 0 )`, and NiPointer has
  `operator==`/ `operator!=` taking `const NiPointer &`; VC6 keeps the temporary (setne, out-of-line DecRefCount)
  (NiBSPNode::CreateClone/CreateFromStream, NiFlipController::AttachImage, NiTArray::SetAt, AddFirstEmpty).
- **The pooled `operator new` is two-level:** TGPOOL_ALLOCATION calls the inline TGPoolManager::AllocateObject
  (invented name; its out-of-line copy is 0x40F030, 30 callers), which calls GetPool()->Allocate(). The extra level
  moves the budget of every allocating function: DamageableObject::DeadObjectRemovalCheck needs `TGEvent::Create()`
  and `SqrLength()`; the faithful header wins over a match it costs (NetFile::SendNextFile).
  The shape is settled; the functions that differ at it are each their own body's budget:
  - **The pooled new is free (cost 33), AllocateObject costs 42, GetPool and Allocate are never inline.** Retail
    has 1,337 pooled allocations: 1,321 with `mov ecx, 0x99C478; call GetPool; mov ecx, eax; call Allocate` in the
    caller, 16 with ecx set earlier, and no out-of-line copy of any class's operator new; 0x40F030 is the only
    allocation helper, called 30 times. Five of its callers (SetClass::AddObjectToSet, TGModelContainer::ExtractModel,
    DamageableObject::BreakOffPiece and VirtualSlot84, TractorBeamProjector::DockTarget) already call it where retail
    does. A charged operator new (a cost-44 probe) loses 12 matches (SetClass::AddObjectToSet and
    RemoveObjectFromSet, STSaveDialog::CreateControls, STLoadDialog::CreateButtons, STNumericBar's constructor,
    SensorData::UpdateObject, Nebula::UpdateObjectsInside, PlacementEditorMode::Update, TGAnimBlender::AddNode,
    DamageableObject::ConvertToDeadHulk, ReticleWindow's constructor, TGModelManager::FindOrLoadModel).
  - **TGPane::AddChild's cost (45) is unconstrained by the matched tree:** at 87 no match moves, and the open
    STButton::Init drops. None of its 222 retail sites (`push 0x7FFFFFFF; call [vtable + 0x100]`) is out of line;
    PrependChild's one copy (0x513C80) is PlayerReticleWindow's last site.
  - ShipClass::SetupProperty *(open)* (14 allocations out, the tube's in, the pulse's out, the projector's in, and Length's six calls,
    all from one quantity) needs about 55 to 60 more units charged per case before the first weapon case. No change to the pool or
    pane headers serves it: a per-new charge of 88 to 96 is refuted by the tree. PlayerReticleWindow's constructor
    once stood beside it here and closed in its own text ("In interface builders ...", above).
- **The verdicts at several sites solve for a shared inline's cost; then look for the spelling with that cost.** Within
  one function, partial expansion across sibling sites bounds it: four SetChannel sites with R and G expanded, B and A
  called need `L >= 2s + 4x`, `L < 3s + 4x` and `L < 4s + 3x` (L the budget left, s SetChannel's cost, x
  the shift helper's). Across functions, matched callers pin it: when sibling functions flip
  expansions in one pattern, or each matched caller's verdict bounds the cost from one side, the window is the cost the
  header body must have (NiTSimpleArray::Realloc with 1.1.2 NiTSet's nested size test, cost 127 against 120, gave three Bezier
  VirtualSlot44s retail's call set; NiTMap::SetAt's 195-196 window: lineage.md, "A brace pair costs two tuples"). The
  spelling with that cost comes from the lineage or the debug copy, never from padding.
- **An inline helper's parameter order shows in the order retail evaluates the arguments.** VC6 evaluates an
  inline's arguments right to left, and a by-value float used several times stays on the FPU (`fld st(0)`) while
  the others are copied to slots: the value retail loads first is the LAST parameter. MetaSurfacePolygonizer's
  CutEdge takes its threshold by value and last (retail evaluates threshold, w1, w0, t1, t0, p1, p0), which brought
  ProcessDamageAndHoleTri to exact bytes (MATCH-PENDING on its other invented helpers) and ProcessDamageTri
  after it; MetaVolumePolygonizer::GetEdgePoint reads the same way in both Polygonize and DamageTool.exe's
  copy (0x415D80).
- **A dot product's term order can come from the callee that computes it.** `splitter.Distance( point )`
  (NiPlane::Distance's nested `operator*`) gives retail's y, x, z order where `GetNormal().Dot( point ) -
  GetConstant()` gives z, y, x (BinaryVoxelizer::VoxelBspNode::IsSegmentInside *(open)*): before reordering terms
  by hand, look for the class's own function that states the expression.
- **A value type with a constructor is not an inline candidate where its container's item must be built.**
  MetaVolumePolygonizer::Polygonize has NiTMap<__int64, VertexInfo>::SetAt out of line at both sites while
  the later, equally costly SetAt<TriIndex> is expanded: no budget gives that, and an empty `VertexInfo() {}`
  (invented; DamageTool.exe mangles VertexInfo as a class, TriIndex and IndexChunk as structs) does, since the
  map's new item must then be constructed and such an inline is not a candidate in a function without EH states.
  A constructor that zeroes the members breaks SetAt's own copy (retail's stores nothing). When two call sites of
  one template differ only in their value type and retail treats them differently, look at the type, not the budget.
- **A derived-to-base pointer argument costs 3 tuples per call and leaves no code:** an own cost a few tuples too high can
  be a parameter type we invented (OptimizedAvoidObstacles::NoteObstacle took `TGObject *` for the `ObjectClass *` its one
  caller has; with it TestCourseOverride goes from 536 to 533). Check only signatures without evidence.
- **A constant that is a square can be a folded vector:** `( end - start ).SqrLength()` of two literal points folds to
  1600 * 1600, and its constructors, operator- and SqrLength take inline sites without code
  (AsteroidTile::IsAsteroidPlaceFree, MATCH-PENDING).
- **Locals typed as their getters' own classes convert at each call that takes the base** (3 tuples each):
  ShipClass::SetAlertLevel's eight subsystems held as `TorpedoSystem *`, `ShieldClass *` and so on, not all as
  `PoweredSubsystem *`, give its 13 AddTails retail's budget to the unit. The reverse: a pointer held as the class whose
  setters it calls converts once (`STButton *tractor = new STToggle( ... )`, TacWeaponsCtrl::CreateTractorPane, 30 tuples).
- **To learn whether the budget is the whole wall, compile one probe with junk statements of the size c2trace asks for.** It
  is a diagnosis, never source; when it is exact, look for the ordinary code of that cost.
- **A Totally Games inline may only forward to its NetImmerse base:** `return NiPoint3::UnitCross( pt );` in
  TGPoint3::UnitCross keeps 0x581E60 exact and costs its callers 66 units, not 224
  (TractorBeamProjector::CalculateRoughDirection, 84.9 to MATCH).
