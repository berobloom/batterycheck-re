# captures/ MANIFEST

**Do not move, rename or delete a file named here: checks and tools read these
paths.** Anything not named here is one-shot evidence and may be purged;
regenerate it with the same call if needed. `captures/scratch/` is for
one-shot screenshots (not committed).

Record for each: what it is, how and when it was made, and what reads it.

## Logs

| file | what | made | used by |
|---|---|---|---|
| `hybrid/orig-binnen.log`, `hybrid/hybrid-binnen.log` | `battery.log` of the original and of the first hybrid (107 functions ours) after Enter in the menu: the same | 2026-11-18, `winrun.py start [--exe .work/hybrid/Battery.exe]`, Enter, walk | `STATUS.md` |
| `hybrid/orig-binnen-walk.png`, `hybrid/hybrid-binnen-walk.png` | after Enter, Right 2 s, jump, Right 3 s: both play; positions differ between any two runs (wall-clock key holds) | same | `STATUS.md` |
| `hybrid/hybrid-51-walk.png`, `hybrid/hybrid-51-binnen.log` | the hybrid with obj_401f50 (event 51) in it: after Enter, Right 2 s, jump, Right 2 s the level loads and plays, no new line in `battery.log` | 2026-11-19, `winrun.py start --exe .work/hybrid/Battery.exe` | `STATUS.md`, `findings/objects.md` |
| `hybrid/hybrid-52-walk.png`, `hybrid/hybrid-52-binnen.log` | the hybrid with all 116 written functions (obj_404250 new, obj_401f50 fixed): Enter, Right 2 s, jump, Right 2 s, wait 5 s; Binnen plays, battery.log as the original's, no access violation (the build before the obj_401f50 fix crashed here at 0x40e0a8) | 2026-11-22, `winrun.py start --exe .work/hybrid/Battery.exe` | `STATUS.md` |
| `hybrid/hybrid-361-walk.png`, `hybrid/hybrid-361-binnen.log` | the hybrid with all 361 written functions (321 matched, 40 near misses, WinMain and the CPU detection among them): Enter, Right 2 s, jump, Right 2 s; Binnen plays | 2026-12-26, `winrun.py start --exe .work/hybrid/Battery.exe` | `STATUS.md` |
| `first-boot.log` | the game's `battery.log` of a first start (defaults) and a new game in Binnen | 2026-11-17, Wine 9.0, `winrun.py start`, Enter | `findings/formats.md`, `harness/README.md` |

## Dumps

| file | address range | taken when | used by |
|---|---|---|---|
