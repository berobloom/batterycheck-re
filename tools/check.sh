#!/bin/sh
# Compile src/ with the original compiler and compare it with the game. Fails when a function that
# docs/progress/PROGRESS.md lists as byte-identical no longer matches, and names it.
#
#   tools/check.sh
#
# It takes a few seconds. Needs what tools/setup.sh checks. One run at a time per folder: it uses .work/src.
# src/check.sh prints the result per function.
set -u
cd "$(dirname "$0")/.."
mkdir -p .work
log=$(mktemp .work/check.XXXXXX)
src/check.sh > "$log" 2>&1 || { tail -n 20 "$log"; echo "FAILED  src/check.sh did not finish ($log)"; exit 1; }
python3 -I - "$log" <<'P'
import re, sys
log = open(sys.argv[1], errors='replace').read()
# "REFS WRONG": the bytes match, but an address the function uses is not the game's
wrong = [l for l in log.splitlines() if 'REFS WRONG' in l]
now = {int(a, 16) for a in re.findall(r'^MATCH +(0x[0-9a-f]+)(?!.*REFS WRONG)', log, re.M)}
page = open('docs/progress/PROGRESS.md').read()
rows = re.findall(r'^\| (0x[0-9A-F]+) \| `(.*?)` \| .*? \| .*? \| (.*?) \|$', page, re.M)
listed = {int(a, 16): (n, s == 'byte-identical') for a, n, s in rows}
if not listed:
    sys.exit('FAILED  no functions found in docs/progress/PROGRESS.md')
lost = [a for a, (_, ok) in listed.items() if ok and a not in now]
new = [a for a, (_, ok) in listed.items() if not ok and a in now]
for a in lost:
    print('LOST    0x%06x %s' % (a, listed[a][0]))
for l in wrong:
    print(l)
for a in new:
    print('NEW     0x%06x %s' % (a, listed[a][0]))
done = len([a for a in listed if a in now])
print('%s Battery.exe: %d of %d functions match (%.1f%%)'
      % ('FAILED ' if lost or wrong else 'ok     ', done, len(listed), 100 * done / len(listed)))
if new:
    print('Run .work/venv/bin/python tools/progress.py to record the new ones.')
sys.exit(1 if lost or wrong else 0)
P
