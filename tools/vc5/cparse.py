"""A small parser and printer for the C in src/battery.c's functions (for permute.py).

Expressions are lists: ['id', name] ['num', t] ['str', t] ['bin', op, a, b] ['un', op, a]
['post', op, a] ['cast', type, a] ['idx', a, b] ['mem', '.'|'->', a, field] ['call', f, args]
['tern', c, a, b] ['asg', op, a, b] ['raw', t]. Statements: ['block', [s...]] ['expr', e]
['if', c, s, else|None] ['while', c, s] ['do', s, c] ['for', i, c, n, s] ['ret', e|None]
['jump', text] ['label', name] ['case', text] ['switch', c, s] ['decl', type, [[declarator, name, init|None]...]]
['note', comment] ['blank'] ['empty']
"""
import re

TOK = re.compile(r'''(?P<ws>[ \t\r]+)|(?P<nl>\n)|(?P<com>/\*.*?\*/)|(?P<str>"(?:\\.|[^"\\])*")|(?P<chr>'(?:\\.|[^'\\])*')
|(?P<num>0[xX][0-9a-fA-F]+[uUlL]*|\d+[uUlL]*)|(?P<id>[A-Za-z_]\w*)
|(?P<op><<=|>>=|\.\.\.|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|[-+*/%&|^~!<>=?:;,.(){}\[\]])''', re.S | re.X)
BASE = set('const unsigned signed int char short long void struct static extern volatile register float double'.split())
PREC = {'*': 10, '/': 10, '%': 10, '+': 9, '-': 9, '<<': 8, '>>': 8, '<': 7, '>': 7, '<=': 7, '>=': 7,
        '==': 6, '!=': 6, '&': 5, '^': 4, '|': 3, '&&': 2, '||': 1}
ASG = {'=', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>='}


def typedefs(src):
    t = set(re.findall(r'^\} \*?(\w+);', src, re.M)) | set(re.findall(r'^typedef [^{;(]*?(\w+);', src, re.M))
    return t | BASE | set('HWND HDC HMENU HKEY HANDLE HMODULE HLOCAL HBITMAP HPALETTE HHOOK HGDIOBJ DWORD WORD BYTE BOOL UINT LONG '
                          'LPARAM WPARAM LRESULT RECT MSG POINT GUID FILE size_t LPSTR LPCSTR HINSTANCE WNDCLASSA '
                          'WNDCLASS LPTOP_LEVEL_EXCEPTION_FILTER OSVERSIONINFO OSVERSIONINFOA CONTEXT EXCEPTION_RECORD EXCEPTION_POINTERS DRAWITEMSTRUCT MENUITEMINFO MENUITEMINFOA MINMAXINFO HRGN HICON SYSTEMTIME LARGE_INTEGER MEMORYSTATUS CRITICAL_SECTION BITMAPINFO PAINTSTRUCT HRESULT RGBQUAD PALETTEENTRY LOGPALETTE'.split())


class Bad(Exception):
    pass


ASM = {}  # asm__N -> the text of an __asm block


def hide_asm(text):
    """an __asm { } block becomes the call asm__N(&a, &b): never moved, and what it names counts as written"""
    def f(m):
        name = next((k for k, v in ASM.items() if v == m[0]), None) or f'asm__{len(ASM)}'
        ASM[name] = m[0]
        rest = set(re.findall(r'[A-Za-z_]\w*', re.sub(r'__asm\s*\{[^}]*\}', '', text)))
        used = [w for w in dict.fromkeys(re.findall(r'[A-Za-z_]\w*', m[0])) if w in rest and w != '__asm']
        return f'{name}(' + ', '.join('&' + w for w in used) + ');'
    return re.sub(r'__asm\s*\{[^}]*\}', f, text)


class P:
    def __init__(self, text, types):
        text = hide_asm(text)
        self.types, self.t = types, []
        i = 0
        nl = 0
        while i < len(text):
            m = TOK.match(text, i)
            if not m:
                raise Bad('token at ' + text[i:i + 20])
            k = m.lastgroup
            if k == 'nl':
                nl += 1
            elif k != 'ws':
                self.t.append((k, m[0], nl))
                nl = 0
            i = m.end()
        self.t.append(('end', '', 0))
        self.i = 0

    def pk(self, o=0):
        return self.t[min(self.i + o, len(self.t) - 1)][1]

    def kind(self, o=0):
        return self.t[min(self.i + o, len(self.t) - 1)][0]

    def nx(self):
        while self.kind() == 'com':  # a comment inside an expression is dropped
            self.i += 1
        v = self.pk()
        self.i += 1
        return v

    def eat(self, v):
        got = self.nx()
        if got != v:
            raise Bad(f'want {v!r}, got {got!r} before {" ".join(x[1] for x in self.t[self.i:self.i + 6])}')

    def typename(self, o=0):
        return self.kind(o) == 'id' and self.pk(o) in self.types

    # expressions
    def expr(self):
        a = self.assign()
        while self.pk() == ',':
            self.nx()
            a = ['bin', ',', a, self.assign()]
        return a

    def assign(self):
        a = self.tern()
        if self.pk() in ASG:
            op = self.nx()
            return ['asg', op, a, self.assign()]
        return a

    def tern(self):
        c = self.binary(1)
        if self.pk() == '?':
            self.nx()
            a = self.expr()
            self.eat(':')
            return ['tern', c, a, self.tern()]
        return c

    def binary(self, p):
        a = self.unary()
        while PREC.get(self.pk(), 0) >= p:
            op = self.nx()
            a = ['bin', op, a, self.binary(PREC[op] + 1)]
        return a

    def paren_text(self):
        """the text of a bracketed group, the opening one already eaten"""
        out, d = [], 1
        while True:
            v = self.nx()
            if v == '':
                raise Bad('eof')
            d += (v == '(') - (v == ')')
            if d == 0:
                return re.sub(r'\( ', '(', re.sub(r' ([),])', r'\1', ' '.join(out))).replace('* *', '**').replace('* *', '**').replace('* )', '*)')
            out.append(v)

    def unary(self):
        while self.kind() == 'com':
            self.i += 1
        v = self.pk()
        if v in ('-', '!', '~', '*', '&', '+', '++', '--'):
            self.nx()
            return ['un', v, self.unary()]
        if v == 'sizeof':
            self.nx()
            if self.pk() == '(':
                self.nx()
                return ['raw', 'sizeof(' + self.paren_text() + ')']
            raise Bad('sizeof')
        if v == '(' and self.typename(1):
            self.nx()
            t = self.paren_text()
            return ['cast', t, self.unary()]
        return self.postfix()

    def postfix(self):
        k, v = self.kind(), self.nx()
        if v == '(':
            a = self.expr()
            self.eat(')')
        elif k in ('num', 'chr'):
            a = ['num', v]
        elif k == 'str':
            while self.kind() == 'str':
                v += ' ' + self.nx()
            a = ['str', v]
        elif k == 'id':
            a = ['id', v]
        else:
            raise Bad(f'primary {v!r}')
        while True:
            v = self.pk()
            if v == '[':
                self.nx()
                a = ['idx', a, self.expr()]
                self.eat(']')
            elif v == '(':
                self.nx()
                args = []
                while self.pk() != ')':
                    if self.typename() :
                        raise Bad('type argument')
                    args.append(self.assign())
                    if self.pk() == ',':
                        self.nx()
                self.nx()
                a = ['call', a, args]
            elif v in ('.', '->'):
                self.nx()
                a = ['mem', v, a, self.nx()]
            elif v in ('++', '--'):
                self.nx()
                a = ['post', v, a]
            else:
                return a

    # statements
    def stmts(self):
        out = []
        while self.pk() not in ('}', ''):
            if out and self.t[self.i][2] > 1:
                out.append(['blank'])
            out.append(self.stmt())
        return out

    def stmt(self):
        if self.kind() == 'com':
            v = self.pk()
            self.i += 1
            return ['note', v]
        v = self.pk()
        if v == '{':
            self.nx()
            b = self.stmts()
            self.eat('}')
            return ['block', b]
        if v == ';':
            self.nx()
            return ['empty']
        if v == 'if':
            self.nx(); self.eat('(')
            c = self.expr(); self.eat(')')
            a = self.stmt()
            e = None
            save = self.i
            while self.kind() == 'com':
                self.i += 1
            if self.pk() == 'else':
                self.nx()
                e = self.stmt()
            else:
                self.i = save
            return ['if', c, a, e]
        if v == 'while':
            self.nx(); self.eat('(')
            c = self.expr(); self.eat(')')
            return ['while', c, self.stmt()]
        if v == 'do':
            self.nx()
            s = self.stmt()
            self.eat('while'); self.eat('(')
            c = self.expr(); self.eat(')'); self.eat(';')
            return ['do', s, c]
        if v == 'for':
            self.nx(); self.eat('(')
            a = None if self.pk() == ';' else self.expr()
            self.eat(';')
            c = None if self.pk() == ';' else self.expr()
            self.eat(';')
            n = None if self.pk() == ')' else self.expr()
            self.eat(')')
            return ['for', a, c, n, self.stmt()]
        if v == 'switch':
            self.nx(); self.eat('(')
            c = self.expr(); self.eat(')')
            return ['switch', c, self.stmt()]
        if v == 'case':
            self.nx()
            e = self.binary(1)
            self.eat(':')
            return ['case', 'case ' + ex(e) + ':']
        if v == 'default' and self.pk(1) == ':':
            self.nx(); self.nx()
            return ['case', 'default:']
        if v == 'return':
            self.nx()
            e = None if self.pk() == ';' else self.expr()
            self.eat(';')
            return ['ret', e]
        if v in ('break', 'continue'):
            self.nx(); self.eat(';')
            return ['jump', v]
        if v == 'goto':
            self.nx()
            l = self.nx(); self.eat(';')
            return ['jump', 'goto ' + l]
        if self.kind() == 'id' and self.pk(1) == ':' and self.pk(2) != ':':
            self.nx(); self.nx()
            return ['label', v]
        if v == '__asm':
            raise Bad('asm')
        if self.typename():
            return self.decl()
        e = self.expr()
        self.eat(';')
        return ['expr', e]

    def decl(self):
        t = []
        while self.typename():
            t.append(self.nx())
            if t[-1] == 'struct':
                t.append(self.nx())
        out = []
        while True:
            d, depth = [], 0
            while depth or self.pk() not in (',', ';', '='):
                v = self.nx()
                if v == '':
                    raise Bad('eof in declaration')
                depth += (v in '([') - (v in ')]')
                d.append(v)
            name = next((x for x in d if re.match(r'[A-Za-z_]', x) and x not in self.types and not x.startswith('__')), None)
            if not name:
                raise Bad('declarator')
            txt = re.sub(r'\s*([][(),.])\s*', r'\1', ' '.join(d)).replace('* ', '*').replace(',', ', ')
            init = None
            if self.pk() == '=':
                self.nx()
                if self.pk() == '{':
                    j, depth, parts = self.i, 0, []
                    while True:
                        v = self.nx()
                        depth += (v == '{') - (v == '}')
                        parts.append(v)
                        if depth == 0:
                            break
                    init = ['raw', ' '.join(parts).replace(' ,', ',')]
                else:
                    init = self.assign()
            out.append([txt, name, init])
            if self.nx() == ';':
                return ['decl', ' '.join(t), out]


def prec(e):
    k = e[0]
    if k == 'bin':
        return 0 if e[1] == ',' else PREC[e[1]] + 2
    return {'asg': 1, 'tern': 2, 'un': 13, 'cast': 13}.get(k, 15)


def ex(e, p=0):
    k = e[0]
    if k in ('id', 'num', 'str', 'raw'):
        s = e[1]
    elif k == 'bin':
        q = prec(e)
        op = e[1]
        a, b = ex(e[2], q), ex(e[3], q + 1)
        if op in ('<<', '>>', '&', '^', '|', '&&', '||'):  # the brackets cl /W3 and people like to see
            for i, x in ((0, e[2]), (1, e[3])):
                if x[0] == 'bin' and x[1] not in (',', op) and not (op in ('&&', '||') and x[1] not in ('&&', '&', '|', '^', '<<', '>>')) and prec(x) >= q + i:
                    if i:
                        b = '(' + ex(x) + ')'
                    else:
                        a = '(' + ex(x) + ')'
        s = f'{a}, {b}' if op == ',' else f'{a} {op} {b}'
    elif k == 'un':
        a = ex(e[2], 13)
        s = e[1] + (' ' if a[:1] == e[1][:1] and e[1] in '-+&' else '') + a
    elif k == 'post':
        s = ex(e[2], 15) + e[1]
    elif k == 'cast':
        s = f'({e[1]}){ex(e[2], 13)}'
    elif k == 'idx':
        s = f'{ex(e[1], 15)}[{ex(e[2])}]'
    elif k == 'mem':
        s = ex(e[2], 15) + e[1] + e[3]
    elif k == 'call':
        s = ex(e[1], 15) + '(' + ', '.join(ex(x, 1) for x in e[2]) + ')'
    elif k == 'tern':
        s = f'{ex(e[1], 3)} ? {ex(e[2])} : {ex(e[3], 2)}'
    elif k == 'asg':
        s = f'{ex(e[2], 13)} {e[1]} {ex(e[3], 1)}'
    else:
        raise Bad(k)
    return f'({s})' if prec(e) < p else s


def st(s, d=1):
    """the statement's lines at indent d"""
    I, k = '    ' * d, s[0]

    def sub(x, tail=''):
        if x[0] == 'block':
            return ' {\n' + ''.join(st(y, d + 1) for y in x[1]) + I + '}'
        return '\n' + st(x, d + 1).rstrip('\n')
    if k == 'block':
        return I + '{\n' + ''.join(st(x, d + 1) for x in s[1]) + I + '}\n'
    if k == 'expr':
        if s[1][0] == 'call' and s[1][1][0] == 'id' and s[1][1][1] in ASM:
            return I + ASM[s[1][1][1]] + '\n'
        return f'{I}{ex(s[1])};\n'
    if k == 'if':
        inner = s[2]
        if s[3] is not None and dangling(inner):
            inner = ['block', [inner]]
        t = f'{I}if ({ex(s[1])})' + sub(inner)
        if s[3] is not None:
            t += ' else' if inner[0] == 'block' else f'\n{I}else'
            t += ' ' + st(s[3], d).lstrip().rstrip('\n') if s[3][0] == 'if' else sub(s[3])
        return t + '\n'
    if k == 'while':
        return f'{I}while ({ex(s[1])})' + sub(s[2]) + '\n'
    if k == 'do':
        b = s[1] if s[1][0] == 'block' else ['block', [s[1]]]
        return f'{I}do' + sub(b) + f' while ({ex(s[2])});\n'
    if k == 'for':
        a, c, n = ('' if x is None else ex(x) for x in s[1:4])
        return f'{I}for ({a};{" " + c if c else ""};{" " + n if n else ""})' + sub(s[4]) + '\n'
    if k == 'switch':
        return f'{I}switch ({ex(s[1])}) {{\n' + ''.join(st(x, d if x[0] == 'case' else d + 1) for x in s[2][1]) + f'{I}}}\n'
    if k == 'ret':
        return f'{I}return{"" if s[1] is None else " " + ex(s[1])};\n'
    if k == 'jump':
        return f'{I}{s[1]};\n'
    if k == 'label':
        return f'{s[1]}:\n'
    if k == 'case':
        return f'{I}{s[1]}\n'
    if k == 'decl':
        return f'{I}{s[1]} ' + ', '.join(x + ('' if i is None else ' = ' + ex(i, 1)) for x, _, i in s[2]) + ';\n'
    if k == 'note':
        return f'{I}{s[1]}\n'
    if k == 'blank':
        return '\n'
    if k == 'empty':
        return f'{I};\n'
    raise Bad(k)


def dangling(s):
    while True:
        if s[0] == 'if':
            if s[3] is None:
                return True
            s = s[3]
        elif s[0] == 'while':
            s = s[2]
        elif s[0] == 'for':
            s = s[4]
        else:
            return False


def split(func):
    """(head up to and with the opening brace line, body statements' text)"""
    i = func.index('\n{\n') + 3
    return func[:i], func[i:func.rindex('}')]
