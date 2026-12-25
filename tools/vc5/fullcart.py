#!/usr/bin/env python3
"""Score spellings of one function in the whole, otherwise unchanged battery.c.

    tools/vc5/fullcart.py [--apply] SPEC.py

SPEC.py as for cart.py, one or more functions. cart.py packs renamed copies
into one file; VC5's register and operand choices also depend on the function's
name and on what stands before it, so its scores can be off. This compiles one
file per spelling (about a second each, JOBS=N at a time, default 6) and
reports the row count and the other functions that stopped matching. --apply
writes the best when it beats the source and loses no other match. MAX=N caps
the spellings per function (60).
"""
import os, re, shutil, subprocess, sys
from multiprocessing import Pool
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import cart, objmatch
R = cart.R


def matches(obj, src):
    pairs = {}
    for m in re.finditer(r'^/\* (0x[0-9a-f]{6}):?.*?\*/\n[^\n]*?(\w+)\(', src, re.M | re.S):
        pairs[m[2]] = m[1]
    exe, o = objmatch.Exe(R / 'original/game/Battery.exe'), objmatch.Obj(obj)
    good = set()
    for n, a in pairs.items():
        f = o.func(n)
        if f:
            code, mask, _ = o.body(f)
            if objmatch.compare(code, mask, exe.read(int(a, 16), len(code))) is None:
                good.add(n)
    return good


def one(job):
    tag, src, name, a = job
    d = R / '.work' / 'fullcart' / tag
    d.mkdir(parents=True, exist_ok=True)
    shutil.copy(R / 'src' / 'battery.h', d)
    (d / 'battery.c').write_text(src)
    (d / 'battery.obj').unlink(missing_ok=True)
    r = subprocess.run([str(R / 'tools/vc5/cl.sh'), '/nologo', '/c', '/W3', '/O2', 'battery.c'], cwd=d, capture_output=True)
    if not (d / 'battery.obj').exists():
        return tag, None, re.findall(r'error .*', r.stdout.decode(errors='replace'))[:1]
    return tag, cart.rows(str(d / 'battery.obj'), name, a), matches(str(d / 'battery.obj'), src)


def main():
    F = {}
    src = cart.SRC.read_text()

    def body(a):
        t = src[slice(*cart.span(src, a))]
        return t[t.index('\n{\n') + 3:t.rindex('}')]
    exec(open(sys.argv[-1]).read(), {'F': F, 'body': body})
    for name, a in list(F):
        i, j = cart.span(src, a)
        C = cart.combos(src[i:j], F[name, a], int(os.environ.get('MAX', 60)))
        full = {f'v{k}': src[:i] + (cart.indent(c[1]) if k else c[1]) + src[j:] for k, c in enumerate(C)}
        with Pool(int(os.environ.get('JOBS', 6))) as p:
            res = {t: (r, g) for t, r, g in p.imap_unordered(one, [(t, s, name, a) for t, s in full.items()])}
        base, good = res['v0']
        for t, (r, g) in res.items():
            if r is None:
                print('ERROR', t, g)
        ok = sorted((r, len(good - g - {name}), int(t[1:])) for t, (r, g) in res.items() if r is not None)
        print(f'{name} {a}: now {base}, best ' + ', '.join(f'{r} (loses {l}) {C[k][0]}' for r, l, k in ok[:5]) + f'  ({len(ok)} tried)')
        win = [k for r, l, k in ok if l == 0 and r < base]
        if '--apply' in sys.argv and win:
            src = full[f'v{win[0]}']
            cart.SRC.write_text(src)


if __name__ == '__main__':
    main()
