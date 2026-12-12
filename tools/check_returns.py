#!/usr/bin/env python3
"""Find C functions written as `void` whose result the original code uses.

A function that ends with a call leaves that call's result in $v0, and the
original may go on to use it. Written as `void` the matching build can still
be right, but on PC the caller would get garbage.

For every call in the original assembly this looks whether $v0 is read after
it before being set again, and reports the ones whose function is `void` in
src/. Follows straight code and both ways of a branch.
Usage (repo root): python tools/check_returns.py
"""
import collections
import glob
import os
import re

OVERLAYS = {os.path.basename(p)[:-2] for p in glob.glob("src/ovl/*.c")}
READS_ALL = re.compile(r"^(sw|sh|sb|swl|swr|mult|multu|beq|bne|beqz|bnez|blez|bgtz|bltz|bgez|"
                       r"mtc2|ctc2|jr|mthi|mtlo|div|divu|swc2)$")


def parse(path):
    """-> list of (op, args) and labels -> index"""
    code, labels = [], {}
    for line in open(path):
        m = re.match(r"\s*(\.L[0-9A-F]+):", line)
        if m:
            labels[m.group(1)] = len(code)
            continue
        m = re.match(r"\s*/\*.*?\*/\s+(\S+)\s*(.*)", line)
        if m:
            code.append((m.group(1), m.group(2).strip()))
    return code, labels


def effect(op, args):
    """'read', 'write' or None: what this instruction does to $v0"""
    regs = re.findall(r"\$(\w+)", args)
    if "v0" not in regs:
        return None
    if READS_ALL.match(op):
        return "read"
    if "v0" in regs[1:]:
        return "read"
    return "write"


def used(code, labels, i):
    """is $v0 read from instruction i on?"""
    todo, seen = [i], set()
    while todo:
        i = todo.pop()
        while i < len(code) and i not in seen:
            seen.add(i)
            op, args = code[i]
            if op in ("jal", "jalr") or op == "jr":
                # the delay slot still runs
                if i + 1 < len(code) and effect(*code[i + 1]) == "read":
                    return True
                break
            e = effect(op, args)
            if e == "read":
                return True
            if e == "write":
                break
            m = re.search(r"\.L[0-9A-F]+", args)
            if (op.startswith("b") or op == "j") and m:
                if i + 1 < len(code):
                    e = effect(*code[i + 1])
                    if e == "read":
                        return True
                    if e == "write":
                        break
                if m.group(0) in labels:
                    todo.append(labels[m.group(0)])
                if op in ("j", "b"):
                    break
                i += 2
                continue
            i += 1
    return False


def main():
    void = collections.defaultdict(set)  # name -> overlays ("" = main)
    where = {}
    for path in glob.glob("src/**/*.c", recursive=True):
        path = path.replace("\\", "/")
        for m in re.finditer(r"^void (\w+)\([^;]*?\) \{", open(path).read(), re.M):
            void[m.group(1)].add(path)
    inc = collections.defaultdict(dict)  # overlay -> function -> file
    for o in OVERLAYS:
        for m in re.finditer(r'#include "ovl/shared/(\w+)\.c"', open(f"src/ovl/{o}.c").read()):
            inc[o][m.group(1).split("__")[0]] = f"src/ovl/shared/{m.group(1)}.c"
    found = collections.defaultdict(list)
    for path in glob.glob("asm/**/nonmatchings/**/*.s", recursive=True):
        path = path.replace("\\", "/")
        m = re.match(r"asm/ovl/(\w+)/", path)
        o = m.group(1) if m else ""
        code, labels = parse(path)
        for i, (op, args) in enumerate(code):
            if op != "jal" or args not in void:
                continue
            files = void[args]
            src = inc[o].get(args) if o else None
            if src is None:
                src = f"src/ovl/{o}.c" if f"src/ovl/{o}.c" in files else None
            if src is None:
                src = next((f for f in files if not f.startswith("src/ovl")), None)
            if src not in files:
                continue
            if i + 1 < len(code):
                e = effect(*code[i + 1])  # delay slot: before the call
            if used(code, labels, i + 2):
                found[(args, src)].append(path.split("/nonmatchings/")[0][4:] + ":" + os.path.basename(path)[:-2])
    for (name, src), callers in sorted(found.items()):
        print(f"{src}: {name} is void, but its result is used by {', '.join(sorted(set(callers))[:4])}")


if __name__ == "__main__":
    main()
