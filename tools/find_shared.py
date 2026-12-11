#!/usr/bin/env python3
"""Find functions that are the same code in several overlays.

Each overlay links its own copy of shared code (the race engine, menus...), so
the same C function sits at a different address in each. Two functions count as
the same when their instructions are identical after replacing every address
inside the overlay range (local functions, variables, branch targets) by its
offset from the function start or by a placeholder; calls and accesses to the
main program (below 0x8005AB68) must be the same.

Usage (repo root, after splitting): python3 tools/find_shared.py [--list]
Writes docs/shared_functions.txt: one line per group of identical functions.
"""
import collections
import hashlib
import os
import re
import sys

OVERLAYS = ["init", "mode_sel", "main_sel", "bdedit", "bp", "comb", "ending",
            "free", "hp", "omt", "sbc1", "sbc2", "tm", "vs"]
OVL_START = 0x8005AB68
LINE = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(.*)")
SYM = re.compile(r"\b(?:func|D|jtbl|jlabel)_([0-9A-F]{8})\b|\.L([0-9A-F]{8})\b")


def functions(ovl):
    d = f"asm/ovl/{ovl}/nonmatchings/{ovl}"
    if not os.path.isdir(d):
        return
    for f in sorted(os.listdir(d)):
        if not f.endswith(".s"):
            continue
        name = f[:-2]
        lines = []
        start = None
        for line in open(os.path.join(d, f)):
            m = LINE.search(line)
            if m:
                addr = int(m.group(1), 16)
                if start is None:
                    start = addr
                lines.append((addr, m.group(2).strip()))
        if lines:
            yield name, start, lines


def normalize(start, end, lines):
    out = []
    for _, ins in lines:
        def sub(m):
            a = int(m.group(1) or m.group(2), 16)
            if start <= a < end:
                return f"@+{a - start:X}"  # inside this function
            if a >= OVL_START:
                return "@OVL"  # another overlay function or variable
            return m.group(0)  # the main program: must match
        ins = SYM.sub(sub, ins)
        ins = re.sub(r"\s+", " ", ins)
        out.append(ins)
    return "\n".join(out)


def main():
    groups = collections.defaultdict(list)
    sizes = {}
    for ovl in OVERLAYS:
        for name, start, lines in functions(ovl):
            end = lines[-1][0] + 4
            h = hashlib.sha1(normalize(start, end, lines).encode()).hexdigest()
            groups[h].append((ovl, name))
            sizes[h] = len(lines)
    shared = [(h, g) for h, g in groups.items() if len({o for o, _ in g}) > 1]
    shared.sort(key=lambda x: (-len(x[1]), -sizes[x[0]]))
    total = sum(len(g) for g in groups.values())
    copies = sum(len(g) for _, g in shared)
    with open("docs/shared_functions.txt", "w", newline="\n") as f:
        f.write("# Groups of identical functions in several overlays (tools/find_shared.py)\n"
                "# instructions  copies  overlay:function ...\n")
        for h, g in shared:
            f.write(f"{sizes[h]:5d} {len(g):3d}  " + " ".join(f"{o}:{n}" for o, n in g) + "\n")
    print(f"{total} overlay functions; {len(shared)} groups shared by 2+ overlays "
          f"cover {copies} of them ({sum(sizes[h] * (len(g) - 1) for h, g in shared)} "
          f"instructions written once instead of several times)")
    by_n = collections.Counter(len({o for o, _ in g}) for _, g in shared)
    for n in sorted(by_n, reverse=True):
        print(f"  in {n:2d} overlays: {by_n[n]} groups")


if __name__ == "__main__":
    main()
