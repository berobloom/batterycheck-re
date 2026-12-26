#!/bin/sh
# Check (and where it needs no root, set up) everything this project needs.
#
#   tools/setup.sh     check tools; create .work/venv with the Python packages
#
# It never runs sudo. For missing system packages it prints the install command
# (Debian/Ubuntu/Pop!_OS names). Run it again until it says "ready".
set -u
ROOT=$(cd "$(dirname "$0")/.." && pwd)
missing_pkgs=""
problems=0
ok()   { printf '  ok       %s\n' "$1"; }
miss() { printf '  MISSING  %s  (apt: %s)\n' "$1" "$2"; missing_pkgs="$missing_pkgs $2"; problems=1; }
note() { printf '  note     %s\n' "$1"; }
have() { command -v "$1" >/dev/null 2>&1; }

echo "== system tools"
for spec in \
    "python3:python3" "git:git" "7z:p7zip-full" "objdump:binutils" \
    "wine:wine" "Xvfb:xvfb" "xdotool:xdotool" "import:imagemagick"; do
    cmd=${spec%%:*}; pkg=${spec#*:}
    if have "$cmd"; then ok "$cmd"; else miss "$cmd" "$pkg"; fi
done
if have wine && [ ! -e /usr/lib/wine/i386-windows ] && [ ! -e /usr/lib/i386-linux-gnu/wine ]; then
    note "Wine has no 32-bit part? Battery.exe is Win32: install wine32 (dpkg --add-architecture i386)"
fi
have ffmpeg && ok "ffmpeg (optional: GIFs, sound)" || note "ffmpeg missing (optional)"

echo "== python tools (.work/venv)"
if have python3 && python3 -c 'import venv, ensurepip' 2>/dev/null; then
    [ -x "$ROOT/.work/venv/bin/python" ] || { python3 -m venv "$ROOT/.work/venv" && echo "  created .work/venv"; }
    if "$ROOT/.work/venv/bin/python" -c 'import capstone, pefile, PIL' 2>/dev/null; then
        ok "capstone, pefile, pillow"
    else
        "$ROOT/.work/venv/bin/pip" install -q capstone pefile pillow \
            && ok "capstone, pefile, pillow (installed)" \
            || { note "pip install failed (network?)"; problems=1; }
    fi
else
    miss "python3 venv" "python3-venv"
fi

echo "== the game"
if [ -f "$ROOT/original/game/Battery.exe" ]; then
    (cd "$ROOT/original" && sha256sum -c --quiet SHA256SUMS) && ok "original/ matches SHA256SUMS" \
        || { note "original/ differs from SHA256SUMS"; problems=1; }
else
    note "original/game is empty: see original/README.md"; problems=1
fi
[ -f "$ROOT/.work/wine/drive_c/Games/Battery/Battery.exe" ] && ok "installed in .work/wine" \
    || note "not installed for Wine yet: tools/install-game.sh"

echo "== optional"
G=${GHIDRA_INSTALL_DIR:-$HOME/Downloads/ghidra_12.1.4_PUBLIC}
if [ -x "$G/support/analyzeHeadless" ]; then ok "Ghidra ($G)"
else note "Ghidra not found (set GHIDRA_INSTALL_DIR for tools/ghidra/)"; fi
VC5=${MSVC5_DIR:-$ROOT/.work/toolchains/VC5SP3}
[ -f "$VC5/BIN/CL.EXE" ] || note "VS97 SP3 not laid over VC5 (the game's toolchain): tools/vc5-install.sh <CD> <SP3>"
if [ -f "$VC5/BIN/CL.EXE" ]; then ok "Visual C++ 5.0 ($VC5)"
else note "Visual C++ 5.0 not set up: tools/vc5-install.sh <CD image> (needed to match functions)"; fi

echo
if [ -n "$missing_pkgs" ]; then
    pkgs=$(echo $missing_pkgs | tr ' ' '\n' | sort -u | tr '\n' ' ')
    echo "Install the missing system packages, then run tools/setup.sh again:"
    echo "  sudo apt install $pkgs"
fi
if [ $problems = 0 ]; then echo "ready"; exit 0; fi
exit 1
