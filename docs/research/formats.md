# File formats

Status: OPEN (inventory only: magics and the first header fields).

All of the game's data files use the Jazz Jackrabbit 2 container formats:
a 4-byte magic, a 4-byte signature, then (for levels and tilesets) a
32-byte name and a version word, followed by zlib streams (`78 da`).
Retail JJ2 files start with a 180-byte copyright text before the magic;
**these do not**, so they are an earlier revision of the formats
(STRONGLY SUPPORTED: offset 0 is the magic in every file). Community
documentation of the JJ2 formats is a guide here, not proof.

| File | Size | Magic | Signature | Name (offset 8) | Version | Level |
|---|---|---|---|---|---|---|
| `Binnen.j2l` | 26 046 | `LEVL` | `00 BA BE 00` | `Battery Check` | 0x0202 @ 0x28 | CONFIRMED (hexdump) |
| `Rain.j2l` | 16 865 | `LEVL` | | `rain` | | CONFIRMED (magic) |
| `Boss.j2l` | 1 483 | `LEVL` | | `Baas Level` | | CONFIRMED (magic) |
| `Binnen.j2t` | 130 811 | `TILE` | `DE AD BE AF` | `binnen` | 0x0200 @ 0x28 | CONFIRMED (hexdump) |
| `Raintile.j2t` | 105 723 | `TILE` | | `raintile` | | CONFIRMED (magic) |
| `Boss.j2t` | 88 944 | `TILE` | | `boss` | | CONFIRMED (magic) |
| `Anims.j2a` | 2 235 969 | `ALIB` | `00 BA BE 00` | (none: a set count and an offset table follow) | | CONFIRMED (hexdump) |
| `Data.j2d` | 368 146 | `PLIB` | `DE AD BA BE` | (none: a file directory, zlib from 0x1c) | | CONFIRMED (hexdump) |
| `Binnen.xm`, `Rain.xm`, `Boss.xm` | | FastTracker 2 XM | | | | LIKELY (extension, the GALAXY XM player) |
| `UnInst.j2` | 3 006 | `DDUnInst` | | | | installer log, see `executables.md` |

The three levels: `Binnen` ("inside", level 1), `Rain` (level 2), `Boss`
(level 3, "Baas Level"); the readme names three levels with the boss last.
The log of a new game shows `LoadLevelMusic "binnen.xm"` and `Total objects
in level 459` (`data/captures/MANIFEST.md`, first boot).

## Level files (.j2l)

Loader: 0x4106a0 (near miss, 6 rows). Reader and check: `tools/j2l.py FILE`.

- CONFIRMED (experiment: `tools/j2l.py` on all three levels; lengths, checksum and sizes
  all agree and no byte is left over): the file is a header of 0x52 bytes and four zlib streams.

| Offset | Size | What |
|---|---|---|
| 0x00 | 8 | magic |
| 0x08 | 32 | level name, also put in the window's title |
| 0x28 | 2 | version, must be 0x202 |
| 0x2a | 4 | length of the file |
| 0x2e | 4 | CRC-32 of everything after the header |
| 0x32 | 4 x 8 | packed and unpacked length of: header block, events, sections, layer maps |

- CONFIRMED (same experiment): the header block is unpacked to 0x49f440, 33517 bytes. The
  offsets that were checked: animated tile count 0x0b (word), tileset name 0x33, first
  animated tile 0x226b (word), layer settings 0x20d3: flags (8 dwords), at +0x28 a byte
  per layer that says whether it has a map, at +0x50 the widths and at +0x70 the heights
  in tiles.
- CONFIRMED (the three files; the names' use in 0x4106a0, 0x40f570 and the log): more texts in the header
  block: level name 0x13, next level 0x73, music file 0xb3. They chain `binnen` to `rain` to
  `boss`; the boss level has no next level.
- CONFIRMED (the three files): the header block ends exactly after 128 animated tiles of 0x89 bytes
  from 0x3e6d. At 0x0b their number, at 0x07 of each the speed (10 in the ones looked at), at 0x08 the number of tiles.
- CONFIRMED (same experiment): events are one dword per tile of layer 3, row by row.
- CONFIRMED (same experiment): a section is four tile words, side by side. A layer's map
  has one section number (word) per four tiles, rows rounded up to whole sections; layers
  without a map take no room.
- STRONGLY SUPPORTED (code 0x4106a0): animated tiles start at 0x3e6d in the header block, 0x89
  bytes each. The loader unrolls each into a list of frames; with a random wait it makes
  four rounds, each with its own random length. That list is then played.
- CONFIRMED (byte match of 0x410200): errors from unpacking are -9 (read), -6 (bad data) and
  -8 (other). From 0x4106a0: -3 wrong magic, -4 version, -5 length, -6 checksum.

## Tilesets (.j2t)

Loader: 0x4104c0 (byte match). Reader and check: `tools/j2t.py FILE`.

- CONFIRMED (experiment: `tools/j2t.py` on all three tilesets; lengths and checksum agree and
  no byte is left over): the header has the level file's form, 0x52 bytes, with version
  0x200 (the loader does not look at the version). The four zlib streams are: info, pictures, runs, masks.
- CONFIRMED (same experiment and code): the info block is 0x6c04 bytes and goes to 0x4a87e0:
  the palette (0x400 bytes), the number of tiles at 0x400, a solid flag per tile at 0x404,
  and three tables of 0x800 offsets: pictures at 0x0c04, runs at 0x2c04, masks at 0x4c04.
- CONFIRMED (same experiment): a picture is 32 by 32 bytes, colour 0 is not drawn.
- CONFIRMED (same experiment, all 2580 tiles): an entry of the runs block is 128 bytes of
  bits (32 rows, lowest bit on the left, set where the tile is drawn) and then per row a
  count and that many pairs of skip and length. The runs always say the same as the bits.
- CONFIRMED (same experiment): masks are 128 bytes of bits in the same order. The second
  half of the mask table holds the mirrored masks; for pictures and runs that half is empty in the files.
- CONFIRMED (same experiment): the solid flag means that the tile has no colour 0, with
  exceptions. 20 full tiles do not have the flag. In `Boss.j2t` tiles 3, 4, 5, 13, 14 and
  15 have it although 32 of their pixels are colour 0.
- Open: in `Boss.j2t` the bits of 17 tiles differ from the picture.

## Animation library (Anims.j2a)

Loaders: 0x40ff60 (header) and 0x40fc80 (one set), both byte matches. Reader and check:
`tools/j2a.py FILE [-v]`.

- CONFIRMED (experiment: `tools/j2a.py`; lengths and checksum agree, no byte is left over,
  all frames decode): the header is 0x1c bytes: magic (8), header size 0x88, version word
  0x200, the bytes 8 and 24, file length, CRC-32 of everything from 0x1c, number of sets (27).
  Then follows one file offset per set. The loader refuses any other values.
- CONFIRMED (same experiment): a set is 0x2c bytes and four zlib streams. The 0x2c bytes:
  `ANIM`, animations (byte), samples (byte), frames (word), number of the first sample,
  and the packed and unpacked length of each stream. In all: 158 animations, 1520 frames, 67 samples.
- CONFIRMED (same experiment): stream 1 has 8 bytes per animation, stream 2 has 24 per frame: width and
  height (words) at 0, offset of the picture at 0x10 and of the mask at 0x14, both in
  stream 3. Stream 4 holds the samples, each starting with its own length.
- CONFIRMED (the same file): the 8 bytes of an animation are the number of frames (word), a word that is
  10 in 95 of the 158 (LIKELY its speed) and a dword that is 0 and gets the pointer to the frame list.
- CONFIRMED (code 0x40e800): words 0x08 and 0x0a of a frame are where the picture is drawn relative to the
  object, x and y. Words 0x0c and 0x0e are 0 in all 1520 frames.
- LIKELY: words 0x04 and 0x06 are a second point, set in 829 frames; the code uses
  the difference of 0x0a and 0x06 as a height. Gap: what the x part is for.
- CONFIRMED (same experiment, all 67 samples): a sample is a `RIFF` file of form `ASFF` with one chunk
  `SAMP`. Counted from `RIFF`: flags 0x30, length in bytes 0x34, loop start 0x38, loop
  end 0x3c, rate in Hz 0x40 (22050, one is 11025), data from 0x4c, one byte per sample point.
  Flag 0x80000 is set in exactly the 12 samples that have a loop; in 10 of them the loop is the whole sample.
- STRONGLY SUPPORTED (first bytes of four samples run smoothly through 0xff to 0x00): the data is signed 8-bit.
- CONFIRMED (same experiment, all 1520 frames): a picture is width and height again, then
  codes: below 0x80 skip that many pixels, 0x80 ends the row, above 0x80 copy (code & 0x7f) bytes.
- CONFIRMED (same experiment, all 1520 frames; used so by 0x407cc0): a mask has one bit per
  pixel, set where the picture is drawn, lowest bit first. Rows follow each other without
  padding, so pixel (x, y) is bit y * width + x.

## Library (Data.j2d)

Loaders: 0x40faf0 (directory), 0x40fa00 (one entry by name). Reader and check:
`tools/j2d.py FILE`.

- CONFIRMED (experiment: `tools/j2d.py`; all lengths and checksums agree, no byte is left
  over): the header is 0x1c bytes: magic (8), version 0x100, file length, CRC-32 of the
  rest, packed and unpacked length of the directory. The directory is a zlib stream of
  0x34-byte entries: name at 0, offset from the end of the directory at 0x24, CRC-32 of the
  unpacked data at 0x28, packed length at 0x2c, unpacked length at 0x30. Each entry's data is a zlib stream.
- CONFIRMED (same experiment): it holds eight entries: the pictures `Picture.credits`, `.level1b`,
  `.level2b`, `.level3b`, `.texten` and `.basisscherm`, and `Std.Palette` and `Menu.Palette`.
- CONFIRMED (same experiment): a picture is width, height and bits per pixel (dwords: 640,
  480, 8), a palette of 0x400 bytes and the pixels. A palette entry is 0x400 bytes.

## Next

- The point at 0x04 and 0x06 of a frame, and the rest of the level's
  header block.
