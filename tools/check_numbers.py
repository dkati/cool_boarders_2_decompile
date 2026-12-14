#!/usr/bin/env python3
"""Compare the calls, variables and numbers of hand-written C with the original.

Functions written as NON_MATCHING are not covered by the sha1 check. This
compiles them with the PS1 compiler and lists, per function:
  calls      functions called by only one of the two
  variables  variables used by only one of the two
  numbers    constants and field offsets in only one of the two (-n; the
             compiler folds numbers in its own way, so many are harmless)
Needs WSL, like the build. Usage (repo root): python tools/check_numbers.py [-n] [NAME...]
"""
import collections
import glob
import os
import re
import subprocess
import sys

OUT = "build/numbers"
SH = r'''cd "$(dirname "$0")/../.."
FL=$(make -f ps1.mk -pn check 2>/dev/null | sed -n 's/^CPP_FLAGS := //p'); CC=$(make -f ps1.mk -pn check 2>/dev/null | sed -n 's/^CC1 := //p')
for f in src/ovl/*.c src/*.c; do b=$(basename $f .c); ( cpp $FL -DNON_MATCHING $f 2>/dev/null |
  $CC -quiet -O2 -G0 -mcpu=3000 -mgas -msoft-float -fno-builtin -o build/numbers/$b.s 2> build/numbers/$b.err ) & done; wait
'''
NUM = re.compile(r"(?<![\w$.])-?(?:0x[0-9A-Fa-f]+|\d+)\b")


def num(x):
    v = int(x, 0) & 0xFFFFFFFF
    return v - (1 << 32) if v >= 1 << 31 else v


def facts(lines):
    calls, syms, nums = set(), set(), set()
    for l in lines:
        l = l.split("#")[0].strip().replace("\t", " ")
        if not l or l.startswith("."):
            continue
        op, _, args = l.partition(" ")
        args = args.strip()
        if op == "jal":
            if not args.startswith("$"):
                calls.add(args)
            continue
        if op[0] in "bj" and op != "break":
            continue
        for s in re.findall(r"(?<![$.\w])([A-Za-z_]\w*)", re.sub(r"%(hi|lo|gp_rel)", "", args)):
            if not re.match(r"jtbl_|L\d|x[0-9A-F]+$", s):
                syms.add(s)
        if "$sp" in args or "$fp" in args and "($fp)" in args or op in ("sll", "sra", "srl"):
            continue
        args = re.sub(r"\b[A-Za-z_]\w*([+-]\d+)?(?=\(|$|,|\))", "", re.sub(r"\$\w+", "", args))
        for x in NUM.findall(args):
            nums.add(num(x))
    return calls, syms, nums


def compiled(path):
    res, name = {}, None
    for l in open(path):
        m = re.match(r"([A-Za-z_]\w*):", l)
        if m:
            name = m.group(1)
            res[name] = []
        elif re.match(r"\s*\.end", l):
            name = None
        elif name:
            res[name].append(l.replace("$sp", "$sp").replace("$29", "$sp"))
    return res


def original(path):
    out = []
    for l in open(path):
        m = re.match(r"\s*/\*.*?\*/\s+(.*)", l)
        if m:
            t = re.sub(r"\(0x([0-9A-F]+) (>> 16|& 0xFFFF)\)", r"0x\1", m.group(1))
            out.append(t)
    return out


def main():
    args = [a for a in sys.argv[1:] if a != "-n"]
    numbers = "-n" in sys.argv
    os.makedirs(OUT, exist_ok=True)
    open(f"{OUT}/run.sh", "w", newline="\n").write(SH)
    p = os.path.abspath(f"{OUT}/run.sh").replace("\\", "/")
    p = f"/mnt/{p[0].lower()}{p[2:]}" if p[1:2] == ":" else p
    subprocess.run(["wsl", "-d", "Ubuntu", "-u", "root", "--", "bash", p], env=dict(os.environ, MSYS_NO_PATHCONV="1"))
    nm = collections.defaultdict(set)  # file -> functions it has as NON_MATCHING
    for f in glob.glob("src/**/*.c", recursive=True):
        t = open(f, encoding="utf-8").read()
        for m in re.finditer(r"^#else\nINCLUDE_ASM\([^,]+, (\w+)\);\n#endif", t, re.M):
            nm[f.replace("\\", "/")].add(m.group(1))
    found = collections.defaultdict(list)
    n = 0
    for s in sorted(glob.glob(f"{OUT}/*.s")):
        b = os.path.basename(s)[:-2]
        ovl = os.path.exists(f"src/ovl/{b}.c")
        src = f"src/ovl/{b}.c" if ovl else f"src/{b}.c"
        for l in open(s[:-2] + ".err"):
            if re.search(r":\d+: (?!warning)", l):
                print("compile error, results for", b, "are not complete:", l.strip())
                break
        funcs = dict.fromkeys(nm[src], src)
        for x in re.findall(r'#include "ovl/shared/(\w+)\.c"', open(src, encoding="utf-8").read()):
            for g in nm[f"src/ovl/shared/{x}.c"]:
                funcs[g] = f"src/ovl/shared/{x}.c"
        code = compiled(s)
        for g, f in funcs.items():
            if args and g not in args:
                continue
            a = [f"asm/ovl/{b}/nonmatchings/{b}/{g}.s"] if ovl else glob.glob(f"asm/nonmatchings/**/{g}.s", recursive=True)
            if g not in code or not a or not os.path.exists(a[0]):
                print("cannot compare", b, g)
                continue
            n += 1
            # static helpers of the file count too
            mine, todo = [], [g]
            seen = set()
            while todo:
                h = todo.pop()
                if h in seen:
                    continue
                seen.add(h)
                mine += code[h]
                todo += [c for c in facts(code[h])[0] if c in code and c.startswith(g + "_") or
                         c in code and re.match(r"s_\w+_[0-9A-F]{8}_\w+$", c)]
            c, o = facts(mine), facts(original(a[0]))
            c = ({x for x in c[0] if x not in seen}, c[1], c[2])
            d = []
            if numbers:
                # the compiler splits offsets (base + rest) and folds products:
                # only numbers that cannot come from such a step are listed
                def close(v, w):
                    return {q for q in v if abs(q) > 8 and q not in w}
                # the compiler output loads a 32-bit number in two halves
                big = {q for q in o[2] if abs(q) > 0x7FFF}
                half = set()
                for q in big:
                    u = q & 0xFFFFFFFF
                    half |= {num(hex(u & 0xFFFF0000)), num(hex((u + 0x8000) & 0xFFFF0000)), u & 0xFFFF,
                             (u & 0xFFFF) - 0x10000}
                ok = {q for q in big if (q & 0xFFFF0000) in {r & 0xFFFF0000 for r in c[2]} or q == -0x80000000}
                o = (o[0], o[1], o[2] - ok)
                c = (c[0], c[1], c[2] - (half - o[2]))
                c, o = (c[0], c[1], close(c[2], o[2]) | (c[2] & o[2])), (o[0], o[1], close(o[2], c[2]) | (c[2] & o[2]))
            for i, what in enumerate(("calls", "variables", "numbers")[:3 if numbers else 2]):
                x, y = o[i] - c[i], c[i] - o[i]
                if what == "variables":
                    strip = lambda v, w: {q for q in v if not q.startswith("D_80") or True}
                    x, y = strip(x, y), strip(y, x)
                if x or y:
                    sh = (lambda q: hex(q)) if what == "numbers" else str
                    d.append(f"{what}: original only [{' '.join(map(sh, sorted(x)))}] C only [{' '.join(map(sh, sorted(y)))}]")
            if d:
                found[(f, g, "\n    ".join(d))].append(b)
    for (f, g, d), os_ in sorted(found.items()):
        print(f"{f}: {g} in {' '.join(os_)}\n    {d}")
    print(f"{n} functions compared, {len(found)} with differences")


if __name__ == "__main__":
    main()
