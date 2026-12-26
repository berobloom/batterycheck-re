#!/usr/bin/env python3
"""Search for a matching spelling of near misses by random meaning-preserving rewrites.

    tools/vc5/permute.py [--minutes N] [--slice N] ADDR...

Each function runs in its own process (JOBS=N at a time, default 5, niced) in turns of
--slice minutes: a turn takes the best spelling so far, applies one to four random rewrites
to make K=16 copies, compiles them in a file with everything that stands before the function
(VC5's code depends on that), and goes on from copies that are not worse. The rewrites
(see RULES) keep the meaning: calls are never moved, statements only swapped when neither
touches what the other writes, brackets come from the parser (cparse.py).

State is in .work/permute/ADDR/: best.c (the function's text), log.txt, and MATCH once a
spelling gives the game's bytes. ADDR+N searches with N declarations added at the top of the
file (see MATCHING.md on symbol numbers), in .work/permute/ADDR+N/. Nothing in src/ is written: apply with --apply ADDR...,
then read the diff and run src/check.sh.
"""
import copy, difflib, os, random, re, shutil, subprocess, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import cart, cparse, objmatch
from cparse import ex, st
R = cart.R
OUT = R / '.work' / 'permute'
K = int(os.environ.get('K', 16))
INTS = {'int', 'long', 'unsigned int', 'unsigned', 'short', 'unsigned short', 'char', 'unsigned char', 'DWORD', 'const int'}


def span(src, a):
    i = re.search(r'\n/\* %s[: ]' % a, src).start() + 1
    return i, cart.body_end(src, i)


# ---- what the source says about types
class Types:
    def __init__(self, src):
        self.names = cparse.typedefs(src)
        self.glob, self.field = {}, {}
        for m in re.finditer(r'^extern ((?:const |unsigned )*\w+) (\**)(\w+)((?:\[\w*\])*);', src, re.M):
            self.glob[m[3]] = m[1] + (' ' + m[2] if m[2] else '') + ('[]' * m[4].count('['))
        for b in re.finditer(r'^typedef struct[^{;]*\{(.*?)^\}', src, re.M | re.S):
            for m in re.finditer(r'^\s+((?:const |unsigned |struct )*\w+) (\**)(\w+)((?:\[[^\]]*\])*);', b[1], re.M):
                self.field.setdefault(m[3], set()).add(m[1] + (' ' + m[2] if m[2] else '') + ('[]' * m[4].count('[')))

    def of(self, e, loc):
        k = e[0]
        if k == 'num':
            return 'int' if e[1][0] != "'" and e[1][-1] not in 'uU' else 'int'
        if k == 'id':
            return loc.get(e[1]) or self.glob.get(e[1])
        if k == 'mem':
            f = self.field.get(e[3], ())
            return next(iter(f)) if len(f) == 1 else None
        if k == 'cast':
            return e[1].replace('**', ' **').replace('  ', ' ').strip()
        if k == 'idx':
            t = self.of(e[1], loc)
            if t and t.endswith('[]'):
                return t[:-2]
            return t[:-1].strip() if t and t.endswith('*') else None
        if k == 'un':
            t = self.of(e[2], loc)
            if e[1] == '*':
                return None if not t else t[:-2] if t.endswith('[]') else t[:-1].strip() if t.endswith('*') else None
            if e[1] == '&':
                return t + ('*' if t.endswith('*') else ' *') if t and not t.endswith(']') else None
            return 'int' if e[1] == '!' else self.wide(t)
        if k == 'bin':
            a, b = self.of(e[2], loc), self.of(e[3], loc)
            if e[1] in ('<', '>', '<=', '>=', '==', '!=', '&&', '||'):
                return 'int'
            if not a or not b:
                return None
            pa, pb = a.endswith(('*', ']')), b.endswith(('*', ']'))
            if pa and pb:
                return 'int' if e[1] == '-' else None
            if pa or pb:
                t = a if pa else b
                return t[:-2] + ' *' if t.endswith('[]') and '*' not in t and t.count('[') == 1 else t if t.endswith('*') else None
            a, b = self.wide(a), self.wide(b)
            if not a or not b:
                return None
            if e[1] in ('<<', '>>'):
                return a
            return 'unsigned int' if 'unsigned int' in (a, b) else 'int'
        return None

    def wide(self, t):
        if t in ('unsigned int', 'unsigned', 'DWORD'):
            return 'unsigned int'
        return 'int' if t in INTS else None


# ---- walking
def exprs(node, parent=None, i=None):
    """every expression below a node as (holder list, index)"""
    if parent is not None:
        yield parent, i
    k = node[0]
    for j in {'bin': (2, 3), 'un': (2,), 'post': (2,), 'cast': (2,), 'idx': (1, 2), 'mem': (2,),
              'tern': (1, 2, 3), 'asg': (2, 3)}.get(k, ()):
        yield from exprs(node[j], node, j)
    if k == 'call':
        yield from exprs(node[1], node, 1)
        for j in range(len(node[2])):
            yield from exprs(node[2][j], node[2], j)


def holders(s):
    """a statement's own expressions as (holder, index)"""
    k = s[0]
    for j in {'expr': (1,), 'if': (1,), 'while': (1,), 'do': (2,), 'for': (1, 2, 3), 'switch': (1,), 'ret': (1,)}.get(k, ()):
        if s[j] is not None:
            yield s, j
    if k == 'decl':
        for d in s[2]:
            if d[2] is not None:
                yield d, 2


def subs(s):
    """child statements as (holder, index)"""
    for j in {'if': (2, 3), 'while': (2,), 'do': (1,), 'for': (4,), 'switch': (2,)}.get(s[0], ()):
        if s[j] is not None:
            yield s, j
    if s[0] == 'block':
        for j in range(len(s[1])):
            yield s[1], j


def allst(s):
    yield s
    for h, j in subs(s):
        yield from allst(h[j])


def lists(root):
    return [s[1] for s in allst(root) if s[0] == 'block']


def every(root):
    for s in allst(root):
        for h, j in holders(s):
            yield from exprs(h[j], h, j)


def effects(e):
    return any(h[j][0] in ('call', 'asg', 'post', 'raw') and h[j][0] != 'raw' or h[j][0] == 'un' and h[j][1] in ('++', '--')
               for h, j in exprs(e, [e], 0))


def ids(e):
    return {h[j][1] for h, j in exprs(e, [e], 0) if h[j][0] == 'id'}


def ids_st(s):
    r = set()
    for x in allst(s):
        for h, j in holders(x):
            r |= ids(h[j])
        if x[0] == 'decl':
            r |= {d[1] for d in x[2]}
    return r


# ---- what a simple statement reads and writes
def simple(s, loc):
    """(writes, reads) of an assignment or increment without calls, else None"""
    if s[0] == 'decl' and len(s[2]) == 1 and s[2][0][2] is not None and s[2][0][2][0] != 'raw' and 'static' not in s[1]:
        e = ['asg', '=', ['id', s[2][0][1]], s[2][0][2]]
    elif s[0] == 'expr':
        e = s[1]
    else:
        return None
    if e[0] == 'asg':
        lhs, rest = e[2], [e[3]]
    elif e[0] == 'post' or e[0] == 'un' and e[1] in ('++', '--'):
        lhs, rest = e[2], []
    else:
        return None
    w = [lhs]
    while rest and rest[0][0] == 'asg':
        w.append(rest[0][2])
        rest = [rest[0][3]]
    if any(effects(x) for x in w + rest) or any(b[j][0] == 'id' and 'volatile' in str(loc.get(b[j][1])) for x in w + rest for b, j in exprs(x, [x], 0)):
        return None
    reads = [h[j] for x in rest for h, j in exprs(x, [x], 0) if h[j][0] in ('id', 'mem', 'idx', 'un')]
    for x in w:
        reads += [h[j] for h, j in exprs(x, [x], 0) if h[j] is not x and h[j][0] in ('id', 'mem', 'idx', 'un')]
        if e[0] != 'asg' or e[1] != '=':
            reads.append(x)
    return w, reads


def clash(a, b, loc, taken):
    """may lvalues a and b be the same storage?"""
    def cls(x):
        if x[0] == 'id':
            return 'reg' if x[1] in loc and x[1] not in taken and '[' not in str(loc[x[1]]) else 'glob' if x[1] not in loc else 'mem'
        return 'mem'
    ca, cb = cls(a), cls(b)
    if a == b:
        return True
    if 'reg' in (ca, cb):
        return False
    if a[0] == 'id' and b[0] == 'id':
        return False
    if a[0] == 'mem' and b[0] == 'mem' and a[2] == b[2]:
        return a[3] == b[3]
    if a[0] == 'mem' and b[0] == 'mem' and a[3] != b[3]:
        return False
    if a[0] == 'idx' and b[0] == 'idx' and a[1] == b[1] and a[2][0] == b[2][0] == 'num':
        return a[2][1] == b[2][1]
    if {a[0], b[0]} == {'id', 'mem'}:
        return False  # a named global scalar against a structure's member
    if a[0] == 'un' and a[1] not in ('*',) or b[0] == 'un' and b[1] not in ('*',):
        return False
    return True


def indep(s, t, loc, taken):
    a, b = simple(s, loc), simple(t, loc)
    if not a or not b:
        return False
    return not any(clash(x, y, loc, taken) for x in a[0] for y in b[0] + b[1]) and \
        not any(clash(x, y, loc, taken) for x in b[0] for y in a[1])


# ---- rewrites: each takes (root, info, rng) and returns True when it changed the tree
FLIP = {'<': '>', '>': '<', '<=': '>=', '>=': '<=', '==': '==', '!=': '!='}
NEG = {'<': '>=', '>': '<=', '<=': '>', '>=': '<', '==': '!=', '!=': '=='}


def pick(root, rng, ok):
    c = [(h, j) for h, j in every(root) if ok(h[j])]
    return rng.choice(c) if c else None


def r_commute(root, inf, rng):
    p = pick(root, rng, lambda e: e[0] == 'bin' and e[1] in ('+', '*', '&', '|', '^', *FLIP) and not (effects(e[2]) and effects(e[3]))
             and not ((effects(e[2]) or effects(e[3])) and any(x[0] != 'num' for x in e[2:] if not effects(x))))
    if not p:
        return False
    e = p[0][p[1]]
    e[1], e[2], e[3] = FLIP.get(e[1], e[1]), e[3], e[2]
    return True


def r_assoc(root, inf, rng):
    def ok(e):
        return e[0] == 'bin' and e[1] in '+-*&|^' and not effects(e) and any(x[0] == 'bin' for x in e[2:]) and e[1] != '-' or \
            e[0] == 'bin' and e[1] == '-' and e[2][0] == 'bin' and e[2][1] in '+-' and not effects(e)
    p = pick(root, rng, ok)
    if not p:
        return False
    h, j = p
    _, op, a, b = h[j]
    if op == '-':  # (x + y) - b -> (x - b) + y; (x - y) - b -> x - b - y or x - (y + b)
        x, y = a[2], a[3]
        h[j] = ['bin', a[1], ['bin', '-', x, b], y] if a[1] == '+' or rng.random() < .5 else ['bin', '-', x, ['bin', '+', y, b]]
        return True
    if a[0] == 'bin' and a[1] == op:
        h[j] = ['bin', op, a[2], ['bin', op, a[3], b]] if rng.random() < .5 else ['bin', op, ['bin', op, a[2], b], a[3]]
        return True
    if b[0] == 'bin' and b[1] == op:
        h[j] = ['bin', op, ['bin', op, a, b[2]], b[3]]
        return True
    if op == '+' and a[0] == 'bin' and a[1] == '-':  # (x - y) + b
        h[j] = ['bin', '-', ['bin', '+', a[2], b], a[3]] if rng.random() < .5 else ['bin', '+', a[2], ['bin', '-', b, a[3]]]
        return True
    if op == '+' and b[0] == 'bin' and b[1] == '-':
        h[j] = ['bin', '-', ['bin', '+', a, b[2]], b[3]]
        return True
    return False


def num(e):
    return int(e[1], 0) if e[0] == 'num' and re.fullmatch(r'0[xX][0-9a-fA-F]+|\d+', e[1]) else None


def r_const(root, inf, rng):
    def ok(e):
        if e[0] != 'bin':
            return False
        a, b = inf.T.of(e[2], inf.loc), num(e[3])
        if b is None or a not in INTS:
            return False
        return e[1] in ('-', '+') or e[1] == '<<' and b < 31 or e[1] == '*' and b and b & b - 1 == 0 or \
            e[1] in ('<', '<=', '>', '>=') and 0 < b < 0x7fff0000 and 'unsigned' not in a
    p = pick(root, rng, ok)
    if not p:
        return False
    h, j = p
    _, op, a, _ = h[j]
    b = num(h[j][3])
    n = lambda v: ['num', hex(v) if v > 255 and v & 0xf == 0 else str(v)] if v >= 0 else ['un', '-', ['num', hex(-v) if -v > 255 and v & 0xf == 0 else str(-v)]]
    if op in '+-':
        h[j] = ['bin', '-' if op == '+' else '+', a, n(-b)]
    elif op == '<<':
        h[j] = ['bin', '*', a, n(1 << b)]
    elif op == '*':
        h[j] = ['bin', '<<', a, n(b.bit_length() - 1)] if b != 2 or rng.random() < .5 or effects(a) else ['bin', '+', a, copy.deepcopy(a)]
    else:
        h[j] = {'<': ['bin', '<=', a, n(b - 1)], '<=': ['bin', '<', a, n(b + 1)],
                '>': ['bin', '>=', a, n(b + 1)], '>=': ['bin', '>', a, n(b - 1)]}[op]
    return True


def r_asgop(root, inf, rng):
    p = pick(root, rng, lambda e: e[0] == 'asg' and not effects(e[2]) and (e[1] != '=' or e[3][0] == 'bin' and e[3][1] in '+-*&|^' and
             (e[3][2] == e[2] or e[3][1] != '-' and e[3][3] == e[2])))
    if not p:
        return False
    e = p[0][p[1]]
    if e[1] != '=':
        op = e[1][:-1]
        e[1], e[3] = '=', ['bin', op, copy.deepcopy(e[2]), e[3]] if op in ('-', '/', '%', '<<', '>>') or rng.random() < .5 or effects(e[3]) else \
            ['bin', op, e[3], copy.deepcopy(e[2])]
    else:
        b = e[3]
        e[1], e[3] = b[1] + '=', b[3] if b[2] == e[2] else b[2]
    return True


def r_index(root, inf, rng):
    def ok(e):
        return e[0] == 'idx' or e[0] == 'un' and e[1] == '*' and e[2][0] == 'bin' and e[2][1] == '+' or \
            e[0] == 'un' and e[1] == '&' and e[2][0] == 'idx' or e[0] == 'mem' and e[1] == '->' and e[2][0] != 'raw' or \
            e[0] == 'mem' and e[1] == '.' and e[2][0] == 'idx'
    p = pick(root, rng, ok)
    if not p:
        return False
    h, j = p
    e = h[j]
    if e[0] == 'idx':
        h[j] = ['un', '*', ['bin', '+', e[1], e[2]]]
    elif e[0] == 'mem' and e[1] == '.':
        h[j] = ['mem', '->', ['bin', '+', e[2][1], e[2][2]], e[3]]
    elif e[0] == 'mem':
        b = e[2]
        if b[0] == 'bin' and b[1] == '+':
            h[j] = ['mem', '.', ['idx', b[2], b[3]], e[3]]
        else:
            return False
    elif e[1] == '&':
        h[j] = ['bin', '+', e[2][1], e[2][2]]
    else:
        h[j] = ['idx', e[2][2], e[2][3]]
    return True


def negate(c):
    if c[0] == 'un' and c[1] == '!':
        return c[2]
    if c[0] == 'bin' and c[1] in NEG:
        return ['bin', NEG[c[1]], c[2], c[3]]
    if c[0] == 'bin' and c[1] in ('&&', '||'):
        return ['bin', '||' if c[1] == '&&' else '&&', negate(c[2]), negate(c[3])]
    return ['un', '!', c]


def r_zero(root, inf, rng):
    def ok(e):
        return e[0] == 'un' and e[1] == '!' or e[0] == 'bin' and e[1] in ('==', '!=') and num(e[3]) == 0
    c = [(h, j) for h, j in every(root) if ok(h[j]) and h[0] != 'asg']
    cond = [(s, 1 if s[0] != 'do' else 2) for s in allst(root) if s[0] in ('if', 'while', 'do')]
    c += [(h, j) for h, j in cond if h[j][0] in ('id', 'mem', 'idx', 'call')]
    if not c:
        return False
    h, j = rng.choice(c)
    e = h[j]
    if e[0] == 'un':
        h[j] = ['bin', '==', e[2], ['num', '0']]
    elif e[0] == 'bin':
        h[j] = ['un', '!', e[2]] if e[1] == '==' else ['bin', '!=', ['num', '0'], e[2]] if h[0] not in ('if', 'while', 'do') else e[2]
    else:
        h[j] = ['bin', '!=', e, ['num', '0']]
    return True


def r_if(root, inf, rng):
    """swap the branches of an if or a ?:, or split && into nested ifs and back"""
    c = [('swap', s, 0) for s in allst(root) if s[0] == 'if' and s[3] is not None]
    c += [('tern', h, j) for h, j in every(root) if h[j][0] == 'tern']
    c += [('nest', s, 0) for s in allst(root) if s[0] == 'if' and s[3] is None and s[1][0] == 'bin' and s[1][1] == '&&']
    c += [('join', s, 0) for s in allst(root) if s[0] == 'if' and s[3] is None and inner(s[2]) and inner(s[2])[0] == 'if' and inner(s[2])[3] is None]
    if not c:
        return False
    w, h, j = rng.choice(c)
    if w == 'swap':
        h[1], h[2], h[3] = negate(h[1]), h[3], h[2]
    elif w == 'tern':
        e = h[j]
        e[1], e[2], e[3] = negate(e[1]), e[3], e[2]
    elif w == 'nest':
        h[1], h[2] = h[1][2], ['if', h[1][3], h[2], None]
    else:
        i = inner(h[2])
        h[1], h[2] = ['bin', '&&', h[1], i[1]], i[2]
    return True


def inner(s):
    if s[0] == 'if':
        return s
    if s[0] == 'block':
        b = [x for x in s[1] if x[0] not in ('blank', 'note')]
        return b[0] if len(b) == 1 else None
    return None


def r_ternif(root, inf, rng):
    """x = c ? a : b;  <->  if (c) x = a; else x = b;"""
    c = []
    for l in lists(root):
        for i, s in enumerate(l):
            if s[0] == 'expr' and s[1][0] == 'asg' and s[1][3][0] == 'tern' and not effects(s[1][2]):
                c.append((l, i))
            if s[0] == 'if' and s[3] is not None:
                a, b = (x if x[0] == 'expr' else inner(x) for x in s[2:4])
                if a and b and a[0] == b[0] == 'expr' and a[1][0] == b[1][0] == 'asg' and a[1][:3] == b[1][:3] and not effects(a[1][2]):
                    c.append((l, i))
    if not c:
        return False
    l, i = rng.choice(c)
    s = l[i]
    if s[0] == 'expr':
        _, op, x, t = s[1]
        l[i] = ['if', t[1], ['expr', ['asg', op, x, t[2]]], ['expr', ['asg', op, copy.deepcopy(x), t[3]]]]
    else:
        a, b = (x if x[0] == 'expr' else inner(x) for x in s[2:4])
        l[i] = ['expr', ['asg', a[1][1], a[1][2], ['tern', s[1], a[1][3], b[1][3]]]]
    return True


def r_return(root, inf, rng):
    """if (c) return; rest  <->  if (!c) { rest }  at the end of a void function or, with continue, of a loop"""
    c = []
    ends = [(root[1], 'ret')] if inf.void else []
    for s in allst(root):
        if s[0] in ('while', 'for', 'do'):
            b = s[{'while': 2, 'for': 4, 'do': 1}[s[0]]]
            if b[0] == 'block':
                ends.append((b[1], 'jump'))
    for l, kind in ends:
        for i, s in enumerate(l):
            if s[0] == 'if' and s[3] is None:
                x = s[2] if s[2][0] != 'block' else inner(s[2])
                rest = l[i + 1:]
                if x and (x == ['ret', None] and kind == 'ret' or x == ['jump', 'continue'] and kind == 'jump') and rest and \
                        not any(y[0] in ('decl', 'label', 'case') for y in rest):
                    c.append((l, i, 'in', kind))
                if i == len(l) - 1 and s[2][0] == 'block' and not any(y[0] == 'decl' for y in s[2][1]):
                    c.append((l, i, 'out', kind))
    if not c:
        return False
    l, i, w, kind = rng.choice(c)
    if w == 'in':
        l[i:] = [['if', negate(l[i][1]), ['block', [y for y in l[i + 1:]]], None]]
    else:
        b = l[i][2][1]
        l[i:] = [['if', negate(l[i][1]), ['ret', None] if kind == 'ret' else ['jump', 'continue'], None]] + b
    return True


def r_swapst(root, inf, rng):
    c = []
    for l in lists(root):
        for i in range(len(l) - 1):
            if indep(l[i], l[i + 1], inf.loc, inf.taken) and (l[i][0] == 'decl') == (l[i + 1][0] == 'decl'):
                c.append((l, i))
    if not c:
        return False
    l, i = rng.choice(c)
    x = l.pop(i)
    j = i + 1
    while j < len(l) and rng.random() < .4 and indep(x, l[j], inf.loc, inf.taken) and (x[0] == 'decl') == (l[j][0] == 'decl'):
        j += 1
    l.insert(j, x)
    return True


def r_decls(root, inf, rng):
    """order of plain declarations, and joined or split ones"""
    c = []
    for l in lists(root):
        d = [i for i, s in enumerate(l) if s[0] == 'decl' and all(x[2] is None for x in s[2])]
        if d:
            c.append((l, d))
    if not c:
        return False
    l, d = rng.choice(c)
    w = rng.random()
    if w < .4:
        s = l[rng.choice(d)]
        if len(s[2]) > 1:
            i = rng.randrange(len(s[2]))
            s[2].insert(rng.randrange(len(s[2])), s[2].pop(i))
            return True
    if w < .7 and len(d) > 1:
        a, b = rng.sample(d, 2)
        l[a], l[b] = l[b], l[a]
        return True
    i = rng.choice(d)
    if len(l[i][2]) > 1:
        x = l[i][2].pop(rng.randrange(len(l[i][2])))
        l.insert(rng.choice(d), ['decl', l[i][1], [x]])
        return True
    return False


def r_shuffle(root, inf, rng):
    """every plain declaration of a block on its own line, in a random order (which operand of + and *
    comes first follows the order the locals were declared in)"""
    c = [l for l in lists(root) if sum(len(s[2]) for s in l if s[0] == 'decl' and all(d[2] is None for d in s[2])) > 1]
    if not c:
        return False
    l = rng.choice(c)
    d = [['decl', s[1], [x]] for s in l if s[0] == 'decl' and all(q[2] is None for q in s[2]) for x in s[2]]
    at = next(i for i, s in enumerate(l) if s[0] == 'decl' and all(q[2] is None for q in s[2]))
    rng.shuffle(d)
    l[:] = [s for s in l if not (s[0] == 'decl' and all(q[2] is None for q in s[2]))]
    l[at:at] = d
    return True


def r_hoist(root, inf, rng):
    """move an inner block's plain declaration to the top of the function when the name is used once as a local"""
    c = []
    for l in lists(root):
        if l is root[1]:
            continue
        for s in l:
            if s[0] == 'decl' and 'static' not in s[1] and 'extern' not in s[1]:
                for k, d in enumerate(s[2]):
                    if '[' not in d[0] and '(' not in d[0] and d[2] is None and \
                            sum(1 for q in allst(root) if q[0] == 'decl' for x in q[2] if x[1] == d[1]) == 1 and d[1] not in inf.params:
                        c.append((l, s, k))
    if not c:
        return False
    l, s, k = rng.choice(c)
    d = s[2].pop(k)
    if not s[2]:
        l[:] = [x for x in l if x is not s]
    root[1].insert(0, ['decl', s[1], [d]])
    return True


def r_declinit(root, inf, rng):
    """int x = e;  ->  int x; ... x = e;  after the declarations, and back"""
    c = []
    for l in lists(root):
        n = sum(1 for s in l if s[0] == 'decl')
        head = 0
        while head < len(l) and l[head][0] in ('decl', 'blank', 'note'):
            head += 1
        for i in range(head):
            if l[i][0] == 'decl' and len(l[i][2]) == 1 and l[i][2][0][2] is not None and l[i][2][0][2][0] != 'raw' and 'static' not in l[i][1] and \
                    'const' not in l[i][1] and '[' not in l[i][2][0][0]:
                later = [d for s in l[i + 1:head] if s[0] == 'decl' for d in s[2] if d[2] is not None]
                if not later:
                    c.append((l, i, head, 'split'))
        if head < len(l) and l[head][0] == 'expr' and l[head][1][0] == 'asg' and l[head][1][1] == '=' and l[head][1][2][0] == 'id':
            v = l[head][1][2][1]
            for i in range(head):
                if l[i][0] == 'decl' and any(d[1] == v and d[2] is None and '[' not in d[0] for d in l[i][2]):
                    c.append((l, i, head, 'join'))
    if not c:
        return False
    l, i, head, w = rng.choice(c)
    if w == 'split':
        d = l[i][2][0]
        l.insert(head, ['expr', ['asg', '=', ['id', d[1]], d[2]]])
        d[2] = None
    else:
        s = l.pop(head)
        v = s[1][2][1]
        k = next(k for k, d in enumerate(l[i][2]) if d[1] == v)
        d = l[i][2].pop(k)
        d[2] = s[1][3]
        t = l[i][1]
        at = max([k for k in range(head) if l[k][0] == 'decl']) + 1
        l.insert(at, ['decl', t, [d]])
        if not l[i][2]:
            l.pop(i)
    return True


def r_long(root, inf, rng):
    c = [s for s in allst(root) if s[0] == 'decl' and s[1] in ('int', 'long', 'unsigned int', 'unsigned long')]
    if not c:
        return False
    s = rng.choice(c)
    if len(s[2]) > 1 and rng.random() < .7:  # one variable only
        d = s[2].pop(rng.randrange(len(s[2])))
        for l in lists(root):
            for i, x in enumerate(l):
                if x is s:
                    l.insert(i + 1, ['decl', s[1].replace('int', '#').replace('long', 'int').replace('#', 'long'), [d]])
                    return True
    s[1] = s[1].replace('int', '#').replace('long', 'int').replace('#', 'long')
    return True


def fresh(root, inf, base):
    have = ids_st(root) | set(inf.loc) | set(inf.T.glob)
    k = 1
    while f'{base}{k}' in have:
        k += 1
    return f'{base}{k}'


def top_decl(root, decl):
    l = root[1]
    i = 0
    while i < len(l) and l[i][0] == 'decl':
        i += 1
    l.insert(i, decl)


def r_temp(root, inf, rng):
    """compute a part of a statement into a new variable just before it"""
    c = []
    for l in lists(root):
        for i, s in enumerate(l):
            hs = [(h, j) for h, j in holders(s)] if s[0] in ('expr', 'if', 'switch', 'ret') else []
            for h, j in hs:
                e = h[j]
                pre = e
                if s[0] == 'expr' and e[0] == 'asg':
                    if effects(e[2]):
                        continue
                calls = [x for a, b in exprs(e, h, j) for x in [a[b]] if x[0] in ('call', 'asg', 'post') or x[0] == 'un' and x[1] in ('++', '--')]
                if s[0] == 'expr' and e[0] == 'asg':
                    calls = [x for x in calls if x is not e]
                if len(calls) > 1:
                    continue
                for a, b in always(e, h, j):
                    x = a[b]
                    if x[0] not in ('bin', 'mem', 'idx', 'tern', 'id', 'un', 'cast') or a is e and b == 2 and e[0] == 'asg' or effects(x):
                        continue
                    if calls and not (calls[0][0] == 'call' and any(y[t] is x for z in calls[0][2] for y, t in exprs(z, calls[0][2], [q is z for q in calls[0][2]].index(True)))):
                        continue
                    if x[0] == 'id' and x[1] not in inf.T.glob or x[0] == 'un' and x[1] == '&' or a[0] == 'un' and a[1] == '&' or lhs_part(e, x):
                        continue
                    t = inf.T.of(x, inf.loc)
                    t = 'int' if t in ('short', 'char', 'unsigned short', 'unsigned char') and rng.random() < .5 else t
                    if t in INTS or t and t.endswith('*') and not t.endswith('**') and '(' not in t:
                        c.append((l, i, a, b, t))
    if not c:
        return False
    l, i, a, b, t = rng.choice(c)
    v = fresh(root, inf, 't')
    base, stars = re.match(r'(.*?)\s*(\**)$', t).groups()
    s = ['expr', ['asg', '=', ['id', v], a[b]]]
    a[b] = ['id', v]
    l.insert(i, s)
    top_decl(root, ['decl', base, [[stars + v, v, None]]])
    inf.loc[v] = t
    return True


def lhs_part(e, x):
    return e[0] == 'asg' and any(h[j] is x for h, j in exprs(e[2], [e[2]], 0)) and x is e[2]


def always(e, h, j):
    """subexpressions evaluated whenever e is"""
    yield h, j
    k = e[0]
    if k == 'bin' and e[1] in ('&&', '||', ','):
        yield from always(e[2], e, 2)
        return
    if k == 'tern':
        yield from always(e[1], e, 1)
        return
    for q in {'bin': (2, 3), 'un': (2,), 'post': (2,), 'cast': (2,), 'idx': (1, 2), 'mem': (2,), 'asg': (2, 3)}.get(k, ()):
        yield from always(e[q], e, q)
    if k == 'call':
        for q in range(len(e[2])):
            yield from always(e[2][q], e[2], q)


def r_untemp(root, inf, rng):
    """v = e; use(v);  ->  use(e);  when v is used nowhere else"""
    n = {}
    for h, j in every(root):
        if h[j][0] == 'id':
            n[h[j][1]] = n.get(h[j][1], 0) + 1
    c = []
    for l in lists(root):
        for i in range(len(l) - 1):
            s, t = l[i], l[i + 1]
            if s[0] == 'expr' and s[1][0] == 'asg' and s[1][1] == '=' and s[1][2][0] == 'id' and s[1][2][1] in inf.loc and \
                    n.get(s[1][2][1]) == 2 and s[1][2][1] not in inf.params and s[1][2][1] not in inf.taken and not effects(s[1][3]) and \
                    t[0] in ('expr', 'if', 'switch', 'ret'):
                for h, j in holders(t):
                    for a, b in always(h[j], h, j):
                        if a[b] == s[1][2] and not (a[0] == 'asg' and b == 2) and sum(1 for p, q in exprs(h[j], h, j) if p[q][0] in ('call', 'post')) <= (1 if h[j][0] == 'call' else 0):
                            c.append((l, i, a, b))
    if not c:
        return False
    l, i, a, b = rng.choice(c)
    v = l[i][1][2][1]
    if inf.T.wide(inf.loc[v]) and inf.T.wide(inf.T.of(l[i][1][3], inf.loc)) != inf.T.wide(inf.loc[v]):
        return False  # the variable's type did something
    if inf.loc[v] in ('char', 'short', 'unsigned char', 'unsigned short') and inf.T.of(l[i][1][3], inf.loc) != inf.loc[v]:
        return False
    a[b] = l[i][1][3]
    l.pop(i)
    for k in lists(root):
        for q, s in enumerate(k):
            if s[0] == 'decl':
                s[2] = [d for d in s[2] if d[1] != v]
        k[:] = [s for s in k if s[0] != 'decl' or s[2]]
    return True


def r_loopvar(root, inf, rng):
    """give a for loop its own counter when every use of the counter is in for loops that set it"""
    loops = [s for s in allst(root) if s[0] == 'for' and s[1] and s[1][0] == 'asg' and s[1][2][0] == 'id' and s[1][2][1] in inf.loc]
    c = []
    for s in loops:
        v = s[1][2][1]
        same = [x for x in loops if x[1][2][1] == v]
        if len(same) < 2 or v in inf.taken or v in inf.params or any(y is not x and any(z is y for z in allst(x)) for x in same for y in same):
            continue
        inside = sum(count(x, v) for x in same)
        if inside == sum(1 for h, j in every(root) if h[j] == ['id', v]):
            c.append((s, v))
    if not c:
        return False
    s, v = rng.choice(c)
    w = fresh(root, inf, v)
    for x in allst(s):
        for h, j in holders(x):
            for a, b in exprs(h[j], h, j):
                if a[b] == ['id', v]:
                    a[b] = ['id', w]
    inf.loc[w] = inf.loc[v]
    base, stars = re.match(r'(.*?)\s*(\**)$', inf.loc[v]).groups()
    top_decl(root, ['decl', base, [[stars + w, w, None]]])
    return True


def count(s, v):
    return sum(1 for x in allst(s) for h, j in holders(x) for a, b in exprs(h[j], h, j) if a[b] == ['id', v])


def r_for(root, inf, rng):
    """for <-> while, and the order in a for's header"""
    c = []
    for l in lists(root):
        for i, s in enumerate(l):
            if s[0] == 'for':
                for q in (1, 3):
                    if s[q] and s[q][0] == 'bin' and s[q][1] == ',' and indep(['expr', s[q][2]], ['expr', s[q][3]], inf.loc, inf.taken):
                        c.append(('head', l, i, q))
                if s[2] and not any(x == ['jump', 'continue'] for x in allst(s[4])) and not any(x[0] == 'decl' for x in (s[4][1] if s[4][0] == 'block' else [])):
                    c.append(('while', l, i, 0))
                if s[1]:
                    c.append(('init', l, i, 0))
    if not c:
        return False
    w, l, i, q = rng.choice(c)
    s = l[i]
    if w == 'head':
        s[q][2], s[q][3] = s[q][3], s[q][2]
    elif w == 'init':
        l.insert(i, ['expr', s[1]])
        s[1] = None
    else:
        b = s[4][1] if s[4][0] == 'block' else [s[4]]
        l[i:i + 1] = ([['expr', s[1]]] if s[1] else []) + [['while', s[2], ['block', b + ([['expr', s[3]]] if s[3] else [])]]]
    return True


def writes(sts, names):
    """does any of the statements set one of the names?"""
    for q in sts:
        for h, j in ((h, j) for x in allst(q) for a, b in holders(x) for h, j in exprs(a[b], a, b)):
            e = h[j]
            t = e[2] if e[0] in ('asg', 'post') or e[0] == 'un' and e[1] in ('++', '--', '&') else None
            if t is not None and t[0] == 'id' and t[1] in names:
                return True
    return False


def set_once(root, v):
    """how often v is assigned (declarations with a value count)"""
    n = sum(1 for x in allst(root) if x[0] == 'decl' for d in x[2] if d[1] == v and d[2] is not None)
    return n + sum(1 for h, j in every(root) if h[j][0] in ('asg', 'post') and h[j][2] == ['id', v] or
                   h[j][0] == 'un' and h[j][1] in ('++', '--', '&') and h[j][2] == ['id', v])


def r_ptr(root, inf, rng):
    """q = &a[i]; q->f  ->  a[i].f, for some or all of the uses; or the other way round"""
    c = []
    for l in lists(root):
        for k, s in enumerate(l):
            for v, e in ([(d[1], d[2]) for d in s[2] if d[2]] if s[0] == 'decl' else
                         [(s[1][2][1], s[1][3])] if s[0] == 'expr' and s[1][0] == 'asg' and s[1][1] == '=' and s[1][2][0] == 'id' else []):
                x = e[2] if e[0] == 'un' and e[1] == '&' and e[2][0] == 'idx' else ['idx', e[2], e[3]] if e[0] == 'bin' and e[1] == '+' else None
                if x is None or effects(x) or v not in inf.loc or not str(inf.loc[v]).endswith('*') or set_once(root, v) != 1 or \
                        writes(l[k + 1:], ids(x)):
                    continue
                uses = [(h, j) for t in l[k + 1:] for y in allst(t) for a, b in holders(y) for h, j in exprs(a[b], a, b)
                        if h[j][0] == 'mem' and h[j][1] == '->' and h[j][2] == ['id', v]]
                if uses:
                    c.append((x, uses))
    if c and rng.random() < .6:
        x, uses = rng.choice(c)
        pr = rng.choice((1, 1, .5, .15))
        n = 0
        for h, j in uses:
            if rng.random() < pr:
                h[j] = ['mem', '.', copy.deepcopy(x), h[j][3]]
                n += 1
        return n > 0
    c = []
    for l in lists(root):
        for k, s in enumerate(l):
            for a, b in holders(s):
                for h, j in always(a[b], a, b):
                    e = h[j]
                    if e[0] == 'mem' and e[1] == '.' and e[2][0] == 'idx' and not effects(e[2]) and s[0] != 'for' and s[0] != 'while' and s[0] != 'do':
                        t = inf.T.of(e[2], inf.loc)
                        if t and '*' not in t and '[' not in t and not writes(l[k:], ids(e[2])) and not (s[0] == 'decl'):
                            c.append((l, k, e[2], t))
    if not c:
        return False
    l, k, x, t = rng.choice(c)
    x = copy.deepcopy(x)
    v = fresh(root, inf, 'q')
    n = 0
    for q in l[k:]:
        for y in allst(q):
            for a, b in holders(y):
                for h, j in list(exprs(a[b], a, b)):
                    if h[j][0] == 'mem' and h[j][1] == '.' and h[j][2] == x and rng.random() < .9:
                        h[j] = ['mem', '->', ['id', v], h[j][3]]
                        n += 1
    if not n:
        return False
    l.insert(k, ['expr', ['asg', '=', ['id', v], ['un', '&', x]]])
    top_decl(root, ['decl', t, [['*' + v, v, None]]])
    return True


RULES = [(r_commute, 10), (r_assoc, 7), (r_const, 4), (r_asgop, 5), (r_index, 4), (r_zero, 2), (r_if, 5), (r_ternif, 2),
         (r_return, 1), (r_swapst, 12), (r_decls, 6), (r_shuffle, 5), (r_hoist, 4), (r_declinit, 4), (r_long, 3), (r_temp, 9), (r_untemp, 5), (r_loopvar, 2), (r_for, 2), (r_ptr, 7)]


class Info:
    def __init__(self, T, head, root):
        self.T, self.loc, self.params = T, {}, set()
        sig = head[head.rindex('*/') + 2:] if '*/' in head else head
        self.void = re.match(r'\s*(static )?(__inline )?void\b', sig) is not None
        m = re.search(r'\((.*)\)\s*\n\{', sig, re.S)
        for p in m[1].split(','):
            q = re.match(r'\s*((?:const |unsigned |struct )*\w+)\s*(\**)\s*(\w+)\s*$', p)
            if q:
                self.loc[q[3]] = q[1] + (' ' + q[2] if q[2] else '')
                self.params.add(q[3])
        self.taken = set()
        for s in allst(root):
            if s[0] == 'decl':
                for d, n, _ in s[2]:
                    if 'extern' in s[1]:
                        continue
                    stars = d[:len(d) - len(d.lstrip('*'))]
                    self.loc[n] = s[1].replace('static ', '').replace('register ', '') + (' ' + stars if stars else '') + '[]' * d.count('[')
                    if '(' in d:
                        self.loc[n] = '?'
        for h, j in every(root):
            e = h[j]
            if e[0] == 'un' and e[1] == '&':
                x = e[2]
                while x[0] in ('idx', 'mem') and (x[0] == 'idx' or x[1] == '.'):
                    x = x[1] if x[0] == 'idx' else x[2]
                if x[0] == 'id':
                    self.taken.add(x[1])


# ---- scoring
REG = re.compile(r'\b(e?[abcd]x|e?[sd]i|e?bp|[abcd][lh])\b')
_game = {}


def score(obj, name, va, exe):
    f = obj.func(name)
    if not f:
        return None
    code, mask, rels = obj.body(f)
    if objmatch.compare(code, mask, exe.read(va, len(code))) is None:
        return 0, 0.0
    c = bytearray(code)
    for off, _n, typ in rels:
        if typ != objmatch.IMAGE_REL_I386_REL32 and off + 4 <= len(c):
            v = int.from_bytes(c[off:off + 4], 'little') + 0x10000000
            c[off:off + 4] = (v & 0xFFFFFFFF).to_bytes(4, 'little')
    t = objmatch.table_start(c, mask, rels)
    ours = objmatch.norm(objmatch.disasm(c[:t or len(c)], va, mask))
    key = (va, len(code) + 8 if not t else t)
    if key not in _game:
        g = exe.read(va, len(code) + 32)
        tg = t and objmatch.table_start_game(g[:len(code)], va)
        n = tg or size_of(va, len(code) + 32)
        _game[key] = objmatch.norm(objmatch.disasm(g[:n], va, [False] * n))
    theirs = _game[key]
    sm = difflib.SequenceMatcher(None, ours, theirs, autojunk=False)
    rows, cost = 0, 0.0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal':
            continue
        n, m = i2 - i1, j2 - j1
        rows += max(n, m)
        cost += abs(n - m) * 1.0
        for k in range(min(n, m)):
            a, b = ours[i1 + k], theirs[j1 + k]
            cost += .6 if REG.sub('r', a) == REG.sub('r', b) else .8 if a.split(' ')[0] == b.split(' ')[0] else 1.0
    if rows == 0:  # a jump goes elsewhere
        return 1, .5
    return rows, cost


SIZES = {}


def size_of(va, most):
    """bytes of the game's function: up to the next known start, without the padding"""
    if va not in SIZES:
        exe = objmatch.Exe(R / 'original/game/Battery.exe')
        known = {int(x, 16) for x in re.findall(r'^/\* (0x4[0-9a-f]{5})[: ]', cart.SRC.read_text(), re.M)}
        nxt = min((x for x in known | set(objmatch.ghidra_starts()) if x > va), default=va + 9000)
        t = exe.read(va, nxt - va)
        n = len(t)
        while t[n - 1] == 0x90:
            n -= 1
        SIZES[va] = n
    return min(SIZES[va], most)


def shift(pre, n):
    """n declarations at the top: they move the numbers of all later symbols, which VC5's operand order follows"""
    at = pre.index('\nextern ') + 1
    return pre[:at] + ''.join(f'extern int zz_{k};\n' for k in range(n)) + pre[at:]


# ---- the search
class Search:
    def __init__(self, a, src):
        self.a, _, n = a.partition('+')
        i, j = span(src, self.a)
        self.pre, self.src0 = shift(src[:i], int(n or 0)), src[i:j]
        self.T = Types(src + (R / 'src' / 'battery.h').read_text())
        self.d = OUT / a
        self.d.mkdir(parents=True, exist_ok=True)
        shutil.copy(R / 'src' / 'battery.h', self.d)
        self.exe = objmatch.Exe(R / 'original/game/Battery.exe')
        self.name = re.search(r'(\w+)\(', self.src0[self.src0.index('*/'):])[1]
        base = self.d / 'base.c'
        best = self.d / 'best.c'
        if not base.exists() or base.read_text() != self.src0 or not best.exists():
            base.write_text(self.src0)
            best.write_text(self.src0)
        self.text = best.read_text()
        self.head, b = cparse.split(self.text)
        self.root = self.parse(b)
        self.seen = set()

    def parse(self, b):
        p = cparse.P(b, self.T.names)
        s = p.stmts()
        if p.pk() != '':
            raise cparse.Bad('trailing ' + p.pk())
        return ['block', s]

    def show(self, root):
        return ''.join(st(s) for s in root[1])

    def place(self, body):
        """the score with the function's own name at its own place"""
        return self.build([body], True)[0]

    def build(self, bodies, real=False):
        """scores of the bodies; None for one that does not compile"""
        call = lambda k: self.name if real else f'{self.name}_v{k}'
        res = [None] * len(bodies)
        live = list(range(len(bodies)))
        hd = self.head[self.head.index('*/') + 3:]
        for _ in range(8):
            if not live:
                return res
            t, line, where = [self.pre], self.pre.count('\n') + 1, []
            for k in live:
                x = re.sub(rf'\b{self.name}\b', call(k), hd) + bodies[k] + '}\n\n'
                where.append((line, k))
                line += x.count('\n')
                t.append(x)
            (self.d / 'u.c').write_text(''.join(t))
            o = self.d / 'u.obj'
            o.unlink(missing_ok=True)
            r = subprocess.run([str(R / 'tools/vc5/cl.sh'), '/nologo', '/c', '/W3', '/O2', 'u.c'], cwd=self.d, capture_output=True)
            if o.exists():
                obj = objmatch.Obj(str(o))
                for k in live:
                    res[k] = score(obj, call(k), int(self.a, 16), self.exe)
                return res
            errs = [int(x) for x in re.findall(r'u\.c\((\d+)\) : (?:fatal )?error', r.stdout.decode(errors='replace'))]
            if not errs:
                return res
            bad = {max((w for w in where if w[0] <= e), default=(0, None))[1] for e in errs}
            if None in bad:
                raise RuntimeError(f'{self.a}: the file before the function does not compile')
            live = [k for k in live if k not in bad]
        return res

    def mutate(self, root, rng):
        t = copy.deepcopy(root)
        inf = Info(self.T, self.head, t)
        done = []
        for _ in range(rng.choice((1, 1, 1, 2, 2, 3, 4))):
            f = rng.choices([r for r, _ in RULES], [w for _, w in RULES])[0]
            if f(t, inf, rng):
                done.append(f.__name__[2:])
                inf = Info(self.T, self.head, t)
        return t, done

    def run(self, until):
        rng = random.Random()
        s0 = self.place(self.show(self.root))
        if s0 is None:
            raise RuntimeError('the start does not compile')
        root0 = self.parse(cparse.split(self.src0)[1])
        b0 = self.place(self.show(root0))
        if b0 and b0[1] <= s0[1]:  # best.c is no gain at the function's own place
            s0, self.root = b0, root0
            (self.d / 'best.c').write_text(self.src0)
        best = cur = (s0, self.root)
        if s0[0] == 0:
            (self.d / 'MATCH').write_text(self.text)
            return s0, 0
        log = open(self.d / 'log.txt', 'a')
        print(time.strftime('%H:%M:%S'), 'start', s0, file=log, flush=True)
        n = stale = 0
        while time.time() < until and best[0][0]:
            c = []
            for _ in range(K * 6):
                if len(c) == K:
                    break
                m, d = self.mutate(cur[1], rng)
                b = self.show(m)
                if d and b not in self.seen:
                    self.seen.add(b)
                    c.append((m, d, b))
            if not c:
                cur = best
                stale += 1
                if stale > 400:
                    break
                continue
            res = [(s, m, d) for s, (m, d, _) in zip(self.build([b for *_, b in c]), c) if s is not None]
            n += len(res)  # scored, not generated: a run that cannot score must show it
            stale += 1
            if not res:
                continue
            s, m, d = min(res, key=lambda x: (x[0][1], len(self.show(x[1])) if x[0][1] == best[0][1] else 0))
            if s[0] == 0:  # a copy further down the file: does it also match where the function stands?
                hits = [x for x in res if x[0][0] == 0]
                one = [(self.place(self.show(x[1])), x[1], x[2]) for x in hits[:6]]
                one = [x for x in one if x[0]]
                if one and min(x[0][1] for x in one) > 0:
                    x = hits[0]
                    f = self.d / f'far{len(list(self.d.glob("far*.c")))}.c'
                    if len(list(self.d.glob('far*.c'))) < 8:
                        f.write_text(self.head + self.show(x[1]) + '}\n')
                    s, m, d = min(one, key=lambda x: x[0][1])
            if s[1] < best[0][1] and s[0]:  # the score of a copy further down the file can differ from the real place's
                s = self.place(self.show(m)) or best[0]
            if s[1] < best[0][1]:
                best = cur = (s, m)
                stale = 0
                (self.d / 'best.c').write_text(self.head + self.show(m) + '}\n')
                print(time.strftime('%H:%M:%S'), n, s, d, file=log, flush=True)
            elif s[1] <= cur[0][1] or rng.random() < .15 and s[1] <= best[0][1] + 3 + best[0][1] * .05:
                cur = (s, m)
            if stale and stale % 60 == 0:
                cur = best
        print(time.strftime('%H:%M:%S'), 'end', best[0], n, 'tried', file=log, flush=True)
        if best[0][0] == 0:
            (self.d / 'MATCH').write_text(self.head + self.show(best[1]) + '}\n')
        return best[0], n


def main():
    a = sys.argv[1:]
    opt = lambda n, d: float(a.pop(a.index(n) + 1)) if n in a else d
    minutes, slc = opt('--minutes', 60), opt('--slice', 10)
    a = [x for x in a if x not in ('--minutes', '--slice')]
    if '--apply' in a:
        a.remove('--apply')
        src = cart.SRC.read_text()
        for x in a:
            i, j = span(src, x)
            src = src[:i] + (OUT / x / 'best.c').read_text() + src[j:]
        cart.SRC.write_text(src)
        return
    if '--one' in a:
        a.remove('--one')
        os.nice(10)
        s = Search(a[0], cart.SRC.read_text())
        r, n = s.run(time.time() + minutes * 60)
        print(a[0], s.name, r, n, 'tried', flush=True)
        return
    end = time.time() + minutes * 60
    todo, run, dead = list(a), {}, set()
    while (time.time() < end and todo) or run:
        while todo and len(run) < int(os.environ.get('JOBS', 5)) and time.time() < end - 20:
            x = todo.pop(0)
            t = min(slc, (end - time.time()) / 60)
            run[x] = subprocess.Popen([sys.executable, __file__, '--one', '--minutes', f'{t:.2f}', x], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
        for x, p in list(run.items()):
            if p.poll() is not None:
                o = p.stdout.read().strip().split('\n')[-1]
                print(time.strftime('%H:%M:%S'), o[:200], flush=True)
                del run[x]
                if p.returncode == 0 and not (OUT / x / 'MATCH').exists():
                    todo.append(x)
        time.sleep(.5)


if __name__ == '__main__':
    main()
