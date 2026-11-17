# analysis/

- `battery_names.txt`: one line per named address of `Battery.exe`, read by
  `tools/ghidra/decomp.sh`:

  ```
  0x41cfb0 WinMain             # STRONGLY SUPPORTED: called by the CRT start ...
  ```

  Virtual address (image base 0x400000; the game has no relocations, so it is
  also the run-time address). Name, then `# LEVEL: why`.
- `battery_funcs.tsv` (when it exists): extra function starts, `0xADDR` in
  the first tab-separated column, that Ghidra's auto-analysis missed (for
  example functions only reached through pointer tables). `DumpDecomp.java`
  creates them before decompiling.

Generated decompiler output goes to `.work/ghidra/battery.c` (not
committed): grep it, or print one function with
`tools/ghidra/fn.sh battery 0xADDR`. Regenerate after editing the names:
`tools/ghidra/decomp.sh battery $PWD/original/game/Battery.exe` (about a
minute).
