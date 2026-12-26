#!/usr/bin/env python3
"""Read the animation library (Anims.j2a) the way 0x40fc80 does and decode every frame.

usage: j2a.py FILE [-v]   (layout and evidence: docs/research/formats.md)
"""
import struct
import sys
import zlib

SET = 0x2c


def decode(b, off):
    """One picture: width, height, then per row skip (below 0x80), end of row (0x80), copy (above)."""
    w, h = struct.unpack_from("<HH", b, off)
    off += 4
    rows = []
    row = 0
    x = 0
    while len(rows) < h:
        c = b[off]
        off += 1
        if c == 0x80:
            if x > w:
                raise ValueError("row too long")
            rows.append(row)
            row = x = 0
        elif c < 0x80:
            x += c
        else:
            n = c & 0x7f
            row |= ((1 << n) - 1) << x
            x += n
            off += n
    return w, h, rows


def mask_rows(b, off, w, h):
    """One bit per pixel, lowest bit first; a row starts right after the last one, without padding."""
    v = int.from_bytes(b[off:off + (w * h + 7) // 8], "little")
    return [v >> (y * w) & ((1 << w) - 1) for y in range(h)]


def samples_ok(b, count):
    """How many samples have the expected header, and how many of those loop."""
    good = loops = off = 0
    for _ in range(count):
        size, = struct.unpack_from("<i", b, off)
        s = b[off + 4:off + size]
        flags, length, start, end, rate = struct.unpack_from("<5I", s, 0x30)
        good += (s[:4] == b"RIFF" and s[8:16] == b"ASFFSAMP" and length == len(s) - 0x4c
                 and rate in (11025, 22050) and bool(flags & 0x80000) == (end > start))
        loops += end > start
        off += size
    return good if off == len(b) else 0, loops


def main(args):
    verbose = "-v" in args
    paths = [a for a in args if a != "-v"]
    if not paths:
        sys.exit(__doc__)
    d = open(paths[0], "rb").read()
    hdr_size, version, _, _, file_len, crc, sets = struct.unpack_from("<IHBBIII", d, 8)
    print(f"version {version:#x}, {sets} sets, length {'ok' if file_len == len(d) else 'WRONG'}, "
          f"crc {'ok' if zlib.crc32(d[0x1c:]) == crc else 'WRONG'}")
    pos = hdr_size
    total = [0, 0, 0]
    size_ok = mask_ok = no_mask = bad = 0
    good = loops = 0
    for s, off in enumerate(struct.unpack_from(f"<{sets}I", d, 0x1c)):
        magic, anims, samples, frames, first = struct.unpack_from("<4sBBHi", d, off)
        sizes = struct.unpack_from("<8i", d, off + 12)
        if off != pos or magic != b"ANIM" or first != total[2]:
            sys.exit(f"set {s}: not where or what it should be")
        pos += SET
        blocks = []
        for comp, plain in zip(sizes[::2], sizes[1::2]):
            blocks.append(zlib.decompress(d[pos:pos + comp]) if comp else b"")
            if len(blocks[-1]) != plain:
                sys.exit(f"set {s}: wrong block length")
            pos += comp
        if verbose:
            print(f"  set {s}: {anims} animations, {frames} frames, {samples} samples from {first}")
        total = [t + n for t, n in zip(total, (anims, frames, samples))]
        n, looped = samples_ok(blocks[3], samples)
        good += n
        loops += looped
        for i in range(frames):
            w, h = struct.unpack_from("<HH", blocks[1], i * 24)
            data, mask = struct.unpack_from("<II", blocks[1], i * 24 + 16)
            try:
                w2, h2, rows = decode(blocks[2], data)
            except (IndexError, ValueError):
                bad += 1
                continue
            size_ok += (w, h) == (w2, h2)
            if mask + 4 > len(blocks[2]):
                no_mask += 1
            else:
                mask_ok += mask_rows(blocks[2], mask, w, h) == rows
    print(f"{total[0]} animations, {total[1]} frames, {total[2]} samples, {len(d) - pos} bytes left over")
    print(f"frames: {bad} do not decode, size agrees in {size_ok}, mask equals the drawn pixels in {mask_ok}, "
          f"no mask in {no_mask}")
    print(f"samples: {good} as expected, {loops} of them loop")


if __name__ == "__main__":
    main(sys.argv[1:])
