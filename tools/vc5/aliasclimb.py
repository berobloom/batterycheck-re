#!/usr/bin/env python3
"""Which references to a struct go through the local pointer, and which are written out?

    tools/vc5/aliasclimb.py SECONDS 0xADDR[+N] 'A=>B' ['A=>B'...]

VC5 keeps `o->x` and `objects[n].x` apart, so a near miss can hang on one reference. This flips
single references between the two spellings, keeps what does not get worse and prints each new
best form with its rows. +N adds N declarations at the top of the file (symshift.py). The best body
is written to .work/aliasclimb/0xADDR/best.c. Flips only that pair: read the winner before use.
"""
import random
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import cart  # noqa: E402
import permute as p  # noqa: E402

limit, addr = float(sys.argv[1]), sys.argv[2]
addr, _, shift = addr.partition("+")
pairs = [x.split("=>") for x in sys.argv[3:]]
src = cart.SRC.read_text()
i, j = p.span(src, addr)
f = src[i:j]
k = f.index("\n{\n") + 3
e = f.rindex("}")
head, body, tail = f[:k], f[k:e], f[e:]
name = re.search(r"(\w+)\(", f[f.index("*/"):])[1]
top = src.index("\nextern ") + 1
flags = re.findall(r"^/\* cflags: (.*) \*/$", src, re.M)
flags = flags[0].split() if flags else ["/O2"]
work = p.R / ".work/aliasclimb" / addr
work.mkdir(parents=True, exist_ok=True)
shutil.copy(p.R / "src/battery.h", work)
exe = p.objmatch.Exe(p.R / "original/game/Battery.exe")

# cut the body at every place where one of the spellings stands; declarations of the pointer stay whole
words = sorted({w for q in pairs for w in q}, key=len, reverse=True)
other = {a: b for q in pairs for a, b in (q, q[::-1])}
parts = re.split("(" + "|".join(r"(?<![\w.>&])" + re.escape(w) if w[0].isalnum() else re.escape(w) for w in words) + ")", body)
sites = [n for n, x in enumerate(parts) if x in other]


def rows(state):
    text = "".join(other[x] if n in state else x for n, x in enumerate(parts))
    pre = src[:top] + "".join(f"extern int zz_{z};\n" for z in range(int(shift or 0))) + src[top:i]
    (work / "u.c").write_text(pre + head + text + tail)
    (work / "u.obj").unlink(missing_ok=True)
    subprocess.run([str(p.R / "tools/vc5/cl.sh"), "/nologo", "/c", "/W3", *flags, "u.c"], cwd=work, capture_output=True)
    if not (work / "u.obj").exists():
        return 99999, text
    s = p.score(p.objmatch.Obj(str(work / "u.obj")), name, int(addr, 16), exe)
    return (s[0] if s else 99999), text


random.seed(int(addr, 16))
end = time.time() + limit
cur, (now, text) = frozenset(), rows(frozenset())
best, seen = now, {cur: now}
print(addr, name, len(sites), "references, rows", now, flush=True)
while time.time() < end and best and len(seen) < 2 ** len(sites):
    new = cur
    for n in random.sample(sites, min(len(sites), random.choice((1, 1, 2, 2, 3)))):
        new = new ^ {n}
    if new in seen:
        if random.random() < 0.02:
            cur = random.choice([s for s, r in seen.items() if r <= best + 2])
            now = seen[cur]
        continue
    r, text = rows(new)
    seen[new] = r
    if r < best:
        best = r
        (work / "best.c").write_text(text)
        print(addr, "rows", r, "flipped", [(body[:len("".join(parts[:n]))].count("\n") + 1, parts[n]) for n in sorted(new)], flush=True)
    if r <= now or random.random() < 0.05 and r <= best + 4:
        cur, now = new, r
print(addr, "done:", len(seen), "forms, best", best, flush=True)
