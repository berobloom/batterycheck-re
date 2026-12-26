# Instructions for AI coding assistants

For the assistant (Claude Code, Codex, Cursor, Copilot and others) that helps someone with this repository.
[CONTRIBUTING.md](CONTRIBUTING.md) has the rules for everybody. Explain what you do to people who are new to this.

## What this project is

The 1998 Windows 95 game Battery Check (Orange Games for Stibat, on the Jazz Jackrabbit 2 engine "GRADE"): notes on how it works, and
`Battery.exe` rebuilt in C that compiles to the same machine code, function by function. There is no port yet.
[docs/PLAN.md](docs/PLAN.md) says where it stands and what is left.

## Rules that are never broken

1. **No game or compiler files in git.** `original/cd`, `original/game`, `.work/` and anything extracted from the game stay out.
2. **Every function keeps matching.** After a change in `src/`, `tools/check.sh` has to pass. Changing a declaration counts: it can change
   the code of functions further down the file.
3. **`__asm` only where the original had it,** never to force a match, and never pasted bytes.
4. **Never claim a result you have not seen.** Run the check and quote it. A near miss is not a match.
5. **Never present an inference as fact.** Label findings CONFIRMED, STRONGLY SUPPORTED, LIKELY or SPECULATIVE
   ([docs/METHOD.md](docs/METHOD.md), section 2), and give the address, capture or experiment they rest on. Evidence from the binary and from
   running it comes before outside documentation. That includes the Jazz Jackrabbit 2 community's notes and `Jazz2.exe`: this is a different
   build of that engine.
6. **Generated files are never edited by hand:** everything in `docs/progress/`, the count in the README's status block and the paragraph
   between its progress markers (`tools/progress.py` writes them).
7. **Never change the original files** in `original/`. Derived files go to `.work/`.

## Before you start

1. `git status --short`: an interrupted run may have left work behind.
2. [docs/PLAN.md](docs/PLAN.md), then [docs/GOTCHAS.md](docs/GOTCHAS.md).
3. For research: [docs/METHOD.md](docs/METHOD.md) and [docs/research/INDEX.md](docs/research/INDEX.md), then only the one file you need. For
   matching: [docs/MATCHING.md](docs/MATCHING.md).

Keep your context small. Grep before reading, and read a range, not a file. Never read whole: `.work/ghidra/*.c`,
`docs/reference/TRAPS.md` (mostly about DOS; grep it when something looks impossible), `src/battery.c`. If the same call fails twice with
the same message, change the approach.

## Where things go

| What | Where |
|---|---|
| Facts about the game, by subsystem | `docs/research/<subsystem>.md` (index: `docs/research/INDEX.md`) |
| Open questions and hypotheses | `docs/research/open-questions.md` |
| Function and variable names | `data/battery_names.txt` (`0xADDR name  # LEVEL: why`) |
| The decompiled game | `src/battery.c`: address comment above each function, `differs:` notes on near misses |
| Harness and tool traps | `docs/GOTCHAS.md`, "This project's traps". A trap of the game goes in the research file's `## Traps`. Tag one that is not about this game `[generic]` |
| Captures and logs the notes use | `data/captures/`, listed in its `MANIFEST.md` |
| Pictures for the README | `docs/media/`, taken from the original |
| Where the project stands, what is next | `docs/PLAN.md` |

Do not duplicate a finding; link to it. Update the research file in the same commit as the code that uses it.

## Addresses

`original/game/Battery.exe` is a PE32 program without relocations, image base 0x400000 (`.text` 0x401000 to 0x445c2c). It always loads there,
so Ghidra, objdump, a debugger and these notes all use the same address. Convert file offsets only with `tools/pe.py --va2off`.

## Commands

The setup is in the [README](README.md#setup). [tools/README.md](tools/README.md) lists every tool.

```sh
tools/setup.sh                  # what is missing on this computer
tools/check.sh                  # compile everything and compare it with the game
tools/lint.sh                   # what CI checks
src/check.sh                    # the result per function
.work/venv/bin/python tools/vc5/objmatch.py --diff .work/src/BATTERY.OBJ NAME 0xADDR     # ours next to the original
.work/venv/bin/python tools/vc5/nearmiss.py --no-build                                   # refresh src/nearmiss.txt after a check
.work/venv/bin/python tools/progress.py                                                  # the progress pages, when a count changes
.work/venv/bin/python tools/winrun.py                                                    # run the original: start, key, shot, log, stop
```

- One check at a time per folder: they share `.work/src`. One client per display: never run two agents on one running game.

## Pull requests

- Keep it small, and commit each finished step with explicit paths. Short subjects: `Match: ...`, `Research: ...`, `Tools: ...`.
- Say in the description that an assistant helped, what you ran, and what it printed.
- Do not upload the game's files or the compiler anywhere. If a step needs that, or a login, leave it to the person.
