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
in level 459` (`captures/MANIFEST.md`, first boot).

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
- CONFIRMED (same experiment): events are one dword per tile of layer 3, row by row.
- CONFIRMED (same experiment): a section is four tile words, side by side. A layer's map
  has one section number (word) per four tiles, rows rounded up to whole sections; layers
  without a map take no room.
- STRONGLY SUPPORTED (code 0x4106a0): animated tiles start at 0x3e6d in the header block, 0x89
  bytes each. The loader unrolls each into a list of frames; with a random wait it makes
  four rounds, each with its own random length. That list is then played.
- CONFIRMED (byte match of 0x410200): errors from unpacking are -9 (read), -6 (bad data) and
  -8 (other). From 0x4106a0: -3 wrong magic, -4 version, -5 length, -6 checksum.

## Next

- What `Data.j2d` holds (menu pictures, sounds, texts?).
