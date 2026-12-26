#!/usr/bin/env python3
"""Read a level file (.j2l) the way 0x4106a0 does and check every length and the checksum.

usage: j2l.py FILE...   (layout and evidence: docs/research/formats.md)
"""
import struct
import sys
import zlib

HDR = 0x52
LAYERS = 0x20d3         # lvl_layers_4a1513 in the unpacked header at 0x49f440


def read(path):
    d = open(path, "rb").read()
    name = d[8:40].split(b"\0")[0].decode("latin1")
    version, file_len, crc = struct.unpack_from("<HII", d, 0x28)
    sizes = struct.unpack_from("<8i", d, 0x32)
    print(f"{path}: '{name}' version {version:#x}")
    print(f"  file length {'ok' if file_len == len(d) else 'WRONG'}, "
          f"crc {'ok' if zlib.crc32(d[HDR:]) == crc else 'WRONG'}")
    pos, blocks = HDR, []
    for what, comp, plain in zip(("header", "events", "words", "maps"), sizes[::2], sizes[1::2]):
        b = zlib.decompress(d[pos:pos + comp])
        print(f"  {what}: {comp} -> {plain} bytes, {'ok' if len(b) == plain else 'WRONG'}")
        blocks.append(b)
        pos += comp
    print(f"  bytes left over: {len(d) - pos}")
    return blocks


def layers(info, events, words, maps):
    """The 8 layers; their sizes must give the lengths of the events and maps blocks."""
    flags = struct.unpack_from("<8I", info, LAYERS)
    visible = info[LAYERS + 0x28:LAYERS + 0x30]
    width = struct.unpack_from("<8I", info, LAYERS + 0x50)
    height = struct.unpack_from("<8i", info, LAYERS + 0x70)
    size = 0
    for i in range(8):
        print(f"  layer {i}: {'drawn' if visible[i] else 'empty'} {width[i]} x {height[i]} flags {flags[i]:05b}")
        if visible[i]:
            size += ((width[i] + 3) >> 2) * height[i] * 2
    print(f"  maps {'ok' if size == len(maps) else 'WRONG'}: {size} from the layers")
    size = width[3] * height[3] * 4
    print(f"  events {'ok' if size == len(events) else 'WRONG'}: {size} from layer 3")
    top = max(struct.unpack(f"<{len(maps) // 2}H", maps), default=0)
    print(f"  highest section {top} of {len(words) // 8}")


def main(paths):
    if not paths:
        sys.exit(__doc__)
    for p in paths:
        info, events, words, maps = read(p)
        anims, = struct.unpack_from("<H", info, 0x0b)
        first, = struct.unpack_from("<H", info, 0x226b)
        print(f"  tileset '{info[0x33:0x53].split(bytes(1))[0].decode('latin1')}', "
              f"{anims} animated tiles from tile {first}, split vertical {info[0x0d]}")
        layers(info, events, words, maps)


if __name__ == "__main__":
    main(sys.argv[1:])
