# findings/ INDEX: read this first, then open ONE file

How to work: `../METHOD.md`. Status: **CLOSED** = confirmed and pinned by a
check, do not re-derive; **OPEN** = work remains (say what).

| Question | File | Status |
|---|---|---|
| Executables: format, compiler, libraries, engine, the CD's other programs | `executables.md` | OPEN (options, library split) |
| File formats: J2L levels, J2T tilesets, J2A animations, J2D data, XM music | `formats.md` | OPEN (J2L, J2T and J2A read; J2D and XM magics only) |
| Memory map: sections, globals, tables | `memory.md` | not started |
| Startup chain, WinMain, main loop, frame timing | `game-loop.md` | OPEN (startup done, the frame loop is not) |
| Input: window messages, DirectInput or keyboard state | `input.md` | not started |
| Video: DirectDraw modes, palette, blitter, present | `video.md` | OPEN (colour tables only) |
| Tile cache: layer sections in video memory | `tile-cache.md` | OPEN (code only) |
| Camera: following, look-ahead, shake, limits | `camera.md` | OPEN (code only, not measured) |
| Particles: slots, kinds, gravity | `particles.md` | OPEN (code only, not measured) |
| Sound: GALAXY, DirectSound, XM, samples | `sound.md` | not started |
| Objects: the actor array, behaviours, fields | `objects.md` | OPEN (behaviour table, field meanings) |
| Player: movement, platforms, states and animation | `player.md` | OPEN (code only, not measured) |
| Random numbers: the inlined generator | `random.md` | OPEN (seeding) |
| Game rules: batteries, energy, mechanisms, Freddy, the boss | `gameplay.md` | not started (the CD's `readme.txt` describes them) |

Add a row per subsystem. Keep each file to what is true now; history lives in
git. Template: `_TEMPLATE.md`.
