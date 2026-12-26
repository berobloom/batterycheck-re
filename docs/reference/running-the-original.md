# Running the original

Battery Check is a Win32 DirectDraw/DirectSound game, so the harness is Wine
on a hidden Xvfb display, not DREA's DOSBox-X.

```sh
tools/install-game.sh                      # .work/wine (win32 prefix) + C:\Games\Battery
.work/venv/bin/python tools/winrun.py start
.work/venv/bin/python tools/winrun.py key Return          # "Nieuw spel"
.work/venv/bin/python tools/winrun.py hold Right 1.5      # walk
.work/venv/bin/python tools/winrun.py key Control_L 0.3   # jump
.work/venv/bin/python tools/winrun.py shot data/captures/scratch/x.png
.work/venv/bin/python tools/winrun.py log                 # the game's battery.log
.work/venv/bin/python tools/winrun.py stop
```

Checked on 2026-11-17 with Wine 9.0 (Ubuntu): the menu shows, Enter starts
the Binnen level, the arrow keys and Ctrl move and jump Batteryman. The game
runs windowed at 640x480 with its menu bar (`Spel`, `Video`, `Muziek`).

## What the game does on start

From `battery.log` under Wine: reports itself as `GRADE (Build 98-98W)`,
detects DirectDraw 5 and Direct3D, WinSock 2.2, the CPU, and picks the
DirectSound driver for GALAXY. `WIN: First time startup, using defaults`
means it keeps settings somewhere (the Wine registry, most likely): delete
`.work/wine` (`install.sh --fresh`) for a first-run state.

## Not here yet

- **A debugger.** `winedbg --gdb` gives a gdb remote stub for a Wine process;
  the game has no relocations, so its addresses are the ones in the notes.
  Not tried yet.
- **Memory reads without a debugger.** `/proc/<pid>/mem` of the Wine
  process (the game's VAs are plain Linux addresses in it): not tried yet.
- **Sound capture.** Wine's audio goes nowhere under Xvfb.
- **Mouse.** Clicks on the menu buttons did nothing; the keyboard works.
  Whether the original uses the mouse at all is open (docs/research/open-questions.md).

[`TRAPS.md`](TRAPS.md) is DREA's list (DOS harness, process and tool traps); grep it for
the process ones. `tools/install-game.sh` and `tools/winrun.py` are this project's.
