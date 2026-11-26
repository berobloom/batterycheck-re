# STATUS

Short: where the project stands, and what is next. History is in git; do not
keep a session diary here.

## State

- Executables identified: `Battery.exe`, PE32, Visual C++ 5.0, static CRT,
  zlib 1.0.4, GALAXY XM player, JJ2 engine build of 9 April 1998
  (`findings/executables.md`). Data in early JJ2 formats
  (`findings/formats.md`).
- Harness: works. Wine 9.0 on Xvfb, `tools/winrun.py`; menu, new game,
  walking and jumping checked by screenshot. No debugger yet.
- Ghidra: whole-program dump in about a minute, 581 functions on the first
  pass; `analysis/battery_names.txt` now holds 346 named addresses.
- Matching: the game's toolchain is pinned: VC5 + VS97 SP3 (linker 5.10.7303,
  SP3 compiler, SP3 LIBC), installed under Wine by `harness/vc5-install.sh`
  and run by `tools/vc5/cl.sh`. `tools/vc5/objmatch.py` (match, search, diff,
  near) and `tools/vc5/libmatch.py` compare .obj/.lib code with the game.
  Named by byte match: 107 CRT functions, 17 zlib functions.
- Decompilation: `src/*.c` (each file one translation unit, types in
  `src/battery.h`, per-file options by a `/* cflags: */` line), checked by
  `src/check.sh`. **102 of 116 game functions match**, every behaviour now written, including the event
  template table `event_info_setup` 0x407170 (`/Od /Oi`), the object loop
  `objects_update`, and behaviours 0x4055d0, 0x401e10, 0x401ee0, 0x404f50,
  0x4059f0, 0x403090, 0x4061c0, 0x404fd0, 0x406530, 0x4056e0, 0x406d40, 0x405100, 0x403310, 0x403e40, 0x405aa0 (conveyor belt). Near misses: `event_param` 0x408950 (9 rows,
  registers), `object_create` 0x4096e0 (28 rows, search control flow),
  obj_403fd0 (third inlined rnd), obj_405310 (34 rows, registers),
  obj_water 0x404c60 (60 rows, one zero short: QUESTIONS 7), obj_405890 (6
  rows, registers), obj_402db0 (7 rows, two registers swapped), obj_406f10 (103 rows, registers; pickups), obj_4029f0 (6 rows, operand order; a moving platform; was 2 before c37b596), obj_405db0 (105 rows, one register; was 5 before c37b596; the same platform, longer), obj_406890 (22 rows, registers; a charger), obj_403580 (21 rows, registers; the boss). placesweep.py on the older near misses (2026-11-18): no position
  changes event_param, object_create, obj_402db0, obj_403fd0, obj_405310 or
  obj_water (30 positions each); obj_405890 cannot move (its externs).
  obj_404250 (event 52, event 51's twin on anim set 4 with a second, slower
  walk) written 2026-11-22: 201 rows. Its two draw tails, case 3's form and
  a direction spelling also took obj_401f50 from 324 to 250 rows
  (`tools/vc5/ordersweep.py`, the source order of independent stores, did
  the rest). Both are schedule and registers now.
  The hybrid found a real bug in obj_401f50 (see Hybrid build): byte
  rows do not test behaviour, the hybrid does.
  Next: the near misses in `src/nearmiss.txt` (first open line), with
  ordersweep.py as a new lever on each; QUESTIONS 7 (zero register).
- Hybrid build: `tools/vc5/hybrid.py` puts every written function (102
  matched, 14 near misses) into a `.hybrid` section of the original exe and
  jumps there from the original's starts; `winrun.py start --exe
  .work/hybrid/Battery.exe` runs it. 2026-11-22: Binnen loads and Batteryman
  walks and jumps with all 116 in, the same battery.log as the original
  (`captures/hybrid/hybrid-52-walk.png`, `hybrid-52-binnen.log`).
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