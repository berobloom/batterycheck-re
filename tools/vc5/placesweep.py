#!/usr/bin/env python3
"""Does a function's code depend on where it stands in src/battery.c?

    tools/vc5/placesweep.py FUNC 0xADDR [LAST]

Moves FUNC (its address comment and body) to just after each of the LAST
(default 20) functions defined before it in src/battery.c, compiles every
copy in .work/placesweep/FUNC/<after>/ and prints FUNC's differing-row
count for each position. VC5's register choices and call order follow what
comes before a function, not only the number of declarations (GOTCHAS:
position in the file). The function must not need a declaration that stands
between its old and new place (declare it inside the function then).
Moving a function moves the count for every function after it: apply the
winner to src/, run src/check.sh, and repair what broke with declsweep.py.
"""
import os
import re
import subprocess
import sys

func, addr = sys.argv[1], sys.argv[2]
last = int(sys.argv[3]) if len(sys.argv) > 3 else 20
src = open('src/battery.c').read()
start = re.search(r'^/\* %s[: ]' % addr, src, re.M).start()  # as src/check.sh finds it
fdef = re.search(r'\n[a-z][^\n;]*\b%s\([^)]*\)\n\{' % func, src[start:])
end = src.index('\n}\n', start + fdef.start()) + 3
blk = src[start:end]
rest = src[:start] + src[end:]
ends = [m.end() for m in re.finditer(r'\n}\n', rest[:start])]
base = os.path.abspath('.work/placesweep/' + func)
res = []
for e in ends[-last:] + [None]:
    if e is None:
        name, text = 'here', src
    else:
        names = re.findall(r'\n(?:[a-z][^\n(;]*?) \**(\w+)\([^;]*?\)\n\{', rest[:e])
        name = names[-1] if names else 'e%d' % e
        text = rest[:e] + '\n' + blk + rest[e:]
    d = os.path.join(base, name)
    os.makedirs(d, exist_ok=True)
    open(os.path.join(d, 'battery.c'), 'w').write(text)
    open(os.path.join(d, 'battery.h'), 'w').write(open('src/battery.h').read())
    obj = os.path.join(d, 'battery.obj')
    if os.path.exists(obj):
        os.remove(obj)
    subprocess.run(f'cd {d} && {os.path.abspath("tools/vc5/cl.sh")} /nologo /c /W3 /O2 battery.c > build.log 2>&1',
                   shell=True)
    if not os.path.exists(obj):
        res.append((name, 'compile failed'))
        continue
    r = subprocess.run([sys.executable, 'tools/vc5/objmatch.py', '--diff', obj, '_' + func, addr],
                       capture_output=True, text=True).stdout.strip().splitlines()
    res.append((name, r[-1] if r else '?'))
for name, r in res:
    print('%-18s %s' % ('after ' + name if name != 'here' else '(where it is)', r))
