#!/usr/bin/env python3
"""Find functions that appear (byte-for-byte, ignoring addresses) in several overlays.

Each function is normalised from splat's asm: mnemonics, registers and constants are
kept; symbol names, branch labels and %hi/%lo targets are replaced with placeholders,
because the same source file linked into two overlays lands at different addresses.

Usage (from repo root, after `make split`):
  python3 tools/find_shared_funcs.py            # summary
  python3 tools/find_shared_funcs.py --csv build/shared_funcs.csv
"""
import argparse
import collections
import csv
import glob
import hashlib
import os
import re

INSN = re.compile(r"^\s*/\*\s+[0-9A-F]+\s+([0-9A-F]{8})\s+[0-9A-F]{8}\s+\*/\s+(.*)$")
SYMS = re.compile(r"(?<![\w.])(func_|D_|jtbl_|\.L)[0-9A-F]{8}\b|%(hi|lo)\([^)]*\)")


def functions(path, unit):
    name = None
    body = []
    addr = None
    for line in open(path):
        if line.startswith("glabel "):
            name, body, addr = line.split()[1], [], None
            continue
        if line.startswith("endlabel") and name:
            if body:
                yield unit, name, addr, body
            name = None
            continue
        if name:
            m = INSN.match(line)
            if m:
                addr = addr or int(m.group(1), 16)
                text = SYMS.sub("@", m.group(2))
                body.append(re.sub(r"\s+", " ", text.strip()))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--csv", help="write every shared group to this CSV")
    ap.add_argument("--min-insns", type=int, default=4)
    a = ap.parse_args()

    units = {"main": [os.path.join("asm", n) for n in ("crt0.s", "game.s", "psyq.s")]}
    for d in sorted(glob.glob(os.path.join("asm", "ovl", "*", "4.s"))):
        units[os.path.basename(os.path.dirname(d))] = [d]

    groups = collections.defaultdict(list)
    sizes = {}
    per_unit = collections.Counter()
    for unit, paths in units.items():
        for u, name, addr, body in (fn for p in paths for fn in functions(p, unit)):
            if len(body) < a.min_insns:
                continue
            h = hashlib.sha1("\n".join(body).encode()).hexdigest()[:16]
            groups[h].append((u, name, addr))
            sizes[h] = len(body)
            per_unit[u] += 1

    shared = {h: g for h, g in groups.items() if len({u for u, _, _ in g}) > 1}
    total = sum(len(g) for g in groups.values())
    copies = sum(len(g) for g in shared.values())
    unique = len(groups)
    print(f"functions (>= {a.min_insns} insns): {total}")
    print(f"distinct function bodies: {unique}  ({total - unique} are duplicates)")
    print(f"bodies shared by 2+ binaries: {len(shared)}, covering {copies} copies")
    print(f"distinct instructions to decompile: {sum(sizes.values())} "
          f"of {sum(sizes[h] * len(g) for h, g in groups.items())} total")

    print("\nhow many binaries share each body:")
    spread = collections.Counter(len({u for u, _, _ in g}) for g in shared.values())
    for n in sorted(spread):
        print(f"  in {n:2d} binaries: {spread[n]} bodies")

    print("\npairs of binaries with the most bodies in common:")
    pairs = collections.Counter()
    for g in shared.values():
        us = sorted({u for u, _, _ in g})
        for i in range(len(us)):
            for j in range(i + 1, len(us)):
                pairs[(us[i], us[j])] += 1
    for (x, y), n in pairs.most_common(12):
        print(f"  {x:9s} {y:9s} {n}")

    print("\nper binary: functions / shared with another binary / only here")
    for u in units:
        sh = sum(1 for g in shared.values() for uu, _, _ in g if uu == u)
        print(f"  {u:9s} {per_unit[u]:5d} {sh:5d} {per_unit[u] - sh:5d}")

    if a.csv:
        with open(a.csv, "w", newline="") as f:
            w = csv.writer(f)
            w.writerow(["group", "insns", "binary", "function", "address"])
            for h, g in sorted(shared.items(), key=lambda kv: -len(kv[1])):
                for u, name, addr in g:
                    w.writerow([h, sizes[h], u, name, f"0x{addr:08X}"])
        print(f"\nwrote {a.csv}")


if __name__ == "__main__":
    main()
