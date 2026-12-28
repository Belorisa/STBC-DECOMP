# Walls that are bounded

Walls to park on: try the named levers once, then stop and record the wall on the function's card. The order to
check things in before calling a wall bounded, and when to stop, is [triage.md](triage.md). Read `README.md` for how
entries are written.

## Walls that are bounded: park, don't grind

### Walls that are bounded: EH frames and unit order

- **Moving a definition into retail's order can move other functions of the unit:** a move changes the declarations
  every later function sees and where the inline copies land. Seen: a CameraMode constructor's and
  MultiplayerWindow::SelectServerHandler's scores dropped, ProximityManager::CollideDamageables turned WRONG-REFERENT
  on `_RESTING_SPEED`, and NiBinaryVoxelData's `_$E420`-`_$E424` stubs moved when VoxelBsp::ClipedPoly's constructor (its
  `new NiPoint3[]`) moved earlier; the other way, TorpedoTube::CreateTorpedo rose. Match the unit before and after
  each move, and bisect a move that loses something.

- **A missing EH-state store or EH frame comes from what the unit compiled before the function.** The rule, from
  scratch A/Bs (`/O2 /GX`, SP5): C2 compiles a unit's functions one after another, and a function whose compiled body
  can't throw (no call that may throw) is from then on non-throwing for every later caller in the same compile, which
  drops the state stores of regions whose only calls go to it, or the whole frame around a local with a destructor.
  Parsing doesn't count: an inline defined in a header ahead of every caller is still throwing for the first caller
  that calls it out of line, and its copy is compiled right after that caller (after the first *out-of-line* caller:
  one that expands it doesn't place the copy). An out-of-line function counts from its definition (one defined
  between two callers frees only the second: the `new X` frame of class-model.md, constructors). The copies of the
  inlines of headers inside an automatic precompiled header (`/YX`, the compile that creates the `.pch`, which is
  what our build does) are compiled later instead, once the unit's own code has passed the inline's offset in the
  precompiled block (measured 2026-12-24; with a long block that is the end of the unit), so the callers before that
  point keep their states; headers after the boundary behave as without a PCH. So retail's states at a site say which mode compiled its unit: a later caller
  that keeps a state for an inline an earlier function of the unit calls out of line (Nebula::CreateOverlay then
  MetaNebula::CreateExterior, both through SetBit and SetField) needs the deferred copies; one that drops it
  (MapWindow::ApplyMapProperties: SetBit non-throwing after CreateOrientationRings calls it, SetField still
  throwing) needs them compiled in place. No source arrangement without a PCH reaches the first kind: the first
  out-of-line caller always places the copy, every later caller sees it, and moving functions out of retail's order
  is a fakematch; a different unit boundary is a fact about retail (one unit when code, initialisers and `.bss` are
  contiguous), not a lever. Measured with `/YX` on the unit alone: exact with it, and nothing else of the unit lost,
  are MetaNebula::CreateExterior (Nebula), PhaserProperty's UpdateAxisLines, CreateSectionLines and UpdateSectionLines,
  PositionOrientationProperty::UpdateAxisLines, ViewScreenNode::SetOffTexture, MetaVolumePolygonizer::CreateGridLinesNode
  (DamagePolygonizer), PhaserGlow::PhaserGlow (PhaserGraphic) and TractorBeamGlow::TractorBeamGlow
  (TractorBeamGraphic: both constructors differ without it only in the EH state numbers of their inlined property
  constructors); closer with it, not exact, are AtmosphereShockWave's and AtmosphereStreaks' constructors
  (ShieldPatchParticles) and MotionBlurPass::CreateShape (0x4EF310, SpecularPass); lost with it are
  MapWindow::ApplyMapProperties (CreateStalkLines drops too), GameSpy::ServerListCallBack and PhaserBank::GetArcPosition. In
  these units `comdat.py order` counts the same with and without `/YX`, because the property and NiPoint3 copies
  retail kept come from other units, so section order can't place the boundary there; the EH states are the
  evidence. Game units build without a PCH, and a unit takes `/YX` alone only on the proofs of docs/rulings.md
  ("Build flags and precompiled headers": its matches and section order both improve, or its own EH states show the
  deferred copies and it gains with nothing lost); the seven units of `auto_pch_units` were admitted that way, and
  the rest stay PARKED with the build named as the wall. Not this wall: SpecularPass::Display (0x4EDDE0),
  PatchInstance::BuildGeometry (0x4EA690) and the Nebula and MetaNebula drafts, which `/YX` doesn't move.

### Walls that are bounded: inline budget

- **Inline budget.** Retail calls NiPoint3's constructor (0x414540), `operator-=`, NiColorA's constructor (0x46C280),
  DecRefCount (0x40CFE0), NiTList::AllocNode or a load record's constructor out of line where this build inlines them
  (or the reverse). Try the levers of "The inline budget" (inline.md) once, and `tools/callset.py fn <addr>` to see
  which shared inline disagrees; then park. The camera mode constructors looked like this wall for NiTMap::SetAt and
  were an inline wrapper instead (inline.md, "Leading calls of one helper out of line"): read the order of the
  out-of-line sites before parking. ShipSubsystem damage-point transforms that keep NiPoint3's constructor and `operator+` out of line are not
  this wall: they are `TGModelUtils::LocalToWorldPoint( target->GetNode(), subsystem->GetDamagePoint() )`
  (PlayerReticleWindow::PlaceSubsystemMarker, ReticleWindow::PlaceOnObject).
  ShipSubsystem::GetWorldLocation, the same shape, closed as a budget (inline.md, "A transform whose sum constructor
  sits one level deeper than LocalToWorldPoint's"). The pool helper 0x40F030, called out of line after 8 inline allocations (PlayerReticleWindow's constructor), is TGPOOL_ALLOCATION's `operator new` budget, now the two-level form (inline.md, "The pooled
  `operator new` is two-level"): what is left is each caller's own budget. An inline NiTArray<NiPointer> RemoveAll whose null temporary retail keeps in memory and
  destroys out of line (0x401EA0; MetaVolumePolygonizer::Polygonize), and the player list's Get called out of line once
  and expanded in a loop of the same function (MultiplayerGame::ChecksumCompleteHandler) are the same wall. One
  inline site too many in a big constructor or destructor (this build expanding a second NiTList constructor or a
  DecRefCount that retail calls) is not this wall until braces and levels are counted: accessor spellings didn't move
  CharacterClass's destructor, which closed with its single-statement bodies unbraced (inline.md, "A braced body is a
  scope"), and its constructor closed once the pooled `operator new` took its two levels. A
  header that gains an inline (NiMath.h's NiSymmetricRandom, even with an empty body) can move a neighbour's budget
  with its source unchanged (MapWindow::CreateStalkLines).
- **Large property-building graphics constructors call every nested inline out of line** (TorpedoGraphic's from
  midway *(open)*): read it as a missing inline level first (inline.md, "A site retail calls out of line where a
  top-level share would expand it"), and the unit's build second: PhaserGlow's and TractorBeamGlow's constructors,
  the same shape, closed with `/YX` on their units (the EH-state entry above).
- **`object->IsKindOf( &T::rtti )` stays out of line (0x450530) in functions with many inline NiPointer and property
  sites,** where small functions expand it (UnshareTriShapeData, AddGlowPasses).
- **NiPoint3 operators and constructors called out of line late in large functions while later sites still expand**
  (TractorBeamProjector::DockTarget): one falling budget can't give it (inline.md, "A cheaper callee out of
  line while a dearer one after it expands"), so look for the missing level or another visiting order before parking.
  In TowTarget the missing level was the vectors' own `Length()`, open-coded as `sqrtf` of the squares.

### Walls that are bounded: register, frame and schedule

- **A schedule-only or operand-order function: run `tools/c2order.py <addr>` first.** It names the first divergence
  (a reorder, an x87 operand swap, base and index, a register, a float copy, the frame) and, for a reorder, reruns
  the real scheduler with retail's input order (docs/c2-backend.md, "Scheduling"). "INPUT ORDER" names the tie and
  the source line: move the statement or the evaluation that emits the node. When the node retail wants first is a
  value read for a store or a call whose pointer ours loads first, a local named before the statement gives the
  order (`float height = leftEndCap->GetHeight(); size->y = height;`, STMenu::GetDesiredSize; the window's `width`
  and `height` before each corner's AddChild, ReticleWindow::ReticleWindow), but a single-use carrier local is
  MATCH-PENDING without evidence: look for the construct that emits the value first. When the tied nodes are register
  loads at a block's head (`mov reg, [slot]` with nothing before them), the order is the register allocator's, not
  a statement's. "NOT THE INPUT ORDER" names the chain
  or the height; two rules close such cases. **A store kept ahead of a load** that ours hoists means retail's load
  went through another pointer than the store's (an embedded object's own inline accessor, `&member`, a parameter),
  or the store was an inline setter's (`t->SetNextTimer( 0 )`, whose `this` isn't substituted as a getter's is):
  ShipClass::SetInvincible through ShipSubsystems' warp accessor (MATCH-PENDING: only the schedule shows the helper),
  TGTimerManager::ProcessTimers through TGTimer::SetNextTimer (MATCH: the SWON demo's queue clears the link through
  the setter). **A
  node ready one cycle early in retail** with an op 0x162 node on our chain means retail read the float without the
  hidden copy (the member itself, not a global object's accessor of a member at a non-zero offset, not a single-use
  named local). A divide retail issues before the epilogue's last pop needs BOTH operands named in locals before it; either
  alone moves nothing (TGIconGroup::GetIconScreenWidth, GetIconScreenHeight: exact, pending).
  Many "schedule-only" cards are other walls on a closer look: a float copy (c2float), a frame slot (framemap) or a
  register choice come first in the diff.
- **A schedule-only function: schedwant's class** (`tools/schedwant.py <addr>`, docs/c2-backend.md, "The
  inverse") says which input of the scheduler retail's order needs, region by region; each class has its levers:
  **tie**: a statement order or an evaluation order (a call's arguments, a member read before or after the call it
  feeds). It is a match when the moved instruction sits on the other side of a branch or join in the evidence, or
  the order is the original's elsewhere (a sibling, the lineage text); a value named in a local only to come first
  is a carrier, MATCH-PENDING. Check a tie with `--probe` before spelling it (c2order's probe calls some ties "not
  the input order"). **tie-loads**: the allocator's order by variable id; no statement order moves it, and the ids
  shift with the unit's declarations (ctxscan): park as declaration-sensitive evidence, never a dummy declaration.
  **memory**: retail kept a store and an access in order that ours calls independent: the access through a second
  pointer into the object (an embedded member's own inline accessor or setter, `&member`, another parameter) or the
  store an inline setter's; the reverse for an order retail drops. Only the class's real helpers count; a pointer
  local made only to unrefine the class is a carrier. A **tie** can be a memory edge in disguise: read the tied
  node's successors in `build/schedwant/<addr>.json`. In ViewScreenObject::MenuEventHandler an inline setter's store
  through a pointer (`characterMenu->SetOwner( this )`, the pointer an earlier call got as `this`) WAW-aliases the
  stores of two NiPoint3 locals passed by address later in the same block, which lifts it one height level into a
  tie retail doesn't have; with the locals and their call in a block that doesn't enclose the earlier call (a bare
  inner block, or the rest of the branch braced) the edges go. A bare block has no evidence and is MATCH-PENDING:
  the two points built as temporaries in the call drop the same edges and are ordinary source, which closed it. Try
  temporaries, an `else` arm or a loop body wherever a bare block helps. **height**: compare the two longest paths schedwant prints:
  where they join and which edge the rival's path has more says what retail's graph lacked (a value used again
  later, a chain through a store). **latency** with an op 0x162 node on the chain: drop it first (the member read
  directly instead of through an accessor, no single-use float local); when `drop` isn't in the found list, no accessor spelling closes it; try
  a tuple without code at the store instead: one pair of parentheses around the one call or product whose float is stored
  (ObjectClass::GetRelativePositionInfo, TractorBeamShape::SetDirection), the accessor returning `( x )`
  (OptimizedFireScript::ShouldFirePhasers), or both operands in locals (above); all pending. Several such groupings in one
  function only steer and are refused. The edge is the
  store's own: every edge into an `fstp` carries one cycle more than into an x87 operation (scratch probe with the
  traced graph: fld -> fstp 2, fmul/fadd -> fstp 4, push or `add esp` -> `fstp [esp]` 2, against fld -> fmul 1,
  fsub -> fsub 3), and these latency cases all needed exactly that cycle gone. Neither a
  processor-model flag nor another build of the compiler gives that edge retail's latency: on the nine units of
  the open x87 cases, `/GB` and `/G4` change no byte, `/G6` and the Processor Pack back end lose a third to two
  thirds of each unit's matches, SP4 changes nothing and RTM only loses, and none makes its function exact.
  **cut81**: a tuple
  more or less before the 81-tuple cut (the entry below on the cap); a float parenthesis that only moves the cut is
  a carrier. **input**: move the statement that emits the moved node and trace the variant with
  `schedwant --trial <variant.cpp>` (it says whether the first diverging pair now goes in retail's order) before
  compiling sets of them with trial.py. Examples on the cards of TriShapeOrientedParticles' constructor (memory), ShieldClass::ReadUpdateState (height), PhaserGraphic::Start (cut81), STMissionLog's constructor (input), all exact since.
- **Register allocation** (ESI/EDI swapped, a result kept in a different register) and **frame slot order** of two
  temporaries: run `tools/framemap.py <addr>` first. A reading of "frame and callee-saved registers agree" means the
  difference is in scratch registers, the schedule or an expression, and declaration order is not the lever; other
  readings name the lever (a slot shared or reused, an FPU copy, an EH state, unused frame bytes). Park after the
  accessor, declaration-order and early-return levers. A wall described as register save order or scheduling is often
  a spelling wall: read the register candidates, their priorities and the choice with `tools/c2trace.py --regs`
  before the function is parked. Not a wall: `cmp reg, ebp` re-testing an NiDynamicCast result after its `and`, where
  ours branches on the `and`'s flags, is a NULL test of the argument the source has and the original didn't
  (NiDynamicCast tests it already; MetaSurfacePolygonizer::AddPieces matched without it).
- **How VC6 SP5 orders frame slots** (docs/c2-backend.md, "Frame layout", read from C2.DLL; `c2trace --frame` prints
  it): the packer places locals one at a time in the order the back end created them, each joining an earlier slot
  that doesn't interfere when it can, and re-sorts a frame over 0x80 bytes by references per byte (an unstable sort:
  equal keys can swap). Scratch compiles (/O2 /GX) show that order is the order the locals are first referenced in
  code (arguments are evaluated right to left, so the last argument's local comes first; a read-modify-write counts
  2 references), not the order they are declared in. Read a swapped pair as one more or one fewer reference, or
  another first use (WeaponsDisplay::UpdateWeaponTargeting: `localTarget` had 5 references in ours, 4 in retail's;
  CanHitTarget's output direction was a local of its own, not `localTarget`, and the function matched). Reordering
  twelve declarations (STFileDialog::CreateScreenshotArea) or struct locals never moved the layout: read
  `c2trace --frame` before reordering anything; ProximityManager::AddObject's, which no reordering moved, closed as
  one array (locals.md, "Arrays and structs pack as one block").
- **How VC6 SP5 picks registers** (scratch compiles): priority is weighted references; a value live across a call
  takes esi, edi, ebx, ebp in that order of priority; ties go to the value written first in the block. A loop
  reference outweighs about 2-3 straight-line ones and a nested-loop reference about 4-5 (VC5's published 3-4 and 12
  overstate VC6).
- **One x87 component flipping in an inlined NiPoint3 sum through two pointers follows a count of the function's own
  locals declared before the expression, period 8:** file-scope declarations don't move it, so `ctxscan` is blind to
  it; locals after the expression and unused ints don't count. Probe with k unused `const NiPoint3 &` locals above
  the statement in a scratch copy; a window that lands is a lead, never kept as a dummy, and it need not be a local:
  both examples closed with none added (PhaserBank::Fire calls through the cast parent in place, as its sibling
  weapons do; WeaponHitEvent::GetWorldHitPoint returns early through a guard clause). The source path length doesn't move VC6's state (0-40 extra characters flat at two window edges; no /Gi here).
- **Before reading a declaration-count flip, put the unit's definitions in retail's address order:** a string
  literal is numbered at its first use in the unit, so a function defined out of order moves the numbers of every
  string first used after it. PyEmbed::SaveModuleState matched once 0x6FA2F0-0x6FAFB0 were in address order
  (SerializePython to LoadModuleState had been defined after SaveModules and the unsaved-module helpers; the four
  NiClusterSorter static members DamageTool proves, reached through NiMain.h, move its count in and out of the
  window, and it is listed in `config/declaration_sensitive.txt`), and
  `_wrap_ObjectGroup_ForceToGroup` once ObjectGroup.cpp was; units still have definitions out of order
  (annotated `FUNCTION` lines, `_$E` aside, not ascending). The original headers were far larger than ours:
  DamageTool.exe keeps `$T` names that the front end numbers from the same counter, `$T55543` in its
  NiMultiTextureProperty object against `$T12380` in ours, so ours is tens of thousands of symbols short and a
  window is landed only by chance, never by a count: restore what evidence shows (retail functions without source,
  such as the eight CopyMembers DamageTool names; the unit's order) and take the state it gives.
- **Frame-slot and register order that flips with the declarations a unit sees is decided by a count, modulo 64:**
  the number of front-end entities the unit declares before the function. Every declaration counts whatever its name
  or meaning. The route (docs/c2-backend.md, "Candidate ids and the declaration count"): the global allocator hashes
  each address it could hold in a register into 64 buckets by the front end's symbol number, frees the ones used
  once in bucket order, and the variables' webs take the freed ids back last freed first; a declaration moves the
  number of every symbol created after it (a string literal at its first use, so the function's own strings move),
  the walk's order changes where a moving address meets another's bucket, and the bytes change at those edges where
  the pieces reloaded at one edge swap ids: an edge's reloads are inserted in ascending piece id, and the frame list
  follows only through them (it takes no id itself: two locals tied in size and references come in instruction
  order). `python tools/c2imm.py <addr> [--top]` prints the predicted byte edges with the pair that swaps at each
  and, from one compile per state, the exact window; `--measure` checks them against 64 compiles and `--pair A/B`
  gives the window where A precedes B: the exact window ctxscan measures. A function whose freed addresses don't move (none created after the insertion point) has no
  edge; `--top` moves them all. Retail's state then says where the original unit numbered the deciding addresses
  (WeaponSystem_GetTargetList: its two strings, five numbers apart, straddling a multiple of 64 the way 42-46 more
  symbols put them), never which declaration it had. Measured at a window edge of `_wrap_ObjectGroup_ForceToGroup` (dummy `extern int`s plus one test
  declaration, scratch copies): a new `extern int`, typedef or forward-declared struct 1; a repeated declaration, or
  a forward declaration of a class already declared, 0; a free function declaration 1 plus 1 a parameter, named or
  not; an enum 1 plus 1 an enumerator; a one-line inline function 2; a struct definition 8 even when empty (its
  implicit members), plus 1 a data member, 2 a member function declaration with one parameter, 2 a static data
  member, 3 a one-line inline member; `#define`s, comments and line numbers count nothing, and nothing declared after
  the function counts. bw1-decomp (`docs/msvc6_symbol_numbering.md` there, CC0: the same compiler, the same period
  of 64) measured the member and enumerator costs alike but a forward declaration at 0 and a struct at 1 plus its
  members: their forward declaration named a class already declared, and our empty struct costs 8. They also found the count is taken before one *sensitive symbol*, a global the function reads (inserts after its declaration, even before the function, moved nothing), and bisected insertion points along the unit's include order to find it; `ctxscan` probes two points only (above the definition, `--top`), so a function that flips at `--top` but not above its definition has its sensitive symbol in between. Locals of the
  function count too. The function's bytes take one of exactly two states, and the state repeats with a period of
  64 in that count: `k` dummy `extern int` lines right above the definition give `_wrap_ObjectGroup_ForceToGroup`
  retail's frame slots for k = 0-8 and 60-63 (after the includes: 0-8, 60-72), GraphicsMenu::ChangeDisplayMode
  for every k but 18-25 and 45-46 (after the includes: flipped at 18-25 and again at 82-89),
  WeaponSystem_GetTargetList for k = 1-5 and 65-69, PyEmbed::SaveModuleState for k = 3, 5, 8-20, 22-33, 41-54,
  57-58. So no single declaration is "the trigger": the bisects recorded on these cards (a NiDDImage.h static, two
  PyEmbed.h declarations, TGObject.h dropping one) each found the declaration that carried the count across a window
  edge, and the reported -6 entities of the two PyEmbed.h functions and -1 of loadSizes land exactly on the windows
  above. Retail's unit saw a different count (its headers declared what ours don't, or the reverse); the state
  can't be steered honestly short of headers whose declarations are retail's, entity for entity. Dummy declarations
  that land a window are a fakematch. The mechanism is narrow: of the open register walls at 95 or more when it was
  measured first, only SaveModuleState had a state that a count reaches (MultiplayerWindow::BuildMissionMenu flipped too, until
  its own source was corrected); the NiTListBlock operand order below and the inline-budget flips (Editor::HighlightNode,
  MetaNebula::CreateExterior) don't move with the count. A function whose bytes change when only another part of
  the unit changes: probe it with dummy externs above its definition (`tools/ctxscan.py <addr>`, scratch copies
  only) and read the pair with `tools/c2imm.py` before bisecting a header diff. A flip that moves with the checkout
  path's length but not with the count (DisableGlossMaps: its candidates, ids, pops and frame list identical in
  both states) is another, address-dependent mechanism *(open)*. Park it with a card; a lost match is accepted only under the
  declaration-sensitive rulings (AGENTS.md, Policies), and restored only by a real declaration or include with its
  evidence, never by tuning headers. Build the whole tree before keeping an include added to a widely included header.
- **Header changes that each cost the same declaration-sensitive match can leave it exact together,** since the symbol count only
  has to land in a window again: OBBForest's GetBox, its SetCallback and MetaVolumePool's GetVolumes with the builder's SetGrid keep
  OptimizedSelectTarget's constructor (0x4888A0) one at a time and all three together, and lose it two at a time. A header lead
  refused only for a match it cost is worth another measurement when other headers have moved, alone and with the leads waiting
  beside it (NiQuaternion's lineage setters came back so). The headers are chosen on their own evidence, never to reach a count.
  The losses don't add up: of five proven header corrections (NiPropertyState.h's declarations, NiStream's statics, three helpers) every one alone
  lost two to four functions, four together lost three, all five two, and the next lanes' headers brought back Nebula::CreateOverlay, SaveBMPFile
  and OptimizedSelectTarget's constructor while AtmosphereShockWave's went. So write every correction on its evidence first, measure
  the whole set, and take the count as it falls.
- **A shift that suits several count-decided functions is a coincidence until the exact ones agree.** MapWindow::CreateStalkLines,
  PyEmbed::SaveModuleState and AIManager::UpdateAI are each exact with 14 to 20 more declarations at the top of their file, which looks
  like one header short of the original's. It isn't: every header the three share is also read by ObjectGroup, Nebula and
  MultiplayerWindow, whose exact functions no such shift keeps. Scan the exact count-decided functions of the units that read the
  same headers (`ctxscan.py --top`) before looking for a missing header.
- **The declaration count is not what holds the register walls:** `ctxscan` over every open register-wall function
  (392, k = 0..63, above the definition and at the top of the file) found more than one byte state in only 7, and an
  exact state in only three, all listed in `config/declaration_sensitive.txt` (PyEmbed::SaveModuleState and
  NiMultiTextureProperty::CreateClone, exact since a wrong include left its header, WeaponSystem_GetTargetList exact). Don't scan a register wall for a count again
  unless a header change is seen to flip it; start from `tools/c2order.py` and `c2trace --regs` instead.
- **A unit's registrations and unrelated includes seldom move its functions:** making DamageVoxelGrid's,
  TorpedoGraphic's and TGModelManager's `_$E` registrations equal retail's run in count and order (NiPropertyState.h
  forward-declaring its fifteen property classes as Gamebryo's NIPROPERTYSTATE.H does, unit includes reordered) left
  every open function there byte-identical, register, control-flow and inline walls alike (TorpedoGraphic's
  constructor still inlines NiProperty::SetField and SetBit where retail calls them). Don't chase a frame, register
  or inline wall through include sets unless the included declarations change something the function uses (an
  inline body, a member, a signature); the only context effect seen is the declaration count above
  (NiMultiTextureProperty::CreateClone's reloads: exact without the include whose registration retail lacks).
- **NiTListBlock's inlined constructor operand order (`items[...]` base/index) is compiler state, not source:** retail
  shows both orders for the same template, even within one loop (LensFlare, CameraMode::UnSerialize,
  OptimizedFireScript's constructor), and it flips per caller. The lineage pointer walk (Gamebryo 1.1.2 CreateFreeMem's
  `item = &items[i]; item->next = item + 1`, which breaks 11 exact functions) and four index spellings were A/B'd over
  six units; the current spelling matches the most sites. Park the near misses as compiler state
  (OptimizedFireScript::OptimizedFireScript 0x481CC0
  *(open)*; LensFlare::UnSerialize 0x4E2E30 and OptimizedSelectTarget::OptimizedSelectTarget 0x48A340 are exact now), unless a real spelling of the function
  itself changes the numbering: CharacterClass::UnSerialize (0x66E220) matched once its random-animation loop indexed
  the member array directly instead of through an array local (one symbol fewer before the site), and
  CameraMode::UnSerialize (0x41F350) is exact only through a comparison written `0 <= i`, MATCH-PENDING.
  The base is the operand the commutative sort puts first (docs/c2-backend.md, "Base and index of a two-register
  address"): the `size * 12` temporary against the load through the block pointer's temporary, compared by hash
  (`(n << 6) & 0xFFFF` against `7 + ((m & 3) << 14)`), so the order follows the two temporaries' descriptor numbers,
  which the back end hands out with reuse of freed ones. `c2trace --addr` prints the comparison and the shifts that
  flip each site: LensFlare::UnSerialize and NiRender::NiRender flip alone with one or two descriptors more or
  fewer before the block; CameraMode needs a shift between two of its own sites; the constructors' loop stores (OptimizedSelectTarget, OptimizedFireScript) need the
  induction temporary numbered past 1024, by amounts no single shift gives. No one NiTList.h change fits them all;
  each is the function's numbering. NiBezierTriangle/NiBezierRectangle::TessellateAdaptive, which needed one descriptor
  less and one more respectively before their store loops, closed once the NetImmerse headers took the SDK debug
  copy's text: a NetImmerse function's numbering moves with proven header text, never with probes.
- **A member array's loaded pointer is a late temporary, so it sorts before an inline's named index:** in an inline
  bit or element test through a member (`piece->removedTriangles.IsSet( i )`), the load of the block pointer gets a
  temporary numbered after every inline local (ClipToGrid: #891 against IsSet's `byteIndex` #769), and the sort puts
  it first (`[eax + esi]`). Reaching the member through a pointer or reference local of the caller (`DamageBitArray
  *removedTriangles = &piece->removedTriangles`), a symbol numbered before the inline, flips it to retail's
  `[esi + eax]` without touching the shared inline (MetaSurfacePolygonizer::ClipToGrid 0x4BA250, exact). Nothing but
  the bytes shows such a local, so the function is MATCH-PENDING R17 unless the function's own file holds the object
  that way elsewhere.
- **An inlined NiTMap::GetAt on a static table pointer** loads the table into a scratch register and then copies it
  when the static is itself a register candidate (several reads in the caller: TGEvent's `objectEventTable`), and
  straight into the saved register when it is not (TGObject::GetTGObjectPtr). Not a header lever: TGEvent's
  Add/RemoveObjectReference(s) (0x6D5850, 0x6D5A80, 0x6D6320) are decided by their own reads of the static.
- **`SetName`-style string setters** ( `if ( n != name ) { delete name; name = NULL; name = new ...; strcpy }`): a
  named local for the new buffer restores retail's ESI/EBX allocation but moves the member store after the copy;
  storing first brings the swap back. What closed it is a register-priority count, not the buffer: `c2trace
  --why-retail` shows the name argument must pop before `this` (gap 2), and a single-use `int length = strlen( n )`
  before the `new` is one more candidate live in that block (+2). SetFloatVarEvent::SetName and
  ExplodeParticleController::SetSceneRoot are exact that way, MATCH-PENDING R17 in config/exceptions.md (nothing but
  the priorities shows the local); the twin EnergyWeaponProperty::SetFireSound matches without it.

- **What the open "register" walls are, measured.** Two censuses over every open function carded or read as a
  register wall. `c2trace --why-retail` (card group `why-retail-census`) finds a pop-order constraint in 29 of 306:
  a shifted compile is exact for 8 and better for 16, each gap on its card. Its note `no candidate X holds <reg> in
  the unforced run` on the others says only that X sits in another register in ours, not that the value is missing.
  `tools/missingvalue.py --census` answers that question from the two disassemblies: in about three quarters
  (230 of 298) every value a callee-saved register holds on one side pairs with one on the other (the same values,
  assigned or ordered differently: the stop rule's residue once no pop-order constraint follows); in the rest retail
  holds a value ours has no saved-register value for, or only ours holds an extra one. Those are candidates for a
  source question, and the first lane over them showed which kind pays: a value TAKEN BEFORE A CALL OR A BRANCH (an
  address, a call's result, a member float) was a named local or a statement in another place (TGTraceStream::
  SetOutputs exact; DamageableObject::BreakOffPiece, TGNetwork::HandleConnectMessage and RadarScope::Update
  raised), while a constant held in a register and a member ours reads again were the compiler's pick each time (the
  same number of uses on both sides). The tool prints each value's lifetime, the form it has in ours and our lines,
  and `build/missingvalue/census.txt` groups them by signature. Run `missingvalue.py <addr>` before any priority
  work on a register wall, and check its pairing against retail's disassembly: it reads registers, not meaning.

- **A small priority gap between `this` and a local can come from the block graph, not from a reference.** An early
  `return member;` at the end of one arm, against an `if` / `else if` that falls through to one shared return, changes
  the blocks the allocator sums. OptimizedAvoidObstacles::CallPreprocessingMethod (gap 1 by `--why-retail`) is exact
  with the single exit its script has (`Update` returns `eRet` once). Check the script, the lineage or a sibling for
  the exits before looking for a reference to add.

### Walls that are bounded: x87

- **x87 operand order and scheduling.** `fadd`/ `fsub`/ `fmul` operand order, where a spill lands, whether a value
  stays on the FPU stack. Try the levers of "x87 operand order" (x87.md) and a named local once; then park. A stray FPU
  value ( `fld a; fld b; fadd st(1) ... fstp st(0)` against retail's `fld a; fadd b`) is the same residue
  (STToggle::GetDesiredSize; STTopLevelMenu::PlaceTitleRow closed with the member read into a named local
  `top`, a copy retail shows as its own instruction: x87.md). An x-only flip in a commutative `a + b` (retail
  `fld right; fadd left`) survives every operand-order spelling tried (PlaceByDirectionMode::GetLookAtPosition's
  `position += fraction * movement` *(open)*) but moves with the numbering before it (x87.md, "A flip on the x
  component alone of a vector sum is the symbol numbers modulo 8": PlacementWatchMode::Update closed that way), and
  ViewScreenNode::ProjectPoint's closed with its viewport accessor read at each use: try the operands' real spellings
  first; only the x term's order differs in
  `( boxMin + boxMax ) * 0.5f` and `R * ( c * s ) + T` (MetaSurfacePolygonizer::AddVolume). The Eberly box tests (OBBNode
  0x4662C0, 0x466510) closed once written as Eberly's library writes them: each `|cross . axis|` stored as a float
  into an array element (`absCrossDot[i] = (float)fabs( ... )`) and the right-hand side into one `rhs` local, then
  `if ( absCrossDot[i] > rhs )`; the face tests' dots as `direction.Dot( axis[i] )` (this the line, not the axis).
  A named rhs alone, nested ifs, `&&`, reversed compares and swapped products had failed.
- **Processor Pack reciprocal is a division per component:** retail's `fld 1.0; fdiv st(1); fstp [m]; fstp st(0)`
  is the Processor Pack back end turning three divisions by one named float into a reciprocal of its own, not a
  `1/scale` in the source: Gamebryo 1.2.2's `worldVel.x = worldVel.x / fThousandUPM;` per component closed
  NiListener::Update and NiSource::Update (NiMilesListener/NiMilesSource::Update). operator/, `*=`, a named scale and
  four operator/= forms all fold into `fdivr [1.0]`.
- **FPU copies without a known spelling:** the subsystem group, where retail copies an unnamed one-level value
  (conditionPercentage, condition, powerPercentage, a property's radius) through fld/fstp before a call
  (ShipSubsystem::IsDisabled, PhaserBank, PulseWeapon, ImpulseEngineSubsystem, PowerSubsystem::AddPower, the weapon
  properties' piece builders), and a long-lived local copied through the FPU (STFillGauge::RoundToPixels,
  STFileMenu::Refresh). A value that comes through two inline levels (or a named copy) is copied with fld/fstp:
  IsDisabled, AddPower and RoundToPixels are exact through an invented second level (a named local inside the
  accessor), marked `(invented)`; the copy is retail's own instruction, so they count as MATCH (docs/rulings.md,
  "Invented helpers and invented text"). In a function with a destructor object only `return ( x );` or two levels give
  the copy (x87.md, "Three kinds of float accessor"; EngPowerCtrl::HandlePowerChange). fld/fstp argument
  pushes into a call whose value is returned are such accessors too, not a missing `return`: the three CreateFromTheme
  functions are exact with `return Create( ... )` and TGUITheme's scale getters returning `( x )`.

### Walls that are bounded: control flow

- **Loop rotation** (retail tests at the top where this build tests at the bottom) and **tail merge** of shared return
  blocks: try `while ( true )` against `for ( ;; )`, `if/else`, a flag, a `goto`-free early return; then park. An early
  `return NULL` joining a shared epilogue with every register saved up front is not a reason to park:
  GraphicsMenu::GetResolutionMenu, once parked on it, closed when its counter was incremented inside the `if`
  (control-flow.md, "A false branch that jumps past the increment"). Not a wall either: a value computed before a NULL test that ours sinks below
  it is a statement placed by the region rule (an if/else assignment where ours had `state = depth != 16`;
  GraphicsMenu::UpdateToggles; docs/rulings-cases.md, "a proven compiler rule").
- **A header change is measured at main's path too.** A slot's whole-tree build can lose nothing and the merge still move
  DisableGlossMaps (next entry): say so when a header lane reports that nothing moved.
- **A branch target that flips with the checkout path or a header name, not with the source** (DisableGlossMaps,
  0x45CD20): the same instructions, one conditional branch threaded one step further on one side (a loop's back
  edge to the block behind an inlined bounds test, against the test's own `jcc`). The back end's jcc threading keeps
  the last (branch, label) pair it retargeted by address and never clears it, so a function whose first chain
  retarget reuses the previous function's tuple addresses is refused it (docs/c2-backend.md, "The threading memo and
  the path's length"). Recognise it: the flip follows the path's length or the length of header names, while
  `c2imm` shows immediates, ids, pops and frame list unchanged and unused `extern`s or `typedef`s don't move it.
  Measure it: `python tools/c2memo.py <unit>` prints each check (`SKIP` is the refusal) and `same-shape` pairs;
  `--force <addr>` forces the coincidence and says whether the bytes change; `--all` lists every function at risk
  (six on the current tree: the `Enable*`/`Disable*` tree walks of ModelHelpers and LODModel). No source spelling
  holds it: retail's state is the retarget done, which the original build got without anything to reproduce. Park
  it with the note, never with a dummy declaration or a path. DisableGlossMaps is exact or 99.9 by the checkout's
  path and the tree's header names, and is listed in `config/declaration_sensitive.txt` for that.
- **NiTArray RemoveAt's out-of-line copy** keeps `setne; test` where this build folds it into the branch
  (NiKeyframeManager::Sequence destructor) *(open)*. {asm: setne; test}

### Walls that are bounded: dead code

- **Dead stores retail keeps** (SetClass::PostFixUp's loop counts, `_realloc`'s frame slot): an empty stand-in is
  MATCH-PENDING, never counted. The real fix is the macro or local the original had (SetClass::PostFixUp and
  DumpCollisions closed with a release-empty trace macro). Values the original built and never used (a TGString
  local, a discarded GetCurrentResolution) are real code: keep them with `// BUG:`.
- **A comparison of a value with itself folds, and takes its load with it.** VC6 at /O2 folds `p->x - p->x`
  (one pointer on both sides, for instance `items[middle]->Compare( items[middle] )`) to 0 and removes the dead
  load, so a binary search over it compiles to "the first probe hits" (`dec; js; sar`) with neither the key nor the
  element read. Retail's unreferenced TGSortedList<TGNetPlayer,int> overloads at 0x401880-0x401D50 have that shape:
  a body that reads none of its arguments needn't compare against a constant.
- **A count-sensitive function can be so in the original: compare the demo's copy** (stbcdemo.exe). OptimizedSelectTarget's
  constructor differs between the demo and retail in two swapped reloads only (0x488AD9, 0x488ADD), which are our two
  states, so its source is right in both and no stable spelling is the original's.
