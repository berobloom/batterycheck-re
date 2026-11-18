# Objects

Status: OPEN (field meanings; which object is which; the 28 behaviours)

## Summary

The game's actors live in one array of 0x80-byte records, `objects`
(pointer at 0x4b11dc). Record 0 is not used by the loops; `object_count`
(0x4b00e0) bounds them. Each record starts with its behaviour, a function
called with the record's index. Positions are 16.16 fixed point in
pixels; event tiles are 32 pixels (x >> 21).

## Findings

Every entry below rests on code that `src/check.sh` matches byte for byte,
so the code is CONFIRMED; the meaning given to a field is the level shown.

- STRONGLY SUPPORTED (code 0x401da0 compares `[obj+0]` with the code address
  0x404c60; 0x4097c0 object_free stores 0 there): field 0x00 is the
  behaviour function pointer and 0 marks a free record. No caller of it
  is matched yet. Port: `Object.behavior`, `src/battery.c`.
- STRONGLY SUPPORTED (code 0x4096e0, `rep movsd` of 0x20 dwords from
  0x4d83a0 + event*0x80): every event id has a whole template object in
  `event_info`; creating an object copies the template, then sets x, y
  (also into 0x04/0x08, the start position) and 0x30 the creator (0x4000
  when an event tile spawned it, event_spawn 0x408a30). So an object's
  behaviour comes from its event id's template. Port: `object_create`,
  a near miss (control flow of the free-record search).
- CONFIRMED (code 0x407170, matched in `src/f407170.c`): `event_info_setup`
  clears the 80 templates and fills 32 of them: event ids 1, 33, 35, 37, 38,
  40-44, 46-48, 50-56, 58-63, 65-70. Each gets a behaviour, `kind` 0x40
  (8 for most; 5 for 60, 62, 63, 69, which share behaviour 0x406f10 and set
  their anim to anim_sets[0x10] + 0, 1, 2 or 0; 2 for 68), 0x3d = 1 for
  most, and an animation set id at 0x36. The same behaviour serves several
  events: 0x405100 for 37 and 41, 0x406f10 for 60/62/63/69. The table is in
  `analysis/battery_names.txt` (the `obj_` entries). Event 59 is
  0x404fc0, which frees itself at once. Gap: which game thing each id is
  (the level files' event ids against the CD's readme).
- CONFIRMED (code 0x409650, matched): once a tick the game recounts
  `object_count` as the highest live index + 1, then for each live object
  calls 0x4095a0(i) and, if the record is still live, its behaviour(i).
- CONFIRMED (code 0x4097c0): freeing lowers `object_first_free` (0x4b00e8)
  to the freed index, so allocation starts its search there.
- STRONGLY SUPPORTED (code 0x4055d0, 0x401ee0, 0x408da0): 0x0c x and 0x10 y
  (16.16); 0x24 a tick counter; 0x28 the sprite frame drawn; 0x30 a target
  object index; 0x34 the animation (u16 index into `anims` 0x4a77c0, 8-byte
  entries {u16 count; u16; u16 *frames}); 0x3c the frame within it; 0x41 the
  state; 0x45 the facing; 0x54/0x58 speeds; 0x78 a sound channel.
- LIKELY (code 0x401da0): objects with behaviour 0x404c60 are rectangles of
  0x54 by 0x68 pixels from (x, y), active while 0x6c > 0; `object_box_at`
  finds the one holding a point. Gap: what 0x404c60 is in the game.
- LIKELY (code 0x404f50): one object kind exists only to read two 8-bit
  parameters of its event tile into 0x4dac4c and 0x4c5420, then frees
  itself. Test: find which event spawns it (event_info 0x4d83a0).
- STRONGLY SUPPORTED (code 0x408360, 0x408da0): "near" means within one
  screen of player 0 (640 x 480 pixels each way); `object_nearest_player`
  compares squared pixel distance and leaves it in `nearest_dist` 0x4b00ec.

- CONFIRMED (code 0x4059f0, 0x403090 matched): behaviours are state
  machines on `state` 0x41 (unsigned; a `switch` in 0x403090). The states
  seen so far: 0 = first tick (read the event tile's parameters, adjust the
  position), 0x1c = idle/waiting, 0x10 = playing an animation once, 0x1d and
  0x1f = further phases. Parameters come from `event_param(tx, ty, pos,
  bits)` on the object's own tile, `event_difficulty` added in 0x405310.
- STRONGLY SUPPORTED (code 0x403090, 0x405310): four bytes at 0x4b11e0
  (`flags_4b11e0`) link objects: event 66 waits for any of them, event 48
  takes its index from its tile parameters (`event_difficulty` + 6 bits)
  and runs while its byte is nonzero, its looping sound's rate ramping up
  from 0 and down after 0xdf (22050 at full).
- LIKELY (code 0x403fd0, near miss): event 42 refills player field 0x60
  (7000 at reset, refilled when below 6650) once per object while the
  player stands at it; 7000 is a maximum. Gap: what 0x60 is (energy?);
  test by watching it under the harness.
- LIKELY (code 0x4059f0): event 50 calls 0x4166b0(x, y) every
  `param0 * 70` ticks (at least 70), phase `param1 * 7`.

## Traps

- Matching object code: whether the game indexes `objects[n].f` or takes
  `Object *o = &objects[n]` changes the registers; both forms occur
  (GOTCHAS.md, "VC5 matching levers").
