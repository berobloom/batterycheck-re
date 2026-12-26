# Player: movement, platforms, animation

Status: OPEN (nothing here was measured at run time; `players[1..]` never seen in use)

## Summary

`fn_40af90` moves a player each tick against the level's masks, `fn_40b800` makes an object solid
for player 0, and `player_input_anim` 0x409f00 turns keys into states and draws the state's
animation. `players` is at 0x4c55e0, 0x1e0 bytes each. Speeds are 16.16 pixels per tick (0x10000 =
1 pixel).

`fn_40af90` matches byte for byte. `fn_40b800` and 0x409f00 are near misses (`src/nearmiss.txt`):
the values below are immediates in the game's code, but the order of tests there is ours.

## Findings

### Movement (0x40af90)

- CONFIRMED (code 0x40af90, matched): `field_01c` is the acceleration. When it is 0 the x speed
  goes to 0 by 0x4000 per tick, else it is added. The keys set it to +-0x4000 (0x409f00).
- CONFIRMED (same): the x speed limit follows `field_060`: 6 px above 3500, 4 px above 1050, 2 px
  above 0, none at 0 or less; `field_108` > 0 adds (it + 16) / 16 px, `field_15c` > 0 adds 3 px
  and counts down only in the air. In water it is always 2 px.
- STRONGLY SUPPORTED (0x409f00: filled by 70 a tick up to 7000 in state 7, reset to 7000 at the
  checkpoint, spent by jumping (17), throwing (140) and being crushed (350)): `field_060` is the
  energy, 7000 when full. A tired robot is slower because of the limits above.
- CONFIRMED (0x40af90): gravity adds 0x4000 a tick while `field_0b0` (nothing below) is set and
  `field_108` is 0; y speed stays within -10 and +8 px. Falling faster than 4 px for more than 16
  ticks plays sample 0x2f, louder and lower each tick (44100 - 128 per tick, at least 11025 Hz).
- CONFIRMED (0x40af90): the step is cut in 8 parts and each part tests four strips of the level's
  masks around (x - 20, y - 16) px: left at x - 21 and right at x + 21 (0x3a high), 40 px wide
  below at y + 45 and above at y - 16. `field_0b4`, `field_0b8`, `field_0b0` and `field_0ac` are
  1 when left, right, below and above are free. A blocked side sets that part of the step to 0 for
  the parts that follow.
- CONFIRMED (0x40af90): a strip hit on event 1 is ignored below and above while moving up, so event 1
  marks tiles to jump through from below (one way).
- CONFIRMED (0x40af90): event 0x11 under the player ends the level: it logs "einde vh level",
  copies the next level's name from the level header (0x49f4b3) and sets `level_4d82e0.won`.

### Standing on objects (0x40b800)

- STRONGLY SUPPORTED (code 0x40b800): the box is widened by the robot's own size (20 px at the
  sides, 44 above, 16 below) and the robot's point is tested against it. Kind 1 also stops the robot
  at the sides, half a pixel outside.
- STRONGLY SUPPORTED: standing sets `standing_on` to the object, `field_170` to the height above its
  y and `field_16c` to the x offset, and 0x40af90 then takes y from the object (and x too when
  `field_164` is 2), so the robot is carried. Stepping off `obj_405aa0` keeps half of its speed
  (`field_174`) and starts the 35 ticks of `field_15c`.
- STRONGLY SUPPORTED: `obj_4029f0` and `obj_405db0` moving down on the robot set `field_150`: the
  robot is crushed (animation 9 or 11, or 10 when it also stands on something).

### States (0x409f00)

- CONFIRMED (code: `p->anim = anim_sets[13] + p->field_041`): `field_041` is the state and also the
  number of the animation in set 13. `fn_409880(p, state, how)` asks for a new state in `field_058`,
  which is taken over at the next pass.
- STRONGLY SUPPORTED (code, the names are ours): 0 walking, 1 and 5 throwing, 7 charging at a
  station, 9 to 11 crushed, 0xc and 0xd out of energy on land, 0xe and 0xf in water, 0x28 to 0x2c a
  jump with a direction key (start, rise, turn, fall, land), 0x46 to 0x4a the same straight up,
  0x39 to 0x3b being shot out of an object (`field_10c`).
- STRONGLY SUPPORTED: a jump needs energy, ground below and room above. It starts at -8 px a tick
  (-10 from a moving `obj_405aa0`), 1 px less when straight up, and 2 px less in water.
- STRONGLY SUPPORTED: throwing needs a battery (`field_140`, or `field_144` when 0x4c1408 is set) and an
  enemy found by `fn_408c60` on the side the robot faces; it raises `batteries` by 1.

## Open

- What `field_10c` objects are (tubes or cannons), and what 0x4c1408 selects.
- Test: read `field_060` with a debugger while walking and jumping, against the energy bar.
