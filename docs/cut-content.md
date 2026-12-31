# Cut and unused content of the original game

What retail Bridge Commander 1.1 still carries but never uses: modes without scripts, missions that were merged or
dropped, voice lines nothing plays, engine functions that are empty or have no caller. This branch keeps all of it as
it is; bringing something back belongs on a mod or on the separate fixes branch.

**Sources.** The game's Python scripts, read in the official SDK 1.1 (`Build/scripts`; paths below are relative to
it), which has every script module of the retail game except `KeyboardBinding` and `Local`; retail's text databases
(`data/TGL`) and sound files (`sfx`); and this repository's source of `stbc.exe`.

**What "unused" means here.** No script and no string of `stbc.exe` names the thing. A name put together at run time
can escape that search, so each entry says how sure it is:

- **certain**: the code itself shows it (an empty body, a missing file, no caller);
- **likely**: nothing names it, and no way to build the name was found;
- **a guess**: a reading of the traces, with nothing that proves it.

## Multiplayer modes

`data/TGL/MultiplayerMissions.TGL` describes six missions. Four have scripts (`Multiplayer/Episode/Mission1`, `2`, `3`
and `5`): Death Match, Team Death Match, UFP vs. Non-UFP Death Match and Defend the Starbase.

| mode | what is left | sure |
|---|---|---|
| Mission4, "Turkey Shoot" | the text: who destroys the most freighters, transports, shuttles or escape pods in the time allowed | certain |
| Mission10, "The Border Skirmish" | the text: Klingons against Romulans over a sector nobody clearly owns | certain |
| Mission6 | a second mode with a starbase to destroy: `Multiplayer/MissionShared.py:242` names its script | certain that it was planned |
| Mission7 | a mode that ends when the Borg are destroyed: `END_BORG_DEAD` (`MissionShared.py:30`) and its handling at line 245 | certain that it was planned |
| Mission9 | a mode that ends when the Enterprise is destroyed: `END_ENTERPRISE_DEAD` (`MissionShared.py:31`), handled at line 256 | certain that it was planned |

The Borg have a species number as well (`SPECIES_BORG`, 715). No Borg model, ship script or sound is in the game.

## Campaign missions

The campaign has 26 missions, and their numbers have gaps. `MainMenu/mainmenu.py` still defines events and handlers for
seven missions that have no script and no button: E2M3, E4M1, E4M3, E5M1, E5M3, E7M4 and E7M5 (certain).

- **E7M4 and E7M5 were merged into E7M3** (likely). E7M3 plays lines named after both and loads the placement file
  `E7M5_P`. A comment in `Maelstrom/Maelstrom.py:17` calls E7M5 a "Bonus branch" and counts the Cardassian freighters
  destroyed in it, "checked in Episode 8".
- **E3M3 was merged into E3M2** (likely). E3M2 plays lines named E3M3, and the recordings lie in its sound folder.
- **E2M3 left its briefing behind** (certain). `E2M3Briefing` in `Maelstrom/Episode2/Episode2.py:145` asks for the text
  database `E2M3.TGL` and the mission script `Maelstrom.Episode2.E2M3.E2M3`. Neither exists, and nothing calls the
  function.
- **An E1M8 is mentioned** in an example comment in `Bridge/HelmMenuHandlers.py:119`. Nothing else is left of it.

Scripts that no other script names (likely unused):

| where | scripts |
|---|---|
| E4M6 | `AttackAI`, `BOPKillAI`, `CebalraiFreighterWarpAI`, `DamageGalor`, `DamageLightGalor`, `InitialBOPAI`, `RammingKeldonAI`, `RihaFreighterFleeAI`, `RihaGalorAI`, `TransportAI`, `E4M6_Cebalrai3_P` |
| E7M3 | `AttackerGroup1AI`, `AttackerGroup2AI`, `CircleAI`, `DefenderAmbushAI`, `ReinforcementAI` |
| E5M4 | `DistanceCheckAI`, `FollowAI`, `PatrolAI` |
| E7M1 | `E7M1NebulaAI`, and two placement files |
| E6M2 | `E6M2_AI_Galor2_Geble`, `E6M2_AI_Night_Ona` |

## Characters

Three characters have a setup script in `Bridge/Characters` that no mission uses (likely):

- `Hanson`, a captain. He was never finished: his script gives him Data's head model.
- `Barel`, a Romulan.
- `Kartok`, a Klingon.

## Voice lines

5004 text entries have a recording. The scripts and the program name all but 895 of them. The names of 289 of those fit
a pattern that may be built at run time (a numbered variant, a goal's audio), which leaves **606 lines that nothing seems
to play** (likely). Most are variants and reminders. Some show a scene that went another way:

| line | text |
|---|---|
| `E6FollowOrders5` | "...I have no choice but to relieve you of command." |
| `E8M2DataVolunteer1` | "I volunteer to beam over to the device." |
| `E8M2MatanDepart01` | "Sir, Matan's vessel appears to be fleeing." |
| `E7M4GeronimoDead1` | "Sir! The distress signal from the Geronimo has ceased." |
| `E4MeetEnterpriseGoalAudio` | "We are to rendezvous with the U.S.S. Enterprise at Starbase 12." |
| `E3M1L045` | "Captain, may I remind you that Starfleet regulations prohibit red alert in space dock?" |

E1M2 has the most of any mission, 46: a longer lesson in the tactical controls, and a count of the asteroid fragments
destroyed. Quick Battle has 30, among them banter after a won or lost simulation, and announcements for ships such as
the Enterprise, the Peregrine and the Ran Kuf.

## Ships, weapons and sounds

- **Decoys** (likely). The Sovereign has a "Decoy launcher" (`ships/Hardpoints/sovereign.py:1124`), a decoy has its own
  ship script, `LaunchObject` in `Actions/ShipScriptActions.py` can launch one, and there is a sound `decoydeploy`. No
  script launches one.
- **Cardassian Facility** (likely). `ships/CardFacility.py`, with a hardpoint file of its own and the Cardassian outpost's
  model. Nothing loads it.
- **Weapon sounds** (likely): `Kessok Cannon`, `Klingon Cannon`, `cardassian_beam_a` and `cardassian_beam_b`.

## Features the program carries but never starts

`stbc.exe` holds complete functions that nothing calls: no other function, no table and no script. That alone doesn't
make them cut content. Many belong to a set that was always written whole, or were replaced by another way of doing the
same thing. The ones below add up to something a player or a mission author could have had. That nothing calls them is
certain; what they were meant for is a reading of the code. The demo (February 2002) and version 1.0 don't call them
either.

- **Pulsing lights.** A finished kind of light for a scene: a group of lights that fade one into the next over a set
  time, shining on chosen objects or on everything (`src/game/PulsingLight.cpp`). The loader of saved
  games knows the type, but nothing makes one, and scripts have no function for it; only its type number,
  `CT_PULSING_LIGHT`, reached them. It also has a fault: a light meant for chosen objects would never reach them.
  Probably for warning lights or beacons (a guess).
- **Textured sparks.** A second kind of spark, drawn as a textured streak that changes its width and length as it flies
  (`TexturedSparksController`). Scripts know the class, but have no function to create one. The game uses the plain
  sparks (`SparkParticleController`).
- **Explosion plumes that bounce.** The burning plumes thrown out by explosions can bounce off a surface they hit: the
  code for the bounce is there. The function that names the object to test against
  (`ExplosionPlumeController::SetPickRoot`) is never called, and it forgets the object again before it returns, so
  plumes fly through everything.
- **Another way to break ships apart.** At the highest damage setting, pieces break off a ship. Next to the code that
  does it lie unused functions for more: whether two pieces overlap, the part two pieces share, the part they don't
  share, cutting the damage to a piece's shape, and moving whole parts of the model over to a new piece
  (`DamageVoxelGrid::Overlaps`, `Intersect` and `Difference`, `MetaVolumePolygonizer::ClipPoints`,
  `TriShapeInfo::MoveTo`). Probably an earlier method, or pieces that were to break again (a guess). A function that
  should tell how much of a ship is left (`Damage::GetSetFraction`) divides a number by itself.
- **A nebula with an edge.** Nebulas make distances count as longer for the sensors. The game has two ways to do it, for
  a whole region and for a cloud made of spheres. A third splits space at a flat plane, with one factor on each side
  (`PlaneDistanceModifier`). Nothing creates it.
- **A camera that keeps looking at a point.** `CameraObjectClass::LookAt` sets a point to watch. The camera's update
  obeys it, and saved games store it, but nothing ever sets it. The camera modes do this work in the finished game.
- **Skipping one spoken line.** `CharacterSpeakingQueue::SkipCurrentLine` stops the line a character is saying and goes
  on with the next. In the game, the skip key (Backspace) uses another function, which skips the running scene.
- **An event that makes a character speak.** `SayLineEvent` carries the name of a line. It can be saved and loaded, but
  nothing sends one.
- **Muffled sound.** Scripts can put one of three filters on a sound region: none, mute and muffle (`FT_MUFFLE`). Muffle
  does nothing: the region ignores it, and the function meant for it (`TGSound::SetMuffled`) is empty. No script asks for
  it.
- **Game controllers.** The program reads up to four joysticks or gamepads every frame, with all axes, buttons and the
  hat, and passes each change on to the open windows as an event (`ET_GAMEPAD`). No window and no script does anything
  with it. An older reader for joysticks is unused as well (`TGSystemWrapperClass::PollJoystick`); it always asks for the
  properties of the first joystick, whichever one it was told to read.
- **Game mode in the GameSpy listing.** The code that would let an event change the mode a server reports exists, with
  its event `ET_SET_GAME_MODE`, but `GameSpy::RegisterHandlers`, which would connect the two, is never called.

## The disc check

The check for the game disc carries two unused parts.

- **Nine ways to end the game** (certain that they are unused; their purpose is likely). Behind the window that asks for
  the disc lie nine tiny functions: two that hang the game, one that prints "Render Error" for ever, two that crash it,
  three that quit with different codes, and one that does nothing (`src/game/CDCheckWindow.cpp`, `0x4FCA40` to
  `0x4FCAD0`; the names there are ours). They were probably meant to punish a failed check in a way that looks like an
  ordinary fault. In the finished game a failed check only offers to try again or quit.
- **Turning off AutoRun** (likely). Two functions switch off Windows' AutoRun for every drive and put the old setting
  back (`DisableAutoRun` and `RestoreAutoRun` in `src/game/BezierCurve.cpp`). The game disc starts its own menu through
  AutoRun, so they were probably meant to keep that menu from appearing when a player put the disc in during a game.

## Unfinished or unused engine code

| what | where | state | sure |
|---|---|---|---|
| stepping a toggle button back | `STToggle::PreviousState` | complete, no caller. The right arrow key steps forward; the left arrow does nothing | certain |
| a curve built point by point | `BezierCurve::SetPoint` and the constructor that takes a number of points | that constructor writes through a pointer it never set, so using it would probably crash | certain |
| adding a system to the repair pane | `EngRepairPane::AddSubsystem` | tests the wrong pointer, so it never adds a real system. The pane is refilled from the repair list instead | certain |
| moving all backdrops to another place | `Backdrop::MoveAllToSet` | complete, no caller | certain |
| putting one torpedo back | `TorpedoSystem::AddTorpedo` | complete, no caller. Reloading uses `LoadAmmoType` | certain |
| lower texture sizes on the fly | `ImageManagerClass::SetMipmapSkipLevel` | complete, no caller. The texture detail option picks other files instead | certain |
| shield flashes in saved games | `ShieldPatchParticles::Save`, `Load` | complete, no caller: a flash is gone after loading | certain |
| loaded models and icons in saved games | `TGModelManager::Serialize`, `TGIconManager::Serialize` and their loading twins | complete, no caller | certain |
| a multiplayer message | `MultiplayerGame::Unknown69FFF0` | opens a message and reads nothing from it; no message type leads to it | certain |
| detail texture of a backdrop | `BackdropSphere::SetDetailTextureFileName` | empty body; the tiling values beside it are kept | certain |
| simplifying a backdrop | `BackdropSphere::SetDecimate` | empty body | certain |
| moving a repair up or down by one place | `RepairSubsystem::IncreasePriority`, `DecreasePriority` | complete, no caller. The repair pane sends an event that moves a repair straight to the front or the end | certain |
| Helm keeping to its orders | `UpdateOrders`, `Bridge/HelmMenuHandlers.py:1543` | "FIXME: Implement this" | certain |

## Developer tools still inside

`stbc.exe` contains a placement editor and a backdrop editor (`src/game/PlacementEditor.cpp`,
`src/game/BackgroundEditor.cpp`), which write their results as Python scripts. The event
`ET_INPUT_DEBUG_TOGGLE_EDIT_MODE` switches the edit mode on and pauses the game (`TopWindow::ToggleEditHandler`), but no
script of the SDK binds a key to it. Whether the editors still work in retail has not been tried.

Other tools are left without a way to start them (certain that nothing calls them):

- **Pictures of the damage model.** Ships are divided into small cells for damage. Functions draw the cells inside a ship,
  those on its surface, the whole grid, the reach of a damage point and the outline of each broken piece in one of five
  colours (`NiBinaryVoxelData::GetInsideVisualRep`, `GetBoundaryVisualRep`, `GetVoxelGridVisualRep`,
  `MetaVolume::GetInfluenceGeometry`, `MetaVolumePolygonizer::CreateGridLinesNode`). The first two are not cut: the SDK's
  DamageTool shares this code and calls them.
- **Filters for ship properties.** `TGModelPropertyManager::GetFilteredTemplates` and `GetRegisteredFilters` serve the
  SDK's ModelPropertyEditor, which calls both.
- **A Python prompt** in a text window (`PyEmbed::RunConsole`).
- **An object log.** Functions open a log file and close it with a list headed "BIG OBJECT LIST", the largest object of
  each kind. Several parts of the game still put together lines for this log, but the function that should write them is empty.
- **Checks and traces.** The window for failed checks ("Assert failed!") is complete, and so is the reader of
  `TGTraceStream.cfg`, which chooses what trace text to show and where. The checks and the trace calls themselves were
  left out of the release.
- **Profiling.** The program loads Intel's VTune library when it finds it, but never calls the two functions that pause
  and resume the measuring (`TGApplication::PauseSampling`, `ResumeSampling`).
