#!/usr/bin/env python3
"""shape.py OBJ FUNC 0xADDR: a near miss's differences in structure only.

Aligns our code with the game's after masking register names and stack slots, and prints what is
still different: a missing copy, another evaluation order, a merged branch. The last line is the
count. A right change to the C can raise objmatch's row count (every register after it moves) while
this count falls (fn_416fa0, fn_407cc0, 2026-12-26). Run from the repository root:
  tools/vc5/shape.py .work/src/BATTERY.OBJ fn_407cc0 0x407cc0
"""
import sys,subprocess,re,difflib
o=subprocess.run([sys.executable,'tools/vc5/objmatch.py','--diff',*sys.argv[1:4]],capture_output=True,text=True).stdout.split('\n')
A=[];B=[]
for l in o:
    if l[:1] not in '* ' or '|' not in l: continue
    a,_,g=l[2:].partition(' | '); a=a.split('|')[0].strip(); g=g.strip()
    if a: A.append(a)
    if g: B.append(g)
def m(s):
    s=s.replace('dword ptr ',''); s=re.sub(r'\[esp( \+ 0x[0-9a-f]+)?\]','[S]',s)
    s=re.sub(r'\b(e[abcd]x|esi|edi|ebp)\b','R',s); return re.sub(r'\b[abcd][lh]\b','B',s)
MA=[m(x) for x in A]; MB=[m(x) for x in B]
n=0
for t,i,j,k,l in difflib.SequenceMatcher(None,MA,MB,False).get_opcodes():
    if t=='equal': continue
    n+=max(j-i,l-k); print(f'-- ours {i}-{j} game {k}-{l}')
    for q in range(max(j-i,l-k)): print('  %-44s| %s'%((A[i+q] if i+q<j else '').replace('dword ptr ',''),(B[k+q] if k+q<l else '').replace('dword ptr ','')))
print(n,'structural rows')
