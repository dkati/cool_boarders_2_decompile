#!/usr/bin/env python3
"""Add jump tables to an overlay function's assembly for m2c.

The tables sit in the overlay's data files as bare addresses, and the jump
targets have no labels, so m2c refuses such functions. This prints the
function with a label at every target and the tables as .rodata.
Usage: tools/m2c_jtbl.py asm/ovl/comb/nonmatchings/comb/NAME.s > out.s
"""
import glob
import os
import re
import sys

path = sys.argv[1]
text = open(path).read()
root = path.split("/nonmatchings/")[0]
names = sorted(set(re.findall(r"%lo\((jtbl_[0-9A-F]+)\)", text)))
files = glob.glob(root + "/**/*.s", recursive=True)
targets, rodata = set(), ""
for n in names:
    words = []
    for f in files:
        s = open(f).read()
        i = s.find(f"dlabel {n}\n")
        if i < 0:
            continue
        body = s[i:s.find(f"enddlabel {n}", i)]
        words = re.findall(r"\.word\s+(?:0x|\.L|func_)([0-9A-F]{8})", body)
        words = [w for w in words if int(w, 16)]  # padding after the table
        break
    rodata += f"\n.align 2\ndlabel {n}\n"
    for w in words:
        targets.add(w)
        rodata += f"    .word .L{w}\n"
    rodata += f"enddlabel {n}\n"
out = [".section .text\n"]
for line in text.splitlines(True):
    m = re.match(r"\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ", line)
    if m and m.group(1) in targets and not out[-1].strip().startswith(f".L{m.group(1)}"):
        out.append(f"  .L{m.group(1)}:\n")
    out.append(line)
sys.stdout.write("".join(out))
if rodata:
    sys.stdout.write("\n.section .rodata\n" + rodata)
