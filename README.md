# Battery Check: reverse engineering and decompilation

<img src="docs/media/cover.jpg" align="right" width="200" alt="The main menu's artwork: the Battery Check logo in yellow and blue over a blue splash, and Batteryman, a yellow and orange robot with a battery for a body, leaping towards the viewer">

A study of **Battery Check** (1998), a Dutch Windows 95 platform game Orange
Games made for Stibat's battery-recycling campaign, and a rebuild of its
program in C that compiles back to the same machine code.

![The original game: in the first level, Binnen, Batteryman runs right past a battery-powered machine and jumps](docs/media/battery-walk.gif)

Battery Check runs on a build of the Jazz Jackrabbit 2 engine dated 9 April
1998, with earlier versions of JJ2's file formats. Batteryman runs through
levels of conveyor belts, lifts, pumps and water. Each machine runs on a
battery holder he has to put a fresh battery in, while his own charge runs
down.

The research half is notes on how the original works, worked out from
`Battery.exe` (Visual C++ 5.0, Win32) and its data, and from experiments with
it running under Wine. Each finding records the code addresses it rests on
and how sure it is.

The decompilation is `src/`, C compiled with the compiler and options the
game was built with. Each function is compared byte for byte with the
original at the same address, and counts as done only when the bytes are the
same.

<p>
  <img src="docs/media/menu.png" width="49%" alt="The main menu: the Battery Check logo, Batteryman, and the buttons Nieuw spel, Spel laden and Stoppen">
  <img src="docs/media/binnen.png" width="49%" alt="The start of the first level, Binnen: Batteryman on a teal tiled floor next to a battery holder, the full and empty battery counters at the top, the energy bar between them">
</p>

All of these are the original `Battery.exe`, captured under Wine.

**The game itself is not included.** You need your own copy of the CD.
Nothing here changes or redistributes the original files.

## Progress

<a href="https://berobloom.github.io/batterycheck-re/BATTERYPROGRESS.HTML"><img src="docs/BATTERYPROGRESS.SVG" width="50%" alt="Battery.exe: the share of the game's functions that compile to the original's bytes"></a>

<!-- progress: written by tools/progress.py -->
**268 of the game's 414 functions compile to the original's exact bytes.**
19 more are near misses and 127 are not written yet. By size that is 35% of
the game's own code: the functions done so far are mostly the small ones.
The C runtime and zlib inside the program match their libraries and are
outside that count.
<!-- /progress -->

[`docs/BATTERYPROGRESS.HTML`](https://berobloom.github.io/batterycheck-re/BATTERYPROGRESS.HTML) lists every
function: search it, filter it by status or subsystem, and click a near miss
to see its instruction diff against the game. [`PROGRESS.md`](PROGRESS.md)
has the same numbers as tables, part by part and by subsystem.
`tools/progress.py` writes all three from a fresh build of the source, not
from hand counts.

## Building and checking

The build needs Visual C++ 5.0 Professional and the Visual Studio 97 Service
Pack 3, the versions the game was built with. They are not included:
`harness/vc5-install.sh` installs them from their images into
`.work/toolchains` and runs `cl` headless under Wine. The Python tools run
from `.work/venv`.

```sh
./setup.sh                      # checks the tools, makes .work/venv
harness/vc5-install.sh <VC5 CD image> <SP3>    # the compiler, under Wine
src/check.sh                    # compile src/*.c, compare every function with Battery.exe
.work/venv/bin/python tools/vc5/objmatch.py --diff .work/src/BATTERY.OBJ NAME 0xADDR  # where one function differs
.work/venv/bin/python tools/progress.py         # rewrite PROGRESS.md and docs/BATTERYPROGRESS.*
.work/venv/bin/python tools/vc5/hybrid.py       # the original with our functions in it
```

The CD and the installed game go in `original/` (see `original/README.md`),
untouched; `original/SHA256SUMS` lists the files the notes were made with.

There is no standalone build of `src/` yet. What runs is a hybrid:
`tools/vc5/hybrid.py` links every written function into a new section of the
original `Battery.exe` and jumps there from each original function, so the
game plays with our code in it.

```sh
harness/install.sh                              # a Wine prefix in .work/wine with the game in it
.work/venv/bin/python tools/winrun.py start     # the original, on a hidden display
.work/venv/bin/python tools/winrun.py start --exe .work/hybrid/Battery.exe   # the hybrid
```

## Layout

| Path | Contents |
|---|---|
| `src/` | The decompiled game; each near miss carries a `differs:` note, and `src/nearmiss.txt` ranks them |
| `findings/` | What has been established about the game, by subsystem, with evidence |
| `analysis/` | Function names with their evidence, the subsystem grouping |
| `QUESTIONS.md` | Open questions and hypotheses |
| `MATCHING.md` | The matching workflow: toolchain, the check, one function, the hybrid |
| `GOTCHAS.md` | Traps in the tools and in matching VC5's output, and what worked |
| `tools/vc5/` | Compiler driver, function comparison, library matching, variants, the hybrid build |
| `tools/winrun.py` | Drives the original under Wine: keys, screenshots, the game's log |
| `tools/pe.py` | PE headers, Rich header, imports, address conversion |
| `tools/ghidra/` | Ghidra headless dump of every function, with the names applied |
| `harness/` | The Wine set-up for running the original and the compiler |

## How the research works

Each finding carries a label: CONFIRMED, STRONGLY SUPPORTED, LIKELY or
SPECULATIVE. The notes never present an inference as fact. Evidence from the
binary and from runtime experiments comes before outside documentation,
including what is known about Jazz Jackrabbit 2. The working rules are in
[`METHOD.md`](METHOD.md) and [`AGENTS.md`](AGENTS.md).

A matching function proves the C means what the game's code does. A near
miss does not. The hybrid build runs every written function inside the
original game, and before it writes the file it checks that every address a
matched function uses is the one the original uses.

The original runs under Wine on a hidden display, which `tools/winrun.py`
drives. The pictures above come from there. The project layout comes from
the DREA template, the same one behind the Wacky Wheels and Sam projects.

## Status

The toolchain is pinned, the libraries are identified, and the object system
is mapped: how objects are created, updated and freed, and what most of the
event behaviours do (water, pumps, lifts, platforms, a raft, checkpoints,
rain, a point that collects what the player carries). Next are the remaining behaviours, then
the player, level loading and drawing. [`STATUS.md`](STATUS.md) has the
details.

## License

Copyright (C) 2026 Berobloom

This program is free software: you can redistribute it and/or modify it under
the terms of the GNU General Public License as published by the Free Software
Foundation, either version 3 of the License, or (at your option) any later
version. It comes WITHOUT ANY WARRANTY. The full text is in [LICENSE](LICENSE).

It covers this project's own code and notes, not the game.

## Legal

Battery Check, its program, its data and its artwork (Orange Games for
Stibat, 1998) are the property of their rights holders. The cover image is
cut from the game's main menu. This project contains no game data and is
meant for people who own the game.
