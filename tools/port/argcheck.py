#!/usr/bin/env python3
"""Calls whose arguments point to another structure than the function's parameter.

The game's C calls many functions without saying what their parameters are, so no compiler
warns when the two sides use different structures. That only matters where a structure has
pointers in it: those are longer in the 64-bit program, so the members are at other places.
This lists every such call, and every cast between two such structures.

Usage (repo root): python3 tools/port/argcheck.py [CLANG]
"""
import collections
import glob
import os
import re
import subprocess
import sys

FLAGS = ("--target=x86_64-w64-mingw32 -std=gnu89 -DM2CTX -DNON_MATCHING -DPORT -w -fsyntax-only -fno-builtin "
         "-Wno-error=incompatible-pointer-types -Iinclude -Isrc -Xclang -ast-dump -fno-color-diagnostics").split()
CLANG = sys.argv[1] if len(sys.argv) > 1 else os.path.expanduser(
    "~/.local/share/retcomm/toolchains/cmake-clang-v1/latest/bin/clang")
NODE = re.compile(r"^([ |`-]*)(\w+) (0x[0-9a-f]+)")
TYPE = re.compile(r"'([^']*)'(?::'([^']*)')?")
params = {}                 # function -> types of its parameters
calls = []                  # (unit, caller, function, argument types)
casts = []
records = {}                # unit, structure -> fields


def base(t):
    """The structure a pointer type points to."""
    m = re.fullmatch(r"(?:const |volatile |struct )*(\w+) ?\*", t)
    return m and m[1]


def unit(path):
    out = subprocess.Popen([CLANG, *FLAGS, path], stdout=subprocess.PIPE, text=True, encoding="utf-8",
                           errors="replace")
    stack, fn, rec, depth_fn = [], "", None, 0
    defs, pending, last_fields = {}, None, []
    open_calls = []          # [depth, name, arguments, is the callee seen]
    for line in out.stdout:
        m = NODE.match(line)
        if not m:
            continue
        d, kind = len(m[1]), m[2]
        while open_calls and d <= open_calls[-1][0]:
            c = open_calls.pop()
            if c[1]:
                calls.append((path, fn, c[1], c[2]))
        if kind == "FunctionDecl":
            n = re.search(r" (\w+) '[^']*'(?: static| extern| inline)*\s*$", line)
            pending = (n[1] if n else "", d, [])
        elif kind == "ParmVarDecl" and pending and d == pending[1] + 2:
            t = TYPE.search(line)
            pending[2].append(t[1])
        elif kind == "CompoundStmt" and pending and d == pending[1] + 2:
            params.setdefault(pending[0], (path, pending[2]))
            params[path, pending[0]] = (path, pending[2])
            fn = pending[0]
        elif kind == "RecordDecl":
            rec = (d, [])
        elif kind == "FieldDecl" and rec:
            rec[1].append(line.rsplit(" '", 1)[0].split()[-1] + " " + TYPE.search(line)[1])
        elif kind == "TypedefDecl":
            n = re.search(r" (\w+) '", line)
            if n and rec:
                records[path, n[1]] = rec[1]
                rec = None
        if open_calls and d == open_calls[-1][0] + 2:
            c = open_calls[-1]
            t = TYPE.search(line)
            if not c[3]:
                c[3] = True
                c[4] = d
            elif t:
                c[2].append(t[1])
        if open_calls and kind == "DeclRefExpr" and not open_calls[-1][1] and not open_calls[-1][2]:
            n = re.search(r"Function 0x\w+ '(\w+)'", line)
            if n:
                open_calls[-1][1] = n[1]
        if kind == "CallExpr":
            open_calls.append([d, "", [], False, 0])
        if kind == "CStyleCastExpr":
            casts.append([path, fn, TYPE.search(line)[1], d, None])
        elif casts and casts[-1][0] == path and casts[-1][4] is None:
            t = TYPE.search(line)
            casts[-1][4] = t[1] if t else ""
    out.wait()


def has_pointer(path, name, seen=()):
    if name in ("GameFunc",):
        return True
    f = records.get((path, name))
    if not f or name in seen:
        return False
    return any("*" in x or any(has_pointer(path, w, seen + (name,)) for w in re.findall(r"\w+", x.split(" ", 1)[1]))
               for x in f)


PLAIN = ("void", "u8", "s8", "char")        # says nothing about a structure
units = ["src/game.c"] + sorted(glob.glob("src/ovl/*.c"))
for u in units:
    unit(u.replace("\\", "/"))
found = collections.defaultdict(set)
for path, fn, name, args in calls:
    if name not in params:
        continue
    where, want = params.get((path, name)) or params[name]
    for i, (a, w) in enumerate(zip(args, want)):
        x, y = base(a), base(w)
        if a == w or x == y and records.get((path, x)) == records.get((where, y)):
            continue
        if not ("*" in a and "*" in w):
            if ("*" in a) != ("*" in w) and "(*)" not in a + w and a != "int":
                found[f"{fn} -> {name}, argument {i + 1}: {a} for {w}"].add(path)
            continue
        if x in ("void", None) or y == "void" or x in PLAIN and y in PLAIN:
            continue
        if (x and has_pointer(path, x)) or (y and has_pointer(where, y)) or "**" in a.replace(" ", "") + w.replace(" ", ""):
            found[f"{fn} -> {name}, argument {i + 1}: {a} for {w}"].add(path)
for path, fn, to, d, frm in casts:
    x, y = base(to), base(frm or "")
    if x and y and x != y and x not in PLAIN and y not in PLAIN and (has_pointer(path, x) or has_pointer(path, y)):
        found[f"{fn}: cast of {frm} to {to}"].add(path)
for k in sorted(found):
    print(k, " ".join(sorted(re.sub(r".*/|\.c", "", p) for p in found[k])))
print(len(calls), "calls,", sum(type(k) is str for k in params), "functions,", len(found), "to look at")
