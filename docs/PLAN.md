# Plan

Where the project stands and what is next. History is in git; do not keep a
session diary here.

## State

- Executables identified: `Battery.exe`, PE32, Visual C++ 5.0, static CRT,
  zlib 1.0.4, GALAXY XM player, JJ2 engine build of 9 April 1998
  (`docs/research/executables.md`). Data in early JJ2 formats, all
  read and checked against the files (`docs/research/formats.md`, `tools/j2*.py`).
- Harness: works. Wine 9.0 on Xvfb, `tools/winrun.py`; menu, new game,
  walking and jumping checked by screenshot. No debugger yet.
- Ghidra: whole-program dump in about a minute, 581 functions on the first
  pass; `data/battery_names.txt` now holds 1092 named addresses.
- Matching: the game's toolchain is pinned: VC5 + VS97 SP3 (linker 5.10.7303,
  SP3 compiler, SP3 LIBC), installed under Wine by `tools/vc5-install.sh`
  and run by `tools/vc5/cl.sh`. `tools/vc5/objmatch.py` (match, search, diff,
  near) and `tools/vc5/libmatch.py` compare .obj/.lib code with the game.
  Named by byte match: 107 CRT functions, 17 zlib functions.
- Decompilation: `src/*.c`, each file one translation unit, types in
  `src/battery.h`, options per file in a `/* cflags: */` line. The counts are in
  [progress/PROGRESS.md](progress/PROGRESS.md). Every function that looks like C
  is written. What `tools/vc5/todo.py` still lists is hand-written assembler,
  tails and jump tables (LIKELY, from their listings).
- File boundaries: `compare_byte_0d` 0x411090 matches only first in its file
  (`src/f411090.c`), so a source file of the game starts there (STRONGLY
  SUPPORTED).
- Hybrid build: `tools/vc5/hybrid.py` puts every written function into a
  `.hybrid` section of the original exe and jumps there from the original's
  starts. 2026-12-26, with all 361 written functions in (336 matched, 25 near
  misses): Binnen loads and plays. Screenshot of the run with 321 matched:
  `data/captures/hybrid/hybrid-361-walk.png`. Not exercised: the dialogs, full
  screen, the later levels, the tile cache. `--skip` and `--only` also send
  pointers to a skipped function (the behaviour table) to the original.

## Checks

| check | proves |
|---|---|
| `tools/check.sh` | every function that was byte-identical still is, with the right addresses |
| `tools/vc5/nearrefs.py` | a near miss uses no address or string that the game's function does not |
| the hybrid | the written functions work together in the running game, as far as you play it |

The hybrid is not a behaviour test yet: two runs of the original already differ,
because key holds are wall-clock. Comparing needs input replayed per frame.

## What is left

1. The open near misses in `src/nearmiss.txt`.
2. The subsystems that [research/INDEX.md](research/INDEX.md) lists as open or
   not started: input, sound, the memory map and the game rules among them.
3. The questions in [research/open-questions.md](research/open-questions.md).
4. A link of `src/`, zlib and LIBC that reproduces `Battery.exe`'s layout
   ([MATCHING.md](MATCHING.md), section 8).
5. A port ([port/README.md](../port/README.md)).
