#!/usr/bin/env python3
"""PE inventory: headers, sections, Rich header, imports, compiler strings.

    tools/pe.py FILE.EXE...            summary per file
    tools/pe.py --imports FILE.EXE     every imported function, by DLL
    tools/pe.py --va2off FILE 0xVA     file offset of a virtual address
    tools/pe.py --off2va FILE 0xOFF    virtual address of a file offset

Needs pefile (in .work/venv). Addresses are the image's own VAs
(image base 0x400000), the convention AGENTS.md sets.
"""
import hashlib
import re
import sys
import time

import pefile

# Rich header product ids of the VC5/VC6 era (prodid -> tool); later ids are
# looked up by build number instead.
RICH_OLD = {
    0: "import entries (count = imported functions)",
    1: "Import0",
    2: "Linker510",
    3: "Cvtomf510 (OMF objects: MASM 6.x)",
    4: "Linker600",
    5: "Cvtomf600",
    6: "Cvtres500",
    7: "Utc11_Basic",
    8: "Utc11_C",
    9: "Utc12_Basic",
    10: "Utc12_C",
    11: "Utc12_CPP",
    12: "AliasObj60",
    13: "VisualBasic60",
    14: "Masm613",
    15: "Masm710",
    16: "Linker511",
    17: "Cvtomf511",
    18: "Masm614",
    19: "Linker512",
    20: "Cvtomf512",
}

LINKERS = {(2, 50): "MS Linker 2.50 (VC 2.x)", (3, 0): "VC 4.0", (4, 20): "VC 4.2",
           (5, 0): "VC 5.0 (pre-SP)", (5, 10): "VC 5.0 / 5.10 (VC5 SP)",
           (5, 12): "VC 5.0 SP3 / VS97", (6, 0): "VC 6.0", (7, 0): "VC .NET 2002",
           (7, 10): "VC .NET 2003"}

STRINGS = re.compile(rb"(?i)(microsoft|visual c|borland|watcom|copyright|\(c\)|"
                     rb"version|build|deflate|inflate|galaxy|epic|orange)")


def rich(pe):
    r = pe.parse_rich_header()
    if not r:
        return []
    vals = r["values"]
    out = []
    for i in range(0, len(vals), 2):
        comp, count = vals[i], vals[i + 1]
        prod, build = comp >> 16, comp & 0xFFFF
        out.append((prod, build, count, RICH_OLD.get(prod, f"prodid {prod}")))
    return out


def summary(path):
    data = open(path, "rb").read()
    pe = pefile.PE(data=data, fast_load=False)
    fh, oh = pe.FILE_HEADER, pe.OPTIONAL_HEADER
    lv = (oh.MajorLinkerVersion, oh.MinorLinkerVersion)
    print(f"== {path}")
    print(f"  sha256     {hashlib.sha256(data).hexdigest()}")
    print(f"  size       {len(data)}")
    print(f"  timestamp  {time.strftime('%Y-%m-%d %H:%M:%S', time.gmtime(fh.TimeDateStamp))} UTC")
    print(f"  linker     {lv[0]}.{lv[1]:02d}  {LINKERS.get(lv, '?')}")
    print(f"  subsystem  {oh.Subsystem} ({'GUI' if oh.Subsystem == 2 else 'console' if oh.Subsystem == 3 else '?'})"
          f"  os {oh.MajorOperatingSystemVersion}.{oh.MinorOperatingSystemVersion}")
    print(f"  imagebase  {oh.ImageBase:#x}  entry {oh.ImageBase + oh.AddressOfEntryPoint:#x}"
          f"  relocs {'yes' if hasattr(pe, 'DIRECTORY_ENTRY_BASERELOC') else 'no'}")
    print("  sections   name      VA        vsize     rawsize   raw@")
    end = 0
    for s in pe.sections:
        nm = s.Name.rstrip(b"\0").decode(errors="replace")
        print(f"             {nm:<9} {oh.ImageBase + s.VirtualAddress:#09x} {s.Misc_VirtualSize:#09x}"
              f" {s.SizeOfRawData:#09x} {s.PointerToRawData:#x}")
        end = max(end, s.PointerToRawData + s.SizeOfRawData)
    if len(data) > end:
        print(f"  overlay    {len(data) - end} bytes at {end:#x}, magic {data[end:end + 8].hex(' ')}")
    for prod, build, count, name in rich(pe):
        print(f"  rich       {name:<44} build {build:<5} x{count}")
    if hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
        dlls = [f"{e.dll.decode()}({len(e.imports)})" for e in pe.DIRECTORY_ENTRY_IMPORT]
        print(f"  imports    {' '.join(dlls)}")
    hits = sorted({m.group(0) for m in re.finditer(rb"[ -~]{6,}", data) if STRINGS.search(m.group(0))})
    for h in hits[:25]:
        print(f"  string     {h.decode(errors='replace')[:110]}")
    if len(hits) > 25:
        print(f"  string     ... {len(hits) - 25} more")


def imports(path):
    pe = pefile.PE(path)
    for e in pe.DIRECTORY_ENTRY_IMPORT:
        print(e.dll.decode())
        for i in e.imports:
            name = i.name.decode() if i.name else f"ord {i.ordinal}"
            print(f"  {i.address:#x} {name}")


def main(argv):
    if not argv:
        print(__doc__.strip())
        return 2
    if argv[0] == "--imports":
        imports(argv[1])
    elif argv[0] in ("--va2off", "--off2va"):
        pe = pefile.PE(argv[1], fast_load=True)
        n = int(argv[2], 16)
        base = pe.OPTIONAL_HEADER.ImageBase
        if argv[0] == "--va2off":
            print(hex(pe.get_offset_from_rva(n - base)))
        else:
            print(hex(base + pe.get_rva_from_offset(n)))
    else:
        for p in argv:
            summary(p)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
