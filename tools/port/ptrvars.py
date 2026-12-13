#!/usr/bin/env python3
"""Which of the game's variables hold pointers (for the 64-bit PC program, where those are larger).

    ptrvars.py OUTDIR UNITS...     (after gen_game_glue.py has written OUTDIR/*_syms.s)

Reads the declarations of the C code with clang and works out where everything in each variable is
with 4-byte and with 8-byte pointers. Writes OUTDIR/ptrvars.json for gen_vars.py: for "main" and
every overlay, by address on the PS1: [size, size on the PC, parts, name, type], a part being
[place, place on the PC, size]; size 0 is a pointer.
"""
import json
import os
import re
import subprocess
import sys

CLANG = os.environ.get("CLANG", "clang")
FLAGS = ("-std=gnu89 -DM2CTX -DNON_MATCHING -DPORT -fno-builtin -Iinclude -Isrc -w "
         "-Wno-error=incompatible-pointer-types -Wno-error=int-conversion").split()
SCALAR = {"char": 1, "signed char": 1, "unsigned char": 1, "short": 2, "unsigned short": 2, "int": 4,
          "unsigned int": 4, "long": 4, "unsigned long": 4, "float": 4, "double": 8, "long long": 8,
          "unsigned long long": 8}


MAIN_END = 0x8005AB68


class Unit:
    """The types of one C file; a type's layout is (size4, align4, size8, align8, parts)"""

    def __init__(self, tree):
        self.typedefs, self.records, self.vars, self.done = {}, {}, {}, {}
        self.walk(tree)

    def walk(self, n):
        kind = n.get("kind")
        if kind == "RecordDecl" and n.get("completeDefinition"):
            fields = []
            for c in n.get("inner", []):
                if c.get("kind") == "RecordDecl":
                    self.walk(c)
                if c.get("kind") == "FieldDecl":
                    owned = [x["id"] for x in n["inner"] if x.get("kind") == "RecordDecl" and x["id"] in self.records]
                    fields.append((c["type"]["qualType"], c.get("isBitfield"), owned[-1] if owned else None))
            self.records[n["id"]] = (n.get("tagUsed"), fields)
            if n.get("name"):
                self.typedefs[f"{n['tagUsed']} {n['name']}"] = n["id"]
            return
        if kind == "TypedefDecl":
            self.typedefs[n["name"]] = self.owned(n) or n["type"]["qualType"]
        if kind == "VarDecl" and n.get("name"):
            self.vars.setdefault(n["name"], []).append((n["type"]["qualType"], self.last_record))
        if kind == "RecordDecl" or kind == "FunctionDecl":
            return
        self.last_record = None
        for c in n.get("inner", []):
            if c:
                self.walk(c)
                if c.get("kind") == "RecordDecl":
                    self.last_record = c.get("id")

    last_record = None

    def owned(self, n):
        for c in n.get("inner", []):
            d = c.get("decl") or c.get("ownedTagDecl")
            if d and d.get("kind") == "RecordDecl":
                return d["id"] if d["id"] in self.records else None
            if c.get("kind") in ("ElaboratedType", "RecordType"):
                r = self.owned(c)
                if r:
                    return r
        return None

    def layout(self, t, owned=None):
        t = re.sub(r"\b(const|volatile|extern|static)\b", "", t)
        t = re.sub(r"\s+", " ", t).strip()
        if t in self.records:
            return self.record(t)
        m = re.match(r"(.*?)\(\*((?:\[\d*\])*)\)", t)  # pointer to a function or an array
        if m and "unnamed" not in m[1]:
            return self.array((4, 4, 8, 8, [(0, 0, 0)]), m[2])
        m = re.match(r"(.*?)\s*((?:\[\d*\])+)$", t)
        if m:
            return self.array(self.layout(m[1], owned), m[2])
        if t.endswith("*"):
            return 4, 4, 8, 8, [(0, 0, 0)]
        if t in SCALAR:
            n = SCALAR[t]
            return n, n, n, n, [(0, 0, n)]
        if t.startswith("enum"):
            return 4, 4, 4, 4, [(0, 0, 4)]
        if "unnamed" in t or "anonymous" in t:
            return self.record(owned)
        if t not in self.typedefs:
            raise KeyError(t)
        return self.layout(self.typedefs[t])

    @staticmethod
    def array(e, dims):
        for d in reversed(re.findall(r"\[(\d*)\]", dims)):
            n = int(d or 0)
            e = e[0] * n, e[1], e[2] * n, e[3], [(a + i * e[0], b + i * e[2], s) for i in range(n or 1) for a, b, s in e[4]]
        return e

    def record(self, i):
        if i in self.done:
            return self.done[i]
        tag, fields = self.records[i]
        at4 = at8 = size4 = size8 = 0
        al4 = al8 = 1
        parts = []
        for t, bits, owned in fields:
            if bits:
                raise KeyError("bit field in " + t)
            s4, a4, s8, a8, p = self.layout(t, owned)
            if tag == "union":
                at4 = at8 = 0
                if size4 and any(x[2] == 0 for x in p + parts):
                    raise KeyError("pointer in a union")
            at4, at8 = -(-at4 // a4) * a4, -(-at8 // a8) * a8
            if tag != "union" or not parts or s4 > size4:
                parts = (parts if tag != "union" else []) + [(at4 + a, at8 + b, s) for a, b, s in p]
            at4, at8 = at4 + s4, at8 + s8
            size4, size8, al4, al8 = max(size4, at4), max(size8, at8), max(al4, a4), max(al8, a8)
        self.done[i] = r = -(-size4 // al4) * al4, al4, -(-size8 // al8) * al8, al8, parts
        return r


def merge(parts):
    out = []
    for a, b, s in parts:
        if s and out and out[-1][2] and out[-1][0] + out[-1][2] == a and out[-1][1] + out[-1][2] == b:
            out[-1][2] += s
        else:
            out.append([a, b, s])
    return out


def main():
    out, units = sys.argv[1], sys.argv[2:]
    units_, found = {}, []
    for u in ["game"] + units:
        src = "src/game.c" if u == "game" else f"src/ovl/{u}.c"
        if not os.path.exists(src):
            continue
        text = subprocess.run([CLANG, "--target=x86_64-w64-mingw32", *FLAGS, "-Xclang", "-ast-dump=json",
                               "-fsyntax-only", src], capture_output=True).stdout
        unit = Unit(json.loads(text))
        pre = "" if u == "game" else f"{u}_c_"
        for line in open(os.path.join(out, f"{u}_syms.s")):
            m = re.match(r"\s*\.set (\w+), 0x([0-9A-F]{8})", line)
            if not m:
                continue
            name, addr = m[1][len(pre):], m[2]
            if name not in unit.vars:
                sys.exit(f"ptrvars: {u}: {name} is not declared")
            for t, rec in unit.vars[name]:
                found.append((u, name, int(addr, 16), t, rec))
        units_[u] = unit
    # an array without a length goes on until the next variable
    result = {}
    starts = {}
    for u, name, addr, t, rec in found:
        starts.setdefault("main" if addr < MAIN_END else u, set()).add(addr)
    for u, name, addr, t, rec in found:
        block = "main" if addr < MAIN_END else u
        try:
            if "[]" in t:
                one = units_[u].layout(t.replace("[]", "[1]", 1), rec)
                if not any(p[2] == 0 for p in one[4]):
                    continue
                t = t.replace("[]", f"[{max(1, (min([a for a in starts[block] if a > addr], default=addr) - addr) // one[0])}]", 1)
            s4, a4, s8, a8, parts = units_[u].layout(t, rec)
        except KeyError as e:
            sys.exit(f"ptrvars: {u}: {name} ({t}): {e}")
        if not any(p[2] == 0 for p in parts):
            continue
        old = result.setdefault(block, {}).get(f"{addr:08X}")
        new = [s4, s8, merge(parts), name, t]
        if old and new[2] != old[2] and new[2] != old[2][:len(new[2])] and old[2] != new[2][:len(old[2])]:
            sys.exit(f"ptrvars: {name} at {addr:08X} is {t} in {u}, but also {old[4]}")
        if not old or s4 > old[0]:
            result[block][f"{addr:08X}"] = new
    json.dump(result, open(os.path.join(out, "ptrvars.json"), "w"))


if __name__ == "__main__":
    main()
