#!/usr/bin/env python3
"""Use the shared C files in every overlay that has the function.

A function shared by several overlays (see tools/align_shared.py) is written
once, in src/ovl/shared/NAME.c. This script:
  - gives each overlay C file (src/ovl/<overlay>.c, except INIT) the standard
    head: the shared header and OVL_ASM_DIR, the overlay's assembly folder
    (a shared file that is NON_MATCHING uses INCLUDE_ASM(OVL_ASM_DIR, NAME));
  - replaces `INCLUDE_ASM("...", NAME);` with `#include "ovl/shared/NAME.c"`
    for every NAME that has a shared file.

With --off it puts all INCLUDE_ASM lines back: splat only writes the assembly
of functions it finds in such a line (make split does this before and after).

Usage (repo root): python3 tools/use_shared.py [--off]
"""
import glob
import os
import re
import sys

OVERLAYS = ["mode_sel", "main_sel", "bdedit", "bp", "comb", "ending", "free", "hp",
            "omt", "sbc1", "sbc2", "tm", "vs"]
HEAD = '#define OVL_{O}\n#include "ovl/shared.h"\n#define OVL_ASM_DIR "asm/ovl/{o}/nonmatchings/{o}"\n'


def off():
    for o in OVERLAYS:
        path = f"src/ovl/{o}.c"
        if os.path.exists(path):
            text = open(path).read()
            text = re.sub(r'#include "ovl/shared/(\w+?)(?:__\w+)?\.c"',
                          rf'INCLUDE_ASM("asm/ovl/{o}/nonmatchings/{o}", \1);', text)
            open(path, "w", newline="\n").write(text)


def main():
    if "--off" in sys.argv:
        return off()
    shared = {os.path.basename(p)[:-2] for p in glob.glob("src/ovl/shared/*.c")}
    # NAME__OVL.c: another version of NAME, for the group that has overlay
    # OVL in it (or for OVL alone if it is in no group)
    variants = {}  # name -> list of (overlay, file)
    for f in sorted(shared):
        if "__" in f:
            name, o = f.split("__")
            variants.setdefault(name, []).append((o, f))
    shared = {f for f in shared if "__" not in f}
    # A name can be given to more than one group (same name, different code).
    # NAME.c is for the first one listed, unless its first line names an
    # overlay of the group it is for: /* group: comb */
    where = {}  # name -> overlays of its group
    chosen = {}
    use = {o: {} for o in OVERLAYS}  # overlay -> name -> file of a variant
    for name, files in variants.items():
        for o, f in files:
            use[o][name] = f
    for name in shared:
        text = open(f"src/ovl/shared/{name}.c").read()
        m = re.match(r"/\* group: (\w+) \*/", text)
        if m:
            chosen[name] = m.group(1)
        # /* for: bp omt hp */ lists the overlays itself: the file has the
        # differences between them in it (see RO in shared.h)
        m = re.match(r"/\* for: ([\w ]+) \*/", text)
        if m:
            chosen[name] = ""
            where[name] = set(m.group(1).split())
    for line in open("docs/shared_groups.txt"):
        if line.startswith("#") or not line.strip():
            continue
        parts = line.split()
        name = parts[0]
        for o, f in variants.get(name, ()):
            if o in parts[2:]:
                for o2 in parts[2:]:
                    use[o2][name] = f
        if name in chosen:
            if chosen[name] not in parts[2:]:
                continue
        elif name in where:
            continue
        where[name] = set(parts[2:])
    # a version can list its overlays with /* for: ... */ as well
    for name, files in variants.items():
        for o, f in files:
            m = re.match(r"/\* for: ([\w ]+) \*/", open(f"src/ovl/shared/{f}.c").read())
            for o2 in m.group(1).split() if m else ():
                use[o2][name] = f
    total = 0
    for o in OVERLAYS:
        path = f"src/ovl/{o}.c"
        if not os.path.exists(path):
            continue
        text = open(path).read()
        if "#define OVL_ASM_DIR" not in text:
            text = text.replace('#include "common.h"\n', HEAD.format(o=o, O=o.upper()), 1)
        n = 0

        # The same name can also be an unrelated function in an overlay
        # outside the group: only the group's overlays get the C file.
        def ok(name):
            return name in shared and o in where.get(name, ())

        def sub(m):
            nonlocal n
            if m.group(1) in use[o]:
                n += 1
                return f'#include "ovl/shared/{use[o][m.group(1)]}.c"'
            if ok(m.group(1)):
                n += 1
                return f'#include "ovl/shared/{m.group(1)}.c"'
            return m.group(0)

        def unsub(m):
            # (the movie player: the same C for copies that differ a little)
            if m.group(1) == "s_mode_sel_80068230" or ok(m.group(1)) or m.group(1) in use[o].values():
                return m.group(0)
            print(f"{o}: {m.group(1)} is not in its group here, back to asm")
            return f'INCLUDE_ASM("asm/ovl/{o}/nonmatchings/{o}", {m.group(1).split("__")[0]});'
        text = re.sub(r'INCLUDE_ASM\("asm/ovl/\w+/nonmatchings/\w+", (\w+)\);', sub, text)
        text = re.sub(r'#include "ovl/shared/(\w+)\.c"', unsub, text)
        open(path, "w", newline="\n").write(text)
        total += n
        if n:
            print(f"{o}: {n} shared functions now from C")
    print(f"{len(shared) + sum(map(len, variants.values()))} shared C files, used {total} times")


if __name__ == "__main__":
    main()
