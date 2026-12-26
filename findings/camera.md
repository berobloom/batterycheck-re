# Camera

Status: OPEN (`fn_401000` matches byte for byte; not measured in the running game)

## Summary

`fn_401000(player)` moves the view of one player once per call. `view_x`
(player +0x188) and `view_y` (+0x18c) are 16.16 pixels of the top left corner.
Three modes: the level is won, an authored move (+0x1c4), or normal play.

## Findings

- CONFIRMED (byte match of 0x401000): when the level is won the view goes a quarter of the way to the
  player each tick for 64 ticks, then stays centred on the player.
- CONFIRMED (byte match): +0x1c4 runs an authored move of 32 ticks. At -100 or
  below it computes a step of 1/32 of the way to the player and counts up from
  -31; at 1 it takes the target from +0x1c8/+0x1cc, replaces them with the step,
  and moves until 33.
- CONFIRMED (byte match): in play the view looks ahead. +0x198 goes towards
  `xspeed * 8` in steps of 1, 2 or 4 pixels a tick; it is added to the centred x.
  Under two steps the goal counts as 0.
- CONFIRMED (byte match): +0x17c shakes the view. A positive value counts down;
  the shake in x is random up to 2 pixels, in y that times +0x17c.
- CONFIRMED (byte match): the view is kept inside the level (`fx_w`, `fx_h`
  less the view) and, when +0x1a8 is set, right of +0x1ac, which follows the limit +0x1a8 by one
  pixel a tick.
- CONFIRMED (byte match): unless +0x1a0 counts down, the new view is the mean of
  the computed one and the last (+0x190, +0x194): the camera's smoothing.
- CONFIRMED (byte match of 0x401000): the vertical look-ahead is switched off. +0x19c is
  stepped towards `yspeed * 4` like its horizontal twin, then set to 0 right before the sum
  that would add it.
