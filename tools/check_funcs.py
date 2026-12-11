#!/usr/bin/env python3
"""Compare every main-exe game function byte-for-byte: original vs our build.

Function sizes come from splat's asm/nonmatchings/<unit>/*.s ("nonmatching NAME, 0xSIZE"),
original addresses from the same files, and built addresses from the linker map.
Prints functions that differ, plus decompilation progress.

Usage (repo root, after make): python3 tools/check_funcs.py [unit]   (default unit: game)
       python3 tools/check_funcs.py ovl/init                  (an overlay: src/ovl/init.c)
"""
import glob
import os
import re
import sys

ORIG = "disc/SCUS_943.58"
BUILT = "build/SCUS_943.58"
MAP = "build/scus_943.58.map"
VRAM, FILE_OFF = 0x80010000, 0x800


OVL_VRAM = 0x8005AB68


def target(unit):
    """(original file, built file, map, vram, file offset, nonmatchings dir, C file)"""
    if unit.startswith("ovl/"):
        name = unit[4:]
        return (f"disc/{name.upper()}.BIN", f"build/ovl/{name.upper()}.BIN", f"build/ovl/{name}.map",
                OVL_VRAM, 0, f"asm/ovl/{name}/nonmatchings/{name}", f"src/ovl/{name}.c")
    return ORIG, BUILT, MAP, VRAM, FILE_OFF, f"asm/nonmatchings/{unit}", f"src/{unit}.c"


def main():
    unit = sys.argv[1] if len(sys.argv) > 1 else "game"
    ORIG, BUILT, MAP, VRAM, FILE_OFF, NM, SRC = target(unit)
    orig = open(ORIG, "rb").read()
    built = open(BUILT, "rb").read()
    built_addr = {}
    for line in open(MAP):
        m = re.match(r"^\s+0x([0-9a-fA-F]{8,16})\s+([A-Za-z_]\w*)\s*$", line)
        if m:
            built_addr[m.group(2)] = int(m.group(1), 16) & 0xFFFFFFFF

    src = open(SRC).read()
    funcs = []
    for path in glob.glob(os.path.join(NM, "*.s")):
        text = open(path).read()
        m = re.search(r"nonmatching (\w+), (0x[0-9A-Fa-f]+)", text)
        # first address after the function's own "nonmatching" line (a .s file can
        # start with migrated rodata such as a jump table)
        a = m and re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ").search(text, m.end())
        if m and a:
            funcs.append((int(a.group(1), 16), m.group(1), int(m.group(2), 16)))

    bad, done = [], 0
    for addr, name, size in sorted(funcs):
        in_c = f'INCLUDE_ASM("{NM}", {name});' not in src
        done += in_c
        b = built_addr.get(name)
        if b is None:
            bad.append((name, "missing from map"))
            continue
        o = orig[addr - VRAM + FILE_OFF:addr - VRAM + FILE_OFF + size]
        n = built[b - VRAM + FILE_OFF:b - VRAM + FILE_OFF + size]
        if b != addr:
            bad.append((name, f"moved {addr:#x} -> {b:#x}" + (" (C)" if in_c else "")))
        elif o != n:
            bad.append((name, "bytes differ" + (" (C)" if in_c else "")))
    for name, why in bad:
        print(f"MISMATCH {name}: {why}")
    print(f"{unit}: {done}/{len(funcs)} functions in C, {len(bad)} mismatching")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
