#!/usr/bin/env python3
"""Find calls in the C code that pass fewer arguments than the callee uses.

The original sometimes leaves an argument in its register and just calls on.
In C that argument must be written out: the matching build cannot tell, but
on the PC the callee would read garbage. The callee's count comes from its C
definition, or else from the argument registers and stack slots its assembly
reads before writing them (a straight scan, so it can be too high or low).
Usage (repo root): python3 tools/check_args.py
"""
import glob
import re


def strip(s):
    s = re.sub(r"/\*.*?\*/", lambda m: re.sub(r"[^\n]", " ", m.group(0)), s, flags=re.S)
    return re.sub(r'"(\\.|[^"\\\n])*"', lambda m: '"' + "_" * (len(m.group(0)) - 2) + '"', s)


def count(s, i):
    """number of arguments in the parentheses that open at i, and their end"""
    depth, commas, some, j = 0, 0, False, i
    while True:
        c = s[j]
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
            if depth == 0:
                return (commas + 1 if some else 0), j
        elif c == "," and depth == 1:
            commas += 1
        if not c.isspace() and j > i:
            some = True
        j += 1


def asm_args(name, seen={}):
    if name in seen:
        return seen[name]
    n = None
    for f in sorted(glob.glob(f"asm/**/{name}.s", recursive=True))[:1]:
        used, written, frame, call = set(), set(), 0, 0
        for line in open(f):
            m = re.match(r"\s*/\*.*?\*/\s+(\S+)\s*(.*)", line)
            if not m:
                continue
            op, rest = m.groups()
            m = re.match(r"\$sp, \$sp, -0x([0-9A-F]+)", rest)
            if op == "addiu" and m:
                frame = int(m.group(1), 16)
            m = re.match(r"\$\w+, +0x([0-9A-F]+)\(\$sp\)", rest)
            if op[0] == "l" and m and frame and int(m.group(1), 16) >= frame + 16:
                used.add((int(m.group(1), 16) - frame) // 4)
            regs = re.findall(r"\$(\w+)", rest)
            reads = op in ("sw", "sh", "sb", "swl", "swr", "mult", "multu", "div", "divu", "jr", "jalr",
                           "mtc2", "ctc2", "j") or op[0] == "b"
            for r in regs[0 if reads else 1:]:
                if re.fullmatch(r"a[0-3]", r) and r not in written:
                    used.add(int(r[1]))
            if not reads and regs:
                written.add(regs[0])
            if call:  # this was the delay slot
                written |= {"a0", "a1", "a2", "a3"}
            call = op in ("jal", "jalr")
        n = max(used, default=-1) + 1
    seen[name] = n
    return n


def main():
    text = {f: strip(open(f, encoding="utf-8").read()) for f in glob.glob("src/**/*.c", recursive=True)}
    defs = {}
    for s in text.values():
        for m in re.finditer(r"^(?!extern|typedef|INCLUDE)[A-Za-z_][\w *]*?\b(\w+)\(", s, re.M):
            n, j = count(s, m.end() - 1)
            if re.match(r"\s*\{", s[j + 1:]):
                defs.setdefault(m.group(1), 0 if s[m.end():j].strip() == "void" else n)
    for f, s in sorted(text.items()):
        for m in re.finditer(r"\b((?:s|func)_\w*[0-9A-F]{8})\(", s):
            line = s[s.rfind("\n", 0, m.start()) + 1:m.start()]
            if not line.startswith((" ", "\t")):
                continue  # a declaration or definition
            n = count(s, m.end() - 1)[0]
            want = defs[m.group(1)] if m.group(1) in defs else asm_args(m.group(1))
            if want is not None and n < want:
                print(f"{f}:{s.count(chr(10), 0, m.start()) + 1}: {m.group(1)} gets {n}, uses {want}"
                      + ("" if m.group(1) in defs else " (from asm)"))


if __name__ == "__main__":
    main()
