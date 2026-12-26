#!/usr/bin/env python3
"""Build a hybrid Battery.exe: the original with our compiled functions in.

    tools/vc5/hybrid.py [--out PATH] [--skip NAME,...] [--only NAME,...]

Reads the objects and the function list of the last src/check.sh run
(.work/src/*.OBJ, .work/src/check.txt), links their code and data into a new
PE section (.hybrid) after the original image, and writes a `jmp` to our copy
over the start of each original function check.txt lists (MATCH and DIFFER).
The original's code stays in place, so everything we have not written runs
as before, and calls from it into a rewritten function land in ours.

Symbols resolve, in this order: defined in one of our objects, then
analysis/battery_names.txt (globals, functions, the CRT), then the
original's import table (`__imp__Name@N`). An unresolved symbol is an error.

Self-check, before writing: for every MATCHed function, each relocated
field must resolve to what the original has there (a call to a function we
replaced counts by its original address). A mismatch means a wrong name in
the names file or a wrong extern, and stops the build.

Default output .work/hybrid/Battery.exe. Run it: tools/winrun.py start --exe PATH.
"""
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from objmatch import (IMAGE_REL_I386_DIR32, IMAGE_REL_I386_DIR32NB,  # noqa: E402
                      IMAGE_REL_I386_REL32, ROOT, Obj, names)

IMAGE_SCN_CNT_UNINITIALIZED_DATA = 0x80
IMAGE_SCN_LNK_INFO = 0x200
IMAGE_SCN_LNK_REMOVE = 0x800
IMAGE_SCN_MEM_DISCARDABLE = 0x02000000
SRC = ROOT / ".work" / "src"
EXE = ROOT / "original" / "game" / "Battery.exe"


def plain(sym):
    """C name of a decorated symbol: _f, _f@8 (stdcall), @f@8 (fastcall)"""
    s = sym
    if s.startswith("@"):
        return s[1:].split("@")[0]
    if s.startswith("_"):
        s = s[1:]
    return s.split("@")[0]


ORDINALS = {(b"comctl32.dll", 17): "InitCommonControls"}


def imports(pe):
    out = {}
    for d in pe.DIRECTORY_ENTRY_IMPORT:
        for imp in d.imports:
            if imp.name:
                out[imp.name.decode()] = imp.address
            elif (d.dll.lower(), imp.ordinal) in ORDINALS:
                out[ORDINALS[d.dll.lower(), imp.ordinal]] = imp.address
    return out


def checked():
    """{symbol: (address, MATCH|DIFFER)} from the last src/check.sh run"""
    out = {}
    for line in (SRC / "check.txt").read_text().splitlines():
        m = re.match(r"(MATCH|DIFFER)\s+(0x[0-9a-f]+)\s+(\S+)", line)
        if m:
            out[m[3]] = (int(m[2], 16), m[1])
    return out


def main(argv):
    import pefile
    out = ROOT / ".work" / "hybrid" / "Battery.exe"
    skip, only = set(), None
    a = list(argv)
    while a:
        k = a.pop(0)
        if k == "--out":
            out = Path(a.pop(0))
        elif k == "--skip":
            skip |= set(a.pop(0).split(","))
        elif k == "--only":
            only = set(a.pop(0).split(","))
        else:
            print(__doc__.strip())
            return 2

    pe = pefile.PE(str(EXE))
    base = pe.OPTIONAL_HEADER.ImageBase
    salign = pe.OPTIONAL_HEADER.SectionAlignment
    falign = pe.OPTIONAL_HEADER.FileAlignment
    last = pe.sections[-1]
    sect_rva = (last.VirtualAddress + max(last.Misc_VirtualSize, last.SizeOfRawData) + salign - 1) // salign * salign
    known = names()
    iat = imports(pe)
    funcs = checked()
    # original size of each function: to the next known start
    from todo import size_of, starts
    from objmatch import Exe
    st = starts(Exe(EXE))

    # 1. lay out every kept section of every object
    objs = [Obj(p) for p in sorted(SRC.glob("*.OBJ"))]
    blob = bytearray()
    place = {}  # (obj index, section index) -> VA
    for oi, o in enumerate(objs):
        for si, s in enumerate(o.sections):
            if s["flags"] & (IMAGE_SCN_LNK_INFO | IMAGE_SCN_LNK_REMOVE | IMAGE_SCN_MEM_DISCARDABLE):
                continue
            while len(blob) % 16:
                blob.append(0xCC)
            place[oi, si] = base + sect_rva + len(blob)
            blob += bytes(len(s["raw"])) if s["flags"] & IMAGE_SCN_CNT_UNINITIALIZED_DATA else s["raw"]

    # 2. symbols our objects define (external ones are visible to all)
    glob = {}
    for oi, o in enumerate(objs):
        for s in o.symbols.values():
            if s["cls"] == 2 and s["sec"] > 0 and (oi, s["sec"] - 1) in place:
                glob[s["name"]] = place[oi, s["sec"] - 1] + s["value"]

    # functions we wrote but do not redirect (--skip/--only): every reference
    # from our code (calls, and pointers such as the behaviour table that our
    # event_info_setup fills) goes to the original's copy, or a skipped
    # behaviour would still run from .hybrid through that table
    def excluded(name):
        if name not in funcs:
            return False
        if name in skip or plain(name) in skip:
            return True
        return only is not None and name not in only and plain(name) not in only

    def resolve(oi, sym):
        if excluded(sym["name"]):
            return funcs[sym["name"]][0]
        if sym["sec"] > 0:
            k = (oi, sym["sec"] - 1)
            return place[k] + sym["value"] if k in place else None
        n = sym["name"]
        if n in glob:
            return glob[n]
        if n.startswith("__imp__"):
            return iat.get(plain(n[6:]))
        if plain(n) in known:
            return known[plain(n)]
        if n in known:
            return known[n]
        # placeholder names carry their address: fn_401000, galaxy_435050
        m = re.search(r"_([0-9a-f]{6})$", plain(n))
        return int(m[1], 16) if m else None

    # 3. apply relocations
    missing = set()
    for oi, o in enumerate(objs):
        for si, s in enumerate(o.sections):
            if (oi, si) not in place:
                continue
            at = place[oi, si] - base - sect_rva
            for va, symidx, typ in s["relocs"]:
                sym = o.symbols[symidx]
                S = resolve(oi, sym)
                if S is None:
                    missing.add(sym["name"])
                    continue
                p = at + va
                v = struct.unpack_from("<I", blob, p)[0]
                if typ == IMAGE_REL_I386_DIR32:
                    v += S
                elif typ == IMAGE_REL_I386_REL32:
                    v += S - (base + sect_rva + p + 4)
                elif typ == IMAGE_REL_I386_DIR32NB:
                    v += S - base
                else:
                    raise SystemExit(f"relocation type {typ:#x} in {s['name']} not handled")
                struct.pack_into("<I", blob, p, v & 0xFFFFFFFF)
    if missing:
        raise SystemExit("unresolved: " + " ".join(sorted(missing)))

    # 4. which functions to redirect
    ours = {}  # symbol -> (original VA, our VA, status)
    for name, (orig, status) in funcs.items():
        if name not in glob:
            raise SystemExit(f"{name}: in check.txt but not defined by our objects")
        if name in skip or plain(name) in skip:
            continue
        if only is not None and name not in only and plain(name) not in only:
            continue
        ours[name] = (orig, glob[name], status)
    back = {v[1]: v[0] for v in ours.values()}  # our copy -> original address

    # 5. self-check: a MATCHed function's relocated fields point where the original's do
    text = next(x for x in pe.sections if x.Name.startswith(b".text"))
    tdata, tva = text.get_data(), base + text.VirtualAddress
    bad = []
    for oi, o in enumerate(objs):
        for f in o.functions:
            if f["name"] not in funcs or funcs[f["name"]][1] != "MATCH":
                continue
            orig = funcs[f["name"]][0]
            si = f["sec"] - 1
            for va, symidx, typ in o.sections[si]["relocs"]:
                if not f["value"] <= va < f["end"]:
                    continue
                off = va - f["value"]
                p = place[oi, si] + va - base - sect_rva
                mine = struct.unpack_from("<I", blob, p)[0]
                theirs = struct.unpack_from("<I", tdata, orig - tva + off)[0]
                if typ == IMAGE_REL_I386_REL32:
                    mine = (place[oi, si] + va + 4 + mine) & 0xFFFFFFFF
                    theirs = (orig + off + 4 + theirs) & 0xFFFFFFFF
                    mine = back.get(mine, mine)
                    if mine == glob.get(o.symbols[symidx]["name"]):
                        # a call to one of ours that is not redirected (--skip/--only)
                        mine = funcs.get(o.symbols[symidx]["name"], (mine,))[0]
                elif place[oi, si] + f["value"] <= mine < place[oi, si] + f["end"]:
                    # a jump table entry: same offset within the function
                    mine = orig + mine - (place[oi, si] + f["value"])
                elif mine in back or o.symbols[symidx]["name"] in funcs:
                    # a pointer to one of our functions (event_info_setup)
                    mine = back.get(mine) or funcs[o.symbols[symidx]["name"]][0]
                elif o.symbols[symidx]["name"].startswith(("$SG", "??_C@")):
                    # our own copy of a string literal: compare the text
                    ours_s = bytes(blob[mine - base - sect_rva:]).split(b"\0")[0]
                    theirs_s = pe.get_string_at_rva(theirs - base)
                    if ours_s == theirs_s:
                        continue
                if mine != theirs:
                    bad.append(f"{f['name']}+{off:#x} {o.symbols[symidx]['name']}: "
                               f"ours {mine:#x}, original {theirs:#x}")
    if bad:
        print("\n".join(bad[:40]))
        raise SystemExit(f"self-check: {len(bad)} relocated fields differ from the original")

    # 6. the new section and the jumps
    data = bytearray(pe.__data__)
    hdr_end = pe.sections[-1].get_file_offset() + 40
    if hdr_end + 40 > pe.OPTIONAL_HEADER.SizeOfHeaders:
        raise SystemExit("no room for another section header")
    raw_ptr = (len(data) + falign - 1) // falign * falign
    vsize = len(blob)
    rsize = (vsize + falign - 1) // falign * falign
    hdr = struct.pack("<8sIIIIIIHHI", b".hybrid", vsize, sect_rva, rsize, raw_ptr, 0, 0, 0, 0,
                      0xE0000060)  # code, initialised data, execute, read, write
    data[hdr_end:hdr_end + 40] = hdr
    nsec_off = pe.FILE_HEADER.get_file_offset() + 2
    struct.pack_into("<H", data, nsec_off, pe.FILE_HEADER.NumberOfSections + 1)
    soi_off = pe.OPTIONAL_HEADER.get_file_offset() + 56
    struct.pack_into("<I", data, soi_off, (sect_rva + vsize + salign - 1) // salign * salign)
    data += bytes(raw_ptr - len(data))
    data += blob + bytes(rsize - vsize)
    small = []
    for name, (orig, mine, status) in sorted(ours.items(), key=lambda x: x[1][0]):
        if orig in st and size_of(st, orig) < 5:
            small.append(name)
            continue
        off = orig - tva + text.PointerToRawData
        data[off:off + 5] = b"\xe9" + struct.pack("<i", mine - (orig + 5))
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(data)
    n_match = sum(1 for v in ours.values() if v[2] == "MATCH")
    print(f"{out}: {len(ours) - len(small)} functions redirected ({n_match} matched, "
          f"{len(ours) - n_match} near misses), {len(blob)} bytes in .hybrid at {base + sect_rva:#x}")
    if small:
        print("not redirected (under 5 bytes): " + " ".join(small))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
