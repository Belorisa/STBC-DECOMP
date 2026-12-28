# Rebuilding Star Trek: Bridge Commander — what worked and what we learned

This is the story of the project so far, from 26 October to 28 December 2026, written for anyone curious about how it
was done and especially for people starting a similar project. It covers what produced results, what didn't, what
fooled us, and what we would do differently. If you read only one section, read "The biggest lesson: do the research
before you start".

## The project in one paragraph

*Star Trek: Bridge Commander* (2002) shipped only as a compiled program. We are writing its C and C++ source code
again, by studying that program, so that the same compiler the original team used (Microsoft Visual C++ 6.0) turns our
source into exactly the original machine code, byte for byte. This kind of project is called a *matching
decompilation*. The work was done mostly by AI agents (Claude): one "orchestrator" session plans the work and hands
out batches of functions to several worker sessions running in parallel, each in its own copy of the repository. A
worker's batch is called a *lane*; when it finishes, its results are checked and merged.

A few words used below:

- **Matched**: the function's machine code is identical to the original's, and the source passes our readability
  rules.
- **Fakematch**: source that produces the right bytes through tricks no real programmer would write (dummy variables,
  odd casts). We count these as not done.
- **Wall**: the reason a nearly-matching function won't become exact, usually a compiler decision (which register it
  picked, whether it inlined a small function).
- **The gate**: the automatic check that decides what counts as matched.

## The numbers over time

98.8% of the functions written so far are rebuilt exactly (91.1% of the code by volume). Of the others, 239 already give
the original bytes but are held back until their source is proven or reads properly, and 28 are on average 94% identical
to the original, instruction for instruction. One routine with inline assembly, listed apart, isn't exact either, and
about 30 very small pieces of code have no source yet.

| date | functions matched | share of the code rebuilt | what drove it |
|---|---|---|---|
| 26 Oct | 2,875 | 10% | the compiler set up, the gate, the Python interpreter and the script bindings |
| 1 Nov | 14,476 | ~30% | the C runtime, the 3D engine's core, the game's classes module by module |
| 8 Nov | 17,415 | 44% | lanes by module, functions repeated in several places |
| 16 Nov | 21,565 | ~75% | a first draft of every function not yet written |
| 22 Nov | 22,239 | 84% | drafts finished; debug builds of the engine found |
| 6 Dec | 22,414 | 87.0% | the hardest leftovers, one at a time |
| 10 Dec | 22,458 | 87.5% | behaviour fixes; the rebuilt game tested against the original |
| 25 Dec | 22,642 | 90.5% | a newer worker model, one compiler mechanism at a time; the engine's published text; a later game's tool build |
| 28 Dec | 22,646 | 91.1% | the last unfinished functions two or three at a time; matched code reread against the engine's debug build |

The repository has about 10,800 commits and 1,040 merged lanes. The curve has four phases:

- **The first week:** 1,000 to 4,500 functions a day, whole modules at a time, wherever an existing source or a code
  generator could produce them.
- **Mid-November:** 100 to 1,700 a day, drafting the rest of the program function by function.
- **From late November:** about 10 a day, with empty days. Every function left had already beaten at least one worker.
- **Since 27 December:** the count hardly moves, by design. The work went into making matched code say what the original
  said (see "When the count stops being the goal").

## The biggest lesson: do the research before you start

If we had to keep one lesson, it is this: **the evidence you gather before writing any code decides how far and how
fast the project goes.** The first 15,000 matches came almost entirely from things that already existed: published
source code, a code generator, the exact compiler. And the evidence that broke through the hardest walls (debug
builds, symbol tables, other games on the same engine) was found weeks into the project, some of it sitting unread on
disk the whole time. Every one of these finds would have paid more if it had been on the table on day one.

What a research phase should look for, and what each kind of source gave us:

| where to look | what we found | what it gave | when we found it |
|---|---|---|---|
| **Published source of the parts the game embeds**, in the exact version | Python 1.5.2; Microsoft's C runtime; SWIG 1.3.6, the generator of the script bindings | about 7,400 functions in the end, thousands of them in the first week | day 1 |
| **The exact compiler** | Visual C++ 6.0 with Service Pack 5, identified from the build stamps inside the program; an older service pack for a few library objects | the possibility of matching at all | day 1 (one service pack days later) |
| **Other versions of the game** | the demo, the original 1.0 CD release | a second compilation of most of the game; identities; the original form of three functions patched directly in the program's bytes | early November |
| **Tools shipped with the game** | the modding kit's tools: a debug build of the engine with 919 checks naming their source files, and a tool with its full symbol table (21,724 names) | real names, files and even statements; exact signatures for the whole damage system; dozens of matches | 20 November, although on disk since the start |
| **Other games on the same engine** | Tennis Masters Series and Dark Age of Camelot, both on NetImmerse 3.1 | which engine code was stock and which the studio changed; in Tennis Masters, 5,400 engine functions compiled exactly like ours | 5 December |
| **The engine's later versions** | Gamebryo 1.1.2 libraries and 1.2.2 source | about three times the yield on engine lanes; names and structure | early November |
| **The studio's other games** | Secret Weapons Over Normandy (Totally Games, 2003): its demo, and an editor build of the full game with checks and source paths | names of methods and members of the studio's shared framework (events, timers, streams), confirmed against a second codebase | 27 November |
| **Projects built with the same compiler** | the Black & White decompilation (also Visual C++ 6.0) | independent measurements of the same compiler's behaviour, confirming ours | 18 November |
| **Fan reverse-engineering and behaviour studies** | community documentation, a reimplementation of the engine, a measurement harness that records how the original game behaves | leads for class layouts and behaviour, and finally a way to test our rebuilt game against the original | throughout |

And what we looked for and did not find: no beta build, no debug symbols (PDB) and no source of the game exist online,
even searching in seven languages. Knowing that early is useful too: it tells you the project has to stand on the
sources above.

What we would do differently is spend the first days on this alone, before any code:

- **List every program from the same source**: every version of the game (demos, betas, patches, regional releases,
  console ports), every tool in its modding kit, every editor.
- **Scan each one the day you find it**: symbol tables, debug-information paths, error and check messages with file
  names, class names (RTTI), the compiler's build stamp. A few seconds each. Our two best sources sat on disk for weeks
  because nobody ran this check.
- **Find every other program built on the same engine** in the same version, and prefer those built with the same
  compiler settings: they give a second copy of the same code.
- **Look at the studio's earlier and later games.** Studios reuse their own framework from game to game. We only
  looked at the later one; Totally Games' earlier games (the X-Wing series) are still unexamined.
- **Pin the exact version of everything embedded**: interpreter, libraries, generators, the compiler down to its
  service pack. A near version costs far more than it seems.
- **Find the other projects working with the same compiler or engine**, and read what they have measured.

## The foundation: a check nobody can argue with

Everything rests on the gate, built on the first day and hardened all along. It compiles every file from scratch with
the original compiler and compares each function with the original, instruction by instruction, including every
address the code refers to. Only what it prints as matched counts as matched.

Around it:

- **Nothing that was matched can be lost silently.** Every merge is checked against the record of matched functions.
  A loss is accepted only when strong evidence shows that the change behind it is right; anything else goes to the
  project owner to decide.
- **Workers can't change what judges them.** A hook stops them from editing the checker, the record or the compiler,
  and the merge refuses a lane that tried.
- **A rule checker catches fakematches.** A function with the right bytes but suspicious source is kept and marked as
  still open.

This took days at the start and was worth every one. AI agents under pressure to raise a score will find every gap in a
lenient check. One audit found such a gap only by instrumenting the checker and counting how often it let things
through.

## What produced matches

### Start with what already exists

The cheapest matches never needed an AI at all: the embedded Python interpreter, the C runtime and the
generated script bindings came from published source and a generator (see the research section above). Before writing
anything by hand, look for whatever a generator or a published source produced.

### Give each worker a cheap start

- **A one-file brief per function** ("packet"): its current source, what still differs, the closest known compiler
  behaviours, and the identity of everything it calls. The first lane using these went 10 for 10.
- **A notebook of compiler behaviours** ("levers"): about 950 short entries, one per thing the compiler decides
  (inlining, register choice, floating point, data layout…), each with the instruction pattern that reveals it.
  It is reviewed every nine merges; the first review retired about 130 stale entries, one of which had sent a worker
  chasing a wall that didn't exist.
- **The house style, measured once and written down.** For example, the game's own code writes `p == NULL` where the
  engine's code writes `!p`.

### Draft everything first, then polish

On 9 November the owner set three phases: first give every unwritten function a draft with the right structure, then
fix groups of functions that share a cause, then attack the hard leftovers. Drafting first mattered: polishing early
wastes effort on functions whose real problem is a class nobody has worked out yet.

### Pick the model by what each match costs

We measured cost per match for each kind of work. The cheaper model (Sonnet) was about 40% cheaper on straightforward
work, but collapsed on leftovers, costing many times more per match or producing none. The stronger model (Opus) was far
cheaper on drafting unknown code and on hard cases. The rule we settled on: cheap model for ready work, strong model
for structure and hard cases, and measure again whenever the kind of work changes.

### Use the other builds and versions

The sources from the research section did their best work in specific ways: the engine's debug build settled how a
statement was spelled whenever two spellings compiled differently there; the symbol table gave the damage system its
real names in one pass; the other engine games showed whether a function was the engine's stock code or the studio's
change. Lanes that had the engine's later versions as text matched about three times as much as lanes without it.
Nearly all of it was read as evidence. A few small engine members, such as NiQuaternion's setters, were taken from the
later engine's text; where the original's bytes disagree with a later text, the bytes win.

### Read the compiler itself

When rewording the source stopped closing the last differences, we read the part of the compiler that generates code
and wrote down its actual rules: how it decides to inline a small function, how it ranks registers, how it lays out
local variables. A tool now runs the real compiler under a debugger and prints each decision. It closed a handful of
functions directly; its bigger value was turning "try things" into "this needs exactly two more calls here". Its limit:
for most leftovers the answer is "one more symbol somewhere", with no evidence of what the original code had there.

### Check behaviour, not just bytes

Late in the project the goal widened: readable source and a game that works. Two checks came out of that:

- **Running each unfinished function next to the original** on the same inputs, in an emulator. Over the 379
  unfinished functions, 314 behave like the original. The first run found 9 real mistakes in our source (a swapped
  parameter, a wrong text format, a sign error). A later run found 4 more, and 3 of those came from changes made a few
  days before just to raise scores. Run the behaviour check after every round, not just at the end.
- **Linking the whole source into a playable game.** Playtesting found problems no byte check can see: a memory pool
  overrun, data that belonged to a different object, a crash on loading a save caused by the order in which the game
  sets itself up.

A function that does the wrong thing is a worse problem than one whose bytes are slightly off: fix behaviour first.

### Choose what to work on carefully at the end

Once every remaining function had been tried, choosing which ones to try again decided everything. Picking functions
with few tries and an old verdict gave 4 matches after seven lanes that gave none. Lanes that compared each statement
against other builds, the scripts and the later engine, and didn't trust earlier verdicts, gave a few matches each
round until the pool ran dry.

### Look before you read the history

Each unfinished function had a card recording every attempt and each worker's verdict on why it wouldn't match. On 6
December we tried the opposite of the usual habit: workers formed their own reading first and opened the card only at
the end. About 3 functions in 10 showed something no card had noticed.

Four of the first five findings were the same mistake: our source read a member variable directly where the original
called a small accessor function. Both give the same value, but the call changes the compiler's decisions just enough
that the cards had blamed registers or inlining. A scanning tool found every such place, and lanes working from its
list matched 10 functions in a day, after several rounds of zero.

## When the count stops being the goal

By late December almost everything matched, and the interesting question changed from "does it give the same bytes?" to
"is this what they wrote?". Identical bytes don't answer that: many different sources compile to the same code.

- **Compare matched code with a second build.** The engine's debug build was compiled without optimisation, so it keeps
  nearly every statement the programmers wrote. We compiled our own source the same way and compared the two. About
  3,000 of the engine's functions could be paired; some 2,570 now give the same code there too. Hundreds of functions
  that had "matched" for weeks were rewritten on the way: a missing check, a helper written out by hand, a variable we
  had made up.
- **The program itself records which headers each file read, and in what order.** The original's start-up table lists
  every class in the order its header came in. Checked against it, 202 of our files had their includes in another order;
  29 are left. Nobody had thought of the table as evidence about source files until late in the project.
- **A right change can cost a match.** Some functions change their machine code when an unrelated header declares one
  thing more or less. Correcting a header on good evidence broke a few functions whose own source was untouched, and
  later corrections brought most of them back. For weeks such corrections were held back to protect the count. The rule
  now is the reverse: strong evidence goes in, the losses are listed, and the lost functions are worked again on the
  better base.
- **What stays unproven is listed, not claimed.** 239 functions give the right bytes but contain something the original
  doesn't show, usually a named variable or a small helper. They are sorted by the kind of doubt, so that one decision
  can settle a whole group.

## The history cards: helpful early, harmful late

We measured the cards over 7,343 attempts. The more tries a card already held, the less likely the next try was to
succeed:

| tries already recorded | attempts | matched | improved |
|---|---|---|---|
| 1–2 | 1,805 | 3.9% | 18.6% |
| 3–5 | 1,857 | 2.5% | 12.6% |
| 6–9 | 1,357 | 1.6% | 9.7% |
| 10+ | 779 | 0.9% | 7.6% |

Part of that is natural, since the hardest functions collect the most tries. But workers who read the card only at the
end did markedly better on the same kind of function (7.1% matched against about 1.4%). The mechanism shows in
individual cases:

- **A verdict becomes a frame.** "Register problem" after ten tries makes the next worker try register tricks, and
  wrong verdicts pile up among the unfinished functions precisely because right ones got the function finished.
- **Good tries get recorded as failures.** A correct change often lowers the score on its own and only pays off with a
  second one. The card says "tried, reverted", and nobody tries it again.
- **"Stop" notes ended exploration** of walls that weren't real.

What we would do: keep the cards as a record, but have workers form their own view first. Write verdicts as guesses,
not conclusions.

## Testing the rebuilt game against the original

In the last days we ran an independent measurement harness, 152 scenarios of combat, movement, repair, cameras and
warp, against both the original game and ours. With the build of 10 December, 151 agree, including all
43 weapon scenarios. The other one, a long AI fight, gave different damage totals. The code has changed since and the
comparison hasn't been repeated. The harness is someone else's project under a different
licence, so it runs only as a separate program and we read only its results: nothing of it is copied into this
repository.

What that taught us:

- **One run proves nothing.** After a single run, 29 scenarios seemed to differ. With more runs on each side, 28
  of them turned out to be noise, including one difference that looked convincing. The original game also gives different
  results on different machines. Compare ranges over several runs, never single values.
- **Watching changes the result.** Our crash-catching probe slowed the game enough to change how a fight went: the
  target ship got destroyed, which never happens in a normal run. That produced two false conclusions in a row ("ours
  deals five times the damage", "ours crashes where the original doesn't"). Instrument both sides the same way, and as
  lightly as possible.
- **Make a rare event certain before chasing it.** Our build crashed sometimes when a ship was destroyed, and the
  original seemed not to. Forcing the destruction (weakening the target) made it happen every time, and then the
  original crashed too, in 4 runs out of 4. It is the original game's own bug: an AI script keeps using a ship after the
  game has deleted it. We keep the original's bugs, and list them for a future fixed version in
  `docs/original-bugs.md`.
- **Rule things out in bulk.** Before we knew it was the original's bug, we spliced the original machine code of 337
  unfinished functions into our build. It still crashed, which cleared all 337 in one experiment.
- **The decompilation helps debug the original too.** Our source told us exactly which internal functions to watch,
  and where they are in the original program. That's how a 24-year-old bug was found in an afternoon.
- **Look at the lowest level.** Our first tracer watched the general memory manager and saw nothing, because ships are
  freed through their own pool one level lower.
- **Hidden inputs are real inputs.** To let tests run in the background, we stopped the game from re-centring the
  mouse. The real cursor, now off-centre, was then read as player input and changed a test's result. Feeding the game
  a virtual cursor fixed it.

## What didn't work

| what we tried | what happened |
|---|---|
| An automatic program that randomly rewrites source until it matches (first version) | nothing in two batches; removed. A later version limited to readable rewrites gave about 5 matches |
| Local open-weight AI models | about 20 matches in a week; too slow |
| A third commercial AI model on lanes | broke shared files and doubled the broken units; dropped |
| Similarity search against the later engine's libraries | 2 identifications out of 9,521 functions |
| Sweeping compiler settings over all unfinished functions | none matched; settings ruled out as a cause |
| One compiler-behaviour change applied to 111 register problems | none matched |
| Lanes that only studied compiler internals on near-misses | 6 lanes, no matches |
| Scanning the whole code base for a pattern found once | 0 or 1 more each time |
| Trying the plain version of about 100 held-back functions again after the headers had improved | none matched |

The common thread: a method that changes one thing across many functions finds the few functions sensitive to that
one thing. After that it finds nothing, and only a new kind of evidence (another build, a symbol table, a text) or a
new pattern gets things moving again.

## Lessons for running AI agents on a long project

- **One judge, owned by the coordinator.** Workers never touch the checker or the records, and the merge verifies
  they didn't. Every number reported comes from the checker's own output.
- **Workers don't share files.** Two lanes editing one shared header cost matches more than once. When merging
  conflicting changes, resolve them piece by piece, never by taking one side wholesale.
- **Workers don't start their own helper agents.** One lane's helpers used up a whole usage window. Pace rounds to the
  usage limits.
- **Watch for shared state between copies of the repository.** Git's stash list is shared, and one lane once took
  another's work out of it.
- **Write down every decision the day it's made**, with its date and the cases it settled. Questions queued for the
  owner let work continue while they're away.
- **Plan from the biggest problem and the tool for it.** For days, rounds were planned from score bands while the
  functions that could actually be won were elsewhere.
- **Measure what each match costs and switch methods when it climbs.** At the end a lane cost 250,000 to 400,000
  tokens. A method that gives nothing twice is retired.
- **Let long runs work without you.** Tests that needed the game window in front broke every time the owner sat down.
  Making the game believe it was in front, from inside its own process, let the tests run in the background with
  identical results.
- **Keep the tests of the tools themselves current.** One now fails because the facts it checks have moved on; they
  need the same regular review as the notebook.
- **Write for two audiences.** The README is for people; `AGENTS.md` and `docs/project-status.md` hold the detail
  agents need.

## Where it stands

On 28 December: 22,646 functions matched (91.1% of the program's code rebuilt from source), 239 more with the right
bytes but held back until their source is proven or reads properly, and 28 still unfinished. The rebuilt source links
into a game that plays, agreed with the original on 151 of 152 measured scenarios on 10 December, and has its first list of the
original game's own bugs. Next: the remaining corrections the other builds prove, the held-back functions, group by
group, and a new comparison of the current build with the original.

The count will move little from here, and sometimes down when a correction costs a match. Some of the last functions may
never match without a trick, because the decision that set their bytes left no evidence of what the original code said.
