# Tile cache

Status: OPEN (code only; the cache has not been seen running)

## Summary

With hardware acceleration the layers are not drawn tile by tile. The game keeps
sections of four tiles (128 by 32 pixels) in surfaces in video memory and
blits those. State: 0x4527e8; entries: 0x452800, one per section of the level's
word list. Drawn by 0x415230.

## Findings

- CONFIRMED (code 0x4091c0, 0x415a30, both byte matches; initial value 512 at 0x44ae98):
  the cache holds at most 512 sections. `-MAXCACHE128`, `-MAXCACHE32`, `-MAXCACHE8`
  and `-MAXCACHE2` on the command line lower that. Surfaces are 128 pixels wide and
  `screen_height / 32` sections high; they are made until the limit is reached or one
  cannot be made. The log then says `CACHE: Created section cache with %u entries`.
- CONFIRMED (same code): a separate 256 by 32 surface holds 8 single tiles, replaced in
  turn (0x415f80). `tile_draw_quarter` (0x415cb0) uses it.
- CONFIRMED (byte match of 0x415710): a section without a slot takes a free one. When
  there is none, every section not used for 4000 ms gives its slot back; if that frees
  nothing the limit drops by 750 ms at a time until something is freed.
- CONFIRMED (byte match of 0x415840): filling a section copies only the tiles that
  changed. A tile word at or above the first animated tile is replaced by that
  animation's current tile, and the section is then marked for a new look at a later tick.
  Bit 0x400 of a tile word mirrors the tile.
- CONFIRMED (byte match of 0x415840, instructions 0x4158c9 to 0x4158d0): the function is
  passed a mask of tiles to look at but ignores it. It tests `mask & !bit`, which is always
  0; `~bit` or `!(mask & bit)` was probably meant (SPECULATIVE). It costs time only.
- STRONGLY SUPPORTED (0x415840 matches; 0x415230 is a near miss): a section whose four tiles
  all have their flag in 0x4a8be4 set is blitted in mode 1, any other in mode 2. LIKELY:
  opaque and with a transparent colour, since the flag marks tiles without colour 0
  (`formats.md`). Gap: the blitter's modes are not written up.
- STRONGLY SUPPORTED (code 0x415230): empty sections are skipped by the layer's masks, and
  the objects of a layer are drawn after its tiles, for layers 7 down to 0.
- STRONGLY SUPPORTED (code, not run): this path needs the setting `Hardware Acceleration`, a display
  mode with `flag_1d` 1, and 0x45274c, which is set from the result of 0x4267f0(5).
  LIKELY: those are DirectDraw's blitter capabilities. Gap: the bits were not looked up.
- CONFIRMED (instructions 0x41552d to 0x415547): a section that sticks out below the view is
  tested against the view's height (0x470f70) but cut to the screen's height (0x4db258).
  LIKELY: with a view lower than the screen, sections are drawn past its lower edge.
  Gap: not seen in the running game.

## Traps

- Whether the harness ever takes this path is not known. The log of the last run has no
  `CACHE:` line, so a replay there does not test these functions.
