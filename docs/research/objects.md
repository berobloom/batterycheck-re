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
  `data/battery_names.txt` (the `obj_` entries). Event 59 is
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

- STRONGLY SUPPORTED (code 0x404c60, its log string "Water met ID %i
  bestaat al", Dutch for "water with ID %i already exists"): event 46 is
  water. Tile parameters: id (6 bits), width and depth in units of 32
  pixels (5 bits each), two flags; the first flag fills it at the start.
  `water_ids` 0x4d7d20 maps an id to its object, so other objects can
  address water by id. The surface bobs on the sine table 0x448030 driven
  by `game_ticks` 0x4b11c0; player fields 0x138/0x13c hold the water
  object the player is in / at (sound 0x16 on entering). Port: obj_water,
  a near miss (open-questions.md 7).
- LIKELY (code 0x4061c0, matched): event 40 is a platform that rides
  sideways. Tile parameters: an index into the byte table 0x4d7dc0
  (`event_difficulty` + 6 bits), the number of turns before it stops
  (3 bits, + 8 per unit of a further 3 bits), its start direction (1 bit),
  and a speed cap (4 bits, pixels per tick). It sets off when its byte in
  0x4d7dc0 changes (state 0x1c -> 8), accelerates to the cap, plays looping
  sound 0x38 with a rate of 8000 + |speed|/64, turns where the tile 80
  pixels ahead is event 0x27 or 0x407990(x, y) is nonzero, and stops after
  the set number of turns. It bobs on the sine table, tilts its sprite by
  speed (frames 9..17 of anim set 0x11) and calls 0x40b800(n, x - 24 px, y,
  0x2c, 0x10, 2) every tick (SPECULATIVE: makes it a surface the player
  stands on; check under the harness). Gap: the platform reading needs a
  level that has one.
- LIKELY (code 0x404fd0, matched): event 35 is a raft. Its tile parameter
  (6 bits) is a water id; through `water_ids` it sits 8 pixels above that
  water's surface, and while player field 0x160 (`standing_on`) is this
  object it sinks, speeding up by 0x4000 a tick to at most 4 pixels a
  tick, never lower than 16 pixels above the water's field 0x64. It calls
  0x40dec0(n) (draw, LIKELY) and 0x40b6b0(n, frame width, 0x2c, 2), the
  width from the 0x18-byte frame table 0x481f80; 0x40b6b0 is probably what
  makes the player stand on it and sets field 0x160 (SPECULATIVE).
- LIKELY (code 0x405890, near miss): event 54 is rain. It sets
  `rain_rate` 0x449830 to its tile parameter (5 bits) * 16, then every
  tick picks a random x within screen width + 256 pixels around player
  field 0x188 (view_x, LIKELY the camera), scans that column of the tile
  layer from the top (rows 0x46ee6c, each a list of u16 words of 4 tiles
  in 0x46ef20; 0 = empty) to the first non-empty tile, and if that is
  below view_y (field 0x18c) - 32 pixels calls `particle_spawn` 0x4165d0
  at a random height from there. 0x4165d0 takes a slot unless
  0x407990(x, y) is nonzero (so 0x407990 is probably "solid at"). Gap:
  what reads rain_rate; screen_width 0x4db25c is a guess.
- LIKELY (code 0x406530, matched): event 38 is the vertical twin of
  event 40, a lift: the same tile parameters and trigger byte, moving on
  y (velocity 0x18, acceleration 0x20, rest position 0x6c), looping
  sound 0xd at a rate of |speed|/32, turning where the tile 80 pixels
  above or below is event 0x27 or 0x407990 is set. It bobs only while
  resting (state 0x1c). Sprite: anim set 0xc, frame 1 drawn in 15 of
  every 32 ticks (a blinking light?), frame 2 on layer 9;
  0x40b800(n, x - 20 px, y, 0x28, 0x10, 2).
- LIKELY (code 0x4056e0, matched): event 53 is a collection point (in a
  battery-recycling game, presumably the recycling bin; SPECULATIVE until
  seen). Idle (0x1c): animates anim set 0xa. When player field 0x148 is
  above 0 and `object_nearest_player(n, 0x1000)` returns player 0 (within
  64 pixels), state 0x10: every 32 ticks it takes one from 0x148 and
  spawns event 67 at the player with itself as creator (obj_4055d0 flies
  to its creator: the item flies into the bin); every third one it also
  spawns event 62 (a kind-5 pickup, obj_406f10: a reward). Back to idle
  when 0x148 reaches 0. Player 0x148 is named `batteries` on that reading
  (SPECULATIVE; check by watching it under the harness).
- LIKELY (code 0x406d40, matched): event 61 is a checkpoint. It follows
  the object `id_objects[id]` (0x4d7ee0, an object index per id; id =
  `event_difficulty` + 6 bits), 64 pixels to the side that object faces
  and 8 below, copying its direction. When its trigger byte (0x4d7dc0)
  changes it copies player 0's x/y into player fields 0x4/0x8 (named
  start_x/start_y: the respawn point, LIKELY), plays sound 0x3b, and from
  then sets `flags_4b11e0[id]` = 0xff every tick and loops frames 1..5 of
  anim set 3 + 1 (a flag waving). Gap: who writes 0x4d7ee0 and the
  trigger bytes; whether 0x4/0x8 is used on death.
- STRONGLY SUPPORTED (code 0x405100, matched; its error string "pomp at
  %i,%i heeft 2x zelfde water id", "pump at %i,%i has the same water id
  twice"): events 37 and 41 are a pump between two waters (ids: 6 bits
  each after the trigger id). Its trigger byte changing flips both waters'
  fill flag (water field 0x5c); then every tick each water level (0x6c)
  moves one step to 0 or to its depth (0x58), with looping sound 0x39 at
  the pump and 0x3a at each water still moving, until both are done. It
  also counts `flags_4b11e0[id]` down by one per tick.
- LIKELY (code 0x402db0, near miss): event 58 moves like event 40 (same
  tile parameters, trigger byte, turns at event 0x27 / 0x407990, sound
  0x38) but has no 0x40b800 call (nothing to stand on), bobs 8 * sine
  instead of 4, and draws a 4-frame loop of anim set 0xf on layer 9: a
  moving decoration or hazard. Gap: what it looks like.
- LIKELY (code 0x403310, matched): event 68 is something thrown at the
  player. It plays sound 2 and anim set 0 + 15 once (a frame every 4
  ticks), then aims at player 0's position at that moment and flies 1/64
  of the distance per tick (anim 0 + 16) until 0x407990 reports a solid
  point, then calls fn_416360 16 times at random offsets of -15..16 pixels
  (a burst) and frees itself. Its `switch` on `state` (0, 0x1c, 7, 0xa) is
  a jump table with a byte index table, case 0 falling through to 0x1c.
- The developers' own messages are in Dutch (the water log above), so
  untranslated Dutch strings in the binary are the game's, not JJ2's.
- CONFIRMED (code 0x403e40, matched): event 55 takes two parameters, an
  animation (bit 0: anim set 1 + 0 or + 1) and a direction (bit 1: -1 or
  +1). It loops that animation at one frame per 4 ticks and draws, on the
  same layer 3, the first frame of anim set 1 + 2 offset by 1/32 of the
  distance to player 0, clamped to 3 px horizontally and 2 px vertically.
  It never changes state after the first tick and does not free itself.
  SPECULATIVE: an eye or a lamp whose pupil follows the player. Gap: what
  the sprites look like.
- LIKELY (code 0x406f10, near miss; touch handler 0x40bd00 read in Ghidra
  only): events 60, 62, 63 and 69 are pickups. Object byte 0x44 holds the
  event id. At rest (state 0x1c) one bobs 8 * sine around y0 and animates a
  frame per 8 ticks. The player's touch (0x40bd00, objects of class 5) adds
  one to a per-player counter (events 60, 62, 63: player bytes 0x118,
  0x140, 0x144 of a 0x1e0 record; STRONGLY SUPPORTED from the code, not
  yet run), plays a sound (0x2e, 0x2c, 0x2d) and sets state 0x1f. In state
  0x1f it flies over 64 ticks, linearly, from (x0, y0) to a point 32 px in
  from one corner of the screen, with its own animation (anim 5 + 9, 11,
  10, 8): event 60 bottom-left, 62 top-left, 63 bottom-right, 69
  top-right, drawn on layer 9 (in front); after 61 ticks it frees itself.
  SPECULATIVE: each corner is where the HUD shows that pickup's count
  (the HUD has FULL top-left, EMPTY top-right, a head "x 5" bottom-left
  and a battery "x 0" bottom-right: docs/media/binnen.png). Gap: which
  pickup is which; event 69 is not counted in 0x40bd00's switch.
- CONFIRMED (code 0x405aa0, matched): event 47 is a conveyor belt.
  Parameters: trigger id (bits 0-5, plus the difficulty), speed (bits
  6-10, signed), length in middle pieces (bits 11-14), run time in units
  of 70 ticks (bits 15-19). It sits 7 px above its event tile. When its
  trigger byte changes it runs for the run time: over the first and the
  last 128 ticks the speed and the sound's pitch ramp linearly (full speed
  = the parameter, pitch 22050). The speed turns the belt's animation
  counter (modulo 6300, a frame per 7 ticks of it, 3 frames); sample 8
  loops, at the listener (volume 0x40) while player 0 stands on it, else
  positioned (0x80). Drawn as anim set 2 + 0 (left end, 15 px left of x),
  + 1 per middle piece (63 px each) and + 2 (right end); it is a platform
  (fn_40b800) (length + 2) * 64 - 16 px wide and 14 high. While it runs,
  player 0 standing on it gets speed << 16 in player field 0x174
  (LIKELY: the push the belt gives; the player code is not read yet).
- STRONGLY SUPPORTED (code 0x4029f0, near miss of operand order only):
  event 44 is a platform that moves on a triangle wave. Parameters:
  trigger id (bits 0-5, plus the difficulty), start phase (bit 6: 0 or
  512), stop phase (bit 8: 0 or 512), speed (bits 9-11, * 2 phase steps
  per tick), run length (bits 12-17, in 1024-step cycles). The phase
  (counter, 0..1023) puts it at y0 - 80 px + phase * 10000 / 65536 for
  phase <= 511 (down to y0 - 2 px), and back up symmetrically above 511.
  A change of its trigger byte starts a run of (length << 10) - stop +
  current steps, with sample 0x37 looping; when the run ends the phase
  jumps to the stop phase. Each time the phase wraps past 0 (the top) a
  player 0 standing on it is thrown up: player yspeed = -8 px/tick, y - 4
  px, and, if player fields 0x10c and 0x150 are 0, fn_409880(player, 0x2b
  or 0x49 by the low nibble of byte 0x1d0, 0). vy is -4 px/tick going up,
  +4 px/tick going down past phase 200 (with fn_402940(n) each tick), else
  0. Near the bottom (phase 481-511) it starts a 5-step animation in
  field_64 (frames 2, 1, 0, 1, 2 of anim set 26, a frame per 4 ticks).
  While player field 0x150 is this object, the player is not on it and
  the phase is below 400, player byte 0x3c is raised to phase / 100 (up to
  3). Drawn: anim set 26 frame 2 (or the field_64 frame) at (x, y), frame
  7 at (x0, y0 - 10 px) on layer 9; platform (fn_40b800) 50 x 100 px at
  (x - 25, y - 37). Gap: what it looks like; what player 0x150 and 0x3c
  are (SPECULATIVE: a launcher or catapult and the throw strength).
- STRONGLY SUPPORTED (code 0x405db0, near miss of one register): event 43
  is event 44's platform (0x4029f0, same parameters and run logic) on a
  longer path: 15000/65536 px per phase step, up to 120 px above y0. It
  draws anim set 21 instead of 26: frame 6 at (x0, y0) and frame 7 there
  for 15 of every 32 ticks (a blinking light), raises player byte 0x3c to
  phase * 3 / 200 (up to 5) instead of phase / 100, and is a 50 x 120 px
  platform at (x - 22, y - 20).
- LIKELY (code 0x406890, near miss of registers): event 33 is a charging
  point. Parameters: id (6 bits, plus the difficulty), direction (1 bit).
  It registers in id_objects[id] and sits 11 px below its tile. Its level
  is flags_4b11e0[id] (0..255; 0 at creation), which drops by one every 4
  ticks. At rest it draws a base (anim set 3, frame 0), a lamp 16 px
  behind it and 31 px up (anim set 13 + 4 when empty, + 6 when not, + 0x3f
  while object_4c1408 is set), and, while the level is above 0, an
  animation (frames 18-23) that runs faster the higher the level and frame
  24 as a bar cut to (256 - level) / 256 of its height (Frame.height,
  0x481f82). State 0x10 is set from outside (not by this code): its
  counter runs anim set 3 frames 0-16 (one per 2 ticks); at 34 ticks the
  level becomes 255, trigger id is stepped and the state becomes 8, in
  which a sprite (anim set 13 + 4, then + 3, then + 2 animated by
  frame_count) flies from the lamp towards player 0 (1/54 of the distance
  per tick, times the tick) on a sine arc, with sound 0x20 at tick 4; after
  54 ticks it is back at rest. SPECULATIVE: the player charges here and the
  energy flies to them. Gap: who sets state 0x10 and the level's effect.
- LIKELY (code 0x403580, near miss of registers): event 56 is the boss.
  Every tick it counts the trigger bytes 0-3 of triggers_4d7dc0 that are
  set (field_70). On creation (state 0) it moves 32 px up and 15 px right,
  clears player 0's fields 0x140 and 0x148 (batteries?) and makes itself
  object_4c1408. Idle (0x1c): a body (anim set 0 + 1) with an eye (0 + 7)
  that looks towards player 0 by up to 4 px each way; every 70 ticks the
  next of four attacks (object field 0x58 cycles 0-3): attacks 0 and 2
  (state 7) throw 1-4 event 68 projectiles from 100 px above it (sound 1,
  anim 0 + 14); attacks 1 and 3 (state 0x1f) play anim 0 + 2 or 0 + 3
  2-5 times. Hit (state 0x10, set by event 66, code 0x403090, while object
  field 0x3e >= 0): sound 4, 5 or 6 for 1, 2 or 3+ triggers set, then
  (state 14) it flashes (anim 0 + 6) for 35 ticks per trigger while every
  flags_4b11e0[0..3] drops by 7, and plays its hit animations (state
  0x1d: anims 0 + 11, 12, 13 and 0, with anim 0 + 18 above it).
  With 3+ triggers it is beaten: field 0x3e = -1 (no more hits), sound 0,
  state 3: anim 0 + 4, a burst of 64 fn_416360 effects, and after 140
  ticks anim 0 + 17 slides down from the top at x = 320 on layer 9 (an
  end banner?). Its switch is a jump table with a byte index table; case
  0x10 falls through into 14, and an inner switch on field 0x58 has its own
  table. Gap: what the anims show; the end banner.
- LIKELY (code 0x401f50, near miss in `src/battery.c`, 250 rows; the earlier "811 instructions like
  the game's, 324 rows" was wrong: the game has two copies of the draw tail, ours had one,
  corrected 2026-11-22): event 51 is a walking
  creature that wakes, chases and grabs the player. State 0: its event tile's
  bit 0 (`event_param(tx, ty, 0, 1)`) decides - set means dormant (state 0x24,
  8 px down, anim anim_next + 1), clear means awake (anim anim_next + 6,
  `fn_4083b0(n)`, state 5, direction 1).
  Dormant (0x24, 0x402011): one anim frame per 8 ticks (`counter > 7`) drawn by `object_draw`;
  when `players[0].field_0a0 > 0` and `object_nearest_player(n, 0x10000) == 0`
  it wakes (state 0x13, anim anim_next + 2). State 0x13 (0x4020aa) waits while
  field_50 is 0 (one frame per 5 ticks; on wrap anim = anim_next and
  field_50 = 1), then falls: vy += 0x4000 up to 0x60000, y += vy; when
  `fn_407990(x, y + 20 px)` says solid it stands up (state 5, anim anim_next +
  6, vx = 1 px/tick, direction towards player 0).
  Walking (5, 0x4021ab): sound_loop 0x3f at volume 0x40 every tick, vx = 1 px
  per tick, and every 7 ticks (`counter > 6`) one anim frame plus a 16 px step in the facing
  direction (that step is stored into x); `object_box_at` on the new position
  puts it in water (state 3, anim anim_next + 5). It turns when the two
  `fn_407990` probes disagree: 48 px ahead of the front foot, and 2 px ahead
  at the y given by `frames_481f80[frame].field_0a - field_06` (a per-frame
  foot offset, CONFIRMED as offsets, LIKELY as "foot").
  When `players[0].field_0a0 > 0`, player 0 is within 64 px in y, both
  `field_10c` and `field_154` are 0 and player 0 is 0-160 px ahead in the
  facing direction it lunges (state 6): vy = -4 px/tick and vx = the distance
  to player 0 divided by 4 * the animation's frame count, clamped to +-6 px.
  Lunge (6, 0x4023b3) moves by vx/vy with vy += 0x4000 (no clamp) and stops in
  water; at the next-to-last frame it checks `object_nearest_player(n, 0x1000)`
  < 0 or `field_154`/`field_10c` set, and if so goes to state 0x14 (0x4026e2,
  a fall towards the player with the same probes as 0x13).
  When the animation ends without that, it grabs: state 0x1d, `players[0].
  field_0a0 -= 700`, `players[0].field_154 = n`, player 0's speeds and fields
  0x1c, 0x10c cleared, `fn_409880(&players[0], 0x17, 0)` and its frame to 0.
  Holding (0x1d, 0x40251a) ends when `field_154` is cleared by someone else;
  carrying (0x20, 0x40255f) then falls like 0x13 and drops into state 0x1c
  (0x40263e), which plays anim frames with sounds 0x40 (frame 1) and 0x41
  (frame 0xa) and after 0x23 more field_50 rounds returns to walking (5).
  In water (3, 0x402814) its y follows `objects[field_6c].y` every tick, one
  frame per 5 ticks with sound 0x16 at frame 8, and when the animation ends
  `fn_416850(n, 2)` then `object_free(n)` remove it. STRONGLY SUPPORTED: it is
  Freddy, the creature the CD's readme says carries Batteryman away (gap: the
  readme's wording against this code, `docs/research/gameplay.md` not started).
- CONFIRMED (code 0x40fd09, 0x401f50, 0x404250): the anim ids a behaviour
  plays are `anim_sets[set] + k`. The Anims.j2a loader, given a set number
  (ebx, which also indexes the file header's set offsets at
  `[eax + ebx*4 + 0x1c]`), stores the running anim total 0x4a77ac into
  `[ebx*4 + 0x4a7740]` and adds the set's anim count, with "Out of
  Tanimations" past 0x200. Event 51 uses set 22 (0x4a7798, port:
  `anim_next_4a7798`), event 52 set 4 (0x4a7750, port: `anim_base_4a7750`).
  WRONG, corrected: an earlier note here read 0x4a7798 as an id counter that
  only moves up; it is a per-set base, fixed after loading.
- STRONGLY SUPPORTED (code 0x404250, near miss in `src/battery.c`): event 52
  is event 51's creature with its own art (anim set 4) and a second walk. The
  ten case bodies are in the same source order as event 51's (byte index
  table 0x404c38, jump table 0x404c08), and states 0, 0x24, 0x13, 0x1d, 0x20,
  0x14 and 3 are event 51's code with the anim offsets changed (+7 walking,
  +3 lunging, +5 in water, +1/+2/+0 as event 51). Differences:
  walking shares its code with a new state 0x1b (0x4044b0, `cmp cl, 5`):
  state 5 walks at vx 1 px with a step every 7 ticks (anim +7), state 0x1b
  at vx 0xe0000 (0.875 px) with a step every 4 ticks (anim +6) and
  `sound_loop` sample 9 at volume 0x80; the step is `x += direction * vx`
  and there is no water test while walking. With player 0 within 64 px in y
  it picks 0x1b when player 0 is 0-400 px ahead, else 5, then lunges under
  event 51's 160 px rule (anim +3). The lunge (6) probes 48 px ahead (event
  51: 16), plays sample 9, and the grab takes 1400 off
  `players[0].field_0a0` (event 51: 700) and calls `fn_409880(&players[0],
  0x18, 0)` (event 51: 0x17). State 0x1c plays samples 0xa and 0xb (event 51:
  0x40, 0x41). Gap: which creature it is on screen (not run).
- CONFIRMED (code 0x401f50): player 0 has fields at 0x1c and 0xa0 (port:
  `Player.field_01c`, `field_0a0`); 0xa0 is read as "> 0" twice and lowered by
  700 when event 51 grabs, and `Frame` (0x481f80, 0x18 bytes) has shorts at
  0x06 and 0x0a whose difference is a pixel offset in y (the y of a foot).

## Traps

- Matching object code: whether the game indexes `objects[n].f` or takes
  `Object *o = &objects[n]` changes the registers; both forms occur
  (docs/GOTCHAS.md, "VC5 matching levers").
- A VC5 `switch` lays its case bodies out in source order while the jump
  table's slots are in value order, with a byte table mapping value to slot
  when the values are sparse. Read the byte table to get the original case
  order and write the cases in that order: obj_401f50 0x401f50 went 1386 ->
  324 rows that way (the game's order was 0, 0x24, 0x13, 5, 6, 0x1d, 0x20,
  0x1c, 0x14, 3). [generic VC5]
