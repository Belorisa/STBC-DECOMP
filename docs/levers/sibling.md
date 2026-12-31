# The demo build as a second compile

`stbcdemo.exe` (2002-02-09, `tools/sibling.py`) is the same source tree compiled two months before retail with the
same compiler and linker. Paired function by function, it is a natural experiment on which walls the function's own
source decides and which ones its unit's context decides. Read `README.md` for how entries are written.

## The demo build as a second compile: frame and register flips

### The demo build as a second compile: what a flip looks like

- **A context flip is a pairwise exchange, nothing else:** the same instruction sequence and frame size, with two
  spilled locals' frame slots exchanged and the callee-saved registers that load them exchanged with them, or one load
  scheduled one instruction away. GraphicsMenu::ChangeDisplayMode (0x554040: slots 0x20/0x40, EBX/EBP; exact in
  main's build, listed declaration-sensitive),
  MapWindow::CreateStalkLines (0x500F50: slots 0x18/0x1C, EDI/EBP; a match once its loop was corrected, so the flip was a
  symptom), MultiplayerWindow::SelectServerHandler (0x506200:
  slots 0x30/0x34 and 0x40/0x44, EDI/EBP), OptimizedSelectTarget's constructor (0x4888A0, exact today, listed declaration-sensitive: one `mov edx, [esp+0x1C]`
  before or after the `add esp, 4` of an operator delete). A diff with other instructions, another frame size or
  another call set is not this wall, even if part of it is a slot swap: CreateStalkLines also called the NiPointer
  constructor out of line where retail doesn't, and that part was source. `tools/sibling.py flips --all` classes every
  annotated pair; `decomp.flip_kind` reads ours against retail the same way but also masks member displacements.
  {asm: mov edi, dword ptr [esp + 0x18]; mov ebp, dword ptr [esp + 0x1c]}

### The demo build as a second compile: what triggers a flip

- **The trigger is a declaration the unit sees, not the unit's code:** in three of the four flips (GraphicsMenu,
  MapWindow, OptimizedSelectTarget) every other function of the unit, its string literals and its static stubs are
  byte-identical between the builds and the unit spans the same number of bytes; only declarations that emit no
  code in that unit can differ. Across all 907 units, the 29 whose own code changed between the builds hold one
  flip and the 878 unchanged ones hold three (one in four flips by chance would land in a changed unit 25% of the
  time): an edit elsewhere in the unit is not what moves a function. This matches the A/B results in our own tree,
  where the same functions flip when a header gains an inline, a static member or an include and nothing in the unit
  changes (walls.md, "Frame-slot and register order that flips with the declarations a unit sees").
- **Only large functions flip:** of 22,575 paired written functions, 4 flip, all between 1036 and 1770 bytes: 4 of
  the 337 functions of 1000 bytes or more (1.2%), none of the 22,238 smaller ones, although declarations changed
  between the builds in widely included headers (TGNetwork's layout, used by 24 units' 27 large functions). A tie
  between two locals of equal weight needs many spilled locals; a small function's register wall is a spelling
  (locals.md) before it is context. Don't park a function under 1000 bytes on the declaration-sensitive reading
  without an A/B that flips it with a header change alone.
- **The four flip units share an include chain in this tree:** all four reach UtopiaApp.h, UtopiaModule.h,
  TGApplication.h, NiApplication.h, PyEmbed.h and TGEventManager.h (95 of 907 units include UtopiaApp.h; all four
  flips landing there by chance: 1.4%). The binary doesn't show which declaration changed: UtopiaApp's and
  UtopiaModule's constructors are identical in both builds, so it was not their member layout. The include sets are
  this tree's reconstruction, so the chain is a lead, not evidence of the original's includes.

### The demo build as a second compile: what it predicted for open walls

- **Large frame/register walls in that chain are the first context candidates:** when measured, about one open
  register wall in eight read as the same instructions with only frame slots and registers moved, and one in four as
  one schedule shift. The large ones of the first kind were CharacterClass::UnSerialize (0x66E220),
  OptimizedSelectTarget::OptimizedSelectTarget (0x48A340), OptimizedFireScript::OptimizedFireScript (0x481CC0) and
  NiOBBox::TestIntersection (0x829860); the first three sit in units of the UtopiaApp.h chain. The reading is not
  proof, and it doesn't rule out the body: CharacterClass::UnSerialize matched from its own statements (the member
  array indexed directly, walls.md's NiTListBlock entry), NiOBBox::TestIntersection from the lineage text (x87.md),
  and two of the same reading outside the chain likewise (NiBezierPatch::CreateSets 0x832C30 from its SDK debug copy,
  lineage.md; NiBezierTriangle3::CreateTriangle2). The two constructors are NiTListBlock operand-order walls (walls.md)
  that flip per caller *(open)*. Smaller walls of the same
  reading, and walls in units outside the chain (under a third of them were inside it, against 45% of all written
  functions), are not predicted by the demo: work them as spellings first.

## DamageTool's decorated names as signature evidence

### DamageTool's decorated names as signature evidence: what they settle

- **A DamageTool copy byte-identical to retail's settles the signature, not the body's spelling:** the types, const,
  references and the template behind a function retail can't see (NiTSimpleList<NiPointer<NiProperty> >::Remove is
  DamageTool's 0x438770, byte-identical to retail's 0x498250). A copy that differs (the damage code's Clip, Build,
  SetUpSceneGraph, ProcessTri's parameter counts) is an older revision: take nothing from it without retail's own
  pushes, `ret N` or loads. Making `this` const or non-const can move a body's registers in this tree even though the
  original's const-ness is proven. The proven signature goes in all the same (docs/rulings.md, "Merge acceptance"): a match it
  costs says the body differs from the original's somewhere, or that other headers still do. NiTriStrips::GetPickInfo
  (0x80EF80) matched only as const once and is exact non-const, as DamageTool has it, since the headers around it moved.

## A later build of the same framework

### A later build of the same framework: read its loops, not only its helpers

- **SWON's Tesla_pt.exe (docs/evidence.md) shares TG's core.** The bytes never compare (VC7.0, debug), but the plain spelling of a
  counterpart's loop is often exact in place of ours: a table indexed by record (TGLocalizationDatabase::BuildEntries), a range check
  written in the loop (ProximityManager::UpdateEntryBounds), float arrays, a reused loop variable and a named radius
  (ProximityManager::GetLineIntersectObjects). Replace what is ours and not the counterpart's, statement by statement.
- **It has the framework's templates out of line, so they can be read as typed:** TGSortedList's GetItem, Find, Remove and RemoveAt return
  early on an empty list (0x87A380, 0x87A410, 0x87A4E0, 0x87A6D0, 0x87A7B0), which closed _wrap_TGNetGroup_Validate after 23 blind texts.
  Our `if ( items != NULL ) { ... }` under a caller's `!items` made two expressions, `!= 0` and `== 0`, of one test. Where retail's bytes
  disagree they win (its Insert searches by halves, retail's from the front).
- **`X::Create` passes the file and line to operator new there** (0x8A27F0, 0x8A2630, 0xD618F0), which is a debug build's form and not retail's:
  retail's operator with them (0x718CD0) has no caller and no address taken, the plain one (0x718CB0) serves every creator. Refused by
  the user for ShipClass::SetupProperty *(open)*, whose call verdicts it would give.
- **Its asserts and error messages name members, classes and functions** (`m_kObjectInfoList.FindIndex(pObject) == -1`, "TGTimerManager::TGTimerManager: ERROR: ...
  new TGTimerQueue."). Take a name only from the counterpart with our function's statements. A message printed by a shared failure helper may
  name the helper and not its caller (LoadBuffers), and a label in a table is not proof of the constant's name (TGANIMATION).
- **In a debug build a missing constructor call on a three-float local means a `float[3]`.** `&&` and nested ifs look alike there.
- **What it lacks:** NetImmerse, UI frames, icons, batches, animation, network, stream vectors, config mapping, directories. Its sound, music,
  paragraph, button, font and socket code is rewritten: no names there.
- **Setters show in its constructors.** Where retail keeps stores through an embedded object ahead of stores through `this`, look for
  setters there and try all of them together: one alone changes nothing (ProximityManager's constructor, 0xADD4D0 and 0xADD520).
- **It holds the original names of address-taken and aggregate locals:** a function built with stack checks passes a descriptor
  (`lea edx, [table]`: count, then offset, size and name of each) before it returns. Scalars whose address is never taken aren't listed.
- **Its camera, input, AI manager and icon code is another design,** and its OBB, physics and projectile code has no counterpart of our
  drawing, tree, collision response or shield code.
