#!/usr/bin/env python3
"""Score many spellings of one function in one go.

    tools/vc5/variants.py FUNC 0xADDR VARIANTS.py

VARIANTS.py is Python run with `src` (src/battery.c's text) and an empty dict
`V`; it fills V[name] = a full copy of battery.c with one spelling changed.
Each copy is compiled in its own folder .work/variants/<VARIANTS>/<name>
(/O2, battery.h beside it) and compared with the game: the zero register in
the first 14 instructions (open-questions.md 7) and the differing-row count of
`objmatch.py --diff`. Apply the winner to src/battery.c and run src/check.sh:
the whole file, since a change can move other functions (GOTCHAS). JOBS=N sets
how many compile at once (default 4).
"""
import os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, 'tools/vc5')
from objmatch import Obj
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
func, addr, vfile = sys.argv[1], sys.argv[2], sys.argv[3]
src = open('src/battery.c').read()
V = {}
exec(open(vfile).read(), {'src': src, 'V': V})
base = os.path.abspath('.work/variants/' + os.path.basename(vfile).replace('.py', ''))


def score(item):
    k, t = item
    d = f'{base}/{k}'
    os.makedirs(d, exist_ok=True)
    open(f'{d}/battery.c', 'w').write(t)
    if os.path.exists(f'{d}/battery.obj'):  # never score an earlier run's object
        os.remove(f'{d}/battery.obj')
    subprocess.run(['cp', 'src/battery.h', d])
    subprocess.run(f'cd {d} && {os.path.abspath("tools/vc5/cl.sh")} /nologo /c /W3 /O2 battery.c > build.log 2>&1', shell=True)
    try:
        o = Obj(f'{d}/battery.obj'); f = o.func(func); code, _, _ = o.body(f)
    except BaseException:
        return f'{k} ERROR ' + '; '.join([x for x in open(f'{d}/build.log').read().splitlines() if 'error' in x][:3])
    z = [i.op_str for i in list(Cs(CS_ARCH_X86, CS_MODE_32).disasm(code, 0))[:14]
         if i.mnemonic == 'xor' and i.op_str.split(',')[0] in ('ebx', 'ebp', 'esi', 'edi')]
    r = subprocess.run(['.work/venv/bin/python', 'tools/vc5/objmatch.py', '--diff', f'{d}/battery.obj', func, addr],
                       capture_output=True, text=True).stdout.strip().splitlines()[-1]
    return f'{k:12} zero={z} {r}'


with ThreadPoolExecutor(int(os.environ.get('JOBS', 4))) as ex:
    for line in ex.map(score, V.items()):
        print(line, flush=True)
