# Executables

Status: OPEN (identification done; compiler options, library list and source
file names not yet).

## Battery.exe (the game)

`original/game/Battery.exe`, 359 936 bytes,
sha256 `67772fe8…5912`. Everything below from `tools/pe.py` unless noted.

| | | Level |
|---|---|---|
| Format | PE32, i386, GUI subsystem, OS 4.0 | CONFIRMED |
| Link time | 1998-04-17 10:46:26 UTC (PE header) | CONFIRMED |
| Build stamp | `GRADE (Win32, Build 98-98) Apr  9 1998 13:28:33` (string; `__DATE__`/`__TIME__` of one source file) | CONFIRMED (string) |
| Linker | 5.10, Rich header `Cvtomf510` build 7303: Visual C++ 5.0 with a service pack | STRONGLY SUPPORTED |
| Compiler | Visual C++ 5.0 **with Visual Studio 97 Service Pack 3** (SP3's C1/C2 behind `cl` 11.00.7022). zlib's `inflate` (1064 bytes, 0x42b0f0) is byte-identical when compiled with SP3's compiler and differs with the CD's original one | CONFIRMED (byte match, 2026-11-17) |
| Options | `/O2`, `/Ox` and `/Ogityb1 /Gs` give the same zlib bytes; the exact set is not pinned yet. Game code: `/O2` matches 102 functions (`/O2` and `/Ox` give identical game bytes, `/O1`, `/Ot`, `/Os` do not, so only /O2 vs /Ox is undecidable from the bytes); the event template file (0x407170) was built with `/Od /Oi` (CONFIRMED: 1272-byte match, `src/f407170.c`), so options differed per source file | OPEN |
| Assembler objects | 2 OMF objects through cvtomf: MASM 6.x modules (the blitters?) | CONFIRMED that 2 exist; what they are is open |
| Image | base 0x400000, entry 0x440d50, **no relocations** (always loads at 0x400000) | CONFIRMED |
| Sections | `.text` 0x401000 (0x44c2c), `.rdata` 0x446000, `.data` 0x448000 (0x9473c in memory, 0xa200 on disk: ~0x8a000 of BSS), `.rsrc` 0x4dd000 | CONFIRMED |
| C runtime | statically linked **SP3** `LIBC.LIB`: 143 of its functions occur byte for byte (`tools/vc5/libmatch.py`), against 131 of the CD's original `LIBC.LIB`; the 12 extra (`_output`, `fast_error_exit`, `__setmbcp`, `tolower`, ...) match only SP3's, none only the original's. The CRT sits at the end of `.text`, from about 0x440720 (`vsprintf`) | CONFIRMED |
| Libraries in it | zlib 1.0.4 (`deflate 1.0.4` / `inflate 1.0.4` banners); GALAXY Music System v4.00b by Carlo Vogelsang (XM player, `Non commercial beta license for Epic MegaGames`) | CONFIRMED (strings) |
| Imports | KERNEL32 71, USER32 69, GDI32 32, WINMM 15, WSOCK32 15, ADVAPI32 6, VERSION 3, COMCTL32 1, SHELL32 1; `ddraw.dll`, `DSOUND.DLL`, `RICHED32.DLL` are loaded at run time (strings) | CONFIRMED |

### Layout of `.text`

| Range | What | Level |
|---|---|---|
| 0x401000 .. | the game's own code (not yet split by source file) | |
| 0x42aee0 .. 0x42ba40 | zlib: `inflate.c` (`inflateEnd` 0x42af30, `inflate` 0x42b0f0), `adler32` 0x42b790, `zcalloc`/`zcfree` 0x42ba00 | CONFIRMED (byte matches; adler32 near miss) |
| 0x439db0 .. 0x43b6f0 | zlib inflate internals (infblock, infutil, inftrees) | CONFIRMED (byte matches) |
| 0x43be60 .. 0x440710 | zlib deflate.c and trees.c | CONFIRMED (byte matches) |
| 0x440720 .. 0x445c2c | VC5 SP3 LIBC | CONFIRMED (byte matches) |

The game's zlib is 1.0.4 code (its `inflate_trees_free` list walk, removed
in 1.1) but built differently from the plain 1.0.4 sources: functions from
other files are inlined (`inflate_codes_free` and `inflate_trees_free` inside
`inflate_blocks_reset` 0x439db0), the order differs from the files' order,
and `adler32` masks both halves with 0xffff before combining them. 15 of its
functions match as compiled from zlib-1.0.4.tar.gz (docs/research/open-questions.md 6).

No public release matches better (sweep of zlib.net's fossils 1.0-pre to
1.1.4, VS97 SP3 `/Ox`, 2026-11-17): 1.0.1, 1.0.2, 1.0.4 and 1.0.5 match the
same 15-16 functions; from 1.0.6 on almost nothing matches. Across all
releases 17 functions match: those, `pqdownheap` 0x43f9a0 (only with
1.0.2's `zlib.h` + `deflate.h`: header declarations change VC5's register
choice), and two 1.0-pre-style wrappers, `inflateInit` 0x42b0e0 and
`deflateInit` 0x43b6f0 (LIKELY, 16 and 27 bytes). So the game's zlib is a
locally edited 1.0.x (CONFIRMED that no release is it; which base, LIKELY
1.0.2 to 1.0.4). Matching it means editing a copy, not finding one.

### Engine

Jazz Jackrabbit 2's engine: STRONGLY SUPPORTED.
For: messages that name the other game (`Make sure Jazz Jackrabbit 2 has been
installed correctly…`, `Please solve this problem and restart Jazz Jackrabbit
2.`), JJ2's data formats (`docs/research/formats.md`), the `Orangegames` and Epic
strings, the engine name `GRADE` in the log. The build is dated 9 April 1998,
and its data formats are older than retail JJ2's (`formats.md`), so this is
not the retail JJ2 code (LIKELY: no retail `Jazz2.exe` compared yet).

## The CD's other programs

All four are VC5 (linker 5.10, cvtres 1668) and from one build of Orange
Games' own installer kit (linked 1998-04-16 within 15 s of each other).
Not part of the decompilation.

| File | What | Notes |
|---|---|---|
| `cd/setup/Setup.exe` | installer wizard | 12 MB overlay at file offset 0x18a00, magic `DiDi`, then `0xDEADBABE`; holds the game files and a DirectX 5 redistributable (`Redist\DirectX\…` names). Compressed, format not decoded: `original/game` came from running it under Wine (`original/README.md`) |
| `cd/AutoRun.exe` | CD autorun menu | 2237-byte overlay, magic `DEADBABE`, `-AR-` |
| `game/UnInst.exe` | uninstaller | reads `UnInst.j2` (magic `DDUnInst`), the install log the installer writes |

## Toolchain install notes (2026-11-17)

- The VC5 CD keeps the compiler uncompressed (no setup needed) and carries the CRT source
  (`VC\CRT`). SP3's `VC\BIN` holds only `CVTRES.EXE`; its C1/C2/LINK sit elsewhere on the
  disc (`tools/vc5-install.sh` encodes this).
- The Rich header has no compiler entries (VC5's `cl` did not stamp them), so the compiler
  had to be pinned by byte match.
- `WinMainCRTStartup` 0x440d50 (416 bytes) is byte-identical to the CD's pre-SP3 CRT
  (masked compare), so it cannot tell the CRT versions apart; `_output` and the other 11
  SP3-only functions can. CONFIRMED

## Traps

- `UnInst.j2` is written by the installer for this install (it holds the
  install path), so its checksum is only valid for an install to
  `C:\Games\Battery`.
