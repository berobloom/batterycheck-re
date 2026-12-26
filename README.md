# Battery Check

<!-- status -->
| Matching | Port | Progress |
|---|---|---|
| 336 of 397 functions (84.6%) | Not started | [All functions](https://nl-retro-decomps.github.io/batterycheck/progress/BATTERYPROGRESS.HTML) |
<!-- /status -->

**The game is not included.** You need your own copy of the Battery Check CD. Nothing here changes or redistributes the original files.

<img src="docs/media/cover.jpg" align="right" width="200" alt="The main menu's artwork: the Battery Check logo in yellow and blue over a blue splash, and Batteryman, a yellow and orange robot with a battery for a body, leaping towards the viewer">

A study of **Battery Check** (1998), a Dutch Windows 95 platform game that Orange Games made for Stibat's battery-recycling campaign, and a
rebuild of its program in C that compiles back to the same machine code.

![The original game: in the first level, Binnen, Batteryman runs right past a battery-powered machine and jumps](docs/media/battery-walk.gif)

Battery Check runs on a build of the Jazz Jackrabbit 2 engine dated 9 April 1998, with earlier versions of JJ2's file formats. Batteryman
runs through levels of conveyor belts, lifts, pumps and water. Each machine runs on a battery holder he has to put a fresh battery in, while
his own charge runs down.

The research notes say how the original works, worked out from `Battery.exe` and its data, and from experiments with it running under Wine.

<p>
  <img src="docs/media/menu.png" width="49%" alt="The main menu: the Battery Check logo, Batteryman, and the buttons Nieuw spel, Spel laden and Stoppen">
  <img src="docs/media/binnen.png" width="49%" alt="The start of the first level, Binnen: Batteryman on a teal tiled floor next to a battery holder, the full and empty battery counters at the top, the energy bar between them">
</p>

All of these are the original `Battery.exe`, captured under Wine.

## Play

There is no port yet, and no standalone build of `src/`. What runs is a hybrid: `tools/vc5/hybrid.py` links every function we have written
into a new section of the original `Battery.exe` and jumps there from each original function, so the game plays with our code in it. After
the [setup](#setup):

```sh
tools/install-game.sh                           # a Wine prefix in .work/wine with the game in it
.work/venv/bin/python tools/winrun.py start     # the original, on a hidden display
src/check.sh && .work/venv/bin/python tools/vc5/hybrid.py                    # build the hybrid
.work/venv/bin/python tools/winrun.py start --exe .work/hybrid/Battery.exe   # and run it
```

[Running the original](docs/reference/running-the-original.md) explains the keys, screenshots and the game's log.

## Matching decompilation

<a href="https://nl-retro-decomps.github.io/batterycheck/progress/BATTERYPROGRESS.HTML"><img src="docs/progress/BATTERYPROGRESS.SVG" width="40%" alt="Battery.exe: the share of the game's functions that compile to the original's bytes"></a>

`src/` is compiled with the compiler and options the game was built with: Visual C++ 5.0 with Service Pack 3, `/O2`, under Wine. Each
function is compared byte for byte with the original at the same address, and counts only when the bytes are the same and every address it
uses is the right one.

<!-- progress: written by tools/progress.py -->
25 more are near misses and 36 are not written. By size, 67% of the game's own code is done: the functions that match are
mostly the small ones.
<!-- /progress -->

The C runtime and zlib inside the program match their libraries and are outside that count.

The [progress page](https://nl-retro-decomps.github.io/batterycheck/progress/BATTERYPROGRESS.HTML) lists every function: search it, filter
it by status or subsystem, and click a near miss to see its instruction diff against the game. [`PROGRESS.md`](docs/progress/PROGRESS.md)
has the same numbers as tables. [`docs/MATCHING.md`](docs/MATCHING.md) describes the workflow and [`docs/COMPILER.md`](docs/COMPILER.md)
the compiler.

```sh
tools/check.sh                                  # compile everything, and name each function that no longer matches
src/check.sh                                    # the result of every function
.work/venv/bin/python tools/progress.py         # rewrite the progress pages and the numbers above
.work/venv/bin/python tools/vc5/objmatch.py --diff .work/src/BATTERY.OBJ NAME 0xADDR    # where one function differs
```

## Setup

You need Linux with Wine (including its 32-bit part), Python 3, your own CD, and Visual C++ 5.0 Professional with the Visual Studio 97
Service Pack 3. The compiler is not included; [`docs/COMPILER.md`](docs/COMPILER.md) explains which images you need.

```sh
tools/setup.sh                                  # says what is missing, and makes .work/venv
tools/vc5-install.sh <VC5 CD image> <SP3>       # the compiler, under Wine
```

The CD and the installed game go in `original/`, untouched: see [`original/README.md`](original/README.md). `original/SHA256SUMS` lists the
files the notes were made with, and `tools/setup.sh` compares yours with it.

## Layout

| Path | Contents |
|---|---|
| `src/` | The decompiled game. Each near miss has a `differs:` note, and `src/nearmiss.txt` ranks them |
| `tools/` | Setup and checks, readers for the game's file formats, running the original; [`tools/README.md`](tools/README.md) lists them |
| `tools/vc5/` | Compiler driver, function comparison, library matching, variants, the hybrid build |
| `tools/ghidra/` | Ghidra headless dump of every function, with the names applied |
| `data/` | Function names with their evidence, the subsystem grouping; `captures/` has recordings of the original and the hybrid |
| `original/` | Where your copy of the game goes; only checksums are in git |
| `docs/` | [The plan](docs/PLAN.md), [matching](docs/MATCHING.md), [the compiler](docs/COMPILER.md), [gotchas](docs/GOTCHAS.md), [the research method](docs/METHOD.md) |
| `docs/research/` | [What has been established](docs/research/INDEX.md) about the game, by subsystem, and [open questions](docs/research/open-questions.md) |
| `docs/reference/` | [Running the original](docs/reference/running-the-original.md), and traps from earlier projects |
| `docs/progress/` | The generated progress pages |
| `port/` | Conventions for a port; there is no code yet |

## Contributing

[`CONTRIBUTING.md`](CONTRIBUTING.md) says how to help, and [`docs/PLAN.md`](docs/PLAN.md) what is left.

Each finding in the notes is labelled CONFIRMED, STRONGLY SUPPORTED, LIKELY or SPECULATIVE. An inference is never presented as fact. A
matching function proves that the C does what the game's code does. A near miss does not.

## Credits

- The game: Orange Games for Stibat, 1998, on the Jazz Jackrabbit 2 engine. The cover image is cut from the game's main menu.
- The matching workflow follows [fnv_decomp](https://github.com/momusdigital/fnv_decomp).
- [Capstone](https://www.capstone-engine.org) and [Ghidra](https://ghidra-sre.org) take the original's code apart.

## License

Our code and notes are under the [MIT license](LICENSE). Versions before 26 December 2026 were published under the GPL, version 3 or later.

The license does not cover the game. Battery Check, its program, its data and its artwork are the property of their rights holders. This
repository contains no game data and is meant for people who own the game. It is a fan project, not affiliated with Orange Games, Stibat or
their successors.
