#!/usr/bin/env python3
"""Undo every change in a permuter result that its score does not need.

    tools/vc5/permmin.py 0xADDR [--file best.c] [--apply]

Compares .work/permute/0xADDR/best.c (or MATCH) with src/battery.c hunk by hunk, puts back each hunk
that does not make the score worse, and prints the score and what is left as a diff (--apply writes it
to the source). Read what is left for its meaning: a better score is not proof of the same behaviour.
"""
import argparse
import difflib
import re
import shutil
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import cart  # noqa: E402
import cparse  # noqa: E402
import permute as p  # noqa: E402


def search(src, addr, tag):
    """(start, body start, body end, a Search that can build) for the function at addr"""
    addr, _, n = addr.partition("+")
    i, j = p.span(src, addr)
    f = src[i:j]
    k = f.index("\n{\n") + 3
    s = p.Search.__new__(p.Search)
    s.a, s.pre, s.head = addr, p.shift(src[:i], int(n or 0)), f[:k]
    s.d = p.R / ".work/permute" / (addr + ("+" + n if n else "")) / tag
    s.d.mkdir(parents=True, exist_ok=True)
    shutil.copy(p.R / "src/battery.h", s.d)
    s.exe = p.objmatch.Exe(p.R / "original/game/Battery.exe")
    s.name = re.search(r"(\w+)\(", s.head[s.head.index("*/"):])[1]
    return i, i + k, i + f.rindex("}"), s


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("addr")
    ap.add_argument("--file")
    ap.add_argument("--apply", action="store_true")
    a = ap.parse_args()
    src = cart.SRC.read_text()
    _, k, e, s = search(src, a.addr, "min")
    d = p.R / ".work/permute" / a.addr
    g = Path(a.file or (d / "MATCH" if (d / "MATCH").exists() else d / "best.c")).read_text()
    g = g[g.index("\n{\n") + 3:g.rindex("}")]
    names = p.Types(src + (p.R / "src/battery.h").read_text()).names

    def lines(t):
        return "".join(cparse.st(q) for q in cparse.P(t, names).stmts()).splitlines(True)
    base, cur = lines(src[k:e]), lines(g)
    r = [s.place("".join(base)), s.place("".join(cur))]
    print("source", r[0], "result", r[1])
    score = r[1]
    if score is None:
        sys.exit("the result does not compile")
    for _ in range(60):
        ops = [o for o in difflib.SequenceMatcher(None, cur, base, False).get_opcodes() if o[0] != "equal"]
        # whole hunks, then single lines of equal-sized ones
        ops = [(x[1], x[2], x[3], x[4]) for x in ops] + \
              [(x[1] + n, x[1] + n + 1, x[3] + n, x[3] + n + 1) for x in ops
               if x[2] - x[1] == x[4] - x[3] > 1 for n in range(x[2] - x[1])]
        c = [cur[:i1] + base[j1:j2] + cur[i2:] for i1, i2, j1, j2 in ops][:40]
        ok = [(q[1], x) for q, x in zip(s.build(["".join(x) for x in c]), c) if q and q[1] <= score[1] and q[0] <= score[0]] if c else []
        if not ok:
            break
        ok = [x for _, x in sorted(ok, key=lambda q: q[0])]
        nxt = next((x for x in ok if (s.place("".join(x)) or (99, 99)) <= score), None)
        if nxt is None:
            break
        cur = nxt
    final = s.place("".join(cur))
    print("reduced", final)
    print("".join(difflib.unified_diff(base, cur, n=1)))
    if a.apply and final and final <= score:
        if cart.SRC.read_text() != src:
            sys.exit("src/battery.c changed meanwhile: not written")
        cart.SRC.write_text(src[:k] + "".join(cur) + src[e:])


if __name__ == "__main__":
    main()
