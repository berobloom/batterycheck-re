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
- Matching: Visual C++ 5.0 Professional (cl 11.00.7022) runs under Wine
  (`harness/vc5-install.sh`, `tools/vc5/cl.sh`). The game's CRT start code is
  byte-identical to that CD's `LIBC.LIB`. No game function compiled yet; no
  object-vs-exe compare tool yet (wacky-re's `tools/wc/objmatch.py` is the model).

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
4. A compare tool: COFF .obj function vs `Battery.exe` at its address,
   relocations masked (the check done by hand on `wincrt0.obj`). Then pin
   the `cl` options on a zlib 1.0.4 function. If no option set matches,
   get Visual Studio 97 Service Pack 3 (the game's linker is 5.10.7303).
5. Debugger: try `winedbg --gdb` on the running game.
