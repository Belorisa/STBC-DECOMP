# The user's rulings: the rules in force

`AGENTS.md`, "Policies", states the principles. This file holds the general rules the user ruled, by topic.
`docs/rulings-cases.md` holds the decisions they came from, in the same sections: the single functions, headers and
units, with dates and reasons. Read a case there when a function, header or unit is named in it.

- **What decides:** this file for a rule; `config/exceptions.md` and the build for what a function counts as today. A
  case records what was decided then, and never overrides either.
- **Only the user adds or changes a ruling.** One that replaces another replaces its text: here, in the cases, and in the
  function's row of `config/exceptions.md`, in one commit.
- **A decision about one function isn't a rule.** It goes in the cases, and never justifies another function. If a function
  counts only by such a decision, it gets a `RULED-MATCH` row in `config/exceptions.md` ("How a function counts").

## How a function counts

| group | what it means | where it is recorded |
|---|---|---|
| matched by the rules | exact bytes, and the general rules below decide every doubt | nowhere: the default |
| matched by a ruling on the function | exact bytes; the user accepted this function by name, and said it is no rule | `RULED-MATCH` in `config/exceptions.md` |
| pending | exact bytes, held back by a [match] rule | `MATCH-PENDING` note and row |

The headline, "matched under the rules", is the first two together; the build prints the second on a line of its own. The
second group is empty: on 2026-12-28 the user moved every function the general rules don't decide to pending.

## Merge acceptance: lost matches and dips

| evidence for the change | what happens |
|---|---|
| strong: retail itself (its instructions, its tables such as `.CRT$XCU`), or an original build that retail doesn't contradict | it goes in; its lost matches and dips are accepted at merge (`--accept`) |
| medium: the Gamebryo text alone, or two sources that disagree | the user decides |
| weak: only the inline budget, the registers or the schedule fit it | it never costs a match |

- Retail's bytes win over every other source. One commit per cause; the user sees every loss in a table after the merge.
- **The brake:** more than five exact functions lost to one cause (pending ones count) goes to the user first.
- A lost function is reopened with a `// PARKED:` note and a card naming the change. The change is never undone, and no
  header tuned, to get it back.
- An evidence-backed correction may lower the score of an edited, non-matching function (`--accept`, on its card). A dip
  from a spelling experiment may not go in.
- Any other lost match goes to the user.

## Declaration-sensitive and declaration-count functions

- Only the user lists a function in `config/declaration_sensitive.txt`. A listed one may flip, with its source
  unchanged, between the byte states its line records; a new state goes to the user.
- A function under 1000 bytes is never parked as declaration-sensitive without a `ctxscan` run or a header-only A/B that
  flips it. It is restored by a real declaration or include only, its evidence in a comment; a dummy one is a fakematch.
- A declaration order only the function's own bytes show is `MATCH-PENDING`.
- An include that retail's COMDAT order proves is kept, though its host header is a best guess.

## Invented helpers and invented text

An inline helper, accessor or macro that nothing in retail names is marked `(invented)` at the code and listed at merge.
What proves that it *existed* decides how the function it closes counts:

| evidence that the helper existed | the function it closes |
|---|---|
| a sibling or debug build shows it (DamageTool's `Slice::GetNumBoundaryEntries`, an AnimOnly body), or the lineage text has it | `MATCH` |
| retail's inline `unsigned short` widening idiom (`mov reg16, [m]; and reg32, 0xffff`, which VC6 emits only for an inline function's `unsigned short` result), even without a sibling | `MATCH` |
| an existing accessor whose callers copy its `float` result through `fld`/`fstp` in retail: the spill shows a second copy level inside the accessor, and only its spelling is unknown (an inner inline, a named local or a value wrapper give the same code) | `MATCH`; the spelling is marked `(invented)` at the accessor |
| retail copies a `float` through `fld`/`fstp` where the plain expression gives integer moves: the copy is an instruction of its own in retail, so the copy level is the original's, whether it sits in the accessor (a second or a third level) or in the caller as a member or an accessor result read into a named local (`float top = clientArea.top;`) | `MATCH`; an invented spelling inside an accessor is marked `(invented)` |
| a proven rule of the compiler places the statement: an instruction retail has on the other side of a branch or a join from ours, which C2's scheduler never moves across (docs/c2-backend.md, "Regions"); the rule decides the statement's place, not its spelling | `MATCH` |
| retail's EH states show the temporary or the copy: a state retail ends where only that spelling ends it | `MATCH` |
| the register priorities need one more candidate in the block (`c2trace --why-retail`) **and** the same file spells the same call's result as a named local elsewhere (the file's habit) | `MATCH-PENDING` (user's ruling, 2026-12-28), as the priorities alone or a habit alone |
| only inline-budget arithmetic, the schedule, the frame's size, or the bytes closing (a bare scope block included) | `MATCH-PENDING`: the exact bytes kept in the tree, a ledger row in `config/exceptions.md` |
| the evidence points at a call, and the callee's body is written out by hand instead | `MATCH-PENDING` |
| retail's bytes show the member read directly | no helper: the callers read the member |

- A helper with evidence of its own is `MATCH` when it closes or clearly raises at least two independent functions;
  functions of one family (twins, sibling classes with one body) are one piece of evidence. An idiom seen in other classes
  isn't evidence for the helper.
- A later Totally Games build (Tesla_pt.exe) counts as a sibling where its own caller has retail's call pattern.
- **An ordinary spelling chosen on budget, schedule or registers is `MATCH`** when no helper, local, block or statement is
  added: either spelling is one a programmer types. Anything added on the same grounds is `MATCH-PENDING`.
- **Exact bytes with sensible source beat an open function:** what only the bytes support is kept as `MATCH-PENDING`.
- `MATCH-PENDING` too: a local that only moves a load or stops a tail call; a declaration's place, unless retail's
  instructions show the order; one condition tested again for each use; a value called again beside the local that holds it.
- Refused, so the function stays open: parentheses in a caller's expression that do nothing a reader could see and only
  steer the schedule, unless the user takes them as pending; a condition repeated only to steer block order; a member
  nothing reads; a spelling used in some copies of a repeated block and not in others.
- A float accessor may return `( x )` where retail shows the copy; it is switched only when a full build loses no match. Where only the
  schedule shows the parentheses, the function they close is `MATCH-PENDING`, the bounds accessors' `GetRight()` and
  `GetBottom()` included.
- A loop whose body compiles to nothing is a release-empty trace macro, one marked macro in a shared header.
- Invented text (a compiled-out trace's strings) is marked `(invented)` too.

## Names

- Direct evidence first (SWIG and engine strings, asserts, symbols, the scripts a class was ported from), then lineage. A
  behaviour-derived name is allowed after them, marked `(name invented)`, proven byte-neutral, and replaced when evidence
  turns up. One Opus lane names a class, a class family, or a subsystem of small classes.
- A name from a script takes the project's style without the Hungarian prefix; a SWIG string outranks it.
- A NetImmerse local keeps its Hungarian name only where the debug copy's frame order proves it.
- A tool's objection never chooses a name.

## Listed apart: neither matched nor open

`PATCHED` (binary-patched in retail, written as the original), `ORIGINAL-ASM`, `IMPORT-THUNK` and `LIBRARY-DATA`, each with a
row in `config/exceptions.md`. No assembler is added to the toolchain.

## Build flags and precompiled headers

- NetImmerse builds with `/YX`. A game unit builds without a precompiled header, but for the 224 that read the shared header list first
  (`src/game/GameHeaders.h`, then `#pragma hdrstop`), which have `/YX`, and the exceptions below.
  A new game file with the engine, framework and audio headers starts with that list too.
- A game unit gets its own `/YX` or `/Ob2` only when its matches and its retail section order both improve; for `/YX`,
  retail's own EH states may stand in for the order when the unit gains and loses nothing. Never because a neighbour has it,
  or to move a score. The evidence is recorded in `docs/toolchain.md`. Exceptions are the user's, unit by unit.
- A TG framework unit may take its own `/YX` without a gained match when it puts most of the unit's initialisers at retail's exact
  place, where hardly any stand without it, and no function is lost (user's ruling, 2026-12-30).
- A game file with a short include list (without the shared list of engine, framework and audio headers most game files start with)
  may do the same (user's ruling, 2026-12-30), when it also puts more functions in retail's order than out of it; a function of
  `config/declaration_sensitive.txt` in a known state is no loss.

## NetImmerse: the debug build and the Gamebryo lineage

- The SDK's debug NetImmerse 3.1 proves names, files and statements. The Gamebryo text is followed; where retail's bytes
  disagree, the bytes win, with a comment naming the functions that decide it.
- A statement either source shows, and retail compiles to nothing, stays under a `// LINEAGE:` note. The note is for
  NetImmerse only.

## Source shape and placement

- Source is never shaped to avoid a `_$E` renumber, to hold a declaration-sensitive match, or for a tool.
- A unit's definitions follow retail's address order. A move that would cost a match waits until the function is chased.
- A helper retail places at its definition has no `static`. `@unit` names the unit whose copy retail kept, strictly.
- Static-initialiser runs are placed by the `.bss` they write; the stub losses that causes are accepted at merge and listed.

## Referents and upstream text

- **One address, one name:** VC6's linker didn't fold identical COMDATs. An address reached under two names is an error in our
  source, and the callers' evidence decides which side is fixed.
- A constant retail keeps in two copies is two spellings, chased in the source.
- The CRT files SP5 changed are written from the SP5 text.
- Surviving upstream lines are exempt from R2, R4 and R17.

## Process

- The goal is readable source and a working game. The original's bugs are kept and labelled, never fixed on this branch.
- Variant trials and permuters are allowed, in any number; the gate, the [match] rules and the reader test decide.
- A lane can't change the verifier, the toolchain is pinned, and annotated data may not overlap or hold an unrecorded pointer.
- Every merge leaves its record in a commit. A change to `src/` on main is gated like a lane's.
- Lanes run on Opus or Sonnet, never Fable, and a worker starts no agents and never uses `git stash`.
- A register-only residue is worked under the lane's ordinary cap: 15 variants, 5 more when a trace names a target.
- "Behaves as retail" is a number of its own, never counted as matched, refreshed on request.
- The levers are audited every 9 lane merges. Cards are data, not documentation.
