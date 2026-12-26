#!/usr/bin/env python3
"""Read a tileset (.j2t) the way 0x4104c0 does and check the layout against its own pictures.

usage: j2t.py FILE...   (layout and evidence: docs/research/formats.md)
"""
import struct
import sys
import zlib

HDR = 0x52
ROWS = range(32)


def read(path):
    d = open(path, "rb").read()
    name = d[8:40].split(b"\0")[0].decode("latin1")
    version, file_len, crc = struct.unpack_from("<HII", d, 0x28)
    sizes = struct.unpack_from("<8i", d, 0x32)
    print(f"{path}: '{name}' version {version:#x}, "
          f"length {'ok' if file_len == len(d) else 'WRONG'}, "
          f"crc {'ok' if zlib.crc32(d[HDR:]) == crc else 'WRONG'}")
    pos, blocks = HDR, []
    for what, comp, plain in zip(("info", "pictures", "runs", "masks"), sizes[::2], sizes[1::2]):
        b = zlib.decompress(d[pos:pos + comp])
        print(f"  {what}: {comp} -> {plain} bytes, {'ok' if len(b) == plain else 'WRONG'}")
        blocks.append(b)
        pos += comp
    print(f"  bytes left over: {len(d) - pos}")
    return blocks


def bits(b, off):
    """32 rows of 32 pixels, one bit each, the lowest bit on the left."""
    return list(struct.unpack_from("<32I", b, off))


def run_rows(b, off):
    """The rows drawn by a run list: per row a count, then (skip, length) pairs."""
    out = []
    for _ in ROWS:
        n, off = b[off], off + 1
        x = row = 0
        for _ in range(n):
            x += b[off]
            row |= ((1 << b[off + 1]) - 1) << x
            x += b[off + 1]
            off += 2
        out.append(row)
    return out


def main(paths):
    if not paths:
        sys.exit(__doc__)
    for p in paths:
        info, gfx, alt, mask = read(p)
        count, = struct.unpack_from("<I", info, 0x400)
        solid = info[0x404:0x804]
        g, a, m = (struct.unpack_from("<2048I", info, o) for o in (0xc04, 0x2c04, 0x4c04))
        n_bits = n_runs = n_mirror = 0
        full = []
        holes = []
        for i in range(count):
            pic = gfx[g[i]:g[i] + 1024]
            drawn = [sum((pic[y * 32 + x] != 0) << x for x in range(32)) for y in ROWS]
            n_bits += bits(alt, a[i]) == drawn
            n_runs += run_rows(alt, a[i] + 128) == bits(alt, a[i])
            n_mirror += [int(f"{r:032b}"[::-1], 2) for r in bits(mask, m[i])] == bits(mask, m[i + 1024])
            if solid[i] and 0 in pic:
                holes.append(i)
            if not solid[i] and 0 not in pic:
                full.append(i)
        print(f"  {count} tiles; drawn-pixel bits equal the picture: {n_bits}, runs equal the bits: {n_runs}, "
              f"second mask mirrored: {n_mirror}")
        print(f"  solid flag but colour 0 in the picture: {holes}; no colour 0 but no flag: {full}")


if __name__ == "__main__":
    main(sys.argv[1:])
