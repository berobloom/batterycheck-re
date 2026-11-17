#!/bin/sh
# Compile src/battery.c with the game's compiler and compare every function
# with Battery.exe at the address in the comment above it.
#
#   src/check.sh            MATCH / DIFFER per function, then the count
#   CFLAGS="/Ox" src/check.sh    other options (default /O2: same bytes as /Ox so far)
#
# The object goes to .work/src/BATTERY.OBJ. Exit status 1 when the source does
# not compile; DIFFER lines are not failures (near misses are expected).
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
OUT="$ROOT/.work/src"
mkdir -p "$OUT"
cp "$ROOT/src/battery.c" "$OUT/battery.c"
cd "$OUT"
"$ROOT/tools/vc5/cl.sh" /nologo /c /W3 ${CFLAGS:-/O2} /FoBATTERY.OBJ battery.c > build.log 2>&1 || true
if [ ! -f BATTERY.OBJ ] || [ BATTERY.OBJ -ot battery.c ] || grep -q ' error ' build.log; then
    cat build.log
    exit 1
fi
grep -i warning build.log || true
# "/* 0xADDR: ..." followed (after more comment lines) by "type name(" -> name addr
awk '
    /^\/\* 0x[0-9a-f]+[: ]/ { addr = $2; sub(":", "", addr); next }
    addr != "" && /^[A-Za-z_].*[A-Za-z_][A-Za-z0-9_]*\(/ {
        line = $0; sub(/\(.*/, "", line); n = split(line, w, /[ *]+/)
        print w[n], addr; addr = ""
    }
' "$ROOT/src/battery.c" | while read -r name addr; do
    "$ROOT/.work/venv/bin/python" "$ROOT/tools/vc5/objmatch.py" BATTERY.OBJ "$name" "$addr" | grep -v '^#'
done > check.txt
cat check.txt
echo "# $(grep -c "^MATCH" check.txt) of $(wc -l < check.txt) functions match, $(grep -c "REFS WRONG" check.txt) with wrong references"
