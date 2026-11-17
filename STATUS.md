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
  pass; three names (CRT start, WinMain, exit).
- Matching: the game's toolchain is pinned: VC5 + VS97 SP3 (linker 5.10.7303,
  SP3 compiler, SP3 LIBC), installed under Wine by `harness/vc5-install.sh`
  and run by `tools/vc5/cl.sh`. `tools/vc5/objmatch.py` (match, search, diff,
  near) and `tools/vc5/libmatch.py` compare .obj/.lib code with the game.
  Named by byte match: 107 CRT functions, 17 zlib functions.
- Decompilation: `src/*.c` (each file one translation unit), checked by
  `src/check.sh` (`/O2`). **77 of 78 game functions match**: error
  reporters, event map, player/object bookkeeping, the game heap and file
  wrappers, sound/music glue and GALAXY's stdio callbacks, joystick, small
  leaves, and the first object behaviour (0x4055d0). `event_param`
  0x408950 is a near miss of 9 rows, registers only. Next functions:
  `tools/vc5/todo.py` (sizes) and `todo.py -d` (disassembly).
- File boundaries: compare_byte_0d 0x411090 matches only first in its file
  (`src/f411090.c`), so a game source file starts there (STRONGLY SUPPORTED).