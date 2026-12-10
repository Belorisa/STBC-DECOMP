# Bugs of the original game

Defects that retail stbc.exe 1.1 has itself, found by running retail and the source-linked build side by side. This
branch is the byte-exact preservation build and keeps them (user's ruling, 2026-10-30: `docs/rulings.md`); each is a
work item for the separate fixes branch, which doesn't exist yet. Bugs of our reconstruction, where our build behaves
unlike retail, are in `docs/issues/README.md` instead.

An entry says what goes wrong, how to reproduce it, the evidence that retail does it too, where the code is, and a
direction for the fix. A fix on the fixes branch states whether it changes the game's behaviour or only removes the
crash, since a fix that changes behaviour makes that branch differ from the original on purpose.

## 1. AI scripts use a ship after it has been deleted (crash)

**What happens.** When a ship is destroyed, the game deletes its object in two stages:
`TGEventHandlerObject::DeleteMeStage1` posts a private `ET_DELETE_OBJECT_PRIVATE` event, and `DeleteMeStage2`
(`src/game/TGEventHandlerObject.cpp`) deletes the object once the other handlers have seen it. `ShipClass`'s scalar
deleting destructor returns the memory to the class's own `TGPool`, whose `Free` writes the free-list link into the
object's first word, its vtable pointer. An AI script still holding the ship calls into it 10 to 30 ms later. In the
measured case the call is `BaseObjectClass.GetWorldLocation` through `_wrap_BaseObjectClass_GetWorldLocation`, whose
virtual call then reads its target from the freed block. The process faults at an address that depends on what the
freed memory holds: 0, a float of the ship's data, or another heap address. When the read happens to land on
something harmless, the game carries on, which is why the crash looks intermittent.

**Reproduce.** Quick Battle, a KessokHeavy under the stock AI attacking a Galaxy that circles (yaw), with the Galaxy's
hull set to 1500 and its shields off, so it dies within the first minute. Retail crashed in 4 of 4 runs and the source
build in 4 of 4, at 30 to 40 s, with the same deletion path and the same stale call on both. With the stock hull
(15000) the Galaxy usually survives the 90 s and neither build crashes.

**The same bug, traced in two more situations.**

- A Warbird under the stock AI against a parked Galaxy crashes within about a minute in both builds (2 of 2 runs each),
  through the same `DeleteMeStage2` deletion and a stale `GetWorldLocation` call 10 ms later. This is the "cloaker AI
  crash" that follows a cleared target.
- A Bird of Prey ramming a Galaxy crashed retail in 2 of 5 runs and the source build in 1 of 5: the same deletion, then
  a script call through `_wrap_BaseObjectClass_GetWorldForwardTG`. So the stale call isn't one particular wrapper: any
  script call on the deleted ship can fault.

**Direction.** The engine can't make a raw SWIG pointer safe after `delete`. Either the AI scripts drop their
references when the ship is destroyed (whether `ET_OBJECT_DESTROYED` reaches them before the deletion is to be
checked), or the wrappers look
objects up by ID (`TGObject::GetObjectByID`) rather than keep pointers. The script-side fix changes no engine code.

## 2. Warping the player between sets crashes when the destination set doesn't exist yet

**What happens.** A set-to-set warp of the player ship access-violates at `0x004090EB`, inside
`Mission::PlayerEnteredSet` (`src/game/Mission.cpp`), unless the destination set was created before the warp. The
handler asks the ship for its containing set and reads that set's name with no check; the fault offset fits a null
containing set at the moment `ET_ENTERED_SET` is handled.

**Reproduce.** A scripted warp of the player to a set that is created by the warp itself. Not yet run on our side; the
function is an exact match, so the source build has the same code.

**Direction.** A null check on the containing set in `PlayerEnteredSet`, or creating the destination set before the
warp sends the player in. Confirm the null set with a trace first.

## 3. A damaging nebula hurts only the ships inside it when it is created, once

**What happens.** `Nebula::SetupDamage` gives a nebula a shield and hull damage figure, and
`Nebula::DamageObjectsInside` (`src/game/Nebula.cpp`) raises `ET_ENVIRONMENT_DAMAGE` for every ship inside, 16 times
a second. The damage is applied only once, one sixteenth of the figure, and only to ships that were inside when the
nebula was created; a ship flying in later takes nothing. In the campaign the player arrives in the E3M2 dust cloud
after it is built, so it never damages the player, although the mission's crew lines warn about it. The repeated
event and the one-tick amount read as a per-second damage that was meant to keep applying.

**Reproduce.** Not yet run on our side. A nebula created around a ship, and a second ship flown in afterwards; compare
the damage each takes.

**Direction.** Find where the damage is consumed (`ShipClass::EnvironmentDamageHandler` and what decides "present at
creation"). Fixing it changes gameplay (E3M2 would start hurting the player), so it is a design decision for the
fixes branch, not only a crash fix.

## 4. ArtificialIntelligence.LogAITree kills or stalls the game

**What happens.** The debug call `ArtificialIntelligence::LogAITree` (`src/game/ArtificialIntelligence.cpp`) ends the
process when it is enabled after an AI exists, and stalls the load when it is enabled at boot. Shipped scripts don't
call it, so it affects only modders and debugging.

**Reproduce.** Not yet run on our side.

**Direction.** Trace a run with it enabled to find the fault, then decide whether it is worth fixing or only worth
documenting for modders.
