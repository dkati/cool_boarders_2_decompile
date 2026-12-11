#!/usr/bin/env python3
"""Compare single functions of the built main exe with the original, even when
earlier functions changed size and everything after them moved.

Call targets (jal) are compared by the function name they reach, not by address,
so only real differences are reported.

Usage (repo root, after make): python3 tools/diff_func.py func_8001EC78 [...]
       python3 tools/diff_func.py --all      every function written in C
       python3 tools/diff_func.py --ovl init NAME... | --all   (an overlay)
"""
import os
import re
import sys

ORIG = "disc/SCUS_943.58"
BUILT = "build/SCUS_943.58"
MAP = "build/scus_943.58.map"
VRAM, FILE_OFF = 0x80010000, 0x800


def load_map():
    addr = {}
    for line in open(MAP):
        m = re.match(r"^\s+0x([0-9a-fA-F]{8,16})\s+([A-Za-z_]\w*)\s*$", line)
        if m:
            addr.setdefault(m.group(2), int(m.group(1), 16) & 0xFFFFFFFF)
    return addr


def orig_info(asm_root):
    """name -> (original address, size) from splat's asm files"""
    info = {}
    for root, _, files in os.walk(asm_root):
        for f in files:
            if not f.endswith(".s"):
                continue
            text = open(os.path.join(root, f)).read()
            m = re.search(r"nonmatching (\w+), 0x([0-9A-Fa-f]+)", text)
            a = re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ", text)
            if m and a:
                info[m.group(1)] = (int(a.group(1), 16), int(m.group(2), 16))
    return info


def words(blob, addr, size):
    o = addr - VRAM + FILE_OFF
    return [int.from_bytes(blob[o + i:o + i + 4], "little") for i in range(0, size, 4)]


def main():
    global ORIG, BUILT, MAP, VRAM, FILE_OFF
    args = sys.argv[1:]
    asm_root, src_file, syms = "asm/nonmatchings", "src/game.c", []
    if args[:1] == ["--ovl"]:
        ovl = args[1]
        args = args[2:]
        ORIG, BUILT, MAP = f"disc/{ovl.upper()}.BIN", f"build/ovl/{ovl.upper()}.BIN", f"build/ovl/{ovl}.map"
        VRAM, FILE_OFF = 0x8005AB68, 0
        asm_root, src_file = f"asm/ovl/{ovl}/nonmatchings", f"src/ovl/{ovl}.c"
        syms = [f"ovl/{ovl}.symbols.txt", f"ovl/{ovl}.undefined_funcs_auto.txt"]
    orig = open(ORIG, "rb").read()
    built = open(BUILT, "rb").read()
    built_addr = load_map()
    info = orig_info(asm_root)
    orig_name = {a: n for n, (a, _) in info.items()}
    for f in ["symbol_addrs.txt", "symbols_psyq.txt", "undefined_funcs_auto.txt"] + syms:
        if os.path.exists(f):
            for m in re.finditer(r"^\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)", open(f).read(), re.M):
                orig_name.setdefault(int(m.group(2), 16), m.group(1))
    built_name = {a: n for n, a in built_addr.items()}
    names = args
    if names == ["--all"]:
        src = open(src_file, encoding="utf-8").read()
        names = sorted(set(re.findall(r"^[A-Za-z][\w \*]*\b((?:func_[0-9A-F]{8}|ovl_\w+))\s*\([^;]*\{", src, re.M)))
    bad = 0
    for n in names:
        if n not in info or n not in built_addr:
            print(f"{n}: unknown")
            continue
        oa, size = info[n]
        ba = built_addr[n]
        nxt = min((a for a in built_addr.values() if a > ba), default=ba + size)
        bsize = nxt - ba
        ow = words(orig, oa, size)
        bw = words(built, ba, min(bsize, size + 64))
        # trim alignment padding (nop words) after the built function
        while len(bw) > len(ow) and bw[-1] == 0:
            bw.pop()
        diffs = []
        for i in range(max(len(ow), len(bw))):
            a = ow[i] if i < len(ow) else None
            b = bw[i] if i < len(bw) else None
            if a is not None and b is not None and a >> 26 == 3 and b >> 26 == 3:
                ta = orig_name.get(((a & 0x3FFFFFF) << 2) | 0x80000000, hex(a))
                tb = built_name.get(((b & 0x3FFFFFF) << 2) | 0x80000000, hex(b))
                if ta == tb or (ta.startswith("0x") and a == b):
                    continue
            if a is not None and b is not None and a >> 26 == 2 and b >> 26 == 2:
                # j inside the function: compare the offset from the function start
                if ((a & 0x3FFFFFF) << 2) - (oa & 0xFFFFFFF) == ((b & 0x3FFFFFF) << 2) - (ba & 0xFFFFFFF):
                    continue
            if a != b:
                diffs.append(i)
        if not diffs:
            print(f"{n}: MATCH ({len(ow)} instructions)")
        else:
            bad += 1
            print(f"{n}: {len(diffs)} words differ ({len(ow)} vs {len(bw)} instructions), "
                  f"first at +0x{diffs[0] * 4:X}")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
