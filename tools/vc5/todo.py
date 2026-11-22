#!/usr/bin/env python3
"""Pick the next game functions to write.

    tools/vc5/todo.py [MAXSIZE]        unnamed functions in the game's own code
                                       (below zlib, 0x42aee0), smallest first
    tools/vc5/todo.py -d 0xVA...       disassembly of each, to the next start,
                                       strings and names shown for addresses

Starts: Ghidra's dump plus 16-aligned addresses after padding/ret (objmatch.py)
bound the sizes; only starts that Ghidra found, or that a call or a stored
pointer reaches, are listed (a padded start alone can be mid-function).
A size is up to the next start of either kind: check the disassembly.
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from objmatch import Exe, ROOT, ghidra_starts, names, padded_starts  # noqa: E402

GAME_END = 0x42AEE0


def referenced(exe):
    """Addresses in .text that a call rel32 targets or a 4-byte value points to
    (function pointers): real starts, unlike some padded_starts."""
    text = exe.read(0x401000, 0x445C2C - 0x401000)
    out = set()
    for i in range(len(text) - 4):
        if text[i] == 0xE8:
            t = 0x401000 + i + 5 + int.from_bytes(text[i + 1:i + 5], "little", signed=True)
            if 0x401000 <= t < 0x445C2C and t % 16 == 0:
                out.add(t)
        v = int.from_bytes(text[i:i + 4], "little")
        if 0x401000 <= v < 0x445C2C and v % 16 == 0:
            out.add(v)
    return out


def starts(exe):
    return sorted(set(ghidra_starts()) | set(padded_starts(exe)))


def size_of(st, va):
    i = st.index(va)
    return (st[i + 1] if i + 1 < len(st) else va + 16) - va


def show(exe, va, st, known):
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    import re
    cs = Cs(CS_ARCH_X86, CS_MODE_32)
    rev = {v: k for k, v in known.items()}
    end = st[st.index(va) + 1] if va in st else va + 64
    # starts inside the function (switch case targets) are not its end:
    # take the first later start with padding (or a named start) before it
    for nxt in (x for x in st if x > va):
        if nxt in rev or exe.read(nxt - 1, 1) in (b"\x90", b"\xcc"):
            end = nxt
            break
    # extend over false starts: keep going while the previous byte is not padding
    # read to the next start (plus slack for false starts), not a fixed
    # window: a fixed 0x400 cut 0x404250 (2.5 KB) off with no warning
    data = exe.read(va, max(end - va, 0) + 0x400)
    print(f"== {va:#x} {rev.get(va, '')}")
    for ins in cs.disasm(data, va):
        if ins.address >= end and exe.read(ins.address - 1, 1) in (b"\x90", b"\xcc"):
            break
        if ins.mnemonic == "nop":
            continue
        text = f"{ins.mnemonic} {ins.op_str}"
        notes = []
        for m in re.findall(r"0x[0-9a-f]{6}", ins.op_str):
            a = int(m, 16)
            if a in rev:
                notes.append(rev[a])
            elif 0x446000 <= a < 0x4dd000:
                s = exe.cstring(a)
                if s and len(s) > 3 and all(32 <= c < 127 or c in (9, 10, 13) for c in s):
                    notes.append(repr(s.decode()[:60]))
        print(f"  {ins.address:#x}  {text:<44}{'; ' + ', '.join(notes) if notes else ''}")
        if ins.address >= end + 0x200:
            break


def main(a):
    exe = Exe(ROOT / "original" / "game" / "Battery.exe")
    st = starts(exe)
    known = names()
    if a and a[0] == "-d":
        for x in a[1:]:
            show(exe, int(x, 16), st, known)
        return 0
    maxsize = int(a[0]) if a else 128
    named = set(known.values())
    real = set(ghidra_starts()) | referenced(exe)
    rows = [(size_of(st, v), v) for v in st if v < GAME_END and v not in named and v in real]
    rows = [r for r in rows if r[0] <= maxsize]
    for size, v in sorted(rows):
        print(f"{v:#x} {size}")
    print(f"# {len(rows)} unnamed starts up to {maxsize} bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
