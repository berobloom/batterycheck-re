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
- Matching: blocked on a Visual C++ 5.0 install (`MSVC5_DIR`).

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
4. Get Visual C++ 5.0 (with the service pack that has linker 5.10.7303),
   run `cl` under Wine, and pin the options on a zlib function.
5. Debugger: try `winedbg --gdb` on the running game.
