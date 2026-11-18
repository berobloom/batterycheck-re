# Objects

Status: OPEN (the behaviour table, the meaning of most fields, which object is which)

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

## Traps

- Matching object code: whether the game indexes `objects[n].f` or takes
  `Object *o = &objects[n]` changes the registers; both forms occur
  (GOTCHAS.md, "VC5 matching levers").
