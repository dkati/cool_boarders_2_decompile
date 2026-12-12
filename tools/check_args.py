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
import os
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


def asm_args(name, o, seen={}):
    if (name, o) in seen:
        return seen[name, o]
    n = None
    where = [f"asm/ovl/{o}/nonmatchings/{o}/{name}.s"] if o else []
    where += glob.glob(f"asm/nonmatchings/**/{name}.s", recursive=True)
    for f in [f for f in where if os.path.exists(f)][:1]:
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
    seen[name, o] = n
    return n


def load(f):
    """the text of f without comments, its .inc files put in their place"""
    s = strip(open(f, encoding="utf-8").read())
    raw = open(f, encoding="utf-8").read()
    for inc in re.findall(r'#include "([^"]+\.inc)"', raw):
        for p in (f"src/{inc}", os.path.join(os.path.dirname(f), inc)):
            if os.path.exists(p):
                s += "\n" + load(p)
                break
    return s


def active(s, o):
    """s with the lines blanked that #if leaves out in overlay o (a test that
    names PORT is not decided: both its sides stay)"""
    names = {"NON_MATCHING", f"OVL_{o.upper()}"}
    stack = []  # [this side is in, a side was in already, undecided]
    out = []
    for line in s.split("\n"):
        m = re.match(r"\s*#\s*(ifdef|ifndef|if|elif|else|endif|define|undef)\b\s*(.*)", line)
        on = all(x[0] for x in stack)
        if not m:
            out.append(line if on else "")
            continue
        out.append("")
        op, rest = m.groups()
        if op in ("define", "undef"):
            if on:
                (names.add if op == "define" else names.discard)(re.match(r"\w+", rest).group(0))
        elif op == "endif":
            stack.pop()
        elif op == "else":
            stack[-1][0] = stack[-1][2] or not stack[-1][1]
        else:
            if op != "if" and op != "elif":
                rest = ("!" if op == "ifndef" else "") + f"defined({rest})"
            unsure = "PORT" in rest or re.sub(r"defined\(\s*\w+\s*\)|[\s!&|()]", "", rest) != ""
            e = re.sub(r"defined\(\s*(\w+)\s*\)", lambda m: str(m.group(1) in names), rest)
            val = unsure or eval(e.replace("&&", " and ").replace("||", " or ").replace("!", " not "))
            if op == "elif":
                val = val and (stack[-1][2] or not stack[-1][1])
                stack[-1] = [val, stack[-1][1] or val, stack[-1][2] or unsure]
            else:
                stack.append([val, val, unsure])
    return "\n".join(out)


def definitions(s):
    defs = {}
    for m in re.finditer(r"^(?!extern|typedef|INCLUDE)[A-Za-z_][\w *]*?\b(\w+)\(", s, re.M):
        n, j = count(s, m.end() - 1)
        if re.match(r"\s*\{", s[j + 1:]):
            defs.setdefault(m.group(1), 0 if s[m.end():j].strip() == "void" else n)
    return defs


def main():
    """every overlay is looked at on its own: one name can have another version in each"""
    main_text = {f: load(f) for f in glob.glob("src/*.c")}
    main_defs = {}
    for s in main_text.values():
        main_defs.update(definitions(s))
    found = {}
    for o in [""] + sorted(os.path.basename(p)[:-2] for p in glob.glob("src/ovl/*.c")):
        text, defs = main_text, dict(main_defs)
        if o:
            files = [f"src/ovl/{o}.c"]
            files += [f"src/ovl/shared/{n}.c" for n in re.findall(r'#include "ovl/shared/(\w+)\.c"',
                                                                 open(files[0], encoding="utf-8").read())]
            text = {f: active(load(f), o) for f in files}
            for s in text.values():
                defs.update(definitions(s))
        for f, s in sorted(text.items()):
            for m in re.finditer(r"\b((?:s|func)_\w*[0-9A-F]{8})\(", s):
                line = s[s.rfind("\n", 0, m.start()) + 1:m.start()]
                if not line.startswith((" ", "\t")):
                    continue  # a declaration or definition
                n = count(s, m.end() - 1)[0]
                want = defs[m.group(1)] if m.group(1) in defs else asm_args(m.group(1), o)
                if want is not None and n < want:
                    found.setdefault((f, s.count("\n", 0, m.start()) + 1, m.group(1), n, want,
                                      "" if m.group(1) in defs else " (from asm)"), []).append(o)
    for (f, line, name, n, want, how), ovls in sorted(found.items()):
        print(f"{f}:{line}: {name} gets {n}, uses {want}{how} in {' '.join(ovls) or 'main'}")


if __name__ == "__main__":
    main()
