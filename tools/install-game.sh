#!/bin/sh
# Make the 32-bit Wine prefix .work/wine and put a writable copy of the game
# in its C:\Games\Battery (the installer's default path).
#
#   tools/install-game.sh            (re)copy original/game; keeps an existing prefix
#   tools/install-game.sh --fresh    delete .work/wine first (forgets settings and saves)
#
# original/game is what the CD's setup/Setup.exe installed (original/README.md).
# The game writes battery.log, its settings and save games next to itself and
# into the Wine registry, so tools/winrun.py runs this copy, never original/.
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
ROOT=$(cd "$HERE/.." && pwd)
PREFIX="$ROOT/.work/wine"
GAME="$PREFIX/drive_c/Games/Battery"
[ "${1:-}" = "--fresh" ] && rm -rf "$PREFIX"
export WINEPREFIX="$PREFIX" WINEARCH=win32 WINEDEBUG=-all
if [ ! -f "$PREFIX/system.reg" ]; then
    echo "creating Wine prefix $PREFIX (win32)"
    # no display needed: wineboot has no window when it succeeds
    DISPLAY= wineboot -i >/dev/null 2>&1
fi
mkdir -p "$GAME"
for f in "$ROOT"/original/game/*; do
    install -m 644 "$f" "$GAME/"
done
echo "installed to $GAME ($(ls "$GAME" | wc -l) files)"
