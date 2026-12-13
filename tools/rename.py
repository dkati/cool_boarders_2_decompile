#!/usr/bin/env python3
"""Give functions and variables real names, everywhere at once.

Reads lines "OLD NEW" or "OLD NEW OVERLAY" (a file, or standard input; # starts a comment). Each OLD name is replaced
as a whole word in the C code, port/, the symbol lists and the assembly (which git does not have:
a new `make split` writes the same names), and files named after it are renamed. Names of the main
program (func_/D_ + address) are added to symbol_addrs.txt.

Overlays are loaded over each other, so one address can be something else in each of them. A line
"OLD NEW OVERLAY" changes the name only in that overlay: its C file, the shared files it
includes, its assembly and its symbol list, to which the name is added.

Usage (repo root): python3 tools/rename.py names.txt
"""
import glob
import os
import re
import sys

TREES = ["src", "port", "include", "ovl", "asm", "tools/port"]
FILES = ["symbol_addrs.txt", "symbols_psyq.txt", "docs/shared_groups.txt", "docs/overlays.md", "tools/use_shared.py"]
SUFFIXES = (".c", ".h", ".inc", ".s", ".txt", ".ld", ".yaml", ".py")


def overlays_of(path, users):
    """the overlays a file belongs to"""
    path = path.replace(os.sep, "/")
    m = re.match(r"src/ovl/(\w+)\.c$|asm/ovl/(\w+)/|ovl/(\w+)\.", path)
    if m:
        return {m[1] or m[2] or m[3]}
    return users.get(os.path.basename(path), set()) if "src/ovl/shared/" in path else set()


def files():
    out = [f for f in FILES + glob.glob("*.ld") + glob.glob("undefined_*_auto.txt") if os.path.exists(f)]
    for tree in TREES:
        for folder, _, names in os.walk(tree):
            out += [os.path.join(folder, n) for n in names if n.endswith(SUFFIXES)]
    return sorted(set(out))


def main():
    text = open(sys.argv[1]).read() if len(sys.argv) > 1 else sys.stdin.read()
    pairs = [line.split("#")[0].split() for line in text.splitlines()]
    pairs = [(p + [None])[:3] for p in pairs if p]
    if len({p[1] for p in pairs}) != len(pairs):
        sys.exit("a new name is given twice")
    users = {}  # shared file -> overlays that include it
    for path in glob.glob("src/ovl/*.c"):
        for name in re.findall(r'#include "ovl/shared/(\w+\.c)"', open(path, encoding="utf-8").read()):
            users.setdefault(name, set()).add(os.path.basename(path)[:-2])
    scopes = {None: {}}
    for old, name, ovl in pairs:
        scopes.setdefault(ovl, {})[old] = name
    taken = re.compile(r"\b(" + "|".join(re.escape(p[1]) for p in pairs) + r")\b")
    content = {}
    for path in files():
        content[path] = open(path, encoding="utf-8", errors="surrogateescape", newline="").read()
        clash = taken.search(re.sub(r'"[^"\n]*"', "", content[path]))  # not in texts
        if clash:
            sys.exit(f"{clash[1]} is already used in {path}")
    count = {(p[0], p[2]): 0 for p in pairs}
    own = {}  # overlay -> address names in its own files
    for path, old in content.items():
        owners = overlays_of(path, users)
        if len(owners) == 1:
            own.setdefault(next(iter(owners)), set()).update(re.findall(r"\b(?:func|D)_[0-9A-F]{8}\b", old))

    changed = 0
    for path, old in content.items():
        text, base = old, os.path.splitext(os.path.basename(path))[0]
        owners = overlays_of(path, users)
        for ovl, names in scopes.items():
            if ovl and (ovl not in owners or not names):
                continue
            if ovl and len(owners) > 1:  # a shared file: not what another of its overlays has there too
                names = {n: to for n, to in names.items() if not any(n in own.get(o, ()) for o in owners - {ovl})}
            if not names:
                continue
            word = re.compile(r"(?<![A-Za-z0-9_])(ovr_|gm_)?(" + "|".join(map(re.escape, names)) +
                              r")(__\w+)?(?![A-Za-z0-9_])")

            def new(m):
                count[m[2], ovl] += 1
                return (m[1] or "") + names[m[2]] + (m[3] or "")

            text = word.sub(new, text)
            if word.fullmatch(base):
                base = word.sub(new, base)
        if text != old:
            open(path, "w", encoding="utf-8", errors="surrogateescape", newline="").write(text)
            changed += 1
        to = os.path.join(os.path.dirname(path), base + os.path.splitext(path)[1])
        if to != path:
            os.replace(path, to)
    for old, name, ovl in pairs:
        m = re.fullmatch(r"(func|D)_([0-9A-F]{8})", old)
        if not m or (int(m[2], 16) < 0x8005AB68) == bool(ovl):
            continue
        path = f"ovl/{ovl}.symbols.txt" if ovl else "symbol_addrs.txt"
        if not re.search(rf"^{name} =", open(path).read(), re.M):
            with open(path, "a", newline="\n") as f:
                f.write(f"{name} = 0x{m[2]};{' // type:func' if m[1] == 'func' else ''}\n")
    for (n, ovl), c in count.items():
        if not c:
            print("not found:", n, ovl or "")
    print(f"{len(pairs)} names, {sum(count.values())} places, {changed} files")


main()
