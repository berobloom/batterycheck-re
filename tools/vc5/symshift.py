#!/usr/bin/env python3
"""Which near misses depend on how many symbols stand before them in the file?

    tools/vc5/symshift.py [N...]

VC5's operand order and register choice follow symbol numbers. This compiles src/battery.c with N
declarations added at its top (default: residues 0..7 in 16 blocks of 32) and prints, for each near
miss, its rows now, its best rows and the first N that give them. Needs a finished src/check.sh run.
Search one with `permute.py 0xADDR+N`; when it matches, move the function (or a declaration) so that
it has that many symbols before it.
"""
import re
import shutil
import subprocess
import sys
from multiprocessing import Pool
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import cart  # noqa: E402
import permute as p  # noqa: E402
from hybrid import checked  # noqa: E402

SRC, NEAR = cart.SRC.read_text(), {k: v[0] for k, v in checked().items() if v[1] == "DIFFER"}
FLAGS = (re.findall(r"^/\* cflags: (.*) \*/$", SRC, re.M) or ["/O2"])[0].split()


def one(n):
    d = p.R / ".work/symshift" / str(n)
    d.mkdir(parents=True, exist_ok=True)
    shutil.copy(p.R / "src/battery.h", d)
    (d / "u.c").write_text(p.shift(SRC, n))
    (d / "u.obj").unlink(missing_ok=True)
    subprocess.run([str(p.R / "tools/vc5/cl.sh"), "/nologo", "/c", "/W3", *FLAGS, "u.c"], cwd=d, capture_output=True)
    if not (d / "u.obj").exists():
        return n, {}
    obj, exe = p.objmatch.Obj(str(d / "u.obj")), p.objmatch.Exe(p.R / "original/game/Battery.exe")
    return n, {k: (p.score(obj, k, va, exe) or (99999,))[0] for k, va in NEAR.items()}


def main():
    ns = sorted({0, *map(int, sys.argv[1:])}) if sys.argv[1:] else [b * 32 + r for b in range(16) for r in range(8)]
    with Pool(5) as pool:
        res = dict(pool.imap_unordered(one, ns, 1))
    if not res[0]:
        sys.exit("src/battery.c does not compile")
    rows = []
    for k, va in NEAR.items():
        best = min(r[k] for r in res.values() if r)
        rows.append((best, res[0][k], va, k, [n for n in ns if res[n] and res[n][k] == best]))
    for best, now, va, k, at in sorted(rows):
        print(f"{va:#x} {k:28} now {now:4} best {best:4}  " + ("any" if len(at) == len(ns) else f"{len(at)} of {len(ns)}: {at[:10]}"))


if __name__ == "__main__":
    main()
