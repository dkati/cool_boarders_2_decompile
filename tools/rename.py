#!/usr/bin/env python3
"""Give functions and variables real names, everywhere at once.

Reads lines "OLD NEW" (a file, or standard input; # starts a comment). Each OLD name is replaced
as a whole word in the C code, port/, the symbol lists and the assembly (which git does not have:
a new `make split` writes the same names), and files named after it are renamed. Names of the main
program (func_/D_ + address) are added to symbol_addrs.txt.

Usage (repo root): python3 tools/rename.py names.txt
"""
import glob
import os
import re
import sys

TREES = ["src", "port", "include", "ovl", "asm", "tools/port"]
FILES = ["symbol_addrs.txt", "symbols_psyq.txt", "docs/shared_groups.txt", "docs/overlays.md", "tools/use_shared.py"]
SUFFIXES = (".c", ".h", ".inc", ".s", ".txt", ".ld", ".yaml", ".py")


def files():
    out = [f for f in FILES + glob.glob("*.ld") + glob.glob("undefined_*_auto.txt") if os.path.exists(f)]
    for tree in TREES:
        for folder, _, names in os.walk(tree):
            out += [os.path.join(folder, n) for n in names if n.endswith(SUFFIXES)]
    return sorted(set(out))


def main():
    text = open(sys.argv[1]).read() if len(sys.argv) > 1 else sys.stdin.read()
    pairs = [line.split("#")[0].split() for line in text.splitlines()]
    names = {p[0]: p[1] for p in pairs if p}
    if len(set(names.values())) != len(names):
        sys.exit("a new name is given twice")
    word = re.compile(r"(?<![A-Za-z0-9_])(ovr_|gm_)?(" + "|".join(map(re.escape, names)) + r")(__\w+)?(?![A-Za-z0-9_])")
    taken = re.compile(r"\b(" + "|".join(map(re.escape, names.values())) + r")\b")
    content = {}
    for path in files():
        content[path] = open(path, encoding="utf-8", errors="surrogateescape", newline="").read()
        clash = taken.search(content[path])
        if clash:
            sys.exit(f"{clash[1]} is already used in {path}")
    count = {n: 0 for n in names}

    def new(m):
        count[m[2]] += 1
        return (m[1] or "") + names[m[2]] + (m[3] or "")

    changed = 0
    for path, old in content.items():
        text = word.sub(new, old)
        if text != old:
            open(path, "w", encoding="utf-8", errors="surrogateescape", newline="").write(text)
            changed += 1
        base, ext = os.path.splitext(os.path.basename(path))
        if word.fullmatch(base):
            os.replace(path, os.path.join(os.path.dirname(path), word.sub(new, base) + ext))
    listed = open("symbol_addrs.txt").read()
    with open("symbol_addrs.txt", "a", newline="\n") as f:
        for old, name in names.items():
            m = re.fullmatch(r"(func|D)_([0-9A-F]{8})", old)
            if m and int(m[2], 16) < 0x8005AB68 and not re.search(rf"^{name} =", listed, re.M):
                f.write(f"{name} = 0x{m[2]};{' // type:func' if m[1] == 'func' else ''}\n")
    for n, c in count.items():
        if not c:
            print("not found:", n)
    print(f"{len(names)} names, {sum(count.values())} places, {changed} files")


main()
