# Levers archive

Entries moved out of the levers (docs/levers/) because they no longer apply, were superseded, or recorded a one-off. Kept for the
record only: workers and tools don't read this file. Each entry keeps its original text, under the reason it moved.

## one constant of one unit (MapWindow), matched; the general rule is the `.rdata` constants entry

- **The game's own `1.0f` timer delay at 0x88E5F4** is a named unit constant, not the merged 1.0 at 0x888860
  (MapWindow's periodic update interval).

## a one-time identification of the CRT library members, done

- **LIBCMT.LIB members match retail with relocations masked:** that named 56 CRT routines at once. Byte-identical
  pairs need object layout or relocation targets to resolve.

## superseded: the inline `const TGPoint3 &` overload (Spelling section) closed these wrappers

- **The SWIG wrappers that pass a `TGPoint3` to a `const NiPoint3 &` method** (eight: ShipClass SetImpulse, SetSpeed,
  SetTargetAngularVelocityDirect, TurnTowardLocation, TurnTowardDirection; ProximityManager::GetNearObjects; the two
  property SetOrientation): retail copies the point into a frame temporary, passes its address, and pushes the float
  argument through fld/fstp, so one inline level sits between the wrapper and the out-of-line method. Tried and
  failed: an explicit temporary in the wrapper (fixes the copy, leaves the float), an inline overload taking
  `TGPoint3` by value (chosen, but not inlined under `/GX`), an inline overload taking `NiPoint3` by value over a
  pointer method (worse, and it moves ShipClass's own callers). The wrapper bodies are generated, so the answer is in
  the declarations.

## superseded: one decorated name may bind one address per unit (`@unit`), and both copies of NiPointer<NiAVObject>::operator= are annotated that way; the entry on annotating every unfolded copy holds

- **Never annotate a name retail emitted at two addresses** (NiPointer<NiAVObject>::operator= at 0x416FA0 and
  0x46C4E0): one decorated name binds one address, and the callers of the other copy turn DIFF.

## done: NiPoint2.h declares operator-

- **Open: NiPoint2 lacks `operator-` (out-of-line copy 0x4BAF80, beside `+` 0x4BAF50 and `*` 0x4BAFB0)**; four
  MetaSurfacePolygonizer drafts spell it by components until NiPoint2.h has it.

## done: the map at 0x68 is NiTMap<__int64, DamageVertexIndices>

- **Open: MetaVolumePolygonizer's map at 0x68 holds six unsigned shorts, not an NiPoint3** (SetValue 0x4C3D60 copies
  three dwords; readers stop at 0xFFFF). The retype renames NiTMap.h's instance annotations and blocks 0x4BE640,
  0x4C2F80 and ~MetaVolumePolygonizer (0x4BD4D0).

## superseded: the shared NiLightLoadRecord level (inline.md, "The inline budget", the load-record entry) is the general rule for the lights' CreateObject

- **An empty `XLoadRecord : public NiDynamicEffectLoadRecord {}`** with `stream.SetLoadRecord( new XLoadRecord )`
  gives retail's CreateObject for the lights.

## one-off negative result for one function, with a score snapshot; the try belongs on the function's card

- **Out-of-line Replace*Anim(NULL, 0, NOINTERP, true) three times** is not the inline `ClearData` (50% vs 79%)
  (TGAnimationEntry).

## settled: EngPowerCtrl::MoveSelection matched by writing each direction's branch whole (control-flow.md, the VC6 merge entry)

- *Wall:* two branches ending in the same `SetFocus( child, true ); return;` get one merged tail in this build
  where retail keeps both (EngPowerCtrl::MoveSelection *(open)*).

## stale: TGTimerList's constructor and destructor now match defined in retail's order, not last in the file (from inline.md)

- **TGTimerList's constructor, destructor and ResetTime matched only once defined last in the file,** where retail
  calls them out of line from their own unit. Order alone doesn't stop VC6 expanding a later function (above), so the
  cause is open: the move changes the budget of the functions it passes.

## done: the three RegisterClasses matched once TGEventHandlerObject's classTables was read directly (user's ruling), a one-off (from inline.md)

- **RegisterClasses' SetAtGrow budget:** spelling parent tables as `&P::classHandlers` instead of `P::GetClassTable()`
  moved UtopiaModule::RegisterClasses *(open)* (53 out-of-line SetAtGrow calls against retail's 51): retail spends
  fewer inline sites per link than the all-accessor form. Lead for InterfaceModule and TGUIModule's RegisterClasses
  too.

## stale: its only example, NiTriShapeData::LoadBinary, now matches; no other case recorded (from walls.md)

- **Instruction selection** `add eax,eax` versus `shl eax,1` (NiTriShapeData::LoadBinary): no source lever known.
  {asm: shl eax, 1}

## one-off fix, done: the stub-ownership rule (statics.md, "A stub's owner is the unit whose `.bss` its stores land in") and `statics.py place-all` cover it

- **Check kept stub annotations against the DATA in their store range:** several UI units were annotated one unit
  late (STRoundedButton/STSaveDialog, the STTargetMenu..STWarpButton chain).

## superseded: x87.md's "A second copy shared across units is a division by a constant" explains this case (Blink divides by 1000.0f, so the if-clamp in CharacterClass::Update no longer moves its referent)

- **A function that loses its match with unchanged source after a neighbour is added** can be a shared float constant:
  a ternary clamp `x < 0.001f ? 0.001f : x` in the new function pooled its constant where an `if` clamp did not, and
  moved the neighbour's referent (CharacterClass::Update against CharacterClass::Blink).

## superseded: the CalculateRoughDirection family matched with the return converted explicitly and `direction =`, not a named result and a new local; inline.md's no-NRVO entry keeps the mechanism (from inline.md)

- **The named-result spelling of the CalculateRoughDirection family:** `TGPoint3 result = rotation * TGPoint3(
  direction ); return result;` gave retail's copy of the operator's temporary into the return slot, and the second sum
  went into a new local rather than `direction =` (no operator= site). PulseWeapon's and PhaserBank's matched with
  `return TGPoint3( ... );` and `direction =` instead, and TractorBeamProjector's now uses the same.

## superseded: walls.md's frame-slot entry now gives the packer as read from C2.DLL (docs/c2-backend.md, "Frame layout"); the size-first sort and the reversed ties were measured from outside and are not what the packer does (from walls.md)

- **How VC6 SP5 orders frame slots** (scratch compiles, /O2 /GX): memory locals go by size (smallest nearest esp),
  then by reference count (most first; a read-modify-write counts 2), and equal counts keep the order in which the
  locals were FIRST REFERENCED in code (arguments are evaluated right to left, so the last argument's local comes
  first). Declaration order alone moves nothing. In frames over 0x80 bytes equal-count ties come out reversed. Read
  retail's slot order as first-reference order and use counts: a swapped pair means one more or one fewer reference,
  or another first use (WeaponsDisplay::UpdateWeaponTargeting: `localTarget` had 5 references in ours, 4 in retail's;
  CanHitTarget's output direction was a local of its own, not `localTarget`, and the function matched).
- **Struct-local stack order isn't declaration order:** reordering twelve declarations
  (STFileDialog::CreateScreenshotArea) or struct locals (ProximityManager::AddObject) never moved VC6's slot layout
  (both *(open)*). The packer places locals in the back end's creation order and, past 0x80 bytes, re-sorts by
  references per byte (docs/c2-backend.md, "Frame layout"): read `c2trace --frame` before reordering anything.

## merged: the c2trace window entries of inline.md (three entries on `--whatif site`/`own`) are one entry now, "`c2trace --whatif` turns an inline wall into a window"

- **`c2trace --whatif site=N,+1` applied several times** turns "which inline went out of line" into a count of sites or
  tuples (TractorBeamProjector::Fire *(open)*, DisruptorGraphic, TacWeaponsCtrl); above 500 own cost the budget is
  twice it.
- **Run c2trace on register-classed walls first:** several are inline-budget walls (one callee's call count differs);
  `--whatif own=+-N` gives an exact window to aim spellings at (PhaserProperty::Unknown686960). Free accessor sites
  still count in the "sites not yet visited" divisor, so removing them changes nested shares: keep the site count when
  trimming cost. A spelling chosen only to land in the window, where the family writes it otherwise, stays MATCH-PENDING
  (PositionOrientationProperty::CreateAxisLines's `!( i % 2 )`).
- **Bound the spelling search with `c2trace --whatif own=+N` first:** CreateSurfaces needed its own cost in 533..568
  (below, operator='s share misses; above, SetAtGrow inlines), which picked the candidate spellings before any compile.
  The window only narrows the search: a spelling inside it still needs its own evidence.

## superseded: 0x407DD0 is annotated as `~NiPointer<MetaVolume>` (Game's copy, beside its `??_E` 0x407D60) under the one-address-one-name ruling, and its users, DamageableObject::InitObject among them, match (from data.md)

- **Seven EH vector-iterator calls pass 0x407DD0 as the element destructor** (a `~NiPointer` copy, from
  NiTArray<NiPointer<T>> `??_G`, `??1` and SetAtGrow). Never annotate a per-type `??1NiPointer<T>` copy there: it
  repins the referent and breaks matched users (DamageableObject::InitObject, ~MetaVolumePool).

## contradicted by its own example: GlowRenderer::Create matches with `delete glow; return NULL;` written at each failing site (from control-flow.md)

- **One shared `delete; return NULL` at the end is a `goto fail`, with the success part in a block;** section locals
  left unbraced live to the end, and retail's end-of-function NiPointer releases and frame size show which sections
  had no block (GlowRenderer::Create *(open)*).

## its only example matches without such a temporary: AvoidObjects names its vectors, `NiPoint3 away` and `NiPoint3 cell` (from locals.md)

- **A temporary bound to a const-reference argument shares its slot with earlier block locals; a named object with a
  destructor doesn't:** retail's smaller frame points to the temporary (OptimizedAvoidObstacles::AvoidObjects
  *(open)*).

## rewritten in locals.md: GlowRenderer::Create matches with an index, `int source`, not a pointer

- **An induction register set up apart from the loop's own and stepped at its use is a pointer of the source's:**
  `NiPointer<NiImage> *source = glow->images; ... SetImage( *source++ );` where retail increments at the use, and
  `SetImage( *source ); source--;` where it steps after the inlined `operator=` (`*source--` steps before it). One
  pointer shared by two loops costs a frame slot: each loop has its own (GlowRenderer::Create's pass loops *(open)*).

## wrong: every retail caller with a non-constant scale shows the test, so it is the inline's (rewritten in lineage.md)

- **Where the copy calls through a wrapper retail's bytes contradict, keep retail's:** AnimOnly's NiAVObject::SetScale
  carries a sign test (`assert( scale > 0 ); if ( scale > 0 ) ... else -scale`) that BC's SetScale lacks (its callers
  match a plain store), so the particle step keeps the explicit `growFade > 0.0f` branch retail shows at the call.

## superseded: FeatureCollector::SetVert matches with the difference written at both uses, no local at all (rewritten in locals.md)

- **A temporary reduced in place moves the other arm's registers.** `slot = index - vertexCapacity; block = GetAt(
  slot / VertPool::SIZE ); slot %= VertPool::SIZE;` in place of a separate second local made the in-capacity arm of
  FeatureCollector::SetVert *(open)* retail's (index in eax, capacity in edx): one local fewer changes the numbering
  of the rest.

## contradicted by its own example: TractorBeamProjector::CalculateRoughDirection matches with `direction * cosf( height ) + up * sinf( height )` (from locals.md)

- **A scalar-first `s * v` on a returned TGPoint3 temporary opens no EH state where `v * s` (the member operator on
  the temporary) does:** TractorBeamProjector::CalculateRoughDirection's height sum `cosf( height ) * direction +
  heightSin * GetProperty()->GetOrientationUp()` (PhaserBank's order) took retail's EH states *(open)*.
  Not universal: GetBeamOrigin's `10.0f * forward` stayed byte-identical.

## superseded: both constructors have `int` indices now, and TractorBeamShape's is exact with the corners written out in each store

- **A 16-bit index into an `unsigned short` index store keeps its multiply:** when retail reloads spilled values as
  words (`mov dx, word ptr [esp+N]`) and keeps `ring * n` as an `imul` each pass where ours strength-reduces it, the
  index locals are `unsigned short` (PhaserBeam::PhaserBeam, TractorBeamShape::TractorBeamShape, both *(open)*). A census of signed/unsigned jumps, movsx/movzx and 16-bit operands, ours against retail, finds
  these sites over every DIFF function.

## superseded: the budgets of both agree with retail's now; what is left of the two functions is EH states (walls.md)

- MetaNebula::CreateExterior (0x59A2C0): ours expands the last `~NiPointer<NiVertexColorProperty>`'s DecRefCount
  (nested budget 68, cost 66), retail calls it. Retail's nested budget there was below 66: three or more budget
  units more were spent before that site in retail, or one site fewer remained (a smaller divisor makes the last
  share larger, not smaller). The material-thunks dip (99.5 -> 98.3) fits: the SetChanged level changed costs before
  the last site.
- PhaserGlow::PhaserGlow (0x4E60C0): own cost 1550, budget 3100, 51 sites; ours gives the first NiBillboardNode
  constructor's nested SetMode -> SetField a share of `3025 / 51 = 59 >= 50`, so it is expanded; retail calls
  SetField (0x4D4F90). Retail's share was below 50, which needs a smaller own cost (a budget under ~2550: own cost
  below ~1275 or the 1000 floor) or more than 60 sites. Retail also calls `NiPoint3()` and NiColorA constructors of
  cost 20-56 at depth 2-3 that ours expands for free; a free (cost <= 40) callee fails only on depth, the 35000 total,
  or an argument mismatch, so those are depth limits: an `inline_depth` lower than ours in effect where the
  NetImmerse inline functions holding those sites were defined, or a different IL shape (the site not being a direct
  call).
