# Battery Check: reverse engineering and decompilation

A study of **Battery Check** (1998), a Dutch Windows 95 platform game Orange
Games made for Stibat's battery-recycling campaign, and the start of a
rebuild of its program in C that compiles back to the same machine code.

Battery Check runs on a build of the Jazz Jackrabbit 2 engine dated 9 April
1998, with earlier versions of JJ2's file formats. Batteryman runs through three
levels of conveyor belts, lifts, stampers and water pumps, each driven by a
battery holder he has to kick a fresh battery into, while his own charge runs
down.

<p>
  <img src="docs/media/menu.png" width="49%" alt="The main menu: the Battery Check logo, Batteryman, and the buttons Nieuw spel, Spel laden and Stoppen">
  <img src="docs/media/binnen.png" width="49%" alt="The start of the first level, Binnen: Batteryman on a teal tiled floor next to a battery holder, the full and empty battery counters at the top, the energy bar between them">
</p>

Both are the original `Battery.exe`, captured under Wine.

**The game itself is not included.** You need your own copy of the CD.
Nothing here changes or redistributes the original files.

## Status

Just started. The game's program is identified (Visual C++ 5.0, a statically
linked C runtime, zlib 1.0.4 and the GALAXY music system inside), the data
formats are recognised as early JJ2 ones, and the original runs headless
under Wine, driven from scripts. The toolchain is pinned (Visual C++ 5.0 with
Visual Studio 97 Service Pack 3) and the first game functions compile to
the original's bytes: `src/battery.c`, checked by `src/check.sh`. [`STATUS.md`](STATUS.md) has the details and what
comes next.

## Setting up

```sh
./setup.sh                      # checks the tools, makes .work/venv
# the CD and the installed game in original/: see original/README.md
harness/install.sh              # a Wine prefix in .work/wine with the game in it
.work/venv/bin/python tools/winrun.py start     # the original, on a hidden display
.work/venv/bin/python tools/pe.py original/game/Battery.exe
tools/ghidra/decomp.sh battery $PWD/original/game/Battery.exe   # .work/ghidra/battery.c
```

## Layout

| Path | Contents |
|---|---|
| `findings/` | What has been established about the game, by subsystem, with evidence |
| `analysis/` | Function names with their evidence |
| `QUESTIONS.md` | Open questions and hypotheses |
| `GOTCHAS.md` | Traps in the tools and the harness |
| `tools/pe.py` | PE headers, Rich header, imports, address conversion |
| `tools/winrun.py` | Drives the original under Wine: keys, screenshots, the game's log |
| `tools/ghidra/` | Ghidra headless dump of every function, with the names applied |
| `harness/` | The Wine set-up for running the original |

## How the research works

Each finding carries a label: CONFIRMED, STRONGLY SUPPORTED, LIKELY or
SPECULATIVE. The notes never present an inference as fact. Evidence from the
binary and from runtime experiments comes before outside documentation,
including what is known about Jazz Jackrabbit 2. The working rules are in
[`METHOD.md`](METHOD.md) and [`AGENTS.md`](AGENTS.md). The project layout
comes from the DREA template, the same one behind the Wacky Wheels project.

## License

Copyright (C) 2026 Berobloom

This program is free software: you can redistribute it and/or modify it under
the terms of the GNU General Public License as published by the Free Software
Foundation, either version 3 of the License, or (at your option) any later
version. It comes WITHOUT ANY WARRANTY. The full text is in [LICENSE](LICENSE).

Battery Check is the property of its rights holders. This project contains
none of its files.
