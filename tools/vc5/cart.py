#!/usr/bin/env python3
"""Try every combination of alternative spellings, for many functions per compile.

    tools/vc5/cart.py [--apply] SPEC.py

SPEC.py is Python that fills F[(name, addr)] = [(old, [new, ...]), ...]: each
`old` must occur exactly once in that function's text (its address comment to
its closing brace); keeping `old` is always tried too; body(addr) gives a function's
statements. Every combination goes
into src/battery.c as a renamed copy (NAME_v12), all of them in JOBS=N files
(default 4), so hundreds of spellings cost a few seconds. Copies that do not
compile are dropped and named. Other functions are cut to prototypes. Prints
the best row counts and the alternatives that gave them; --apply writes the
best combination into src/ when it beats the source as it is. Copies stand
elsewhere in the file than the real function, and VC5 depends on that: run
src/check.sh afterwards. FULL=1 keeps the other functions whole: slower, but the
scores are much nearer to check.sh's. MAX=N caps the combinations per function (400).
"""
import contextlib, functools, io, itertools, os, re, shutil, subprocess, sys
from multiprocessing import Pool
from pathlib import Path
R = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(R / 'tools' / 'vc5'))
import objmatch
SRC = R / 'src' / 'battery.c'


def body_end(src, i):
    """index after the newline that follows the brace closing the first block after i"""
    depth = 0
    for m in re.compile(r"/\*.*?\*/|\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'|[{}]", re.S).finditer(src, i):
        depth += {'{': 1, '}': -1}.get(m[0], 0)
        if m[0] == '}' and depth == 0:
            return src.index('\n', m.end()) + 1
    raise SystemExit('unbalanced braces')


def span(src, addr):
    i = src.index(f'\n/* {addr}:') + 1
    return i, body_end(src, i)


def indent(text):
    """re-indent a function whose applied alternatives came unindented"""
    if not re.search(r'^[^\s{}/#]', text[text.index('\n{\n') + 3:], re.M):
        return text
    head, body = text.split('\n{\n', 1)
    out, d, hang = [], 1, 0
    for l in body.splitlines():
        l = l.strip()
        lead = len(l) - len(l.lstrip('}'))
        case = l.startswith(('case ', 'default:'))
        out.append('    ' * max(0, d - lead - case + hang) + l if l else '')
        d += l.count('{') - l.count('}')
        hang = hang + 1 if re.match(r'(if|for|while|else)\b', l.lstrip('} ')) and not l.endswith(('{', ';', '}')) else 0
    return head + '\n{\n' + '\n'.join(out) + '\n'


def combos(text, alts, cap):
    for old, _ in alts:
        if text.count(old) != 1:
            sys.exit(f'{text.count(old)} occurrences of {old!r}')
    picks = list(itertools.product(*[range(len(n) + 1) for _, n in alts]))
    if len(picks) > cap:
        picks = [picks[i * len(picks) // cap] for i in range(cap)]
    out = []
    for p in picks:
        t = text
        for (old, new), c in zip(alts, p):
            if c:
                if t.count(old) != 1:
                    break
                t = t.replace(old, new[c - 1])
        else:
            out.append((p, t))
    return out


def slim(src, keep):
    """src with the body of every other function replaced by ';': builds several times faster.
    Rows can differ from the whole file's (VC5 depends on what precedes a function), so the
    whole-file check decides."""
    out, at = [], 0
    for m in re.finditer(r'^/\* (0x[0-9a-f]{6})[: ](?:(?!\*/).)*\*/\n(?!static)([A-Za-z_][^;{}]*?\))\n(?=\{\n)', src, re.S | re.M):
        if m[1] not in keep and m.start() >= at:
            out += [src[at:m.end(2)], ';\n']
            at = body_end(src, m.end())
    return ''.join(out) + src[at:]


objmatch.Exe = functools.lru_cache(None)(objmatch.Exe)
_Obj = objmatch.Obj


@functools.lru_cache(4)
def _obj(path, _mtime, _size):
    return _Obj(path)


def Obj(path):
    """a cached objmatch.Obj; permute.py rebuilds the same path, so the key holds the file's time and size"""
    t = os.stat(path)
    return _obj(str(path), t.st_mtime_ns, t.st_size)


objmatch.Obj = Obj


def rows(obj, name, addr):
    b = io.StringIO()
    try:
        with contextlib.redirect_stdout(b):
            objmatch.main(['--diff', obj, name, addr])
        return int(re.search(r'# (\d+) differing', b.getvalue())[1])
    except BaseException:
        return 99999


def build(job):
    """one file with many renamed copies of each function; copies that do not compile are dropped"""
    n, src, names, C, picks = job
    d = R / '.work' / 'cart' / str(n)
    d.mkdir(parents=True, exist_ok=True)
    shutil.copy(R / 'src' / 'battery.h', d)
    bad, errs = set(), []
    for _ in range(6):
        t, where = src, []
        for x, (name, a) in sorted(enumerate(names), key=lambda v: -src.index(f'\n/* {v[1][1]}:')):
            i, j = span(t, a)
            parts = [(x, k, re.sub(rf'\b{name}\b', f'{name}_v{k}', C[x][k][1])) for k in picks[x] if (x, k) not in bad]
            t = t[:i] + ''.join(f'/*@{x},{k}*/\n{q}' for x, k, q in parts) + '/*@*/\n' + t[j:]
        cur = None
        for l in t.split('\n'):
            m = re.match(r'/\*@(?:(\d+),(\d+))?\*/$', l)
            if m:
                cur = (int(m[1]), int(m[2])) if m[1] else None
            where.append(cur)
        (d / 'battery.c').write_text(t)
        (d / 'battery.obj').unlink(missing_ok=True)
        r = subprocess.run([str(R / 'tools/vc5/cl.sh'), '/nologo', '/c', '/W3', '/O2', 'battery.c'], cwd=d, capture_output=True)
        if (d / 'battery.obj').exists():
            break
        el = re.findall(r'battery\.c\((\d+)\) : (?:fatal )?error (.*)', r.stdout.decode(errors='replace'))
        hit = {where[int(l) - 1] for l, _ in el} - {None}
        if not hit:
            return [], [str(el[:2] or r.stdout[-300:])]
        first = where[int(el[0][0]) - 1]  # a syntax error spills over: only the first is certain
        hit = {first} if first and any('C2059' in e or 'C1' in e for _, e in el) else hit
        errs += [f'{names[x][0]} {C[x][k][0]}: {el[0][1].strip()}' for x, k in hit]
        bad |= hit
    o = str(d / 'battery.obj')
    return [(x, k, rows(o, f'{names[x][0]}_v{k}', names[x][1])) for x in range(len(names))
            for k in picks[x] if (x, k) not in bad], errs


def main():
    apply = '--apply' in sys.argv
    F = {}
    src = SRC.read_text()

    def body(a):
        t = src[slice(*span(src, a))]
        return t[t.index('\n{\n') + 3:t.rindex('}')]
    exec(open(sys.argv[-1]).read(), {'F': F, 'body': body})
    names = list(F)
    C = [combos(src[slice(*span(src, a))], F[n, a], int(os.environ.get('MAX', 400))) for n, a in names]
    base_src = src if os.environ.get('FULL') else slim(src, {a for _, a in names})
    nb = min(int(os.environ.get('JOBS', 4)), max(map(len, C)))
    jobs = [(b, base_src, names, C, [range(b, len(c), nb) for c in C]) for b in range(nb)]
    best = {}
    with Pool(nb) as p:
        for res, err in p.imap_unordered(build, jobs):
            for e in err:
                print('ERROR', e)
            for x, k, r in res:
                best.setdefault(x, []).append((r, k))
    for x, (n, a) in enumerate(names):
        b = sorted(best.get(x, []))
        if not b:
            print(f'{n} {a}: nothing built')
            continue
        now = dict((k, r) for r, k in b).get(0)  # None: the source as it is was not built
        print(f'{n} {a}: now {now}, best ' + ', '.join(f'{r} {C[x][k][0]}' for r, k in b[:4]) + f'  ({len(b)} tried)')
        if apply and now is not None and b[0][0] < now:
            i, j = span(src, a)
            src = src[:i] + indent(C[x][b[0][1]][1]) + src[j:]
    if apply:
        SRC.write_text(src)


if __name__ == '__main__':
    main()
