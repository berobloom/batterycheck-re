#!/usr/bin/env python3
"""Rank every near miss of src/check.sh and refresh src/nearmiss.txt.

    tools/vc5/nearmiss.py [--no-build]

Runs src/check.sh (unless --no-build: the last run's .work/src/check.txt),
counts each DIFFER function's differing instruction rows with
`objmatch.py --diff`, and rewrites the numbers of src/nearmiss.txt, smallest
first. The status column is kept by hand and survives the rewrite: a new near
miss gets an empty one, a near miss that now matches gets MATCH (keep the line
as a record until the next tidy-up).
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
OUT = ROOT / "src" / "nearmiss.txt"
PY = ROOT / ".work" / "venv" / "bin" / "python"

HEADER = """\
# Near misses, smallest first: the work list for near-miss sessions.
#
# Columns: differing instruction rows (`tools/vc5/objmatch.py --diff`, relocated
# fields masked on both sides), game address, function, status.
# Regenerate the numbers with `tools/vc5/nearmiss.py`; the status column is kept
# by hand and survives it.
# Status: (empty) = open; MATCH = now byte-identical (findings, names and STATUS
# in the same commit); SKIP: <causes, what was tried> = budget spent, take the
# next; LAYOUT: <why> = not fixable in C.
# Take the FIRST line with an empty status. Write the status in the same commit
# as the code. The function's own `differs:` note in src/ has the details.
"""


def statuses():
    out = {}
    if OUT.exists():
        for line in OUT.read_text().splitlines():
            if line.startswith("#") or not line.strip():
                continue
            m = re.match(r"\S+\s+(0x[0-9a-f]+)\s+(\S+)\s*(.*)$", line)
            if m:
                out[int(m[1], 16)] = (m[2], m[3].strip())
    return out


def main(argv):
    if "--no-build" not in argv:
        r = subprocess.run(["src/check.sh"], cwd=ROOT, capture_output=True, text=True)
        if r.returncode:
            sys.exit("src/check.sh failed:\n" + r.stdout[-2000:])
    rows, matched = [], set()
    for line in (ROOT / ".work" / "src" / "check.txt").read_text().splitlines():
        m = re.match(r"(MATCH|DIFFER)\s+(0x[0-9a-f]+)\s+(\S+)", line)
        if not m:
            continue
        addr, sym = int(m[2], 16), m[3]
        name = sym.lstrip("_@").split("@")[0]
        if m[1] == "MATCH":
            matched.add(addr)
            continue
        obj = ROOT / ".work" / "src" / "BATTERY.OBJ"
        for o in sorted((ROOT / ".work" / "src").glob("*.OBJ")):
            if sym.encode() in o.read_bytes():
                obj = o
                break
        d = subprocess.run([str(PY), "tools/vc5/objmatch.py", "--diff", str(obj), sym, m[2]],
                           cwd=ROOT, capture_output=True, text=True).stdout.strip().splitlines()
        n = re.match(r"# (\d+) differing rows", d[-1]) if d else None
        rows.append((int(n[1]) if n else -1, addr, name))
    old = statuses()
    for addr, (name, st) in old.items():
        if addr in matched and not any(a == addr for _, a, _ in rows):
            rows.append((0, addr, name))
    lines = []
    for n, addr, name in sorted(rows):
        st = old.get(addr, ("", ""))[1]
        if addr in matched:
            st = "MATCH"
        lines.append(f"{n:<4} {addr:#08x} {name:<22} {st}".rstrip())
    OUT.write_text(HEADER + "\n" + "\n".join(lines) + "\n")
    open_ = sum(1 for line in lines if len(line.split(None, 3)) < 4)
    print(f"{OUT.relative_to(ROOT)}: {len(rows)} lines, {open_} open")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
