#!/usr/bin/env python3
"""Do the near misses refer to the same addresses and strings as the game?

    tools/vc5/nearrefs.py [NAME...]

`objmatch.py --diff` masks relocated fields and `hybrid.py` checks them for matched functions only,
so a wrong global in a near miss shows up nowhere (fn_4106a0 compared a level's magic with the wrong
address: the hybrid called every level damaged). For each DIFFER of the last src/check.sh run this
prints the addresses and string literals our code uses and the game's function does not (`ours`),
and the other way round (`game`; numbers that only look like addresses can end up here).
Exit status 1 when something is reported under `ours`.
"""
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import capstone  # noqa: E402
import objmatch as o  # noqa: E402
from hybrid import EXE, SRC, checked, imports, plain  # noqa: E402


def main(only):
    import pefile
    ex, known, iat, funcs = o.Exe(EXE), o.names(), imports(pefile.PE(str(EXE))), checked()
    at = {v: k for k, v in known.items()}
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    top = ex.base + ex.pe.OPTIONAL_HEADER.SizeOfImage

    def target(sym):
        if sym.startswith("__imp__"):
            return iat.get(plain(sym[6:]))
        if sym in funcs:
            return funcs[sym][0]
        for n in (plain(sym), sym):
            if n in known:
                return known[n]
        m = re.search(r"_([0-9a-f]{6})$", plain(sym))
        return int(m[1], 16) if m else None

    found = 0
    for ob in [o.Obj(p) for p in sorted(SRC.glob("*.OBJ"))]:
        for f in ob.functions:
            va, status = funcs.get(f["name"], (0, ""))
            if status != "DIFFER" or (only and plain(f["name"]) not in only):
                continue
            code, _, rels = ob.body(f)
            ours, texts = {}, {}
            for off, sym, typ in rels:
                add = struct.unpack_from("<I", code, off)[0] if typ != o.IMAGE_REL_I386_REL32 else 0
                if sym.startswith(("$SG", "??_C@")):
                    texts[ob.literal(sym)] = add
                elif not sym.startswith("$"):
                    t = target(sym)
                    ours[(t + add) & 0xFFFFFFFF if t is not None else sym] = sym
            game, end = set(), max([len(code)] + [0]) + 48
            for i in md.disasm(ex.read(va, end), va):
                for m in re.finditer(r"0x([0-9a-f]{6})\b", i.op_str):
                    v = int(m[1], 16)
                    inside = va <= v < va + end
                    if ex.base + 0x1000 <= v < top and not (inside and i.mnemonic[0] == "j"):
                        game.add(v)
            strings = {ex.cstring(v) for v in game}
            bad = [f"{k:#x} {s}" if isinstance(k, int) else f"unresolved {s}" for k, s in ours.items() if k not in game]
            bad += [repr(t) for t, add in texts.items() if t is not None and t not in strings
                    and not any(x and t.endswith(x) for x in strings if add or len(x) > 3)]
            extra = [f"{v:#x} {at.get(v, '')}".strip() for v in sorted(game - set(ours))
                     if v in at or v - 1 in at]
            if bad:
                found += 1
                print(f"{va:#x} {plain(f['name'])}\n    ours: " + "; ".join(bad))
                if extra:
                    print("    game: " + "; ".join(extra[:12]))
    print(f"{found} near misses with an address or string the game's function does not use")
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
