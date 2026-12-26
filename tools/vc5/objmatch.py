#!/usr/bin/env python3
"""Compare the functions of a COFF .obj (VC5 cl output) with Battery.exe.

    tools/vc5/objmatch.py FILE.obj                 every function: MATCH at its address
                                                   (from analysis/battery_names.txt), or
                                                   search .text for it
    tools/vc5/objmatch.py FILE.obj NAME [0xVA]     one function (name as in the .obj,
                                                   with or without the leading _)
    tools/vc5/objmatch.py --diff FILE.obj NAME 0xVA  instruction listing side by side,
                                                   differing lines marked; switch
                                                   tables after the code compare as words
    tools/vc5/objmatch.py --near FILE.obj [NAME]   for functions not found: the most similar
                                                   function start in the game (from the
                                                   Ghidra dump .work/ghidra/battery.c), with
                                                   its count of differing instruction rows
    tools/vc5/objmatch.py --list FILE.obj          one function per "NAME 0xVA" line of
                                                   stdin, in one process (src/check.sh)
    options: --exe PATH (default original/game/Battery.exe), --quiet

Relocated fields (DIR32, REL32) are masked: a function MATCHes when every
other byte is the same. A MATCH says nothing about where the masked fields
point; check the call targets and globals separately.
"""
import difflib
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
NAMES = ROOT / "analysis" / "battery_names.txt"

IMAGE_REL_I386_DIR32 = 0x6
IMAGE_REL_I386_DIR32NB = 0x7
IMAGE_REL_I386_REL32 = 0x14


class Obj:
    """Minimal COFF object reader: sections, relocations, symbols."""

    def __init__(self, path):
        d = Path(path).read_bytes()
        self.data = d
        machine, nsec, _, symptr, nsym, optsz, _ = struct.unpack_from("<HHIIIHH", d, 0)
        if machine != 0x14C:
            raise SystemExit(f"{path}: not an i386 COFF object (machine {machine:#x})")
        strtab = symptr + nsym * 18
        self.sections = []
        for i in range(nsec):
            o = 20 + optsz + 40 * i
            name = d[o:o + 8].rstrip(b"\0").decode(errors="replace")
            if name.startswith("/"):
                name = self._str(strtab, int(name[1:]))
            size, rawptr, relptr, _, nrel, _, flags = struct.unpack_from("<IIIIHHI", d, o + 16)
            raw = d[rawptr:rawptr + size] if rawptr else bytes(size)
            relocs = []
            for r in range(nrel):
                va, symidx, typ = struct.unpack_from("<IIH", d, relptr + 10 * r)
                relocs.append((va, symidx, typ))
            self.sections.append(dict(name=name, raw=raw, relocs=relocs, flags=flags))
        self.symbols = {}
        i = 0
        while i < nsym:
            o = symptr + 18 * i
            n = d[o:o + 8]
            name = self._str(strtab, struct.unpack_from("<I", n, 4)[0]) if n[:4] == b"\0\0\0\0" \
                else n.rstrip(b"\0").decode(errors="replace")
            value, secnum, typ, cls, naux = struct.unpack_from("<IhHBB", d, o + 8)
            self.symbols[i] = dict(name=name, value=value, sec=secnum, type=typ, cls=cls)
            i += 1 + naux
        # functions: type 0x20, defined in a code section
        self.functions = []
        for s in self.symbols.values():
            if s["type"] == 0x20 and s["sec"] > 0 and self.sections[s["sec"] - 1]["flags"] & 0x20:
                self.functions.append(s)
        for f in self.functions:
            sec = self.sections[f["sec"] - 1]
            later = [g["value"] for g in self.functions if g["sec"] == f["sec"] and g["value"] > f["value"]]
            f["end"] = min(later) if later else len(sec["raw"])

    @staticmethod
    def _str_at(d, o):
        return d[o:d.index(b"\0", o)].decode(errors="replace")

    def _str(self, strtab, off):
        return self._str_at(self.data, strtab + off)

    def literal(self, name):
        """the zero-terminated bytes a $SG symbol labels"""
        for sy in self.symbols.values():
            if sy["name"] == name and sy["sec"] > 0:
                raw = self.sections[sy["sec"] - 1]["raw"]
                end = raw.find(b"\0", sy["value"])
                return raw[sy["value"]:end if end >= 0 else len(raw)]
        return None

    def func(self, name):
        for f in self.functions:
            if f["name"] in (name, "_" + name) or f["name"].lstrip("_") == name.lstrip("_"):
                return f
            # __stdcall _name@N, __fastcall @name@N
            if f["name"].lstrip("_@").split("@")[0] == name.lstrip("_@"):
                return f
        return None

    def body(self, f):
        """bytes and a mask (True = relocated, ignore) for one function"""
        sec = self.sections[f["sec"] - 1]
        lo, hi = f["value"], f["end"]
        code = sec["raw"][lo:hi]
        mask = [False] * len(code)
        rels = []
        for va, symidx, typ in sec["relocs"]:
            if lo <= va < hi and typ in (IMAGE_REL_I386_DIR32, IMAGE_REL_I386_DIR32NB, IMAGE_REL_I386_REL32):
                for k in range(4):
                    if va - lo + k < len(mask):
                        mask[va - lo + k] = True
                rels.append((va - lo, self.symbols.get(symidx, {}).get("name", "?"), typ))
        # cl pads each function with nop (0x90) up to 16 bytes; the linker may drop or
        # reorder neighbours (/Gy, /OPT:REF), so compare without the padding
        n = len(code)
        while n and code[n - 1] in (0xCC, 0x90) and not mask[n - 1]:
            n -= 1
        return code[:n], mask[:n], rels


class Exe:
    def __init__(self, path):
        import pefile
        self.pe = pefile.PE(str(path))
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        t = next(s for s in self.pe.sections if s.Name.startswith(b".text"))
        self.text_va = self.base + t.VirtualAddress
        self.text = t.get_data()[:t.Misc_VirtualSize]

    def cstring(self, va):
        try:
            off = self.pe.get_offset_from_rva(va - self.base)
        except Exception:
            return None
        d = self.pe.__data__
        end = d.find(b"\0", off)
        return bytes(d[off:end])

    def read(self, va, n):
        o = va - self.text_va
        return self.text[o:o + n]


def names():
    out = {}
    if NAMES.exists():
        for line in NAMES.read_text().splitlines():
            line = line.split("#")[0].split()
            if len(line) >= 2:
                out[line[1]] = int(line[0], 16)
    return out


def refcheck(exe, va, f, obj, known):
    """the masked fields: where the game's DIR32/REL32 point vs the names file.
    Returns the mismatches as text ('' when all known targets agree)."""
    code, _, rels = obj.body(f)
    game = exe.read(va, max((o for o, _, _ in rels), default=0) + 4)
    bad = []
    for off, sym, typ in rels:
        if sym.startswith(("$SG", "??_C@")):
            # a string literal: the game's pointer must lead to the same text
            val = struct.unpack_from("<I", game, off)[0]
            ours = obj.literal(sym)
            add = struct.unpack_from("<I", code, off)[0] if off + 4 <= len(code) else 0
            theirs = exe.cstring(val - add)  # an inlined strcpy reads the literal at +4, +8, ...
            if ours is not None and ours != theirs:
                bad.append(f"{sym} {ours[:30]!r} -> {val:#x} {theirs[:30]!r}")
            continue
        want = known.get(sym.lstrip("_")) or known.get(sym)
        if want is None:
            continue
        val = struct.unpack_from("<I", game, off)[0]
        got = (va + off + 4 + val) & 0xFFFFFFFF if typ == IMAGE_REL_I386_REL32 else val
        if typ != IMAGE_REL_I386_REL32 and off + 4 <= len(code):
            want = (want + struct.unpack_from("<I", code, off)[0]) & 0xFFFFFFFF  # addend: &g.field
        if got != want:
            bad.append(f"{sym} -> {got:#x}, names file {want:#x}")
    return "; ".join(bad)


def compare(code, mask, game):
    if len(game) < len(code):
        return 0
    for i, b in enumerate(code):
        if not mask[i] and game[i] != b:
            return i
    return None


def search(exe, code, mask):
    """every .text address where the masked pattern occurs"""
    if len(code) < 8:
        return []
    pat = b"".join(b"." if m else re.escape(bytes([c])) for c, m in zip(code, mask))
    return [exe.text_va + m.start() for m in re.finditer(pat, exe.text, re.S)]


def disasm(code, va, mask):
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    cs = Cs(CS_ARCH_X86, CS_MODE_32)
    cs.skipdata = True
    out = []
    for ins in cs.disasm(bytes(code), va):
        o = ins.address - va
        masked = any(mask[o:o + ins.size]) if mask else False
        text = f"{ins.mnemonic} {ins.op_str}"
        if masked:
            # relocated fields carry a 0x10000000 placeholder (diff mode), so only
            # long values are addresses; a short immediate beside one is real
            text = re.sub(r"0x[0-9a-f]{6,}|(?<=\[)0(?=\])|(?<= )0$", "@", text)
        out.append(text)
    return out


def norm(lines):
    # a relocated operand shows as 0 in an object and as an address in the game
    # (and a relocated displacement of 0 prints as a bare [reg])
    out = [re.sub(r"(?<=[\[ ])0(?=[\],]|$)", "@", re.sub(r"0x[0-9a-f]{6,}", "@", t)) for t in lines]
    return [t.replace(" + @]", "]") for t in out]


def ghidra_starts():
    path = ROOT / ".work" / "ghidra" / "battery.c"
    if not path.exists():
        raise SystemExit("no .work/ghidra/battery.c: run tools/ghidra/decomp.sh first")
    starts = []
    for line in path.read_text(errors="replace").splitlines():
        if line.startswith("// ==== "):
            starts.append(int(line.split()[2], 16))
    return sorted(set(starts))


def padded_starts(exe):
    """16-aligned .text addresses right after nop padding or a ret: VC5 starts every
    function on a 16-byte boundary and fills the gap with 0x90"""
    t = exe.text
    out = []
    for o in range(16, len(t), 16):
        prev = t[o - 1]
        if prev == 0x90 or prev == 0xC3 or (o >= 3 and t[o - 3] == 0xC2):
            if t[o] != 0x90:
                out.append(exe.text_va + o)
    return out


def table_start(code, mask, rels):
    """offset of the first switch table: two DIR32 fields 4 bytes apart that are not the
    address and the value of one instruction (mov [global], offset other)"""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    offs = sorted(off for off, _n, typ in rels if typ != IMAGE_REL_I386_REL32)
    pairs = [x for x, y in zip(offs, offs[1:]) if y == x + 4]
    if not pairs:
        return None
    cs = Cs(CS_ARCH_X86, CS_MODE_32)
    cs.skipdata = True
    for ins in cs.disasm(bytes(code), 0):
        if pairs[0] <= ins.address:
            return pairs[0]
        if pairs[0] + 8 <= ins.address + ins.size:
            pairs.pop(0)
        if not pairs:
            return None
    return pairs[0]


def table_start_game(code, va):
    """offset of the lowest table an indirect jmp [reg*4 + table] in the code reads"""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    cs = Cs(CS_ARCH_X86, CS_MODE_32)
    cs.skipdata = True
    lo = None
    end = len(code)
    for ins in cs.disasm(bytes(code), va):
        if ins.address - va >= end:
            break
        m = re.match(r"jmp dword ptr \[\w+\*4 \+ (0x[0-9a-f]+)\]", f"{ins.mnemonic} {ins.op_str}")
        if m:
            t = int(m.group(1), 16) - va
            if 0 < t < len(code):
                lo = t if lo is None else min(lo, t)
                end = min(end, t)
    return lo


def table_words(data, mask, span):
    out = []
    for o in range(0, len(data) - 3, 4):
        v = int.from_bytes(data[o:o + 4], "little")
        reloc = any(mask[o:o + 4]) if mask is not None else span[0] <= v < span[1]
        out.append("dd @" if reloc else "dd 0x%08x" % v)
    return out


def diff_rows(ours, theirs):
    """differing rows; game rows after the end of our function do not count"""
    sm = difflib.SequenceMatcher(None, ours, theirs, autojunk=False)
    ops = sm.get_opcodes()
    while ops and ops[-1][0] == "insert":
        ops.pop()
    return sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in ops if tag != "equal")


def near(exe, obj, todo):
    starts = sorted(set(ghidra_starts()) | set(padded_starts(exe)))
    cache = {}
    for f in todo:
        code, mask, _ = obj.body(f)
        if search(exe, code, mask):
            continue
        ours = norm(disasm(code, 0, mask))
        best = []
        n = len(code) + len(code) // 4 + 32
        for va in starts:
            if va not in cache or len(cache[va][0]) < n:
                raw = exe.read(va, n)
                cache[va] = (raw, norm(disasm(raw, va, None)))
            theirs = cache[va][1]
            if abs(len(theirs) - len(ours)) > len(ours):
                continue
            sm = difflib.SequenceMatcher(None, ours, theirs, autojunk=False)
            if sm.quick_ratio() < 0.6:
                continue
            best.append((sm.ratio(), va, theirs))
        best.sort(reverse=True)
        if not best:
            print(f"NONE    {f['name']} ({len(code)} bytes)")
            continue
        r, va, theirs = best[0]
        print(f"NEAR    {va:#x} {f['name']} ({len(code)} bytes) ratio {r:.2f}, "
              f"{diff_rows(ours, theirs)} differing rows")


def main(a):
    exe_path = ROOT / "original" / "game" / "Battery.exe"
    quiet = "--quiet" in a
    a = [x for x in a if x != "--quiet"]
    if "--exe" in a:
        i = a.index("--exe")
        exe_path = Path(a[i + 1])
        del a[i:i + 2]
    if not a:
        print(__doc__.strip())
        return 2
    exe = Exe(exe_path)
    if a[0] == "--diff":
        obj = Obj(a[1])
        f = obj.func(a[2]) or sys.exit(f"no function {a[2]}")
        va = int(a[3], 16)
        code, mask, rels = obj.body(f)
        # a relocated DIR32 field holds only its addend (0, 4, ...): add a large
        # placeholder so it prints as an address and masks like the game's
        code = bytearray(code)
        for off, _name, typ in rels:
            if typ != IMAGE_REL_I386_REL32 and off + 4 <= len(code):
                v = int.from_bytes(code[off:off + 4], "little") + 0x10000000
                code[off:off + 4] = (v & 0xFFFFFFFF).to_bytes(4, "little")
        game = exe.read(va, len(code) + 32)
        # switch tables follow the code: disassemble up to them, then compare them
        # as words (an address inside the function is @, as a relocated one is)
        t_ours = table_start(code, mask, rels)
        t_game = t_ours and table_start_game(game[:len(code)], va)
        ours = disasm(code[:t_ours or len(code)], va, mask)
        theirs = disasm(game[:t_game or len(code)], va, [False] * len(code))
        theirs = norm(theirs)
        ours = norm(ours)
        if t_ours and t_game:
            ours += table_words(code[t_ours:], mask[t_ours:], None)
            theirs += table_words(game[t_game:len(code)], None, (va, va + len(code)))
        sm = difflib.SequenceMatcher(None, ours, theirs, autojunk=False)
        rows = 0
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            for k in range(max(i2 - i1, j2 - j1)):
                l = ours[i1 + k] if i1 + k < i2 else ""
                r = theirs[j1 + k] if j1 + k < j2 else ""
                mark = " " if tag == "equal" else "*"
                rows += mark == "*"
                print(f"{mark} {l:<44} | {r}")
        print(f"# {rows} differing rows (ours left, game right)")
        return 0
    if a[0] == "--near":
        obj = Obj(a[1])
        todo = [obj.func(a[2])] if len(a) > 2 else obj.functions
        near(exe, obj, todo)
        return 0
    listed = a[0] == "--list"
    if listed:
        a = a[1:]
    obj = Obj(a[0])
    known = names()
    todo = obj.functions
    vas = {}
    if listed:
        todo = []
        for line in sys.stdin:
            name, addr = line.split()
            f = obj.func(name)
            if f is None:
                print(f"no function {name} in {a[0]}", file=sys.stderr)
                continue
            todo.append(f)
            vas[f["name"]] = int(addr, 16)
    elif len(a) > 1:
        f = obj.func(a[1]) or sys.exit(f"no function {a[1]} in {a[0]}")
        todo = [f]
    nmatch = 0
    for f in todo:
        code, mask, _ = obj.body(f)
        name = f["name"]
        va = int(a[2], 16) if len(a) > 2 else vas.get(name) or known.get(name.lstrip("_")) or known.get(name)
        if va:
            r = compare(code, mask, exe.read(va, len(code)))
            if r is None:
                nmatch += 1
                bad = refcheck(exe, va, f, obj, known)
                print(f"MATCH   {va:#x} {name} ({len(code)} bytes)" + (f"  REFS WRONG: {bad}" if bad else ""))
            elif not quiet:
                print(f"DIFFER  {va:#x} {name} ({len(code)} bytes): first at +{r:#x}")
            continue
        hits = search(exe, code, mask)
        if hits:
            nmatch += 1
            print(f"FOUND   {' '.join(hex(h) for h in hits)} {name} ({len(code)} bytes)")
        elif not quiet:
            print(f"NOTFOUND {name} ({len(code)} bytes)")
    print(f"# {nmatch} of {len(todo)} functions match")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
