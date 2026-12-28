# Star Trek: Bridge Commander — rebuilding the game's source code

*Star Trek: Bridge Commander* (Totally Games, 2002) shipped as a compiled program, `stbc.exe`. Its source code was
never released. This project writes that source code again, in C and C++, by studying the compiled program, with
the aim of a readable code base and a working game built from it.

## Where it stands

**91.6% of the game's code** (22,669 functions) is rebuilt from source and compiles to exactly the original bytes.

98.9% of the game's functions are rebuilt exactly (91.6% of the code by volume). The rest is written and compiles: 216
functions already give the original bytes but are held back until their source is proven or reads properly, and the last
28 are on average 94% identical to the original, instruction for instruction.

That covers the game itself, the 3D engine it runs on (NetImmerse 3.1), the Python interpreter that runs its mission
scripts, the bindings between the two, and the GameSpy networking code. The rest is still being worked on; the
per-module counts are in [docs/project-status.md](docs/project-status.md).

The rebuilt code already links into a playable `stbc.exe`. An independent test harness, 152 scenarios of combat,
movement, repair, cameras and warp, runs the original game and the rebuilt one side by side and compares what it
measures. 143 scenarios agree within the variation the original itself shows from run to run. The other 9, mostly AI
fights that vary a lot on both sides, need more runs to settle. In an emulator, none of the 28 unfinished functions was
seen to do anything the original doesn't, though the test reaches only a small part of four of them.

For a more detailed reading, see [RETROSPECTIVE.md](RETROSPECTIVE.md).

## How "exactly the original bytes" works

The original developers used Microsoft Visual C++ 6.0. This project uses the same compiler with the same settings.
Each rebuilt function is compiled and compared with the corresponding function in the shipped game, instruction by
instruction. A function counts only when the two are identical. This is called a *matching decompilation*: it proves
the rewritten source is faithful, down to the order of operations and the way data is laid out, rather than merely
doing something similar.

Matching bytes are not the whole goal. The code also has to read like code a person wrote: real names, real types,
the original classes, no tricks that only exist to fool the compiler. A function that matches through such tricks is
held back until it is written properly.

The original game's own bugs are kept as they are and labelled in the code, so this version behaves like the one
players know. Fixes will live in a separate version later; the bugs found so far are listed in
[docs/original-bugs.md](docs/original-bugs.md).

## How the work is done

Most of the reconstruction is done by AI agents (Claude), following a written method: the skills in
`.claude/skills/`, from [Game-Decompilation-Skill-For-Claude](https://github.com/lemiur/Game-Decompilation-Skill-For-Claude).
Every result goes through the same automatic checks before it is accepted, whoever wrote it.

If you want to take part or run the tools, start with [AGENTS.md](AGENTS.md): it holds the commands, the rules a
function must pass and where everything else is documented.

## What you need

- **Your own copy of the game.** No game files are included here. The project targets the patched 1.1 release
  (the GOG version is the same program).
- **Microsoft Visual C++ 6.0 with Service Pack 5**, to build anything. It is not included either.
  [docs/toolchain.md](docs/toolchain.md) explains the setup.
- Python 3 for the tools, and optionally Ghidra for studying the program.

## Status in detail

- [docs/project-status.md](docs/project-status.md): what the program is made of, the module map, the counts per
  module and the toolchain.
- [docs/bugs-found.md](docs/bugs-found.md): every bug found so far, ours and the original game's, in plain language.
- [docs/original-bugs.md](docs/original-bugs.md): bugs of the original game, kept here, for the fixes version.
- [docs/issues/README.md](docs/issues/README.md): problems seen in the rebuilt game that the original doesn't have.

This project is not affiliated with or endorsed by the rights holders of *Star Trek: Bridge Commander*.
