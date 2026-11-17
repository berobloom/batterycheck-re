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

## Next

- Field layout of the J2L header after the version word (sizes of the zlib
  streams at 0x2c..0x50 look like JJ2's compressed/uncompressed pairs):
  find the loader by the `LoadLevel(%s): Incorrect version` string.
- What `Data.j2d` holds (menu pictures, sounds, texts?).
