#!/bin/sh
# Lay out Visual C++ 5.0 for use under Wine, without its setup program.
#
#   tools/vc5-install.sh "<VC++ 5.0 Professional CD image>" ["<VS97 SP3 image>"]
#
# With the Service Pack 3 image (archive.org item
# Microsoft_Visual_Studio_97_Service_Pack_3_X03-50158_1997, sha1 89c160ab...)
# it also writes .work/toolchains/VC5SP3: the CD's toolchain with SP3's C1,
# C1XX, C2, LINK (5.10.7303), MSPDB50/MSDIS100, headers, libraries and CRT
# source laid over it. That is the game's toolchain (docs/research/executables.md),
# and tools/vc5/cl.sh uses it when it exists.
#
# Accepts the CD's .iso (VCPP-5.00.iso, volume VC50PROCD1, 654 651 392 bytes)
# or WinWorld's 7z archive that wraps it. Writes .work/toolchains/VC5/
# (BIN INCLUDE LIB CRT) and a 32-bit Wine prefix .work/wine-vc5 kept apart
# from the game's. Use it through tools/vc5/cl.sh.
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
ROOT=$(cd "$HERE/.." && pwd)
SRC=${1:?usage: vc5-install.sh <VC++ 5.0 CD image or WinWorld archive>}
TC="$ROOT/.work/toolchains"
MEDIA="$TC/media"
OUT="$TC/VC5"
mkdir -p "$MEDIA"
ISO="$SRC"
if ! 7z l "$SRC" 2>/dev/null | grep -q 'DEVSTUDIO'; then
    # WinWorld wraps the image in a 7z archive with a .iso name
    7z x -y -o"$MEDIA" "$SRC" >/dev/null
    ISO=$(find "$MEDIA" -iname 'VCPP-5.00.iso' | head -1)
    [ -n "$ISO" ] || { echo "no VCPP-5.00.iso inside $SRC"; exit 1; }
fi
rm -rf "$OUT" "$TC/cd"
7z x -y -o"$TC/cd" "$ISO" 'DEVSTUDIO/VC/BIN/*' 'DEVSTUDIO/VC/INCLUDE/*' \
    'DEVSTUDIO/VC/LIB/*' 'DEVSTUDIO/VC/CRT/*' 'DEVSTUDIO/SHAREDIDE/BIN/*' \
    DEVSTUDIO/VC/REDIST/MSVCP50.DLL -r >/dev/null
mkdir -p "$OUT"
cp -r "$TC/cd/DEVSTUDIO/VC/BIN" "$TC/cd/DEVSTUDIO/VC/INCLUDE" \
      "$TC/cd/DEVSTUDIO/VC/LIB" "$TC/cd/DEVSTUDIO/VC/CRT" "$OUT/"
# link.exe needs mspdb50 and msdis100 (SharedIDE), msdis100 needs msvcp50
for f in MSPDB50.DLL MSDIS100.DLL RC.EXE RCDLL.DLL; do
    cp "$TC/cd/DEVSTUDIO/SHAREDIDE/BIN/$f" "$OUT/BIN/"
done
cp "$TC/cd/DEVSTUDIO/VC/REDIST/MSVCP50.DLL" "$OUT/BIN/"
chmod -R u+w "$OUT"
rm -rf "$TC/cd"
export WINEPREFIX="$ROOT/.work/wine-vc5" WINEARCH=win32 WINEDEBUG=-all
[ -f "$WINEPREFIX/system.reg" ] || DISPLAY= wineboot -i >/dev/null 2>&1
if [ -n "${2:-}" ]; then
    SP="$TC/sp3x"
    rm -rf "$SP" "$TC/VC5SP3"
    7z x -y -o"$SP" "$2" 'ENU/VC/*' 'ALL/VC/*' 'ALL/SHARED/BIN/*' -r >/dev/null
    cp -r "$OUT" "$TC/VC5SP3"
    cp -r "$SP/ALL/VC/BIN" "$SP/ALL/VC/CRT" "$SP/ALL/VC/INCLUDE" "$SP/ALL/VC/LIB" "$TC/VC5SP3/"
    cp "$SP"/ENU/VC/BIN/* "$TC/VC5SP3/BIN/"
    cp "$SP/ALL/SHARED/BIN/MSPDB50.DLL" "$SP/ALL/SHARED/BIN/MSDIS100.DLL" "$TC/VC5SP3/BIN/"
    chmod -R u+w "$TC/VC5SP3"
    rm -rf "$SP"
fi
"$ROOT/tools/vc5/cl.sh" 2>&1 | head -1
"$ROOT/tools/vc5/cl.sh" --link 2>&1 | head -1
