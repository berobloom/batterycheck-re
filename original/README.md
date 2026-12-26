# original/

The untouched game files. Never edit them (they are read-only); the harness
works on a copy in `.work/wine`. Not committed (`.gitignore`);
`SHA256SUMS` is.

- `cd/`: the CD (`BATTERYCHECK.iso`, 12 707 840 bytes, sha256
  `a180da38…bf4a3`, volume dated 1998-04-17): `AutoRun.exe`,
  `AutoRun.inf`, `readme.txt` (Dutch manual), `setup/Setup.exe`.
- `game/`: what `setup/Setup.exe` installs into `C:\Games\Battery`.

The installer's payload is compressed in its own format (`DiDi` overlay,
`docs/research/executables.md`), so `game/` was made by running the installer:

```sh
7z x -o<scratch>/iso BATTERYCHECK.iso
cp -r <scratch>/iso/{AutoRun.exe,AutoRun.inf,readme.txt,setup} original/cd/
WINEPREFIX=<scratch>/pfx WINEARCH=win32 wineboot -i
WINEPREFIX=<scratch>/pfx wine <scratch>/iso/setup/Setup.exe
#   Yes, Next (C:\Games\Battery\), Next (start menu only), Finish, OK
cp <scratch>/pfx/drive_c/Games/Battery/* original/game/
(cd original && find cd game -type f | sort | xargs sha256sum > SHA256SUMS)
```

Check before trusting a result: `(cd original && sha256sum -c SHA256SUMS)`.
`game/UnInst.j2` is the installer's log of this install (it holds the path).
