# Particles

Status: OPEN (read from the code only; `fn_416fa0` and `fn_4178a0` are near misses)

## Summary

512 slots in `slots`. `fn_416fa0` moves them once a tick, `fn_4178a0` draws them
for one player. A slot that was not drawn since the last tick is freed, so
particles outside every view disappear.

## Findings

- STRONGLY SUPPORTED (code 0x416fa0, 0x4178a0): `field_16` counts the draws of a
  slot since the last tick; 0 with `slots_drawn` set frees it. Kinds 1 to 4
  are only drawn inside the view, so they last as long as they are seen.
- STRONGLY SUPPORTED (code 0x416fa0): kinds, by the byte `used`:
  1 falls, bounces off the level (7/8 of vx, half of vy) and stops when slow;
  2 and 4 fall and age through colours at random (2 also bounces and leaves
  kind 3 behind); 3 rises and drifts by a random sine; 5 falls without end;
  6 speeds up by 1/16 a tick; 7 drifts, then sticks to the level or to an
  object and plays sound 0x2b; 8 moves inside a water object's box and plays its
  last frames (8 to 11) once it leaves it; 9 falls and ages; 0x40 and up are quarters of a level tile.
- STRONGLY SUPPORTED (code 0x416fa0): below the height `snd_far_y` gravity is a quarter
  of that above it, for kinds 1, 2, 4 and the tile pieces. LIKELY that height is
  the water line. Gap: not measured in a level with water.
- STRONGLY SUPPORTED (code 0x4178a0): kind 6 draws text, kinds 5, 7, 8 and 9 draw
  animation frames, 1 to 4 write pixels.
