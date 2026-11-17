# tools/

Python 3 in `.work/venv` (`./setup.sh` makes it: capstone, pefile, pillow).
Every tool prints its usage with no arguments.

| Tool | Does |
|---|---|
| `pe.py FILE...` | PE summary: sha256, link time, linker version, sections, overlay, Rich header decoded, imports per DLL, compiler/library strings |
| `pe.py --imports FILE` | every import with its IAT address |
| `pe.py --va2off FILE 0xVA` / `--off2va` | convert between virtual address and file offset |
| `winrun.py` | drive the original under Wine on Xvfb: start/stop, key (real hold), keys, shot, the game's log (`harness/README.md`) |
| `vc5/cl.sh [opts] FILE.c` | Visual C++ 5.0 `cl` under Wine, headless (`--link`, `--lib`, `--dumpbin` for the others); install with `harness/vc5-install.sh <CD image>` |
| `ghidra/decomp.sh battery $PWD/original/game/Battery.exe` | Ghidra headless: apply `analysis/battery_names.txt`, add `battery_funcs.tsv` starts, dump every function to `.work/ghidra/battery.c` (~1 min) |
| `ghidra/fn.sh battery 0xADDR...` | print one function from that dump |

DREA's DOS tools (MZ/LE loaders, real-mode disassembler, Watcom and Turbo
Pascal matching, `dosrun.py`) are not copied: they do not apply to a PE. The
Watcom matching tools of `../wacky-re/tools/wc/` are the model for the VC5
ones this project will need (compile one function, compare it with the game
at its address, list the differences).

Name per-session one-off probes `tools/probes/<topic>.py`; promote a probe to
`tools/` when a check or a second session uses it.
