#!/usr/bin/env python3
"""Find the source order of independent stores that VC5 schedules like the game.

    tools/vc5/ordersweep.py FUNC 0xADDR [--file src/battery.c] [--apply] [-j 4]

VC5 /O2 moves loads above stores and pairs instructions, and where it puts a
store follows where the statement sits among its independent neighbours
(obj_404250: `o->anim = ...` written first in a run of four stores gave the
game's code exactly; no other order did). This walks FUNC's body, finds runs
of consecutive one-line stores (`o->f = ...;`, `o->f++;`, `players[0].f ...`,
`x = ...;`) at the same indentation with no call on the line, and tries the
orders that keep every dependency (a statement that names a field another one
assigns keeps its place relative to it). Runs of up to 5 statements: every
such order; longer runs: each statement moved to each place. Greedy, one run
at a time, top to bottom; a run's best order is kept only when it lowers the
row count of `objmatch.py --diff` (ties keep the written order).

--apply writes the result back into the file; otherwise it is left in
.work/ordersweep/FUNC/best.c. Run src/check.sh after applying: a change can
move other functions (GOTCHAS).
"""
import argparse, itertools, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
CL = os.path.join(ROOT, 'tools/vc5/cl.sh')
PY = os.path.join(ROOT, '.work/venv/bin/python')
OBJMATCH = os.path.join(ROOT, 'tools/vc5/objmatch.py')

STORE = re.compile(r'^(\s+)((?:o->|players\[0\]\.|\w+\s*=)[^;{}]*;)\s*(/\*.*\*/)?\s*$')
CALL = re.compile(r'\b(?!unsigned\b|int\b|char\b|short\b|signed\b|sizeof\b)[A-Za-z_]\w*\s*\(')
TARGET = re.compile(r'^\s*((?:o->|players\[0\]\.)?(\w+))')


def target(line):
    m = TARGET.match(line)
    return m.group(2) if m else None


def names(line):
    return set(re.findall(r'(?:->|\.)?\b(\w+)\b', line))


def runs(lines, lo, hi):
    """(start, end) of runs of 2+ independent-candidate store lines."""
    out, i = [], lo
    while i < hi:
        m = STORE.match(lines[i])
        if not m or CALL.search(m.group(2)):
            i += 1
            continue
        ind, j = m.group(1), i + 1
        while j < hi:
            m2 = STORE.match(lines[j])
            if not m2 or m2.group(1) != ind or CALL.search(m2.group(2)):
                break
            j += 1
        if j - i >= 2:
            out.append((i, j))
        i = j
    return out


def orders(block):
    n = len(block)
    tg = [target(l) for l in block]
    rhs = [names(l.split('=', 1)[1]) if '=' in l else names(l) for l in block]
    dep = set()
    for a in range(n):
        for b in range(a + 1, n):
            if (tg[a] and (tg[a] in rhs[b] or tg[a] == tg[b])) or (tg[b] and tg[b] in rhs[a]):
                dep.add((a, b))
    ok = lambda p: all(p.index(a) < p.index(b) for a, b in dep)
    if n <= 5:
        cands = itertools.permutations(range(n))
    else:
        cands = set()
        for a in range(n):
            for b in range(n):
                p = list(range(n)); x = p.pop(a); p.insert(b, x); cands.add(tuple(p))
    return [p for p in cands if ok(p) and list(p) != list(range(n))]


def score(text, func, addr, d, cflags):
    os.makedirs(d, exist_ok=True)
    open(f'{d}/battery.c', 'w').write(text)
    subprocess.run(['cp', os.path.join(ROOT, 'src/battery.h'), d])
    subprocess.run(f'cd {d} && {CL} /nologo /c /W3 {cflags} battery.c > build.log 2>&1', shell=True)
    r = subprocess.run([PY, OBJMATCH, '--diff', f'{d}/battery.obj', func, addr],
                       capture_output=True, text=True).stdout.strip().splitlines()
    m = re.match(r'# (\d+) differing rows', r[-1]) if r else None
    return int(m.group(1)) if m else 10 ** 9


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('func'); ap.add_argument('addr')
    ap.add_argument('--file', default='src/battery.c')
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('-j', type=int, default=4)
    a = ap.parse_args()
    os.chdir(ROOT)
    text = open(a.file).read()
    m = re.search(r'/\*\s*cflags:\s*(.*?)\s*\*/', text)
    cflags = m.group(1) if m else '/O2'
    cname = a.func.lstrip('_')
    lines = text.split('\n')
    lo = next(i for i, l in enumerate(lines) if re.match(rf'\w[\w\s\*]*\b{cname}\s*\(', l) and not l.rstrip().endswith(';'))
    hi = next(i for i in range(lo, len(lines)) if lines[i] == '}')
    base = os.path.join(ROOT, '.work/ordersweep', cname)
    best = score(text, a.func, a.addr, f'{base}/start', cflags)
    print(f'start: {best} rows', flush=True)
    run_no = 0
    for s, e in runs(lines, lo, hi):
        block = lines[s:e]
        cands = orders(block)
        if not cands:
            continue
        run_no += 1
        texts = []
        for p in cands:
            nl = lines[:s] + [block[k] for k in p] + lines[e:]
            texts.append((p, '\n'.join(nl)))
        with ThreadPoolExecutor(a.j) as ex:
            res = list(ex.map(lambda t: (score(t[1][1], a.func, a.addr, f'{base}/r{run_no}_{t[0]}', cflags), t[1][0]),
                              enumerate(texts)))
        r, p = min(res)
        print(f'line {s + 1}-{e}: {len(cands)} orders, best {r} (now {best})', flush=True)
        if r < best:
            best = r
            lines[s:e] = [block[k] for k in p]
    out = '\n'.join(lines)
    open(f'{base}/best.c', 'w').write(out)
    if a.apply:
        open(a.file, 'w').write(out)
    print(f'end: {best} rows; {"applied to " + a.file if a.apply else base + "/best.c"}')


if __name__ == '__main__':
    sys.exit(main())
