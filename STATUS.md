# STATUS

Short: where the project stands, and what is next. History is in git; do not
keep a session diary here.

## State

- Executables identified: `Battery.exe`, PE32, Visual C++ 5.0, static CRT,
  zlib 1.0.4, GALAXY XM player, JJ2 engine build of 9 April 1998
  (`findings/executables.md`). Data in early JJ2 formats, all
  read and checked against the files (`findings/formats.md`, `tools/j2*.py`).
- Harness: works. Wine 9.0 on Xvfb, `tools/winrun.py`; menu, new game,
  walking and jumping checked by screenshot. No debugger yet.
- Ghidra: whole-program dump in about a minute, 581 functions on the first
  pass; `analysis/battery_names.txt` now holds 1092 named addresses.
- Matching: the game's toolchain is pinned: VC5 + VS97 SP3 (linker 5.10.7303,
  SP3 compiler, SP3 LIBC), installed under Wine by `harness/vc5-install.sh`
  and run by `tools/vc5/cl.sh`. `tools/vc5/objmatch.py` (match, search, diff,
  near) and `tools/vc5/libmatch.py` compare .obj/.lib code with the game.
  Named by byte match: 107 CRT functions, 17 zlib functions.
- Decompilation: `src/*.c` (each file one translation unit, types in
  `src/battery.h`, per-file options by a `/* cflags: */` line), checked by
  `src/check.sh`. **331 of 361 written functions match** (0 wrong references; 410 game functions in all),
  including `event_info_setup` 0x407170 (`/Od /Oi`), `objects_update`,
  `object_create` 0x4096e0, `obj_water` 0x404c60 (missing `else` block at
  0x404f22..0x404f42 fixed, resolving QUESTIONS 7), `obj_406f10` 0x406f10,
  `obj_404250` 0x404250 (2573 bytes), `obj_401f50` 0x401f50 (2529 bytes),
  and `video_driver_name` 0x426fb0.
  30 near misses remain (`src/nearmiss.txt`; the open ones have 2-103 rows). The older 7:
  `obj_405890` 0x405890 (6 rows, registers), `obj_402db0` 0x402db0 (7 rows,
  two registers swapped), `event_param` 0x408950 (9 rows, registers),
  `obj_403580` 0x403580 (21 rows, registers), `obj_406890` 0x406890 (22 rows,
  registers), `obj_403fd0` 0x403fd0 (25 rows, third inlined rnd and sound
  schedule), `obj_405310` 0x405310 (27 rows, ebp vs ebx zero reg and dead
  spill of `players[0].y` at 0x4054fe).
  Every function that looks like C is written now; what `tools/vc5/todo.py`
  still lists is hand-written assembler, tails and jump tables (LIKELY, from
  their listings). Next: the open near misses in `src/nearmiss.txt`.
- Hybrid build: `tools/vc5/hybrid.py` puts every written function into a `.hybrid` section of the original exe and
  jumps there from the original's starts; `winrun.py start --exe
  .work/hybrid/Battery.exe` runs it. 2026-11-22: Binnen loads and Batteryman
  walks and jumps with all 116 in, the same battery.log as the original
  (`captures/hybrid/hybrid-52-walk.png`, `hybrid-52-binnen.log`).
  2026-12-26: all 361 written functions in (321 matched, 40 near misses):
  Binnen loads and plays (`captures/hybrid/hybrid-361-walk.png`). The first
  run called the level damaged: `fn_4106a0`, a near miss, compared the magic
  with 0x44ac7c instead of 0x44ac74. `tools/vc5/nearrefs.py` now checks the
  addresses and strings of near misses. Run again the same day with 330 matched
  and 31 near misses, and with 331 and 30: Binnen loads and plays. Not exercised:
  the dialogs, full screen, the later levels, the tile cache.
  WRONG, corrected: the 2026-11-19 note said the hybrid with obj_401f50 ran
  fine; the same input crashed it at 0x40e0a8 (sprite_draw reading frame
  18518) through a port bug in obj_401f50 (a `break` that skipped the
  anim_frame wrap, fixed). `--skip`/`--only` now also send pointers to a
  skipped function (the behaviour table) to the original; before, a skipped
  behaviour still ran from `.hybrid`, and bisecting with `--skip` misled.
  Not yet a behaviour test: two runs of the original already differ (key
  holds are wall-clock), so comparing needs input replayed per frame.
- File boundaries: compare_byte_0d 0x411090 matches only first in its file
  (`src/f411090.c`), so a game source file starts there (STRONGLY SUPPORTED).