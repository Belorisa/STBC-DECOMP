# Locals and evaluation order

Named locals, declaration order and evaluation order: what moves loads, frame slots and register choices. A wall
reported as `register` starts here or in x87.md; the order to check things in is [triage.md](triage.md), and
`tools/framemap.py` says first whether the frame is in question at all. Read `README.md` for how entries are written.

## Locals and evaluation order

### Locals and evaluation order: named locals and call order

- **A one-use local can give way to a variable that is there,** where its name fits the value: a second lookup assigned back
  (`dialog = ...FindMainWindow( ... );`: OptionsWindow::QuitHandler), an object held in the variable before its cast
  (STTargetMenu::RestorePersistentTarget), the next size in the size variable that is free (BinaryVoxelizer::Finalize).
- **`mov [p], r32; mov r8, r8'` and a store of r8' means the source reads `*p` again** after storing it (TGMessage::BreakUpMessage,
  0x6B88D0). `c2trace --temps` shows the byte's own pick. When a card calls a right form worse, look for a second residue first.

- **An argument loaded into a callee-saved register before another argument's call and pushed after it** was a named local, and so was
  the call's result (SetClass::Serialize, 0x414A49 and 0x414A51). The effect can be the place of a far block.
- **A load from a slot the function never writes, or from a parameter's home, can be an uninitialised local:** drop our initialiser and
  look for the arm that sets it (MultiplayerWindow::StartGameHandler, 0x504A9C; ImageManagerClass::FindDetailPath).
- **The last push of a constructor call is its first parameter:** read which of two equal lookups is which from the pushes
  (TacWeaponsCtrl::CreateTorpedoesPane, 0x54842D and 0x548431).

- **A value cleared between a call and the test of its result (`call; xor ebp, ebp; test al, al`) is a hit test kept in a
  bool local** with the clear as its own statement before the `if`: `bool intersects = Test( ... ); Record *record =
  NULL; if ( !intersects ) continue;`, NiTriBasedGeom::FindIntersections' pick shape. Testing the call directly with
  the clear after it, or the clear before the call, hands the register the clear needs to another value for the
  whole loop (OBBLeaf::FindRayIntersections, FindSegmentIntersections: 65 to MATCH). {asm: call; xor; test al}
- **An accessor's result tested for NULL and then read through is a named local when retail reads through the
  tested register** (`lea eax, [edi + 0x28]; test eax, eax; je; mov eax, [eax + 8]`); calling the accessor again
  reads the member from the owner instead (`mov eax, [edi + 0x30]`), and the zero register and the leaves' shared
  tails follow from it: `TGPlayerList *playerList = network->GetPlayerList(); if ( playerList == NULL )`
  (GameSpy::PlayersCallback). {asm: lea; test; je; mov}
- **A member read retail makes between two calls of one argument list is a named local:** `long id =
  object->GetObjID();` after `char *className = object->GetClassName();` puts the ID load before GetObjType and moved
  the list position to a stack slot as retail has it (TGObject::FixUpLoadedObjects); the same pair, `long id =
  GetObjID(); char *className = GetClassName();`, holds the ID in a block-local callee-saved register across the call
  (STMenu::FixUpPointers). A call's result named before a virtual call that takes it ( `HDC dc = BeginPaint( ... ); if
  ( app->OnWindowDraw( dc ) )`, the lineage's own form) keeps the vtable load after the call instead of spilling it
  (NiEventHandler::WinProc).
- **A nested call or load retail makes before the outer call's other arguments is a named local.** VC6 evaluates
  arguments right to left and a nested call argument after the constant arguments are pushed, so retail calling it
  first means the source named it first: the parent's module dict (UnloadOtherModules, one merged `add esp`); a
  `detailPath` (ImageManagerClass::GetImage); a returned pointer passed into a three-argument call
  (`NiImage *headImage = ...SetImage( ... )`, CharacterClass::ReplaceBodyAndHead); the argument of an override that
  only calls the base ( `TGPane::SetFocus( GetNthChild( 0 ), layout )`, ConsoleWindow::SetFocus); both arguments when
  retail calls `__ftol` for one before pushing the reference arguments (SetClass::StartPick); a `child` from
  GetChildSubsystem before the recursive call's outer arguments (ShipClass::FindBrokenSubsystems, FindSubsystemsInRange); a
  float read from a stream before the target pointer is loaded (MultiplayerWindow::ReceiveGameInitializeMessage); a
  `GetString` call before the pool allocation of `new X( a, GetString(...) )` (TacWeaponsCtrl::CreatePhasersPane);
  a call result retail fetches before the constants are pushed (`call X`, then `push imm; push eax`) set in its own
  statement (TopWindow::ForceTacticalVisible, NamedReticleWindow::SetTargetID); a call's
  result before passing it to a virtual (`NiNode *flash = CreateFlash( t ); SetNiObject( flash );`: VC6 then loads the
  vptr after the inner call, WarpFlash::Init, UnSerialize); a virtual result pushed before the other arguments
  ( `TGMessage *copy = message->Copy();`); `STSubPane *subPane = (STSubPane *)GetSubPane(); subPane->F( true );`
  fixing the push order around a virtual call (STTopLevelMenu::SetVisible).
- **Arguments of a constructor are evaluated right to left; members filled one by one, left to right.** Retail
  computing a NiFrustum's left, right, top, bottom in that order is `NiFrustum frustum; frustum.left = ...;`, and its
  NiRect port's constant stores scheduled among them with both slots live is the port declared first
  (ZoomCameraObjectClass::Create).
- **A load retail schedules early is a named local too:** a named local before a call ( `NiRender *renderer`, `window`,
  a per-second step, `const NiPoint3 &forward`) moves a load across the call the way retail has it. Members read into
  locals ahead of a call reproduce retail's load order (WarpFlash's ship constructor); a constructor argument loaded
  before the pool allocation is declared before the `new` (each key angle of RotateBonesController::SetTarget in a
  float local before its `new NiRotKey`); a table load scheduled before a CRT call
  (GetDetailTexturePath); a lookup scheduled before the error code's load (TGNetwork::SendTGMessage); a function-pointer
  table entry read into a local before the allocation call gives retail's `mov ebp,[table]` (TGAnimTrack::CopyFrom); a
  member read retail does before the lookups (the current ammo type in TacWeaponsCtrl::CreateTorpedoesPane); a
  hoisted id before a list walk (`long id = object->GetObjID();`, CameraMode::GetLaggedRotation); a `TGPane *container =
  GetParent();` declared after the first calls gave retail's early `[this+0x14]` load (EngRepairPane::
  HandleSelectOption); `PyObject *x = NULL;` just before `CallFunction` (CharacterClass::SetStatus). A global
  loaded once, stored and tested is a local copy (`AILogScope *parent = current;`, the AILog constructor), and so is a
  getter called once into a local and tested, then passed (EngPowerCtrl's `GetCurrentPlayer()`). A value retail reloads
  across a string-op sequence is a named local (`char *subdirectoryName = sub->GetName();` before the `strcpy`/`strcat`
  run: TGSystemWrapperClass::DeleteDirectoryContents, CopyDirectory). A float getter's result passed to
  `stream->WriteFloat` goes through a named local (fstp, mov, push; BridgeSet::Serialize). A property named before
  its float getter ( `X *prop = p->GetProperty();`) gives retail's fld/fstp where the chained call gives integer moves
  (ShipSubsystems::GetSubsystemChecksum). The local must mean something; an unnamed temporary is R17 fake code.
- **A word member read through an inline accessor is extended at each use; a direct read fuses the extension into
  the load.** Retail's `mov di, word ptr [ecx]` with the raw word spilled and `and edi, 0xffff` at each use (and
  `mov r16, [m]` ... `and r32, 0xffff` for a second word) is an `unsigned short Get...() const` accessor whose result
  each use converts on its own; `xor reg, reg; mov reg16, [m]` with the extended value CSE'd is the member read
  directly, or a short local copied from it (NiBinaryVoxelData::Slice::IsInside and IsSolid through GetSolidCount/GetSurfaceCount:
  MATCH).
  A header inline whose `?:` arm extends before the join, where retail extends after it, is an `if ( ... ) return
  ...; return 0;` body (NiBinaryVoxelData::Slice::GetRowCount). *Evidence required:* the accessor's name, or mark it invented.
  {asm: mov di, word ptr top; mov ebp, 0; mov dword ptr top, edi; and edi, 0xffff}
- **An array member reached through a pointer local keeps the field offset in the displacement.**
  `const NiBinaryVoxelData::Slice::Range *solidSpans = spans;` and `solidSpans[middle].firstRow` give retail's
  `lea eax, [eax + eax*2]; mov ebx, [ecx + eax*4 + 0xc]`; `spans[middle].firstRow` folds the offset into the index
  as one more element (`lea eax, [eax + eax*2 + 3]; mov ebx, [ecx + eax*4]`), and inline accessors returning the
  array fold the same way (NiBinaryVoxelData::Slice::IsInside: MATCH; NiBinaryVoxelData::Slice::IsBoundary's `surfaceSpans` *(open)*).
  {asm: lea eax, [eax + eax*2]}
- **An index offset retail adds before scaling (`inc ecx; shl ecx, 4`, then a base at a later field) is its own
  value:** `int middleSide = halfSides + 1;` gives retail's `lea eax, [edx + ebp + 8]` with stores at -8/-4/0, where
  `colors[ring * n + halfSides + 1]` and `( halfSides + 1 )` are reassociated and fold the +1 into the displacement
  (`+0x14` base, stores at -4/0/+4). Both beam twins' retail agree (PhaserBeam, TractorBeamShape *(open)*).
  {asm: inc ecx; shl ecx, 4}
- **The reverse: a value retail reloads at every use has no local.** A getter written at each call
  (`subsystem->GetParentShip()`) closed STRepairButton::SetSubsystem; re-reading an event accessor
  ( `event->GetDestination()` twice) where retail reloads it, a cached local folding the reload
  (ReticleManagerWindow::ShipDestroyedHandler); re-reading an accessor per test also fixes a vtable register pick
  (OptimizedTorpsReady::SystemDisabled); an expression written at both uses (`( current + 1 ) % numLights`)
  where a `next` local doesn't match, because retail recomputes it after a store VC6 assumes may alias the operand
  (PulsingLight::Update). Retail keeping zero in EBX (`xor ebx, ebx`, then `cmp reg, ebx` / `push ebx`) where this
  build uses `test` / `push 0` means a long-lived local the source has took EBX: a pointer retail reloads from a member
  each time (`warpSequence->` rather than a local copy), or one local merged across branches that retail splits per
  branch (STWarpButton::HandleWarpEvent). {asm: xor ebx, ebx}
- **A local holding a global, read once in retail, can still have one use written through the accessor:** C2 folds
  the accessor's load into the local's when no call or store separates them, so the bytes keep one load but the
  local loses a reference, and with it the register priority that pushed `this` or a parameter out of its register.
  `TopWindow *topWindow = TopWindow::GetTopWindow();` followed by `TopWindow::GetTopWindow()->FindMainWindow( ... )`
  (the unit's other dialog lookup spelled the same way) put the top window in a frame slot and `this` in EBP as retail
  (GraphicsMenu::ResolutionChangePreHandler: exact, MATCH-PENDING by the user's ruling of 2026-12-05, since only the
  registers show the spelling; `docs/rulings.md`, "Invented helpers and invented text"). The sign: retail's local lives in a frame slot, loaded once into
  ECX for the first call and stored, while ours keeps it in a callee-saved register and spills something else.
  Where retail moves the local into ECX (`mov ecx, ebx`) for that call, the use is the local's and the trick is wrong
  (InterfaceModule::DoTheRightThing). {asm: mov ecx, dword ptr [A]; mov dword ptr [esp + N], ecx}
- **Retail loading every argument field in each branch before one shared call** is one local per argument, set in each
  branch (DamageCollisionTest::TestDamage); a virtual getter called separately in each branch is a local per branch
  (CharacterClass::MorphBody).
- ** `x->F( x->G() )` as one expression shares the vtable load;** two statements reload it as retail does
  (STMissionLog).
- **An inline accessor as the object of an inline setter is evaluated before the setter's argument:**
  `GetAppWindow()->SetHeight( GetSystemMetrics( ... ) )` loads the window before the call; `appWindow->` loads it
  after (UtopiaApp::UtopiaApp).
- **Reading a global manager through its accessors instead of its members changes the load schedule**
  (TGSound::SetVolume; `IsEnabled()` covers `unknown1C && enabled`).
- **Every `sprintf` argument evaluated before the first push means the original named the arguments in locals,**
  declared in retail's load order: `char *className = object->GetClassName(); long id = object->GetObjID();` puts the
  ID load after the virtual call (TGObject::FixUpLoadedObjects). The order is decided by the bytes, so test both
  (Episode::Serialize/UnSerialize).
- **A 16-bit local compared but the full dword pushed** to an int parameter: the call re-reads the accessor
  ( `LaunchEvent( event->GetUnicode(), ... )`, STMenu::KeyboardHandler).
- **Height computed before width but width stored first** is a two-argument inline call (arguments evaluate right
  to left; TGIconManager::SetScreenSize in ReticleManagerWindow::SetZoom).
- **An event's setter order follows retail's stores** (SetEventType before SetDestination).
- **A per-iteration float computed right after the iterator call, before its null test,** belongs inside the loop
  body, not hoisted above it (ApplySplashDamage).
- **A load hoisted above an early-exit test** ( `NiTListIterator item = list.GetHeadPos();` before
  `if ( root != NULL )`) reproduces retail's entry order (FocusManager::RemoveAllObjectsUnder).
- **A loop invariant computed before a plain `for` fixes its schedule;** an `if`-guard plus `do/while` is the
  decompiler's shape, not the source's (SetRedbookCDVolume).
- **Where a post-increment's store lands shows a helper call around it.** A counter stored before the destination is a
  post-increment through a returning helper: the class's static member `static long GetNextID() { return nextID++; }`
  (WeaponPayload.h) then `id = GetNextID();`; `id = nextID++` stores the id first (PhaserBank::RetargetBeam,
  TractorBeamProjector::UpdateTarget). A post-increment argument read before a later argument's call and stored only
  after it (the counter read, the call, then a reload, `inc` and store just before the outer call) is the argument list
  of an inline helper that makes the outer call, whose call is the sequence point; `sprintf( text, fmt, ...,
  numSaved++ )` stores at once. TGObject::Serialize and UnSerializeObject are exact that way (FormatSaving/FormatLoading,
  invented names, with the member read directly, `id` rather than `GetObjID()`, to place its load after the call) but
  MATCH-PENDING, since nothing outside the bytes shows the helper (docs/rulings.md, "Invented helpers and invented
  text").
- **`count++; return count - 1;`** gives retail's `inc word [m]; mov si, [m]; lea eax, [esi-1]` where
  `return count++` doesn't (SimpleFeatureCollector::PushVert). {asm: inc word; mov; lea}
- **Accumulate in place where retail spills a sum and reloads it:** `end.x += width; if ( end.x > wrapWidth )`
  matched where a named local for the sum did not (TGParagraph::WrapWord, TGParagraph::IsPastWrapWidth 0x732EA0).
- **A named local for a scale product** ( `float scale = width * 0.0015625f;`) stops VC6 folding two constants into
  one (TGInputManager::GetMouseX).
- ** `(float)flag` reloaded through a float slot before each call** is one reused named float local
  (PlacementEditorMode::Update); `and bl,1` before `and al,bl` is `bool result = true; result &= A(); result &= B();`.
- ** `PyObject_Str` into a local before `Py_DECREF`:** the macro would evaluate it twice.
- ** `strcmp`'s first argument** is the string loaded into EAX; inline `strcmp` in a `CompareKey` gives retail's
  unrolled two-character loop (TGPlayerList, GetIfRegistered).
- **Operand order of a pointer compare** decides `cmp [esp],reg`: `action == movieAction` (TGMovieManager::IsPlaying).
- **`this` in EBX where retail has EBP, with both allowed and no cost on either, is a spelling, not a bound:** trials
  dipped, and the SDK debug copy's statements closed all three seen (NiTriStrip::CreateOBB 0x80DDE0 and
  NiTriangles::CreateOBB through GetVertexCount, GetTriangleCount and GetWorldVertices; NiAnimBlender::AddSequence
  0x7988E0). For a NetImmerse function, compare with its debug copy (`tools/sdkdebug.py fn <addr>`) before parking.
- **Two loads ours makes above an `&&` where retail tests the first before reading the second** (`branchload.py`'s
  `ours-above`) **are locals named before the `if`:** the condition reads the members and the locals are named inside
  it, `if ( data->particleColors && data->GetColors() ) { NiColorA *particleColors = data->particleColors; NiColorA
  *colors = data->GetColors(); ...` (TriShapeParticles::UpdateQuads, TriShapeOrientedParticles::UpdateQuads).
- **Members copied to the frame with integer moves right after a member store** are locals taken from them there,
  `lastUpdate = time; float waveRate = rate; float waveAmplitude = amplitude;`, and the expression that uses them is
  written inline at each use, not through one more local (LensFlareController::Update). Likewise values retail loads
  before a member store that could alias them were read into locals before that store, the product of them computed
  later (TGImageOverlay::Build: width and height before `pixelStride = stride`).
- **`mov eax, offset; add eax, base; mov esi, [eax]` as separate steps** is an entry pointer tested through and then
  read into a local: `ProximityEntry *entry = &table.entries[i]; if ( entry->object != NULL ) { ObjectClass *object =
  entry->object; ...` (ProximityManager::Update, as its matched destructor).
- **Two callee-saved values picked in the wrong order, with identical instructions otherwise:** run `c2trace --prio
  NAME#1=-N` first. If lowering one local's priority comes out exact, trial reading the member it copies
  (`parentShip->` for `ship->`) at each use: the member read folds into the load already made, the bytes of the
  site stay, and only the local's reference count drops (WarpEngineSubsystem::Update: the model and the stretch
  test read through `parentShip`, as its other arm already did).
- **When `framemap` puts one variable in another's slot, look at the matched sibling first:** it may simply reuse one
  variable. NetFile::CompareScriptChecksums frees `hashes` and allocates it again for the subdirectory hashes, as
  its twin CompareDirectoryChecksums does; two named arrays get two slots.
- **A member pointer re-read after an out-of-line operator call doesn't prove a statement boundary:** the accessor
  called at each use inside one expression re-reads it too, without the named point's 12 bytes of frame:
  `modelEmitPosition = emitFrom->GetWorldTranslate() + emitFrom->GetWorldScale() * ( emitFrom->GetWorldRotate() *
  emitPosition );` (EmitterController::UpdateEmitPosition).
- **A table walked with a pointer of its own,** `int *row = table + 3; for ( ...; i++, row += 3 )`, not by stepping
  the parameter, gives retail's register roles and the step at the bottom of the loop
  (TGLocalizationDatabase::BuildEntries: one step's place against the count guard is left; fourteen loop
  forms don't move it).
- **A call's result copied into a local before its first use** is declare-then-assign, `NiPoint3 predicted; predicted =
  PredictPosition( ... );`, and the `operator=` is an inline site of its own that can push a later constructor out
  of line; a velocity rescaled in place is `float speed = v.Length(); v = direction; v *= speed;`
  (TorpedoTube::CreateNetTorpedo).
- **A walked pointer set back to the start after the loop,** `overlayPixel = overlay->GetPixels();`, not a second
  local, keeps both in one home slot (TGImageOverlay::Build).

### Locals and evaluation order: the zero register

- **A long-lived value short of its register by a point or two: look at the blocks it only crosses.** Where retail holds a value there in
  a rotation register (ecx, edx) and ours has a global candidate in eax, that candidate is the point. A variable set twice took it
  away where a one-use local didn't (`ammoType`, TacWeaponsCtrl::CreateTorpedoesPane).
- **`xor r, r; cmp eax, r` after a call means the result went through a variable** (a local or an accessor's result) and the constant's
  web starts there; the plain test gives `test eax, eax` (AIManager::UpdateAI, 0x4722FB).
- **A call's result named in a local is one more register candidate in its block,** enough to turn a small priority gap between two
  others (AIManager::UpdateAI, `ship` in the log block: 2 points). It takes a new variable: reusing an earlier one dissolves that
  one's web. Shown by registers only, so MATCH-PENDING.
  A named `bool` result is two: the local and the 0 its test reads (`bool found = GetAt( key, chunk ); if ( found )`). Each value with
  two references in that block gains 8 outside a loop (MetaVolumePolygonizer::Polygonize, the key's halves from 21 to 29), each value
  that only crosses it loses 1, or 2 in a loop (SetClass::Serialize, `isDamageable`). A bool holding a plain comparison is none.
  A bool live across a call inside a loop can only have ebx, and it puts 400 on ebx for every other web, so its neighbours go to ebp:
  retail's pair of registers there asks for a bool set on separate paths (CameraLagTracker::AddSample, MATCH-PENDING; the
  same condition in one initialised bool is threaded away).
  Didn't help in: SetClass::UpdateEngineSounds, MetaVolumePolygonizer::FloodGroup, NiBinaryVoxelData::BuildBits,
  UtopiaModule::ProcessInternalLoad, ShipClass::SetupProperty, TGInputManager::Poll.
- **A result with two definitions is a register candidate too,** and so is the constant it is compared with, although the back end threads
  the other arm away and no instruction shows it: `if ( p != NULL ? p->IsReady() : false )` for the `&&`
  (TimeSliceProcess::UpdatePriority, 80.9 to exact). MATCH-PENDING. Where the result is a pointer the join can survive and show an epilogue
  retail lacks (SetClass::UpdateEngineSounds *(open)*).
- **An accessor inside an inline function makes its result a candidate of the global allocator,** which prefers its base pointer's
  register; a bare member read there is only a temporary. The sign is `mov ebp, [ebp]` in retail where ours has `mov edx, [ebp]`
  (FeatureCollector::PushVert's `GetVertices()`, seen in MetaVolumePolygonizer::Polygonize). Called straight from the function's own
  text it did nothing there.
- **Reloads at one edge in another order than retail's: count what is freed before the pieces are made** (docs/c2-backend.md, "Reloads at
  an edge"). Two sources of one more freed id: a flag tested through an inline accessor in place of the member (freed late;
  `players[i].IsInUse()`, MultiplayerGame::ChecksumCompleteHandler), and, for 16-bit locals, an inline with parameters in place of the
  open-coded statement (`MarkVisited( x, y, z )` and `ClearBuffer( buffer, count )`, MetaVolumePolygonizer::WalkVoxels). Moving
  declarations does nothing. Only the order shows them, so MATCH-PENDING. Didn't help in: DamageVoxelGrid::Overlaps, ModelMerge_Merge,
  TGAnimationEntry::AddNode.
- **Retail keeps zero in a register only when the constant's spill cost pays for it** (`docs/c2-backend.md`,
  "Constants compete like locals"): spill 1 or more in a scratch register or in a callee-saved register another
  candidate already takes (a loop counter starting at 0 shares it: `i = 0` is a copy and costs nothing), and spill 3
  or more in a callee-saved register nothing else uses, since its push and pop cost 2. Below that the register
  given at the pop is dropped and every use goes back to `test` and immediates. So when retail has `xor ebx, ebx`
  and `cmp reg, ebx` / `mov [m], ebx` / `push ebx` where ours tests and stores immediates, read `c2trace --regs`
  for the zero's `const` row (the one with the most refs, allowed set ebx when a byte use is in its web): its spill
  against that threshold is the number to find in the source. {asm: xor ebx, ebx; cmp top, ebx}
- **What pays into the zero's spill:** each store of 0 to memory (a member, an array element, a frame local whose
  address is passed) 1; the first float `0.0f` or `false` byte store in the web 2 (an all-dword web pays its load
  as 2, a web with a float or byte use as 1). Free: compares and tests with 0 (they become `cmp reg, zero-reg` only
  once the constant has a register), a pushed 0 argument, a local or counter initialised to 0, and the compare of a
  call's returned value (one exception measured: a bool member tested right after a call added 2). Not in the web at all: a float *local* initialised to `0.0f` is stored as an immediate
  even with the zero in a register. Measured on scratch files (`c2trace <file.cpp> H --regs`).
- **A store of 0 retail shows once can be two in the source:** the spill is counted on the IL before the
  cross-jump folds identical tails, so a member cleared in each `else` (`if ( player != NULL ) { ... if ( repair !=
  NULL ) id = ...; else id = 0; } else id = 0;`), or an inlined helper that stores 0 called in two arms (`AddTail`
  in the `else` of the inner test and of the outer one, its `node->next = NULL` twice), pays 1 per copy while the
  code keeps one block. Retail's single `mov [m], zero-reg` reached by two jumps, where a scratch or callee-saved
  zero is one short of its threshold, is the sign (EngRepairPane::HandleSetPlayer: ecx, spill 0 -> 1;
  TGNetwork::QueueReceivedMessage: ebx, 2 -> 3). {asm: xor ecx, ecx; cmp eax, ecx; je}
- **A float local the code treats as bits is an `int`:** a checksum accumulated through `void *` (rotated and
  xored as an `int`) and returned as a float is `int checksum = 0; ... return *(float *)&checksum;`. The int's
  `= 0` store joins the zero's web, the float's doesn't; retail's `xor ebx, ebx; mov [esp+..], ebx` at the entry
  shows it (ShipSubsystems::GetSubsystemChecksum, GetWeaponChecksum: exact, MATCH-PENDING, since only the zero's spill cost shows
  the int).
- **A count test in front of a loop:** `if ( n > 0 ) { for ( int i = 0; i < n; i++ ) ... }` shows as retail's
  `mov eax, [count]; cmp eax, zero-reg` before the loop (the loop's own guard merges into it); without the `if` the
  guard is `cmp [count], reg` on memory. Its zero compare joins the zero's web (ShipClass::FindSubsystemsInRange,
  as its sibling ShipSubsystems::GetSubsystemChecksum has it).
- **A register swap between zero and a parameter can be a parameter the source reads where ours reads a member**:
  retail pushing the parameter's register where ours reloads `member` (`CloneModel( modelName )` after
  `unknown108` was copied from it) lengthens the parameter's range and gives it the callee-saved register first
  (DamageableObject::SetupModel). Read the pushes of the diff before chasing the priorities.
- **Byte compares on memory with `bl`** (`cmp byte ptr [edi + 0x3c], bl`) are retail's form of a bool member test
  when the zero is in ebx and no call comes between; ours with the zero dropped loads and tests (`mov al, [..];
  test al, al`). The form follows the zero's register: it is not a spelling to chase, but a count of the zero's
  uses (TGNetwork::QueueReceivedMessage closed with the store of 0 written in both arms, the entry above). Didn't help in:
  EngRepairPane::HandleSetPlayer (spill 0, needs 1).
- **A zero kept in a callee-saved register and returned at the end (`mov eax, ebx`) is a variable, not a constant:**
  one result initialised to NULL, set through an else-if chain and returned once, where early returns drop it
  (TGSoundFile::Get).

### Locals and evaluation order: declaration order and frame slots

- **Byte locals of equal size are packed in the order they reach their last reference,** so the order of a function's final stores
  decides who takes a parameter's home (TGMessage::UnSerialize *(open)*). Not checked on larger locals.
- **Which of two float locals is set first can decide whether retail's store exists:** the later one gets a slot, the earlier stays on
  the FPU (Planet::GetEnvironmentalDamage, 0x5A3FA0).

- **EH state stores give where a destructible local is constructed, and they outrank an inline-budget gain from
  declaring it elsewhere:** OptimizedAvoidObstacles::TestCourseOverride's list is made after the first GetNextObject
  (state 0 starts after that call, the earlier returns destroy nothing); declared before the proximity test it scored
  higher and differed from retail in `tools/behave.py`.
- **One flag rewritten between two phases is retail's single byte slot:** a success flag cleared after the first
  test and set again by the second phase (`succeeded = false;` after `if ( !succeeded ) goto done;`, then `succeeded
  = true` when the fix-ups pass) gave retail's frame where a second bool added a slot
  (UtopiaModule::ProcessInternalLoad *(open)*).
- **A global read into a local at entry, used twice in one arm, keeps its load at the entry;** a local used once is
  moved into its use (GraphicsMenu::GetChosenModeFlags: `currentMode` read first, its depth read at both tests).
- **An address-taken local whose frame slot retail shares with an early temporary lives in a block that opens after
  that temporary:** such a local interferes from the start of its enclosing block, so the tail that uses it sits inside
  a test (`if ( change > max ) { ...; return true; } return false;`) rather than after an early return
  (IdealControlledCameraMode::PlaceWithLimitedUpTurn).
- **An out-parameter whose address retail takes at different slots in two loops is declared in each loop's body**,
  not once at function scope (NiBinaryVoxelData::BuildBits' `cell`).
- **Two same-shaped calls in one sum are ordered by their symbol numbers, which follow the class's declaration
  order:** in `CountInsideSliceRanges() + CountBoundarySliceRanges()`, swapping the operands in the source changes
  nothing; a header-only A/B of the two declarations flips the call order. Reordering real declarations for one
  function's bytes is MATCH-PENDING unless other evidence shows the order (docs/rulings-cases.md, "A member declaration
  order that only the function's own bytes show"; BinaryVoxelizer::SliceData::GetSize). A sibling build that expands
  the two callees inline can't decide that order: both orders compile alike there (DamageTool's GetSize, 0x408940).
- **The written order of an integer product's factors never reaches the bytes:** the front end puts `a * b` and
  `b * a` in its own order, so the whole tree compiles identically either way (NiTSimpleArray::Add's `size * growBy`,
  a tree-wide header A/B). `imul r, [mem]` against `mov r2, [mem]; imul r2, r` is a register choice at the site, not a
  spelling.
- **The declaration order of two register locals can decide the prologue's callee-saved registers:** declaring
  `unsigned short previous = polygon->count - 1;` before `NiPoint3 *vertices = polygon->vertices;` gave retail's
  EBX/EBP/ESI assignment for the output pointers and the planes (NiBinaryVoxelData::VoxelPackedBsp::ClipPosNeg
  *(open)* on the loop head's reload order). Try it when only the prologue's register picks differ and the
  body is right; `framemap` shows which registers each local took.
- **An address-taken local copied from a pointer orders the copy only when it lives in the block of the call that
  returned the pointer:** a call's alias class reaches every address-taken local of the blocks enclosing it, so with
  `TGRect lastBounds;` after an early return (`if ( last == NULL ) { return; }`) the copy `last->GetBounds(
  &lastBounds )` keeps each store before the next load, as retail does; declared inside `if ( last != NULL ) { ... }`
  the loads hoist above the stores (TGConsole::KeepInView; docs/c2-backend.md, "Memory dependences"). The other direction, a load that sinks
  below stores into a local where retail has it first: put the work in `if ( p != NULL ) { ... }` instead of an early `continue`
  (MotionBlurPass::Display *(open)*, that residue closed), or declare the array in a block that doesn't enclose the `new` or the call
  (BinaryVoxelizer::Build). Read
  `c2trace --sched`'s memory list: the local's storage must be in the load's class.
- **A loop's reloads at a block's head follow the variables' first reference, not their declaration:** the allocator
  emits them in ascending variable id and the ids count first references in statement order (docs/c2-backend.md,
  "Loads at a block's head"); `c2order` prints the ids a head-load tie needs. Moving a declaration changes nothing;
  moving the first statement that names the variable does (DamageVoxelGrid::Overlaps *(open)*).
- **A second pointer into an object makes every access through either one alias:** a pointer that is the only one into
  its alias class gets one part per member range, and stores and loads of different members are then independent
  and reorder; another pointer variable (an inline setter's `this` bound to a variable, `S *p = &member`, a second
  parameter of the same type) keeps them in order. TGTimerManager::ProcessTimers keeps `timer->next`'s store first
  through the inline setter TGTimer::SetNextTimer (MATCH: the SWON demo's queue clears the link through it), and
  ProximityManager's constructor only through pointer locals `&axes[0..2]` (MATCH-PENDING R17 in
  config/exceptions.md: nothing shows the original had those pointers); TriShapeOrientedParticles'
  constructor (0x4FA460) needs the same dependence with no such pointer in sight *(open)*.
- **A local whose address is taken interferes from the start of its enclosing block:** to share a dead parameter's
  slot as retail does, it sits in a nested block after the parameter's last read, e.g. the body under
  `if ( set != NULL ) { ... }` rather than after an early return (OptimizedFireScript::WeaponTooDangerous).
- **Arrays and structs pack as one block: a `NiPoint3 col[3]` array packs in index order; named points pack in the
  constructors' push order**, whatever their declaration order (CameraObjectClass::Unknown42C030/42C0B0). So two
  struct locals in retail's slots in the order opposite to ours, or packed as one block, are one array or one struct:
  `ProximityEndpoint endpoints[2]` for the lower and upper end (ProximityManager::AddObject, as ProximityEntry keeps
  them per axis); three floats read red-first into neighbouring slots are a `NiColor`, three direction floats a
  `NiPoint3` that shares a slot with another case's `NiPoint3` (LightObjectClass::UnSerialize).
- **A float local with an unused 4-byte slot beside it is the `x` of a two-float struct whose `y` stays on the FPU:**
  retail writing the rounded width to `[esp+8]`, never touching `[esp+0xC]`, and storing the rounded height straight
  from the FPU was `NiPoint2 size; size.x = ...; size.y = ...;` (STStylizedWindow::SetMaximumSize: exact; two float
  locals, ternaries, separate pixel ints or results written back to the parameters all leave the slot out or move the
  rounded width into a parameter's slot). Read an untouched slot next to a float local as the struct's other member
  before inventing a local for it. Only the frame shows the struct, so a function it closes is MATCH-PENDING
  (docs/rulings-cases.md, the frame-size row). {asm: fstp dword ptr [esp + 8]}
- **`framemap` read and write counts are evidence of roles:** a retail slot with more reads is a different variable used
  at those sites (STFileDialog::CreateScreenshotArea's bars sized to `blockHeight`); a slot written as an
  integer copy is the copy, not the computed value (TractorBeamProjector::HoldTarget: `strength` the product, `needed`
  its copy).
- **`str + " "` (the implicit TGString conversion) and `str + TGString( " " )`** give different temporary slots; the
  first gives retail's `lea` (WeaponsDisplay::UpdateSpeed).
- **A single-use float sum retail stores before an intervening call,** where ours forward-substitutes it into the later
  argument, can come from the accessor it reads: TacWeaponsCtrl::Init and CreatePhasersPane closed when TGRect's
  `GetWidth()` and `GetHeight()` returned `( x )` (x87.md, "Three kinds of float accessor").

- **Two same-size buffers in swapped slots can be a missing statement, not a declaration order.** Past 0x80 bytes the
  packer sorts by references per byte (`c2trace --frame`; walls.md, "How VC6 SP5 orders frame slots"), so one more
  reference moves a buffer: retail's lone `mov byte ptr [buffer + 0x20], 0` was `name[32] = 0;` (the player name cut
  to 32 characters), and with it `name` sorted before `address` as retail's frame has it (UtopiaApp::Initialize). Read the stores only retail makes
  into a buffer before calling its slot a wall. An initialiser retail stores after a guarded early return is declared
  after the guard (`int hostMode = HOST_MODE_NONE;` at the command-line test, same function).
- **Stores scheduled in retail's order come from statement order:** `float previousTime = 0.0f;` declared before
  `previousVolume`, and `passed++` after the paired volume assignment, closed TGSound::Update's last two swaps; a
  parameter read before a call that crosses its block ( `listenPort = port;` before the GameSpy delete) puts it in a
  callee-saved register as retail does (UtopiaModule::InitializeNetwork).
- **Declaration order of locals** sets frame slots where it moves their first reference (a declaration with an
  initialiser is a reference; the packer's order is first reference, not declaration: walls.md, "How VC6 SP5 orders
  frame slots"); retail's load order is a good first guess (slot 49's vertex loop:
  radius, colors, sizes, vertices, normals, then the corner offsets). It also decides register picks: `low` before
  `high` (a bisection sum), width read before stride (an imul), `slot = index++` before `icons = pane`, dividing in
  place (`x /= length; NiACos( x )` shares one frame slot) (PlaceByDirectionMode, ApplyColorTable, WeaponsDisplay). And
  which float locals stay in FPU registers: `float high = ..; float low = ..;` kept both, the reverse spilled one
  (TGStream's length codec 0x6D3A90). `tools/framemap.py` reading "frame and callee-saved registers agree" means the
  difference is elsewhere: declaration order is not the lever then.
- **Declaration order sets the entry stores:** the order of the NULL/false initial stores at entry follows it
  (NiReadSGI). `unsigned int i = 0;` declared beside the other zeroed locals fixes the order of the entry stores,
  where `for ( i = 0; ...)` moves the `i` store later (NiKeyframeManager::LinkObject). A zeroed ID cleared with `xor`
  before the stream setup is declared before the stream (ReceiveCreateTorpMessage). A zeroing store scheduled after a
  call is the local declared after the call: `unsigned int hash = TGHashString( key ); unsigned int low = 0;`
  (TGLocalizationDatabase::FindString), never a second `low = 0;`. A constant store early in the frame, in an
  argument's slot, can be a local's initialiser declared before the allocations, not an exception-state store
  (TGOverlayManager::BuildRandomSequence).
- **Block scope decides slot sharing.** A struct local at function scope gets its own frame slot; declared in a block
  it shares one with a later local (TGRedbookClass::CloseRedbookCD); retail sharing a slot between a temporary and a
  later local puts the later one in a block scope (TorpCameraMode::GetIdealDirection *(open)*). A named local whose
  dead slot ours reuses for a later statement's temporary, where retail reuses an earlier temporary's slot, sits in a
  block of its own: `{ NiPoint3 position = ...; object->SetTranslate( &position ); }` before `AlignToVectors(
  camera->GetWorldForward(), ... )` (PlacementEditor::PlaceInFrontOfCamera). Retail's frame smaller by a NiPoint3 or
  more, its loop temporaries in an early local's slots: the early locals sit in a block of their own (or an inlined
  helper's body; PhaserBank::FindFiringPosition's angle vectors). A block of its own also lets its address-taken
  neighbours share dead parameter slots (PlacementEditor::WriteRegionScript's LoadPlacements block: count in
  fileName's slot, written in setName's: MATCH). `framemap.py` shows the shared slots. Large buffers in
  the wrong frame slots: scope the error-path locals inside their `if` blocks; declaration order doesn't move them
  (Game::ClearMissionTempDir). Locals two loops share are one function-scope declaration (retail's shared frame slots,
  EngRepairPane::UpdateAreas), and so is one pointer reused through a run of like statements where retail has one slot
  (`NiNode *bone` for all six bones, RotateBonesController::SetTarget). A message printed into a buffer the function
  already has: a frame one buffer smaller than the source's means the not-found message reuses the same `line` buffer
  (TGTraceOptions::ReadOptions).
- **Loop counters: one per function or one per loop.** NetImmerse declares one `unsigned short i` at the top and reuses
  it in every loop; per-loop counters change the address-mode operand order (NiGeometryData IsEqual/LoadBinary/
  SaveBinary, NiGeometry::ApplyTransform). Game code can want the opposite: two loops in one block with separate
  counters ( `for ( int j ... )`, `for ( int k ... )`) fixed a swapped `[edi+ebx]` operand order in the second
  (ShipSubsystems::GetWeaponSystemChecksum). One counter per loop (VC6 for-scope) is not a free frame-slot lever: it moved the
  inline budget instead (NiBezierTriangle3::CreateTriangle2).
- **Parameter slots reused for locals.** VC6 reuses a parameter's stack home for a local once the parameter is dead or
  in a register (the BMP bottom-up flag, the TGA flags; TriShapeInfo's constructor and
  MetaSurfacePolygonizer::IsTriangleOutsideGrid): a frame offset in
  the parameter area is not a parameter, nor a sign that the source reused the parameter. A float local whose address
  goes to a call can live in a dead reference parameter's stack slot: a frame smaller than the sum of its locals by
  exactly that local's size means this, not a missing local (GetTurnBetweenFrames' `angle`). A parameter's stack slot
  receiving a callee's out-pointer means a local reuses that slot; the test after the call is on the parameter itself
  (EngRepairPane::AddSubsystem).
- **Several arrays read into locals before a run of `memcpy`s** give retail's frame (TGUIBatch::Grow).
- **Local char arrays with an element list compile to per-element stores**; read the array base from the call's
  `lea`, adjusted for the pushes already made (TGLocalizationDatabase::WriteSample's "ID1" keys).
- **A local struct array walked with `i < sizeof( a ) / sizeof( a[0] )`** gives retail's unsigned `jb` bound
  (NetFile::RequestChecksums); a byte store at a buffer's last element before a `sprintf` is
  `buffer[sizeof( buffer ) - 1] = 0;` (UITreeDialog::AddTreeElement).
- **Index math on the parameter, loop bounds on the member:** retail's beam constructors use `numSides_` for the
  vertex index and `numSides` for the bound (PhaserBeam, TractorBeamShape *(open)*).

- **A loop invariant retail computes before the outer loop's entry test, after the other entry stores, is declared
  inside the outer loop body:** VC6 hoists it (`float halfTile = tileSize * 0.5f;`, AsteroidField::CreateSlots).

- **Register roles follow first-use order:** a pointer fetched once before a branch takes the other callee-saved
  register from the same fetch made inside each arm (VC6 merges the two loads); retail's "size compare first, entry
  load after" with ebx = entry came from fetching inside each arm (TGPhonemeSequence::Update).

- **An ID re-read for a lookup right after a virtual call lands in eax through an inline accessor** (`GetTargetID()`),
  in ecx/edx as a bare member read (Torpedo::WriteNetState; its twin StartFiringEvent::WriteToNetStream is exact only
  through an invented `GetTargetID`, MATCH-PENDING by the user's ruling).
- **Components set one per nested loop into one `NiPoint3` local, then copied whole,** give each component its own
  frame slot, where three float locals let the innermost share a temporary's slot (AsteroidField::CreateSlots).
- **Each call's result tested in its own arm, jumping straight into a shared block,** is `if ( Call() ) flag = true;`
  per arm then `if ( flag )`; `flag = Call();` per arm leaves one shared test (WeaponsDisplay::UpdateWeaponTargeting).

- **Unused frame bytes can be array sizes, not unused locals:** compare `c2trace --frame` with retail's slot offsets;
  a 4-byte gap after each buffer means `_MAX_PATH` (260) buffers where the source has 256 (CharacterAction::
  ConvertFolderLWVs). In the same function, a fail branch that jumps past a `delete` to the epilogue is the original's
  leak (a `// BUG:` note), not a layout to steer.

- **Two parameter stores to members:** swapping the statements swaps the store order and which parameter slot a later
  float temporary reuses (PhaserGraphic::Start).
- **A one-instruction schedule shift right after a region at its 81-tuple cap** (`c2trace --sched` shows which cut a
  diff sits on) means retail had a different tuple count upstream in that region: look for a non-emitting tuple, not
  at the local expression (PhaserGraphic::Start: the property accessor's own parentheses). The class's existing accessors where the code reads members
  closed such a flip where a matched twin uses them (TractorBeamProperty/PhaserProperty::WriteInit, as
  EnergyWeaponProperty::WriteInit). In TGTextButton's frame trio inlined accessors moved no cut, and the tuples that
  can are op1a0 (after a constructor call), op162 (a substituted float held on the FPU) and labels. Which accessors
  leave a tuple: x87.md, "Three kinds of float accessor".

- **A parent walk through the accessor at each use** (`while ( pane->GetParent() ... ) pane = pane->GetParent();`) keeps
  the step read through the walked pointer's register; a named `parent` step variable lets VC6 copy-propagate it into
  another register (ViewScreenObject::IsMenuUp).

- **Arguments copied to the stack before `operator new`** are the class's inline static `Create( args )`
  (STFileDialog::CreateContentArea).
- **A constructor argument computed before `operator new` and its null test, with no evidenced `Create`,** is a
  named local taken before the new-expression: VC6 evaluates `new T( p + 1 )`'s arguments inside the non-null arm,
  and the scheduler never lifts them across that branch (`char *fileName = open + 1; ... new
  TGLogFileOutput( fileName )`: TGTraceStream::SetOutputs, MATCH, the proven-rule row).
- **A loop counter retail counts in the register of the variable it starts from** (no `mov esi, ebx` copy before the
  loop) is that variable itself: `for ( ; numBlips < n; numBlips++ )`, not `for ( int i = numBlips; ...)`
  (RadarScope::Update).
- **A member float copied to a frame slot by integer moves right after the call that returns its owner, before the
  next call,** is a named local read there (`float objectRadius = GetNiObject()->GetWorldBound().radius;` before
  `rand()`): ours otherwise keeps the owner pointer in a callee-saved register across the call and reads the field
  in the `fmul` (DamageableObject::BreakOffPiece).
- **A pointer argument stored to a frame slot at entry** is a local initialised from it before the calls
  (`polyColor = color; if ( !polyColor ) polyColor = white;`: TGIconManager::CreateIconPoly).
- **A global retail reloads after external calls has external linkage,** where a `static` would be hoisted
  (TorpedoController::UpdateFlares: MATCH).
- **A `push` inside a loop shifts every `[esp+N]` by 4:** check it before reading a loop variable as a mystery value
  (TractorBeamShape::SetDirection).

- **A local that only renames a loop index or a member** can decide the register census (removing it closed
  TGStringToStringMap::AddMapping); it isn't universal (removing it made ImpulseEngineSubsystem::GetMaxAngularAccel
  and TGUIBatch::Grow worse).
- **A store written by hand into both arms of an if/else is written once after it:** VC6 tail-duplicates it itself,
  and the register pick then matches (WeaponSystem::Update).

- **A dead double store of an int around a 16-bit mask before an `fild` is a short-typed variable:** check the width
  of the data read (TGOverlayManager::ConvertLWVToLIP: the marker position is the 2 bytes read).
- **A sum on a hoisted common subexpression follows the matched twin's operand order** (`clock + ( duration - delay )`,
  as Play's `clock + duration`: TGTimedAction::Restart).
- **A member read where a twin calls the accessor flips a vtable register pick or a call's inline budget:**
  `STSubPane::Cast( GetParent() )` as STMenu::SetChosen (STButton::SetChosen), `GetContainingSet()`
  (BridgeObjectClass::ShakeCrew), `GetNode()` (AddAlertLight).
- **A float local used twice can be the drafter's:** retail's x87 slot for the second use (`fxch; fadd st(1)` leaving
  the older value) came from `offTime * 0.5f` written at both sites, CSE'd by VC6 (BridgeObjectClass::AddAlertLight).
- **Two values loaded onto the FPU before a branch and one popped after it** can be one float local and accessor calls
  in the arms, not two locals: `next = GetValue(); if ( up ) next += GetKeyInterval(); else next -= ...`
  (STNumericBar::Step; member reads load in each arm).
- **A min of two `unsigned short` members kept in a 32-bit register (`and eax, 0xFFFF` after the pick) is an `unsigned
  int` local,** and `i++, j++` in a loop's increment orders the `inc`s (SimpleFeatureCollector::CollectTris).
- **An if/else picking a flag adds front-end tuples a ternary doesn't** (about 15): enough to move a later inline
  decision across its budget share (ProximityManager::CollideDamageables, `c2trace --whatif own=+N` first).

- **`bool a[8] = { false, ... }` gives eight byte stores** where a clearing loop gives dword stores
  (MetaVolumePolygonizer::UpdateVoxel); a float kept on the x87 stack across a fill loop is a local computed
  before it.
- **`NiPoint3 p = obj->GetWorldLocation(); offset = p - origin;`** keeps the copy on the FPU: retail's "load x, y, z,
  then subtract z, y, x" (BridgeObjectClass::DoCrewReactions, PlayerReticleWindow::LayOutLockBars,
  AsteroidField::IsShipNearSlot); the one-line `obj->GetWorldLocation() - origin` doesn't.
- **One pointer plus a per-row `(src - dst)` in retail** is one int offset indexing both images,
  `dst[off] = f( src[off] ); off += stride;` (BridgeObjectClass::ApplyAlphaTable).
- **A shared subexpression retail spills to a named slot** (`vertex - numColumns - 1`) is a named local,
  `int above = vertex - numColumns` (AtmosphereShockWave/AtmosphereStreaks constructors).
- **An expression CSE'd across stores that could alias its operands** (`index - across` over `unsigned short` stores,
  `across` address-taken) was a named local (BackdropSphere/StarSphere::CreateMesh). An element compared in a
  search loop read into a local (`filed = list.Get( before )`) fixes the argument loads' registers (PyEmbed).
- **`char *copy = new char[...]; strcpy( copy, src ); arr[i] = copy;`** gives retail's store after the copy; filing
  first (`arr[i] = new ...; strcpy( arr[i], ... )`) reloads (PyEmbed::SetUnsavedModules).
- **A NiPointer declared, then assigned from `new`,** shows as EH state 0 and the NULL init before the `new`
  (TGIconGroup::LoadIconTexture). A lineage forwarding accessor (`shape->GetVertexCount()`) turns two inline sites
  into one, which can flip an earlier site's share (BridgeObjectClass::PrepareGamma).
- **A member operator evaluates its argument before the object:** when retail evaluates `sinf( w )` before the
  vector-returning call, the spelling is `GetOrientationRight() * sinf( w )`, not `sinf( w ) * ...`
  (PhaserBank::CalculateRoughDirection: MATCH).
- **Getters fetched in the order of use** give retail's register picks (ShipClass::SetTargetSubsystem: phasers,
  torpedoes, pulse, tractor). An unrolled quad written `colors[vertex++] = c;` four times, the last increment dead,
  gives retail's per-use `and 0xffff` masking (TGIconPoly::SetColor).
- **`size.x = size.x + position.x`, not `+=` or `position.x + size.x`,** with the point filled by an out-parameter
  accessor, gives retail's integer copy of only the y term (EngRepairPane::ResizeToContents).
- **A pair of values copied through one out-parameter getter** is two shared locals filled by the class's own
  accessor, `float min; float max; source->GetArcHeightAngles( &min, &max ); SetArcHeightAngles( min, max );`, not
  two by-value getters: the by-value pair moved `this` into ECX for the next call at the wrong place
  (PulseWeaponProperty::Copy, exact reusing `min`/`max` for the width pair). Look for an out-parameter
  getter in the class before calling a register wall around a setter pair.
- **Both operands of `&&` loaded before the first test** are named locals for both (NiKeyframeManager::IsEqual's file
  names); a value returned into a different frame home than the variable it was passed from is a second local of its
  own meaning (NiD3DRender::DrawMultiPrimitive' pass buffer).
- **A bool stored to a frame slot as a byte and then pushed as a dword** is a named `bool` local passed by value, not
  the expression written in the call (DDFramebuffer::CreateBuffers' `tripleBuffer`, in a braced `case` block).
- **A loaded `obj->member` pointer reusing the base register** (`mov ecx, [ecx+0xc]`) where ours takes a fresh one
  points at an inline accessor (DDFramebuffer::CreateBufferImages: `GetDirectDraw()` on DDDeviceObject, which the SDK's
  debug build confirms, AnimOnly 0x51E66E).
- **`strlen` written at each use, with no length local,** gives retail's repeated `repne scasb`
  (TGConfigMapping::SaveConfigFile).
- **An inline accessor flips a commutative float add's operand order** where neither source order does
  (`row->GetBottom()` against `GetTop() + GetHeight()`: EngPowerCtrl::RebuildBars).

- **A call's result named before it is compared with a member** makes VC6 load the member after the call into a
  scratch register; `Call() == member` loads the member first into a callee-saved one (SetManager::MakeRenderedSet).
- **For a list walk that removes by value, keep the `next` local** (`id = Get( pos ); next = GetNextPos( pos ); ...
  pos = next;`): it threads the loop's NULL test into Get's test (TacticalControlWindow::PostFixUp).

- **The frame-time clamp** is `float delta = time - last; if ( delta < MIN ) delta = MIN; elapsed = delta;`, as
  ShipClass::Update writes it (`fcom` plus `fld [pool]`); the `?:` form and a clamp on the member don't
  (PhysicsObjectClass::Update, Torpedo::Update; SetClass::Update is a candidate). A unit with another 0.001f use can
  hit retail's second copy at 0x894A1C: that copy is a division (`/ 1000.0f`, x87.md), so the clamp and
  Blink coexist (CharacterClass::Update).
- **A slot-order wall where one variable is reassigned in a nested block can be that block's own same-named local,**
  which splits the reference count the packer sorts by (walls.md, "How VC6 SP5 orders frame slots";
  NamedReticleWindow::LayOutName).


- **One of our locals pairing 50/50 with two retail slots (framemap) is two variables** (two HKEYs:
  GetRegistryInstallPath); two block-scoped locals sharing a slot where retail keeps two are overlapping
  function-scope declarations.
- **A register zeroed at entry and moved to eax at a shared NULL return** is a result local initialised NULL with one
  return (ShipClass_GetSubsystems, as ArtificialIntelligence_GetAllAIsInTree).

- **A search written into the result variable** (`name = &s[i]; break;`) gives retail's one register; a helper that
  returns the pointer splits it across two (TGHandler::CallPython).
- **A cached member address used for the first field only, the other fields read from `this`,** is separate setters
  (`SetTarget( id ); SetTargetOffset( offset )`), not one struct overload (PulseWeapon::Fire).
- **A 12-byte slot retail has beyond ours is a named NiPoint3 local** where a sibling names one (a temporary with no
  unwind state of its own is a NiPoint3, not a TGPoint3: class-model.md): the cross product into `NiPoint3 right` before
  `right.UnitCross( *forward )`, as TorpCameraMode::GetIdealDirection writes it (ChaseCameraMode::GetIdealDirection).

- **Two named NiPoint3 edge vectors whose `SqrLength`s retail tests only after both are built** are single-use float
  squared lengths of temporaries (TestTriangle). A chained `b[i] = a[i] = T( u, v )` stores the FPU value into both
  and copies the field from the first (StarSphere::CreateMesh).

- **A per-row address `(T *)bits + y * pitch`** loads the row after the zero-trip test and frees the counter's slot; a
  pointer advanced with `row += pitch` doesn't (NiRawImageData::ConvertFromFormattedData).
- **A scratch NiColor/NiColorA filled member by member** gives integer-move copies where the constructor gives fld/fstp;
  one pair reused for two colours gives retail's shared slots (STNumericBar::UpdateGauge).
- **A separate down-counter on a constant-3 loop** follows the arrays' base expression (pointer locals give it, but as
  single-use renames they are R17) (MetaVolumePolygonizer::ClipPoints, OBBNode::DivideTriangles).

- **An output-pointer argument passed a live local:** check whether the callee writes it; a framemap 50/50 pairing
  plus retail passing the argument from a slot of its own means a separate output local
  (WeaponsDisplay::UpdateWeaponTargeting with PulseWeapon::CanHitTarget's direction: a meaning fix).
- **`X->GetRight()` for `X->GetWidth() + X->GetLeft()`** moved an fadd next to its fld (STButton::Layout);
  decided per function (GetBottom made STMissionLog worse).

- **EH state -1 stored before the next call** means the object was a temporary of the full expression
  (`x = T( arg )`), not a named local (UseAppBuffers' NiD3DPixelFormatEntry).
- **One of our loop counters spread over several retail slots (framemap)** was declared in each loop,
  `for ( int row ... )` in an inner block (NiBezierTriangle3::CreateTriangle4).
- **The EH state numbers show which locals were declared together:** three constructed locals whose states are
  numbered one after another before any of them is assigned were one declaration, `TGPoint3 forward, right, up;`,
  then the assignments (PulseWeapon::IsInArc, which this closed to MATCH together with `forward * offset` operand
  order and an early `return false` for the behind-the-weapon test; TorpedoTube::IsInArc, now MATCH too).
- **A parameter stepped as a loop cursor, not a copy of it:** when framemap shows one variable holding several values
  that retail keeps in other slots, and retail reloads the parameter at a loop's join, the second loop walks the
  parameter itself (`while ( ... ) { x--; ... } *start = x;` rather than a `left = x` local:
  MetaVolumePolygonizer::FloodRun).

### Locals and evaluation order: elements, pointers and references

- **A value read back right after its store adds one value-numbering expression and no instruction,** which turns an address's operand
  order: `upper[n] = lower[n]` where both come from the same value (MetaVolumePolygonizer::Refresh), an accessor called just after
  its member is set (DamageBitArray's constructor sizing its block with `GetByteCount()`: TriShapeInfo's constructor). It moves only
  sites decided by value-numbering keys, not by the reader's temporaries (`c2keys` prints which).
- **One reader temporary fewer can turn an address the shift table says is far away:** a 16-bit view reuses the last freed key. A signed
  local read without casts, in place of an unsigned one read through `(int)`, frees one (MetaSurfacePolygonizer::SubdivideTri).
- **`( a & ~M ) | b` keeps its mask before the or only on a signed member;** on an unsigned one the clear moves past it (STMenu::Init,
  0x525852). A one-bit test is then `( flags & X ) != 0`: `( flags >> n ) & 1` gives `sar`.
- **A reference local to a member struct is a register temporary (`add eax, 0xc` once, then loads off it); retail
  folding the offset into each load's displacement had no reference.** Where dropping it also loses a spill slot of
  `this`, the chain's start is a named local: `NiTriShape *shape = piece->shape;` then
  `shape->GetModelBound().GetCenter()` and `.GetRadius()` (MetaSurfacePolygonizer::CopyPiecesInGrid, MATCH; removing
  the local also moved the next function, ClipToGrid, +5).
- **A scalar retail stores with `fst` for a second use while using it from the FPU is the expression written twice,**
  shared by the compiler, not a named local: `velocity * ( 1.0f - damage / momentum )` and `angular * ( 1.0f - damage
  / momentum )` (TractorBeamProjector::TowTarget).
- **An induction register set up apart from the loop's own and stepped at its use is a variable of the source's:** an
  index, `int source = 0; ... SetImage( glow->images[source++] );`, where retail increments at the use, and
  `SetImage( glow->images[source] ); source--;` where it steps after the inlined `operator=` (GlowRenderer::Create).
- **Indices retail computes at their first store, with some stores on inductions of their own, are written in each
  store:** `ring[i * 18 + 2] = ( i * 3 ) % 96;` for every corner, not six corner locals and a pointer (the triangle block of MapWindow::CreateOrientationRings; TractorBeamShape's constructor, where 16-bit corner locals had looked right).
- **A base pointer kept apart from its index is a value of its own, indexed more than once.** C2 folds
  `&(&p[a])[b]` into one scaled term, `(a + b) * size`, whenever `p` is a single-use expression: through an inline's
  result, a Range method's `this`, a `char *` cast or a local used once alike. Retail's `lea base, [this + a*12 + 4];
  ... [base + b*12 + 8]; lea run, [base + b*12]` (two scaled terms) means `p` was a candidate of its own: an inline
  function's pointer parameter (or a local) subscripted several times, `runs[index].firstRow + runs[index].end -
  runs[index].start`. The same parameter, bound to a member array, lets a caller's `&slice->spans` argument be CSE'd as
  the base across calls. In NiBinaryVoxelData::Slice's GetRowCount and GetNumBoundaryEntries, `unsigned short last =
  count - 1; const Range *runs = ...;` (in that order) and an invented static `GetEndRow( runs, index )` are
  byte-identical over both units; either makes both Slice::IsBoundary copies exact (MATCH-PENDING: the base's spelling)
  and brings ConvertToPointers and ConvertToOffsets *(open)* to an operand-sort residue (DamageTool.exe's out-of-line
  GetNumBoundaryEntries, 0x40B8E0, shows the two terms and the index cut to an unsigned short).

- **Two arrays written with one index compile to one pointer plus a constant difference** (`mov [esi+ecx], ...;
  mov [ecx], ...; add ecx, 4`, ESI holding the arrays' distance). Where retail shows that shape, spell it `a[i] = ...;
  b[i] = ...; i++`, not two `*p++` walks (LensFlare::Build).

- **Element and pointer locals.** A per-loop element local ( `entry = entries[i];`) gives one load where
  `entries[i]->` twice reloads it; keep a loaded element in a local ( `ShipClass *ship = ships[j];`) when retail
  returns the register it just loaded (MultiplayerGame::GetShipFromPlayerID). Retail reloading an NiTArray's base
  before its size after an inline SetAt is the compared element named first, `Backdrop *current = backdrops.GetAt( i
  ); if ( current == this )` (Backdrop::MoveForward, MoveBack). `NiBound *bound = &worldBound;` declared after the
  bool flag local, with the child walk merging through it, gives retail's registers in world-bound walks
  (NiNode::UpdateDownwardPass, NiNode::UpdateWorldBound; NiBone::UpdateDownwardPass). A pointer-array
  element passed to a call with `&count` is named first ( `SetClass *set = sets[i];`,
  MultiplayerGame::ReceiveClientReadyMessage). A member assigned from `new` and then called through is a local first (
  `TGPane *bars = new TGPane( ... ); unknown88 = bars; bars->AddChild( ... );`): retail keeps the pointer in a
  register (PlayerReticleWindow::PlayerReticleWindow).
- **A reference local to an array element (`T &e = arr[i]`) blocks retail's hoisting of a common load;** index at each
  use (ProximityAxis::UpdateEntry).
- **Members reached through reference and pointer locals** ( `NiPoint3 &boxCenter = center; NiPoint3 *boxAxis = axis;`)
  give retail's `lea edi, [ecx+4]; lea esi, [ecx+0x10]` before a call: Gamebryo's `NiPoint3 &center = box.center`
  idiom carried into member code (OBBNode::ComputeOBB). {asm: lea edi; lea esi}
- **A loop over a static array through a global pointer** strength-reduces only with local copies of the pointer and
  the count (Backdrop::DeleteAll); an index-dependent loop inside an inline blocks strength reduction of the caller's
  loops (NiSkinController).
- ** `*normals++ = normal` in an `unsigned short` loop** steps by pointer as retail does; `normals[i]` indexes. A
  copy-out written `result[i++] = RemoveHead()` puts the pointer copy after the loop's entry test, where `*out++`
  puts it before (SetClass::GetTargetableObjects). The same holds outside `unsigned short` loops: retail stepping a
  local pointer (or a count) after each store (`*corner++ = v`, `array[count++] = v`) is the post-increment in the
  source (MetaSurfacePolygonizer::SubdivideTri). `array[corner++]` with a counter from 0 can be right where a
  stepped pointer looks as good: MetaVolumePolygonizer::CollectFeatures is exact only with the index (0x4BE9A9).
- **`xor reg, reg; mov reg16, [...]`** is an `int` local loaded from an `unsigned short` array ( `int triangle =
  order[i];`); `mov reg16; and 0xFFFF` is the element used as it is. {asm: xor; mov word}
- **A dword bit-mask local with byte ORs** ( `or dword [esp], 4`) is an `int` returned as `unsigned char`
  (GetCornerBits).
- **A raw 16-bit compare after one 16-bit load** ( `cmp cx, 0x800`) is several flag accessors CSE'd into one load:
  `IsButtonEvent()`, `GetButtonNum() == MEF_BUTTON_LEFT`, `GetFlags() & MEF_BUTTON_DOWN` (Editor and TGUIObject
  MouseHandler), not a local copy of the flags.
- **A lookup written out inside a destructor** lets `TGSortedList::Find` expand where an inline helper's extra level
  keeps it out of line (~CharacterAction).
- **A byte walk whose pointer starts at `+2` and reads `[p-2]`, `[p-4]`, `[p-3]` around its `add p, 3`** is
  `bytes[i * 3]`, `bytes[i * 3 + 1]`, `bytes[i * 3 + 2]` indexed by the loop counter, not a `bytes += 3` walk
  (BridgeObjectClass::ApplyGamma, PrepareGamma).
- **Two arrays walked in one loop that retail keeps as two pointers** (ours merges them into one index, `sub ecx,
  esi` then `[ecx + esi]`) were written with a pointer of their own for one of them, `refs++` in the loop's increment
  (BinaryVoxelizer::Finalize).
- **An inline `strcmp` reads its first argument through eax and the second through esi:** where retail reads a
  literal through eax the original wrote the literal first, `strcmp( ".py", &name[length - 3] )`
  (PyEmbed::SaveModules).
- **A `unsigned short` count read as `xor ebx, ebx; mov bx, [..]`** (not `mov bx; and ebx, 0xFFFF`) is an `int`
  local, as the matched twin writes it (BridgeObjectClass::PrepareGamma, as ApplyGamma). {asm: xor ebx, ebx; mov bx, word}
- **An `unsigned short` loop counter shows as `inc; and eax, 0xffff; cmp eax, end`** before each compare, and a
  loop start that reuses a bound masked to 16 bits (MetaVolumePolygonizer::FloodGroup's row loops *(open)*).
- **A constant-trip loop retail counts down beside its index (`dec`/`jne` on a frame slot)**, where ours compares the
  index with the constant, has an `unsigned short` counter (MetaSurfacePolygonizer::Refresh's corner loops).
- **A count of its own beside the loop index:** where retail recomputes `( n & 0xffff ) * 3` at each store beside a widened
  loop index, or steps a second frame slot at the loop's end, the source stores at a separate `unsigned short` count that is
  used again after the loop (MetaSurfacePolygonizer::Refresh passes it to ProcessMesh; DamageTool's copy keeps the same
  counter). It shows as extra branches: the reloads around the slot. A triangle list's own `k += 3` at the loop's end, for
  `i * 3`, is the same sign (CreateFan, MotionBlurPass::Display *(open)*).
- **One bit mask shared by several inlined bit tests (`shl bl, cl` once, then `test [a+i], bl`, `or [b+i], bl`)**
  needs the helpers to build the mask as the same expression: VC6 shares `(unsigned char)( 1 << ( i & 7 ) )` with
  an `unsigned char mask` local but not with `1 << ( i & 7 )` widened to int. DamageBitArray::Set as TestAndSet
  spells it moved MotionBlurPass::Display and MetaSurfacePolygonizer::ClipToGrid toward retail *(open)*; IsSet spelled
  so too closed DamageVoxelGrid::Intersect once the copies it moved were placed (inline.md, "A helper's cost decides
  out-of-line copies two levels away"). {asm: shl bl, cl}

### Locals and evaluation order: vectors and copies

- **A `Force`-style constructor's eax pushed straight as the argument is `&Force( ... )` passed as a temporary,** not
  a named local's address (DamageableObject::BreakOffPiece, as ShipClass passes it).
- **`share * mass` gives `fld st(0); fmul [mem]`; `share * GetMass()` loads the member first** (`fld mem; fmul
  st(1)`): read the member directly where the neighbouring products do (DamageableObject::BreakOffPiece).
- **Two `add reg, 6` in a loop filling unsigned short triangles are `t[0..2] = ...; t += 3;` written twice,** not six
  `*t++` (GlowRenderer::Create).

- **A struct copied into a named local gives retail's "load every field on the FPU, then push" order:**
  `NiColor color = niLight->GetAmbientColor(); fprintf( ..., color.r, color.g, color.b, dimmer );`
  (LightPlacement::WriteScriptProperties), where three getter calls in the arguments load each field late.
- **A 12-byte scratch colour in a 16-byte home, sorted before the NiColorA beside it, is an NiColorA product whose
  alpha is dead:** `NiColorA rgb = normalColor * 1.2f;` (the game's habit: RadarScope, PhaserGraphic). Filling an
  NiColorA member by member gets the size but its reference count sorts it wrong (STNumericBar::UpdateGauge).

- **Copy construction versus member-wise assignment:** `TGPoint3 pt = *this;` (copy constructor) and
  `TGPoint3 pt; pt.x = x; pt.y = y; pt.z = z;` compile differently; the second closed TGPoint3::MultMatrix, and
  `TGPoint3 pt( x, y, z )` matches neither. When retail copies a vector or color field by field, try it. A
  NiPoint3 built from read floats with integer `mov`s is `p.x = x; p.y = y; p.z = z;`, where the constructor gives
  fld/fstp (MultiplayerGame::ReceiveDamageVolumeMessage). A bare `NiPoint3 axis;` with member stores gives retail's
  frame where the constructor-argument form allocates a larger one (ObjectClass::RandomOrientation);
  `member = NiColorA( 0, 0, 0, 0 )` orders the member stores before the next load where four float stores don't
  (TopWindow::FadeIn).
- **Float pairs copied with interleaved `mov eax, [a]; mov [b], eax; mov ecx, [a+4]; mov [b+4], ecx` are one
  NiPoint2 (or struct) member copied whole** (TGInputManager's cursor and move points). Two adjacent float
  out-parameters kept away from a dead slot are an NiPoint2 (Editor::ShowObjectName). Three ReadFloat results side by
  side in a frame one NiPoint3 larger were read into a NiPoint3 local (CameraObjectClass::UnSerialize); one matrix
  frame slot reused for two rotations is one reused local, a frame 36 bytes larger two matrices.
- **Retail writing a point through a register holding `&member`, right after passing `&member` to a call,** is an
  inline `GetPosition( NiPoint2 * )`-style helper (Editor::MouseHandler). Spilled float locals followed by a zeroed
  `NiRect` local point to an inline out-parameter getter (ViewScreenNode::GetScreenRect in
  ViewScreenObject::RenderScreen, MATCH-PENDING on its written-out GetRemoteCam).
- **Evaluation order of three calls in one statement.** `NiPoint3( f(), f(), f() )` with an inline float `f`
  evaluates y, x, z: retail's random axes (y from the first rand) are `NiPoint3( NiSymmetricRandom(),
  NiSymmetricRandom(), NiSymmetricRandom() )` (Gamebryo's helper, NiMath.h); open-coded `rand()` expressions give z
  first (SpinController::CreateClone, SunEffect::Create). `x.SetXYZ( r(), r(), r() )` gives three stack spills and the
  last value stored straight from the FPU (right-to-left argument evaluation).
- **Chained assignments store right to left:** `a = b = v` stores `b` first (`fst b; fstp a`), so write the chain in
  retail's store order (TGIconPoly::UpdateVertices); `points[0] = points[1] = x;` stores the second element
  first (CameraObjectClass::SweepTo), and `a.x = a.y = a.z = 0.0f` stores z, y, x where the NiPoint3 constructor or
  separate member stores give x, y, z (CreateFan). The chain also reloads the stored value from memory for the second
  target (`a = b = x` stores, then reads the first target back); two statements keep it in a register
  (MetaVolumePolygonizer's polygonizer drafts). What a chain does to the operand census is x87.md's "The order of
  two memory operands".
- **A NiPoint3 read component-wise through the pointer `operator*` returns, which no named copy, reference or
  helper reproduces, can be a block-order error elsewhere in the function:** ShipClass::TestLineHit closed when
  its shield fallback became the `else` of the percentage test (the layout then gave retail's NiPoint3 constructor
  verdict, and the read with it). Check the block order against retail before working the read.

- **A velocity local whose x and y are copied by integer moves before its `Length()` (z through `fld; fst`) is
  reused later as the call's out-of-line argument:** `velocity = aim * speed; SetVelocity( &velocity );` keeps it in
  one frame slot, where a fresh `aimedVelocity` local lets the first copy live on the FPU (Torpedo::ReadNetState; PulseWeapon::CreateNetPulse's aim block has the same shape). When retail unitizes the aim
  straight into the velocity's slot and copies the scaled product back through a temporary, the aim itself is that
  local: `velocity = Predict( ... ) - position; velocity.Unitize(); velocity = velocity * speed;` (`*=` scales in
  place with no temporary): Torpedo::ReadNetState, PulseWeapon::CreateNetPulse and TorpedoTube::CreateNetTorpedo
  moved toward retail with it *(all open)*.
- **One 12-byte slot holding two vectors whose lives don't overlap is one reused local.** Retail copying the hit
  normal into the event from the slot the start point used is `start = point; start.Unitize();`, not a second
  `normal` local; the packer gave the second local its own slot (Torpedo::HitPlanet, exact with the accessor
  entry below: MATCH-PENDING, a merged variable shown by the frame alone, as STStylizedWindow::SetMaximumSize). Try each
  earlier local of the same type: only one gives retail's frame.
- **A distance whose difference's z alone retail stores to a frame slot before squaring** (`fstp [slot]`, then
  `fld [slot]; fmul [slot]`) is the difference named first: `NiPoint3 offset = a - b; float time = offset.Length() /
  speed;`, where `( a - b ).Length()` keeps all three on the FPU (Torpedo::SteerTowardTarget MATCH, ReadNetState,
  PulseWeapon::CreateNetPulse, TorpedoTube::CreateNetTorpedo). It doesn't hold where retail spills dz into a 4-byte
  slot of a frame the named local would grow (TorpedoTube::CanHit).
- **An argument vector retail builds in a slot shared with the expression's other temporaries is `&( sum )`** (C4238,
  the TG idiom of GraphicsMenu's `&( string + title )`): `SetVelocity( &( speed * ( rotation * heading ) ) );`
  (Torpedo::SteerTowardTarget MATCH) and `SetVelocity( &( *direction * speed + ship->GetVelocity() ) );`
  (PulseWeapon::CreateNetPulse: one 12-byte slot fewer, retail's frame; it closes PulseWeapon::CreatePulse). A
  block-scoped named local doesn't share the slot. Two points built in the call,
  `LookToward( &NiPoint3( ... ), &NiPoint3( ... ), 1.0f )`, do what a bare block around two named points faked
  (ViewScreenObject::MenuEventHandler). The other way round too: where retail gives each such vector a
  12-byte slot of its own, the `&( product )` temporaries keep them apart, while named locals in disjoint scopes share
  one; and two same-sized aggregates of different switch arms that retail keeps in one slot are one function-scope
  local (WarpEngineSubsystem::Update: `NiMatrix3 scale` for the stretch and the squash).
- **A scratch-register rotation one pick off from the first call's arguments** can be the inline accessor where the
  source reads the member: `ObjectClass::GetObjectByID( GetContainingSet(), targetID )` as DetectCollision writes it
  gives retail's ecx/eax, `containingSet` gives eax/ecx (Torpedo::SteerTowardTarget and HitPlanet, both MATCH). It
  moved nothing in TorpedoTube::CanFire or TractorBeamProjector::UpdateBeam, where the pick sits inside an inline.
- **Two members copied by integer moves into frame slots and then loaded with `fld` at each test and in the branch
  after are two named locals read once:** `float maxAngularAccel = torpedo->GetMaxAngularAccel(); float
  guidanceLifetime = torpedo->GetGuidanceLifeTime(); if ( maxAngularAccel == 0.0f || guidanceLifetime == 0.0f )`
  (TorpedoTube::CreateNetTorpedo's guidance tail, byte-exact; the function *(open: frame)*).
- **Index values computed once before a run of stores through a pointer, when an operand is address-taken (an
  out-parameter local), are named locals:** with `GetGridSize( columns, rows )` every `triList[k] = vertex -
  columns` store reloads `columns`; retail's `vertex - columns`, `vertex - 1` and `( vertex - columns ) - 1` in
  registers ahead of the twelve stores are three locals (ShieldPatchParticles::PatchInstance::BuildGeometry).
- **Two TGPoint3 getter temporaries in one expression open EH states 0/-1** (the first lives across the second
  getter); two statements open none. `( cosf( a ) * GetLength() ) * GetOrientationForward() + ( sinf( a ) *
  GetWidth() ) * GetOrientationRight()` gives the call order getter, scalar getter, intrinsic (PhaserBank's
  GetArcPosition, exact, and CenterOnArc, exact and pending with NiCos and NiSin: two tuples fewer than cosf and sinf).

### Locals and evaluation order: temporaries and returned values

- **A flag store (`mov [esp+N], 0`) before a two-arm branch, with -1 as the only EH state, is a conditional
  expression whose arms return a class by value:** `NiPoint3 location = subsystem != NULL ?
  subsystem->GetWorldLocation() : target->GetWorldLocation();`. The flag is VC6's conditional destruction of one
  arm's temporary; an if/else assignment doesn't produce it (OptimizedFireScript::PredictTargetLocation).

- **Temporaries.** A temporary destroyed right after its last use was unnamed: a TGString freed before the next
  statement is a full-expression temporary ( `GetName().GetCString()`), not a named local
  (STSubsystemMenu::TargetButtonClicked). Implicit conversion versus an explicit temporary:
  `*reason + fileName` matched where `+ TGString( fileName )` gave other temporary slots
  (NetFile::ReceiveChecksumFailure). `TGString( a ) + TGString( b )` builds b first; retail building the left operand
  first is `charPtr + TGString( b )`, the conversion inside operator+ (STSaveDialog, STLoadDialog paths). An implicit
  `TGColorA = NiColorA` conversion copies the converted temporary from its stack slot; an explicit `TGColorA( ... )`
  copies through the constructor's returned pointer (ShipClass::ShowShieldHit). A smart-pointer temporary released
  right after a raw pointer is taken from it is a named raw local ( `NiRender *renderer = UtopiaApp::GetRenderer();`,
  TGMovieManager::LoadForcedMovie). `const T &` stream save parameters: VC6 binds `true`, `false` and accessor results
  to `NiStreamSaveBinary( stream, const T & )`, and those temporaries share one frame slot as in retail's SaveBinary
  copies. Full-expression temporaries share frame slots: `f( NiPoint3( MODEL_FORWARD ), NiPoint3( MODEL_UP ) )` closed
  WarpSet's constructor frame.
- ** `a + b` with a member operator** evaluates `a` first as a call argument and `b` first as a named local's
  initializer (PlacementEditor::MoveCameraToObject); a sum temporary sharing frame slots with the others is VC6's `&(
  a + b )` (C4238, silent at /W3; PlacementEditorMode::Update), never a bare block. *Evidence required:* C4238 is a
  VC6 extension; use it only where retail's frame shares the sum's slot with the other temporaries and no standard
  spelling gives it.
- **Retail's EH states show where a temporary dies:** split the statement there (ChaseCameraMode::GetIdealDirection).
- **Destructor order shows the scope of smart-pointer locals.** When retail releases a group of `NiPointer` locals
  before a later statement, the original had a `{ }` block there, and the block reproduces it
  (MetaNebula::CreateExterior; Nebula::CreateOverlay).
- **A vector sum retail keeps on the FPU is a named intermediate** ( `NiPoint3 lookAt = a + b; forward = lookAt -
  r;`, not `a + b - r`); the tell is a TGPoint3 temporary whose EH state ends after the sum
  (PlacementWatchMode::Update).
- **Returned values: through the returned pointer or a named local.** Assignment through a returned reference
  ( `controllers.RemoveAt( i ) = 0;`) reproduces retail's use of the returned pointer, where a named local does not. A
  function result stored into a member goes through the returned pointer; a named local first (
  `NiPoint3 position = ...; pos[i].pos = position;`) gives retail's direct frame reads (NiAnimBlender::SamplePose). A
  returned NiMatrix3 passed on by address needs a named local (`NiMatrix3 turn = F(); Rotate( turn );`): passing the
  call directly reuses the returned pointer and costs a register. A named local copy passed by reference
  ( `NiMatrix3 rotate = node->rotate; SetRotate( rotate );`) passes `lea` of the local, where an explicit temporary
  `NiMatrix3( x )` passes the constructor's returned EAX (TGAnimationEntry 0x6CC400). An out-of-line constructor whose
  return value is pushed straight into the next call is a temporary built in the argument ( `ApplyForce( &Force( ...
  ) )`), where a named local gives `lea` of the local (ShipClass::ApplyWeaponHit).
- **Retail's EH states decide argument temporaries against named locals:** states that open and close around the
  argument temporaries only (0-1, then 2-3) show `NiPoint3 turn = TGPoint3( a ).GetPerpendicularComponent( TGPoint3( b ) );`
  with no named TGPoint3 result locals; removing those locals also lowered the own cost by 8
  (OptimizedAvoidObstacles::CalculateDirectionAppeal).
- **An address retail holds across a loop of calls is a reference local.** `&volumeList->objects` kept in ebx through
  Damage::CloneGrid's loop is a reference to the pool's array, `NiTArray< NiPointer<MetaVolume> > &volumes`, the idiom
  DamageableObject::Serialize and SendDamageVolumes use. The reference removes one inline site from the caller,
  which can flip a nested inline decision after it (there GetBox's second NiPoint3 constructor): check the budget.
- **A local the registers suggest is ruled out when a `goto` jumps past its initialisation** (C2362): in
  UtopiaModule::ProcessInternalLoad *(open)* retail reads the float before loading the app pointer, but a named float
  there doesn't compile under the function's `goto fileRead`, so the original had none in that scope.
- **`b = a = f()` stores `a` first.** Retail storing a call's result to two places from one register with no reload
  between says the second-written one is on the left: `remap[key] = indices[slot] = PushVert( ... )`
  (MetaSurfacePolygonizer::ProcessDamageAndHoleTri, exact and MATCH-PENDING on other grounds); the other order reloads.
- **A pointer retail computes again from a static buffer was written from the buffer again.** After a call (a
  memset), `weighed` addressed from the static `vertexBuffer` once more gives retail's reload of the static, where
  deriving it from the previous pointer keeps a register (MetaSurfacePolygonizer::Refresh; SubdivideTri).
- **A bit-array index declared `unsigned short` stops one bit mask being shared.** With a 32-bit index VC6 builds
  the mask once (`mov bl, 1; shl bl, cl`) for every IsSet and Set on that index in a loop; an `unsigned short` index
  rebuilds it. It doesn't prove the original's type: MetaSurfacePolygonizer::ClipToGrid gained by it and is
  exact with an `int` index. The reverse sign: `mov r16, [m];
  and r32, 0FFFFh` after a load (not an `xor` before it) is an `unsigned short` local (MetaSurfacePolygonizer::Refresh),
  and a dead store of an `__int64`'s high dword to a slot of its own is an `__int64` variable shifted in place (`key >>= 16;`
  twice on IsCellSet's parameter, MetaVolumePolygonizer::ClipToGrid, MATCH-PENDING).
  {asm: mov top, word ptr top; and top, 0xffff}
- **A table row read by index keeps the row variable live; a stepped pointer doesn't.** Retail reloading `below`
  after each call of a loop and testing `~below & 7` later means the loop reads `cutTriangles[below][i][0..2]`, not a
  `triangle` pointer stepped by 3 (MetaSurfacePolygonizer::ProcessDamageTri: exact with it, MATCH-PENDING on other
  grounds; ProcessTri *(open)*). `a[i] |= b[i]` gives the two-array `sub edx, ecx; [edx + ecx]` form where two
  stepped pointers don't (MetaVolumePolygonizer::FloodGroup *(open)*).
- **An index split into quotient and remainder is the expression written at both uses, not a named local:**
  `slot = (unsigned int)( index - vertexCapacity ) % SIZE; block = GetAt( (unsigned int)( index - vertexCapacity ) / SIZE );`
  (FeatureCollector::SetVert, 66.7 with the difference in a local). The compiler shares the subtraction, and a named one
  changes the numbering of the rest.
- **A reference local held across a call, where retail reads the array again, is not the source.** When retail
  reloads the base pointer right after a call (`mov ecx, [esi + 4]` after it), the source wrote `axis.endpoints[i]`
  at each use; `Endpoint &lower = axis.endpoints[i];` keeps the address in a register across the call, however
  natural it reads (ProximityManager::SortAxis). The reverse of the
  reference-local lever above: let retail's reload, or its absence, decide.
- **eax holding a global on every path to the `ret`, reloaded where a void function needn't, is a return value**
  (TGObject::ResetNextID returns nextID: the reload at 0x6F14B9 stands above the NULL test).
- **A reused variable instead of a discarded result and a second local** can also free a function from the declaration count:
  MultiplayerWindow::BuildMissionMenu looks the title up into the variable its loop reuses, and holds at all 64 counts
  (`tools/ctxscan.py`). Judge such a spelling by the counts it holds at, not by today's bytes.
- **A counter zeroed at the function's top, not before its loop,** supplies earlier zeros and keeps its register: DisruptorGraphic's
  `xor ecx, ecx` at 0x4DD382 is the tips' 0.0f and stays the triangle index. In both beam constructors the one move gave
  retail's frame size and the zero's register (TractorBeamShape, MATCH-PENDING; PhaserBeam 45.5 to 71.4).
- **Array pointers set up after a loop's test mean one running index in the source** (`vertices[count] = ...; colors[count] =
  ...; count++;`), not a pointer stepped per array (TorpedoGraphic's constructor, 80.1 to 97.6; 0x4F4DC4, 0x4F508A).
- **One variable for a value and what it becomes** shows in the frame's slots: `pattern = ~pattern & 0xFF;`
  (MetaVolumePolygonizer::Polygonize), `offsetX *= fraction;` (RadarScope::Update), one out-parameter passed to three getters
  and copied after each (TGAnimationEntry::AddNode *(open)*). Replay the frame packer before guessing: locals
  by references, then last use, each into the newest slot it doesn't meet.
- **An inline helper's outputs come first in its parameter list when retail computes the destinations' addresses last**
  (arguments are evaluated right to left): CutEdge in MetaSurfacePolygonizer::ProcessTri, 64.1 to 99.0 by the order alone.
- **One local per axis or per pass, not one reused,** when the frame's slots differ throughout: OBBLeaf::BoxIntersectsTri's nine
  crossed distances as `cross00` to `cross22` went from 67.6 to 97.9 (the engine's own text then closed it). The frame packing moves as a
  whole, so try it before single swaps. The reverse, one variable for a value and what it becomes, is the entry above.
- **A parameter's home slot holding another value means the original moved a local copy of the parameter:** `unsigned char *out =
  dest;` in ProcessRLERow, whose `count` lives in dest's slot (0x8245EC; 62.4 to exact, MATCH-PENDING).
- **An allocation's count is read from a frame slot: check which.** Calls and branches agree with the wrong count
  (MetaVolumePolygonizer::CollectFeatures sized its textures by the new vertex count, retail by the old, 0x4BED21).
- **`if ( capacity < n ) { delete [] buffer; buffer = new T[n]; capacity = n; } T *local = buffer;`**, the local read back after
  the growth, not set in both arms (MetaVolumePolygonizer::CollectFeatures, 0x4BE6A7).
- **A repeated literal that has a name can be the inline cost a large function lacks:** naming the rings' two counts in their
  allocations and constructor calls supplied the last 106 tuples of MapWindow::CreateOrientationRings, once its sine was written
  `vector * NiSin( angle )` (retail copies a sine to a second slot before a getter call).
- **Counters in adjacent frame slots that share a slot with a small struct are one array** (`int cell[3]`, FloodGroup *(open)*); `cmp reg, 6`
  on a byte offset beside a block copy is one loop filling two arrays, not a memcpy.
- **A vector declared above two arms and assigned in each** leaves its value in a statement temporary later constructor calls don't
  reach, so the next temporary can share its slot; declared and initialised per arm it can't (TractorBeamProjector::DockTarget).
- **An inline helper's named result starts its life at its own call and leaves no copy** (OBBNode::BoxIntersectsBox 0x466E40 *(open)*); an argument
  temporary that has a slot of its own in retail is a named local holding the whole argument (PhaserBeam::OnPreDisplay). A slot also
  refutes a helper: one whose locals would share where retail's don't (SetClass::LookAtObject's `up`, ShipClass::UpdateSubsystems).
- **A copy set before an intermediate loop** (`end = length`) crosses that loop and loses register priority; a value named in a loop block
  that also reads the losing variable raises it, 2 x the block's weight a reference (TGConfigMapping::CopyTrimmed, CharacterClass::FitHeadObject).
- **An uninitialised local declared in a loop and used after an inner loop is live over the whole body** and can hold a callee-saved
  register: look for retail's `xor reg, reg` (BinaryVoxelizer::Build).
