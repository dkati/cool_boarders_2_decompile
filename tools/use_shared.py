#!/usr/bin/env python3
"""Use the shared C files in every overlay that has the function.

A function shared by several overlays (see tools/align_shared.py) is written
once, in src/ovl/shared/NAME.c. This script:
  - gives each overlay C file (src/ovl/<overlay>.c, except INIT) the standard
    head: the shared header and OVL_ASM_DIR, the overlay's assembly folder
    (a shared file that is NON_MATCHING uses INCLUDE_ASM(OVL_ASM_DIR, NAME));
  - replaces `INCLUDE_ASM("...", NAME);` with `#include "ovl/shared/NAME.c"`
    for every NAME that has a shared file.

Usage (repo root): python3 tools/use_shared.py
"""
import glob
import os
import re

OVERLAYS = ["mode_sel", "main_sel", "bdedit", "bp", "comb", "ending", "free", "hp",
            "omt", "sbc1", "sbc2", "tm", "vs"]
HEAD = '#include "ovl/shared.h"\n#define OVL_ASM_DIR "asm/ovl/{o}/nonmatchings/{o}"\n'


def main():
    shared = {os.path.basename(p)[:-2] for p in glob.glob("src/ovl/shared/*.c")}
    # A name given to more than one group (same name, different code) must
    # not be shared: the file would replace different code in some overlay.
    seen, dups = set(), set()
    for line in open("docs/shared_groups.txt"):
        if line.startswith("#") or not line.strip():
            continue
        name = line.split()[0]
        (dups if name in seen else seen).add(name)
    for name in sorted(shared & dups):
        print(f"warning: {name} names more than one group, not used")
    shared -= dups
    total = 0
    for o in OVERLAYS:
        path = f"src/ovl/{o}.c"
        if not os.path.exists(path):
            continue
        text = open(path).read()
        if "#define OVL_ASM_DIR" not in text:
            text = text.replace('#include "common.h"\n', HEAD.format(o=o), 1)
        n = 0

        def sub(m):
            nonlocal n
            if m.group(1) in shared:
                n += 1
                return f'#include "ovl/shared/{m.group(1)}.c"'
            return m.group(0)
        text = re.sub(r'INCLUDE_ASM\("asm/ovl/\w+/nonmatchings/\w+", (\w+)\);', sub, text)
        open(path, "w", newline="\n").write(text)
        total += n
        if n:
            print(f"{o}: {n} shared functions now from C")
    print(f"{len(shared)} shared C files, used {total} times")


if __name__ == "__main__":
    main()
