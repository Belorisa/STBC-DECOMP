# Every bug we found

This file lists the bugs found while rebuilding *Star Trek: Bridge Commander*, in plain language. There are two
kinds, and the difference matters:

- **Our mistakes**: places where the rebuilt source did something the original game doesn't. These are fixed as soon
  as they are found, because the goal is a faithful copy of the original.
- **The original game's own bugs**: defects that were in the game as it shipped in 2002. These are kept on purpose and
  labelled, so the rebuilt game behaves exactly like the one players know. A later "fixed" version can correct them;
  [original-bugs.md](original-bugs.md) is its worklist.

## Why our mistakes can slip past the byte check

A function counts as matched only when it compiles to exactly the original bytes, so a matched function's own
instructions are right. It can still hide a mistake in what the bytes don't show, such as which object a variable
belongs to: some of the bugs found by playing, below, were of that kind. And a few functions (the count is in [project-status.md](project-status.md)) are not matched yet:
their source is written and compiles to *almost* the original
code. "Almost" usually means the compiler made a different choice (a register, an order), but sometimes it means the
source really says something different. The byte check can't tell those two apart, so two other checks look for
behaviour:

- **The behaviour checker** runs the original function and ours side by side in an emulator, on the same generated
  inputs, and compares everything they do: return values, memory writes, the calls they make and their arguments.
- **Playing the rebuilt game**: the whole source is linked into a working `stbc.exe` and played, and an independent
  test harness measures it against the original in 152 scenarios.

## Our mistakes, found by the behaviour checker

Each of these was found by the checker, confirmed against the original's code, and fixed. Most are tiny: a constant,
an order, a sign. That is exactly the kind of difference a reader would never notice and a player might.

| where | what our source did wrong | what it affected |
|---|---|---|
| `SaveTGAFile`, `SaveBMPFile` | opened the screenshot file in a different mode than the original's `"w+b"` | screenshots |
| `ReticleWindow` | used the wrong minimum width (the original's is 4.0) | the size of the targeting reticle |
| `STToggle::GetDesiredSize` | used the wrong indent (the original's is 5.0) | the layout of toggle buttons in menus |
| `TorpedoTube::CanHit` | accepted any non-zero value as "yes" where the original accepts exactly 1 | when a torpedo tube judges it can hit |
| `CharacterClass::ResolveConflict` | read a value twice where the original reads it once | which of two competing animations a bridge officer plays (a glance, a turn) |
| `ProximityManager::SortAxis` | stored object pairs in the opposite order, at the other end of the list | the order in which nearby objects are checked for collisions |
| `TractorBeamProjector::DockTarget` | made two calls in the wrong order | docking with the tractor beam |
| `MetaSurfacePolygonizer::ProcessTri` | turned a negative number into a huge positive key | the shape of the holes cut by damage |
| The damage polygonizer, several functions | advanced a counter once where the original advances it twice; a threshold passed in the wrong place; a flag never set | the geometry of damage holes |
| `TGGeomUtils.CalcAngularDifferenceSingle` (scripts) | two parameters had swapped roles | an angle helper the mission scripts call |
| `PlacementEditor::ConfigureLight` | resized an overflowing panel and laid it out, where the original only resizes | the placement editor's light panel |
| `DisruptorGraphic` | used constants that differ from the original's in the last digit | the shape of disruptor beams, imperceptibly |
| `Torpedo` hull hit | called the script handler with a different argument format | what the scripts receive when a torpedo hits a hull |
| `TGUIObject`, `STNumericBar::Resize` | read a shape twice, and tested a value as a number instead of a flag | interface layout |
| `MetaNebula::CanSee` | compared distances in a different order | whether a ship inside a nebula can see another, in rare cases |
| `Nebula::CreateSphere` | stored an intermediate value in a `float` variable where the original keeps it at the processor's higher precision | the nebula sphere's shading, for extremely small sizes, where ours overflowed |
| `MultiplayerGame::ChecksumCompleteHandler` | renamed a duplicate player "Name(2)" where the original writes "Name2" | player names in multiplayer |
| `MultiplayerWindow::SelectServerHandler` | called a script with a different argument format | the mission description shown when choosing a server |
| `TGParagraph::InsertChar`, `AppendChar` | treated a character code as signed, so one special glyph became a negative number | a separator symbol in the crew's dialogue text |
| `STSubsystemMenu::TargetButtonClicked` | targeted a different random working subsystem than the one it picked | which subsystem the player targets from that menu |
| `SetClass::Render` | accepted any non-zero value where the original accepts exactly 1 | when rendering waits for the screen buffer |
| `TorpedoTube::CreateTorpedo`, `PulseWeapon::CreatePulse` and their network versions | built a temporary value differently | the clean-up path if an error interrupts firing |
| `MetaNebula::CanSee` (again), `PlayerReticleWindow::PlaceOnTarget`, `OptimizedAvoidObstacles::TestCourseOverride`, `TGFrame::TileFrame` | each reintroduced by changes made only to raise the byte score: a comparison order, a call order, where a list is created, which way a loop tests its end | nebula visibility, the targeting reticle, AI obstacle avoidance, tiled interface frames |

The last row is a lesson of its own: changes made only to get closer to the original bytes can quietly change
behaviour. The behaviour checker now runs after every round of work.

The checker found no difference in any of the functions that were still not matched when it last ran over all of them. Its trials
reached less than a third of the code in four, so for those it says little. In some others most trials ended early on both
sides (a fault, or the step limit): in `MetaVolumePolygonizer::FloodGroup` only 1 of 40 ran to the end.

## Our mistakes, found by playing the rebuilt game

| what happened | the cause | fixed in |
|---|---|---|
| The first rebuilt game crashed while saving its settings | `TGConfigMapping::SaveConfigFile` allocated one byte too few for a section title like `[General]`, which overran its slot in the game's memory pool and broke the pool | the source |
| The mouse cursor jumped to the top-left corner on every movement | four variables we had made separate globals were really part of the input manager; the real ones were never set | the source |
| Loading a save made with the original game crashed | the rebuilt game set up its modules in a different order, so the music manager took the sound manager's ID, and the save pointed at the wrong object | the tool that links the game: modules now start in the original's order |
| The disc check failed | the game reads a few bytes from its own program file's header; the rebuilt file had zeros there | the linking tool |
| Saved games went nowhere | the rebuilt game's folder had no `saves` folder, which the game never creates itself | the linking tool |
| The editors' mouse dragging behaved oddly | the editors read the cursor position where the original reads the mouse's movement | the source |

## Things that looked like our bugs but weren't

- **A crash when a ship is destroyed while the AI is fighting it.** Our build crashed in some test runs and the
  original seemed not to. Forcing the situation showed the original crashes in exactly the same way: it is the original
  game's bug (below).
- **Black screens after switching away from the game in fullscreen**, seen once. Players of the original report the same
  on modern systems; it is parked until it happens again (see [issues/README.md](issues/README.md)).
- **Damage and timing differences in single test runs.** With more runs on each side, they disappeared into the
  original's own run-to-run variation.

## The original game's own bugs

### The ones that matter to players

These are described in full, with how to reproduce them, in [original-bugs.md](original-bugs.md):

1. **A crash when a ship is destroyed.** The game deletes the ship's object while an AI script still uses it; the
   script's next call reads freed memory. Whether it crashes depends on what that memory holds by then. The same bug
   is behind the crashes with cloaking AI ships and in ramming tests.
2. **A crash when warping the player to a star system that doesn't exist yet.** Reported by others; not yet
   reproduced here.
3. **Damaging nebulae hurt almost nothing**: the damage is applied once, to ships already inside, and never again.
   Reported by others; not yet reproduced here.
4. **A debug function for the AI kills or freezes the game** (only reachable by modders). Reported by others; not
   yet reproduced here.

### The small ones, labelled in the code

While rebuilding the code we found many smaller defects, too small to notice in play or harmless in practice. Each one
is kept exactly as the original has it and marked in the source with a comment starting `// BUG:`, so anyone can find
them with a search. There are about 400 such notes in 200 files. Some 70 of them mark code that is merely redundant (the
original does the same thing twice); the rest are real defects, for example:

- memory that is never freed on an error path (a directory listing, a dialogue line, a copied key);
- a pointer used before it is checked for "nothing", or never checked at all;
- a colour test that checks the red component where the blue one was meant;
- a hit point passed again as the hit direction;
- a random number that wraps around instead of going negative;
- an image copy that steps through rows using the other image's row width;
- a particle effect that moves only a third of its particles' velocities.

None of these is fixed here, on purpose. They belong to the future fixed version, together with the four above.
