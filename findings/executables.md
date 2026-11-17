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
| Compiler | Visual C++ 5.0 (`cl` 11.00). VC5's compiler writes no Rich entries, which fits a header with only imports, cvtres and cvtomf | LIKELY: the C objects leave no trace; pin it by compiling CRT/zlib source and comparing |
| Assembler objects | 2 OMF objects through cvtomf: MASM 6.x modules (the blitters?) | CONFIRMED that 2 exist; what they are is open |
| Image | base 0x400000, entry 0x440d50, **no relocations** (always loads at 0x400000) | CONFIRMED |
| Sections | `.text` 0x401000 (0x44c2c), `.rdata` 0x446000, `.data` 0x448000 (0x9473c in memory, 0xa200 on disk: ~0x8a000 of BSS), `.rsrc` 0x4dd000 | CONFIRMED |
| C runtime | statically linked VC5 `LIBC.LIB`: `WinMainCRTStartup` at 0x440d50 is byte-identical to `wincrt0.obj` of the VC5 Professional CD's `LIBC.LIB` (416 bytes, 35 relocation slots masked; 2026-11-17) | CONFIRMED |
| Libraries in it | zlib 1.0.4 (`deflate 1.0.4` / `inflate 1.0.4` banners); GALAXY Music System v4.00b by Carlo Vogelsang (XM player, `Non commercial beta license for Epic MegaGames`) | CONFIRMED (strings) |
| Imports | KERNEL32 71, USER32 69, GDI32 32, WINMM 15, WSOCK32 15, ADVAPI32 6, VERSION 3, COMCTL32 1, SHELL32 1; `ddraw.dll`, `DSOUND.DLL`, `RICHED32.DLL` are loaded at run time (strings) | CONFIRMED |

### Engine

Jazz Jackrabbit 2's engine: STRONGLY SUPPORTED.
For: messages that name the other game (`Make sure Jazz Jackrabbit 2 has been
installed correctly…`, `Please solve this problem and restart Jazz Jackrabbit
2.`), JJ2's data formats (`findings/formats.md`), the `Orangegames` and Epic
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

## Traps

- `UnInst.j2` is written by the installer for this install (it holds the
  install path), so its checksum is only valid for an install to
  `C:\Games\Battery`.
