#!/bin/sh
# Compile each src/*.c with the game's compiler and compare every function
# with Battery.exe at the address in the comment above it.
#
#   src/check.sh            MATCH / DIFFER per function, then the count
#   CFLAGS="/Ox" src/check.sh    other options (default /O2: same bytes as /Ox so far);
#                                a file's own "/* cflags: ... */" line wins
#
# Objects go to .work/src/<NAME>.OBJ. Exit status 1 when the source does
# not compile; DIFFER lines are not failures (near misses are expected).
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
OUT="$ROOT/.work/src"
mkdir -p "$OUT"
cd "$OUT"
: > check.txt
# each src/*.c is one translation unit, as the game's own files were: VC5's
# code for a function can depend on what came before it in the same file
for SRC in "$ROOT"/src/*.c; do
    base=$(basename "$SRC" .c)
    OBJ=$(echo "$base" | tr a-z A-Z).OBJ
    cp "$SRC" "$base.c"
    cp "$ROOT"/src/*.h . 2>/dev/null || true
    # a file can pin its own options: a line "/* cflags: /Od /Oi */"
    FLAGS=$(sed -n 's|^/\* cflags: \(.*\) \*/$|\1|p' "$SRC" | head -1)
    "$ROOT/tools/vc5/cl.sh" /nologo /c /W3 ${FLAGS:-${CFLAGS:-/O2}} /Fo$OBJ "$base.c" > "$base.log" 2>&1 || true
    if [ ! -f "$OBJ" ] || [ "$OBJ" -ot "$base.c" ] || grep -q ' error ' "$base.log"; then
        cat "$base.log"
        exit 1
    fi
    grep -i warning "$base.log" || true
    # "/* 0xADDR: ..." followed (after more comment lines) by "type name(" -> name addr
    awk '
        /^\/\* 0x[0-9a-f]+[: ]/ { addr = $2; sub(":", "", addr); next }
        addr != "" && /^[A-Za-z_].*[A-Za-z_][A-Za-z0-9_]*\(/ {
            line = $0; sub(/\(.*/, "", line); n = split(line, w, /[ *]+/)
            print w[n], addr; addr = ""
        }
    ' "$SRC" | while read -r name addr; do
        "$ROOT/.work/venv/bin/python" "$ROOT/tools/vc5/objmatch.py" "$OBJ" "$name" "$addr" | grep -v '^#'
    done >> check.txt
done
cat check.txt
echo "# $(grep -c "^MATCH" check.txt) of $(wc -l < check.txt) functions match, $(grep -c "REFS WRONG" check.txt) with wrong references"
