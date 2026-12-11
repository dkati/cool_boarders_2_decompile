#!/usr/bin/env python3
"""Give code shared between overlays the same names in every overlay.

Most overlays link their own copy of the same code (the race engine is in all
9 race overlays), at different addresses. To write such a function once in C
(src/ovl/shared/NAME.c, #included by each overlay's C file), the function and
every overlay function or variable it uses must have the same name everywhere.

1. Functions are grouped by their instructions, with addresses inside the
   overlay range replaced by placeholders (as tools/find_shared.py does).
   Copies inside one overlay are matched up by address order.
2. For each group, the overlay symbols used at the same instruction are joined
   (union-find), together with the functions themselves.
3. A joined set that would give one overlay two different addresses for one
   name (the code is not really the same) is dropped, with the groups using it,
   until no conflict is left.
4. Each set found in 2+ overlays gets a name: s_<overlay>_<address> for
   functions, sd_<overlay>_<address> for variables, after the first overlay of
   REF_ORDER that has it. Jump tables keep their own names.

Writes the names into ovl/<overlay>.symbols.txt (between the markers below) and
docs/shared_groups.txt (the shared functions and the overlays that have them).
Then re-split the overlays (their C files list the new names).

Usage (repo root): python3 tools/align_shared.py
"""
import collections
import hashlib
import os
import re

OVERLAYS = ["mode_sel", "main_sel", "bdedit", "bp", "comb", "ending", "free", "hp",
            "omt", "sbc1", "sbc2", "tm", "vs"]  # INIT stays as it is
REF_ORDER = ["comb", "bp", "free", "hp", "omt", "sbc1", "sbc2", "tm", "vs", "main_sel",
             "mode_sel", "bdedit", "ending"]
OVL_START = 0x8005AB68
BEGIN = "// ---- shared names (tools/align_shared.py) ----"
END = "// ---- end of shared names ----"

INS = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)\s*(.*)")
DATA = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8})")
IDENT = re.compile(r"(?<![$%\w.])([A-Za-z_]\w*)")
LOCAL = re.compile(r"\.L([0-9A-F]{8})\b")


def symbol_table(ovl):
    """name -> address of every label in the overlay's asm and symbol files"""
    addr = {}
    for path in [f"ovl/{ovl}.symbols.txt", "symbol_addrs.txt", "symbols_psyq.txt"]:
        if os.path.exists(path):
            for m in re.finditer(r"^\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)", open(path).read(), re.M):
                addr.setdefault(m.group(1), int(m.group(2), 16))
    for root, _, files in os.walk(f"asm/ovl/{ovl}"):
        for f in files:
            if not f.endswith(".s"):
                continue
            pending = None
            for line in open(os.path.join(root, f)):
                m = re.match(r"\s*(glabel|dlabel)\s+(\w+)", line)
                if m:
                    pending = m.group(2)
                    continue
                if pending:
                    d = DATA.search(line)
                    if d:
                        addr.setdefault(pending, int(d.group(1), 16))
                        pending = None
    return addr


def functions(ovl):
    d = f"asm/ovl/{ovl}/nonmatchings/{ovl}"
    for f in sorted(os.listdir(d)):
        if f.endswith(".s"):
            lines = [(int(m.group(1), 16), m.group(2), m.group(3))
                     for m in map(INS.search, open(os.path.join(d, f))) if m]
            if lines:
                yield f[:-2], lines


def analyse(ovl, name, lines, table):
    """(normalized text, [overlay addresses referenced, in order])"""
    start, end = lines[0][0], lines[-1][0] + 4
    refs = []
    out = []
    for _, op, args in lines:
        def ident(m):
            n = m.group(1)
            a = table.get(n)
            if a is None:
                mm = re.fullmatch(r"(?:func|D|jtbl)_([0-9A-F]{8})", n)
                a = int(mm.group(1), 16) if mm else None
            if a is None or a < OVL_START:
                return n
            if start <= a < end:
                return f"@+{a - start:X}"
            if n.startswith("jtbl_"):
                return "@JT"  # jump tables are not joined
            refs.append(a)
            return "@OVL"
        args = LOCAL.sub(lambda m: f"@+{int(m.group(1), 16) - start:X}", args)
        args = IDENT.sub(ident, args)
        out.append(op + " " + re.sub(r"\s+", " ", args))
    return "\n".join(out), refs


class UF:
    def __init__(self):
        self.p = {}

    def find(self, x):
        self.p.setdefault(x, x)
        while self.p[x] != x:
            self.p[x] = self.p[self.p[x]]
            x = self.p[x]
        return x

    def union(self, a, b):
        self.p[self.find(a)] = self.find(b)


def named_by_hand(ovl):
    """addresses that already have a name in ovl/<ovl>.symbols.txt (not ours)"""
    text = open(f"ovl/{ovl}.symbols.txt").read()
    if BEGIN in text:
        text = text[:text.index(BEGIN)]
    return {int(m.group(1), 16) for m in re.finditer(r"=\s*0x([0-9A-Fa-f]+)", text)}


def main():
    tables = {o: symbol_table(o) for o in OVERLAYS}
    fixed = {(o, a) for o in OVERLAYS for a in named_by_hand(o)}
    starts = {o: {} for o in OVERLAYS}  # address -> current name
    info = {}
    groups = collections.defaultdict(list)
    for o in OVERLAYS:
        for name, lines in functions(o):
            text, refs = analyse(o, name, lines, tables[o])
            starts[o][lines[0][0]] = name
            info[(o, lines[0][0])] = (name, refs, len(lines))
            groups[hashlib.sha1(text.encode()).hexdigest()].append((o, lines[0][0]))
    # split groups into slots: the i-th copy (by address) in each overlay
    slots = []
    for members in groups.values():
        per = collections.defaultdict(list)
        for o, a in members:
            per[o].append(a)
        if len(per) < 2:
            continue
        for i in range(max(len(v) for v in per.values())):
            slot = [(o, sorted(v)[i]) for o, v in per.items() if len(v) > i]
            if len(slot) >= 2:
                slots.append(slot)
    active = set(range(len(slots)))
    while True:
        uf = UF()
        for s in active:
            slot = slots[s]
            for o, a in slot[1:]:
                uf.union(slot[0], (o, a))
            nref = len(info[slot[0]][1])
            for j in range(nref):
                first = (slot[0][0], info[slot[0]][1][j])
                for o, a in slot[1:]:
                    uf.union(first, (o, info[(o, a)][1][j]))
        classes = collections.defaultdict(set)
        for x in list(uf.p):
            classes[uf.find(x)].add(x)
        bad = set()
        for root, members in classes.items():
            per = collections.Counter(o for o, _ in members)
            if any(n > 1 for n in per.values()) or members & fixed:
                bad |= members
        if not bad:
            break
        drop = {s for s in active
                if any(m in bad for m in slots[s])
                or any((o, r) in bad for o, a in slots[s] for r in info[(o, a)][1])}
        active -= drop
    # names
    names = {}  # (overlay, address) -> new name
    for members in classes.values():
        ovls = {o for o, _ in members}
        if len(ovls) < 2:
            continue
        ref = next(o for o in REF_ORDER if o in ovls)
        a = next(a for o, a in members if o == ref)
        is_func = any(a2 in starts[o2] for o2, a2 in members)
        new = f"{'s' if is_func else 'sd'}_{ref}_{a:08X}"
        for m in members:
            names[m] = new
    for o in OVERLAYS:
        path = f"ovl/{o}.symbols.txt"
        text = open(path).read()
        if BEGIN in text:
            text = text[:text.index(BEGIN)].rstrip("\n") + "\n"
        lines = [BEGIN]
        for (oo, a), n in sorted(names.items(), key=lambda x: x[0][1]):
            if oo == o:
                lines.append(f"{n} = 0x{a:08X};" + (" // type:func" if a in starts[o] else ""))
        lines.append(END)
        open(path, "w", newline="\n").write(text + "\n".join(lines) + "\n")
    with open("docs/shared_groups.txt", "w", newline="\n") as f:
        f.write("# Functions written once for several overlays (tools/align_shared.py)\n"
                "# name  instructions  overlays\n")
        rows = sorted({(names[slots[s][0]], info[slots[s][0]][2],
                        " ".join(sorted(o for o, _ in slots[s]))) for s in active},
                      key=lambda r: (-len(r[2].split()), r[0]))
        for n, size, ovls in rows:
            f.write(f"{n} {size} {ovls}\n")
    funcs = sum(len(slots[s]) for s in active)
    print(f"{len(active)} of {len(slots)} shared functions kept (covering {funcs} overlay "
          f"functions); {sum(1 for v in names.values() if v.startswith('sd_'))} variable names, "
          f"{len(names)} names in all")


if __name__ == "__main__":
    main()
