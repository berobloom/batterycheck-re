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
- Decompilation: `src/battery.c`, checked by `src/check.sh` (`/O2`; `/Ox`
  gives the same bytes). **21 of 22 game functions match**: error
  reporters, the event map (accessors, spawn, init), player 0 distance
  checks, object/slot bookkeeping, player reset, fixmul, input queues,
  window title, mem_resize. `event_param` 0x408950 is a near miss of 9
  rows, registers only. `objmatch.py` checks the masked
  globals and call targets against the names file on every MATCH.

## Next

Take the first open item when QUEUE.md has none open. Mark items CLOSED or
BLOCKED (with the reason) rather than deleting them.

1. Function inventory: find the starts Ghidra missed (pointer tables in
   `.rdata`/`.data`, the window procedure from `RegisterClass`), write
   `analysis/battery_funcs.tsv`, re-run the dump.
2. Separate the library code from the game's: the static CRT, zlib 1.0.4
   (source is public: name its functions by matching), GALAXY. What is left
   is the game; the two MASM objects are in it somewhere.
3. Name from strings: the log messages (`LOG:`, `VID:`, `SND:`, `NET:`,
   `LoadLevel`, `MainProg`) point at their functions.
4. More game functions, smallest and clearest first (the 76 game
   functions of 24..96 bytes; the error reporters 0x408850/0x408890/0x4088d0
   next to the event map ones). Ghidra misses functions (0x408950 was one):
   use `objmatch.py --near` and the padding-based starts.
5. zlib's build (QUESTIONS.md 6): low priority, it is library code.
6. Debugger: try `winedbg --gdb` on the running game.
