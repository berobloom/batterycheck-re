#!/usr/bin/env python3
"""List the library Data.j2d the way 0x40faf0 does and check every entry.

usage: j2d.py FILE   (layout and evidence: docs/research/formats.md)
"""
import struct
import sys
import zlib

ENTRY = 0x34


def main(args):
    if len(args) != 1:
        sys.exit(__doc__)
    d = open(args[0], "rb").read()
    version, file_len, crc, comp, plain = struct.unpack_from("<5I", d, 8)
    print(f"version {version:#x}, length {'ok' if file_len == len(d) else 'WRONG'}, "
          f"crc {'ok' if zlib.crc32(d[0x1c:]) == crc else 'WRONG'}")
    base = 0x1c + comp
    directory = zlib.decompress(d[0x1c:base])
    end = 0
    for i in range(0, plain, ENTRY):
        name = directory[i:i + 0x20].split(b"\0")[0].decode("latin1")
        offset, crc, comp, size = struct.unpack_from("<4I", directory, i + 0x24)
        b = zlib.decompress(d[base + offset:base + offset + comp])
        ok = len(b) == size and zlib.crc32(b) == crc
        what = "palette" if size == 0x400 else ""
        w, h, bpp = struct.unpack_from("<3I", b)
        if size == 12 + 0x400 + w * h * bpp // 8:
            what = f"picture {w} x {h}, {bpp} bits"
        print(f"  {name}: {comp} -> {size} bytes, {'ok' if ok else 'WRONG'}, {what}")
        end = max(end, base + offset + comp)
    print(f"bytes left over: {len(d) - end}")


if __name__ == "__main__":
    main(sys.argv[1:])
