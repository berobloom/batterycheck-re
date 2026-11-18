# Battery Check reverse engineering

## Project goal

Reverse engineer the 1998 Windows 95 game **Battery Check** (Orange Games for
Stibat, a Dutch battery-recycling promotion CD; built on the Jazz Jackrabbit 2
engine "GRADE") and rebuild `Battery.exe` in C that compiles back to the same
machine code, function by function, the way `../wacky-re` does for Wacky
Wheels. The notes on how the game works come first; the matching
decompilation is built on them.

## Session start (in this order)

1. `git status --short`: an interrupted run may have left work behind.
2. `QUEUE.md`: the human's work list. Its first open item is the task.
3. `METHOD.md`: how to RE and port one thing. Follow it.
4. `findings/INDEX.md`, then only the one findings file the task needs.
5. `STATUS.md`, then `GOTCHAS.md` (the rest is in `harness/TRAPS.md`: grep
   it when something looks impossible; most of it is about DOS, the process
   traps are not).

## Context budget

Written for small local models as much as for large ones:

- Grep before reading; read a range, not a file. Never read whole:
  decompiler output (`.work/ghidra/*.c`), call graphs, `harness/TRAPS.md`.
- Cap every command's output (`| head -80`); every scan loop advances its
  index and has a limit.
- Large tool results are written to files: parse the file, do not call the
  tool again to see it.
- If the same call fails twice with the same message, change the approach or
  mark the item BLOCKED and continue offline. If the harness fails twice in a
  row, stop using it for this item.

## Evidence rules

Never present an inference as fact. Every finding carries a level:
CONFIRMED, STRONGLY SUPPORTED, LIKELY or SPECULATIVE (METHOD.md section 2),
plus its evidence (addresses, capture files, the experiment). Prefer evidence
from the binary and runtime experiments over external documentation. The
Jazz Jackrabbit 2 community's format notes and JJ2's own `Jazz2.exe` are
outside documentation for this game: Battery Check is a different build of that
engine (`Apr  9 1998`, data formats older than retail JJ2's), so check every borrowed fact
against `Battery.exe`.

## Where things go

| What | Where |
|---|---|
| Facts about the game, by subsystem | `findings/<subsystem>.md` (index: `findings/INDEX.md`) |
| Open questions and hypotheses | `QUESTIONS.md` |
| Function / variable names | `analysis/battery_names.txt` (`0xADDR name  # LEVEL: why`) |
| The decompiled game | `src/battery.c` (address comment above each function, `differs:` notes on near misses); `src/check.sh` |
| Harness and tool traps | `GOTCHAS.md` "This project's traps" (game traps: the findings file's `## Traps`); tag ones that are not about this game `[generic]` |
| Captures, logs, dumps the checks use | `captures/` + `captures/MANIFEST.md` |
| Pictures for the README | `docs/media/`, taken from the original under the harness |
| Progress numbers | `PROGRESS.md`, `docs/BATTERYPROGRESS.HTML`/`.SVG`: written by `tools/progress.py`, never by hand |
| The matching workflow | `MATCHING.md` |
| What was done, what is next | `STATUS.md` |
| The human's priorities | `QUEUE.md` (only the human ticks `[x]`) |

Do not duplicate a finding; link to it.

## Feeding DREA

Every problem this project runs into that is not about the game itself (a
harness or tool trap, a wrong doc, a platform fact, a better method) is also
written into `../DREA` the same session, tagged `[battery]`:
`harness/TRAPS.md` (and `GOTCHAS.md` if it cost a session), `METHOD.md`, or a
fix to the tool or doc that was wrong. This is DREA's first Win32 project:
Win32 platform facts and the Wine harness are new material for it. Say so in
the commit.

## Binaries and addresses

- `original/` holds the untouched game files (read-only; checksums in
  `original/SHA256SUMS`): `original/cd/` is the CD, `original/game/` what the
  CD's installer put in `C:\Games\Battery`. Derived files go to `.work/`
  (not committed).
- Executable: `original/game/Battery.exe`, PE32 GUI, Visual C++ 5.0 (linker
  5.10), CRT linked statically, no relocations; details in
  `findings/executables.md`.
- Address convention: the image's own virtual addresses, image base
  0x400000 (`.text` 0x401000..0x445c2c). There is no relocation table, so the
  game always loads there: the same address in Ghidra, objdump, a debugger
  and these notes. File offsets only through `tools/pe.py --va2off`.

## Running the original

Wine (32-bit prefix `.work/wine`) on a hidden Xvfb display, driven by
`tools/winrun.py` (start, stop, key with a real hold, shot, the game's own
log). `harness/install.sh` makes the prefix and copies `original/game` into
it. Details and limits: `harness/README.md`. There is no MCP server and no
debugger stub yet: `winedbg --gdb` is the route when one is needed. One
client per display: never run two agents on one harness.

The game writes `battery.log` next to itself (startup, video and sound
detection, level loading): `tools/winrun.py log`.

## Matching (the decompilation)

Microsoft Visual C++ 5.0 Professional (the CD, `cl` 11.00.7022, `link`
5.00.7022) is laid out in `.work/toolchains/VC5` by `harness/vc5-install.sh`
and runs under Wine in its own prefix `.work/wine-vc5`, headless, through
`tools/vc5/cl.sh` (`--link`, `--lib`, `--dumpbin`). `VC5/CRT/SRC` is the C
runtime's source. The game was built with Visual Studio 97 Service
Pack 3 laid over that (compiler, linker 5.10.7303 and LIBC: CONFIRMED,
`findings/executables.md`); `harness/vc5-install.sh <CD> <SP3>` makes that
toolchain, `.work/toolchains/VC5SP3`, the default of `tools/vc5/cl.sh`.
Compare with `tools/vc5/objmatch.py` and `tools/vc5/libmatch.py`. Pin the compiler options on library functions first (the
static CRT and zlib 1.0.4 are known source), as wacky-re pinned Watcom's.

## Reverse engineering rules

- Preserve the original binaries.
- Record addresses for every important conclusion.
- Small experiments that distinguish hypotheses beat long traces.
- When you discover something important, update the findings file in the
  same commit as the code that uses it.

## Commits

Commit after each finished piece of work (a findings section, a named
subsystem, a matched function), not at the end of a session; also when
asked. Use explicit paths. Short subjects in the project's style
(`Findings: ...`, `Tools: ...`, `Harness: ...`).
