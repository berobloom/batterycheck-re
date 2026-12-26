# The compiler

What `Battery.exe` was built with, how we know, and how to set it up. What makes this compiler choose one instruction over another is in
[MATCHING.md](MATCHING.md), section 5, and in [GOTCHAS.md](GOTCHAS.md), "VC5 matching levers that worked".

## What the game was built with

- **Compiler: Visual C++ 5.0 with Visual Studio 97 Service Pack 3** (`cl`
  11.00.7022 with SP3's C1/C2). CONFIRMED: zlib's `inflate` is byte-identical
  only with SP3's compiler, and 12 LIBC functions occur only in SP3's
  `LIBC.LIB` (`docs/research/executables.md`).
- **Options: `/O2`** for the game's code so far (`/Ox` gives the same bytes);
  one source file, the event templates at 0x407170, was built with **`/Od
  /Oi`**. Options were set per file. A file pins its own with a line
  `/* cflags: ... */`, which `src/check.sh` reads.
- **Install:** `tools/vc5-install.sh <CD image> <SP3>` lays the CD out in
  `.work/toolchains/VC5`, SP3 over a copy in `.work/toolchains/VC5SP3`, and
  makes the Wine prefix `.work/wine-vc5`.
- **Driver:** `tools/vc5/cl.sh` runs `cl` headless under Wine (`--link`,
  `--lib`, `--dumpbin` for the other tools). `MSVC5_DIR` selects another
  toolchain (the CD's original, for comparisons).

## Setting it up

You need two disc images. They are not included and we can't tell you where to get them:

1. Microsoft Visual C++ 5.0 Professional (volume `VC50PROCD1`);
2. Visual Studio 97 Service Pack 3.

```sh
tools/vc5-install.sh <VC5 CD image> <SP3 image>
tools/setup.sh
```

The script needs `7z` and Wine. It writes only to `.work/`. The install notes, and which files come from where, are in
[research/executables.md](research/executables.md), "Toolchain install notes".
