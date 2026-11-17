#!/usr/bin/env python3
"""Which functions of a COFF static library (.LIB) occur in Battery.exe.

    tools/vc5/libmatch.py LIB.LIB [LIB2.LIB ...]       counts per library
    tools/vc5/libmatch.py -l LIB.LIB                    every found function with its address
    tools/vc5/libmatch.py -m LIBA.LIB LIBB.LIB          functions found from one library and
                                                        not the other (pins the version)

Reads the ar archive itself (no LIB.EXE). Each member's functions are searched
in .text with relocated fields masked and nop padding trimmed (objmatch.py).
Functions under 8 bytes are skipped: too short to place. Hits under 32 bytes
are often other code of the same shape: check the region before naming.
"""
import struct
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from objmatch import Exe, Obj, ROOT, search  # noqa: E402


def members(path):
    d = Path(path).read_bytes()
    if d[:8] != b"!<arch>\n":
        raise SystemExit(f"{path}: not an ar archive")
    o = 8
    longnames = b""
    while o + 60 <= len(d):
        hdr = d[o:o + 60]
        name = hdr[:16].decode(errors="replace").rstrip()
        size = int(hdr[48:58].decode().strip())
        body = d[o + 60:o + 60 + size]
        o += 60 + size + (size & 1)
        if name == "//":
            longnames = body
            continue
        if name == "/":
            continue
        if name.startswith("/") and name[1:].isdigit():
            i = int(name[1:])
            name = longnames[i:longnames.index(b"\0", i)].decode(errors="replace") \
                if b"\0" in longnames[i:] else longnames[i:].split(b"\n")[0].decode()
        name = name.rstrip("/")
        if body[:2] == b"\x4c\x01":
            yield name, body


def found(lib, exe):
    out = {}
    with tempfile.TemporaryDirectory() as td:
        for i, (mname, body) in enumerate(members(lib)):
            p = Path(td) / f"m{i}.obj"
            p.write_bytes(body)
            try:
                obj = Obj(p)
            except SystemExit:
                continue
            for f in obj.functions:
                code, mask, _ = obj.body(f)
                if len(code) < 8:
                    continue
                hits = search(exe, code, mask)
                key = (mname.split("\\")[-1], f["name"])
                out[key] = (hits, len(code))
    return out


def main(a):
    if not a:
        print(__doc__.strip())
        return 2
    exe = Exe(ROOT / "original" / "game" / "Battery.exe")
    if a[0] == "-l":
        res = found(a[1], exe)
        for (m, n), (hits, size) in sorted(res.items(), key=lambda kv: kv[1][0][:1] or [0]):
            if hits:
                print(f"{' '.join(hex(h) for h in hits):<20} {n:<32} {size:>5}  {m}")
        return 0
    if a[0] == "-m":
        ra, rb = found(a[1], exe), found(a[2], exe)
        fa = {k for k, v in ra.items() if v[0]}
        fb = {k for k, v in rb.items() if v[0]}
        print(f"{a[1]}: {len(fa)} found;  {a[2]}: {len(fb)} found")
        for k in sorted(fa - fb):
            print(f"  only first : {k[1]:<32} {k[0]}  {' '.join(hex(h) for h in ra[k][0])}")
        for k in sorted(fb - fa):
            print(f"  only second: {k[1]:<32} {k[0]}  {' '.join(hex(h) for h in rb[k][0])}")
        return 0
    for lib in a:
        res = found(lib, exe)
        n = sum(1 for v in res.values() if v[0])
        print(f"{lib}: {n} of {len(res)} functions found")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
