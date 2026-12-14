#!/usr/bin/env python3
"""Give twins that tools/align_shared.py missed the same name.

align_shared.py only joins functions whose instructions are exactly the same,
and gives up on a whole family when two names clash. This goes further:
  - exact copies and near copies (other field offsets, a few lines more) of a
    function in different overlays are paired, best match first;
  - so are the variables and functions they use at the same instruction;
  - a pair is joined only if no overlay would get one name twice and no name
    given before would change.
New names go into ovl/<overlay>.symbols.txt (block "twin names", above the one
of align_shared.py), the copies that are the same in every way into
docs/shared_groups.txt, and the old func_/D_ names in src/ovl are replaced.
Then re-split the overlays (make -f ps1.mk split).

Usage (repo root): python tools/name_twins.py [--dry]
"""
import collections
import difflib
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
from align_shared import BEGIN as OLD_BEGIN  # noqa: E402
from align_shared import OVERLAYS, REF_ORDER, OVL_START, analyse, functions, symbol_table  # noqa: E402

BEGIN = "// ---- twin names (tools/name_twins.py) ----"
END = "// ---- end of twin names ----"
AUTO = re.compile(r"(?:func|D|jtbl)_[0-9A-F]{8}$")


def main():
    tables = {o: symbol_table(o) for o in OVERLAYS}
    byaddr = {o: {} for o in OVERLAYS}  # address -> given name
    for o in OVERLAYS:
        for n, a in tables[o].items():
            if a >= OVL_START and not AUTO.match(n):
                byaddr[o][a] = n
    fn = {}  # (overlay, address) -> name, normalized lines, per-line reference, text
    for o in OVERLAYS:
        for name, lines in functions(o):
            norm, refs, text = [], [], []
            s, e = lines[0][0], lines[-1][0] + 4
            whole, _ = analyse(o, name, lines, tables[o])
            for ln, one in zip(lines, whole.split("\n")):
                # references of this line alone
                _, r = analyse(o, name, [ln], tables[o])
                r = [a for a in r if not s <= a < e]
                norm.append(one)
                refs.append(r[0] if len(r) == 1 and "@OVL" in one else None)
            fn[(o, s)] = (name, norm, refs, whole)
    print(len(fn), "functions")
    votes = collections.Counter()

    def vote(x, y, w):
        if x[0] != y[0]:
            votes[(x, y) if x < y else (y, x)] += w

    bodies = collections.defaultdict(list)
    for k, v in fn.items():
        bodies[v[3]].append(k)
    for text, ks in bodies.items():
        per = collections.defaultdict(list)
        for o, a in sorted(ks):
            per[o].append(a)
        many = any(len(v) > 1 for v in per.values())
        for o1 in per:
            for o2 in per:
                if o1 >= o2:
                    continue
                for i, a1 in enumerate(per[o1]):
                    for j, a2 in enumerate(per[o2]):
                        same = byaddr[o1].get(a1, 1) == byaddr[o2].get(a2, 2)
                        if i != j and not same:
                            continue
                        w = 1 if many and not same else 20
                        vote((o1, a1), (o2, a2), 1000 if w > 1 else 100)
                        for r1, r2 in zip(fn[(o1, a1)][2], fn[(o2, a2)][2]):
                            if r1 and r2:
                                vote((o1, r1), (o2, r2), w)
    # near copies, one of each body
    reps = sorted(((len(v[1]), k) for k, v in ((ks[0], fn[ks[0]]) for ks in bodies.values())))
    ops = {k: [l.split(" ", 1)[0] for l in fn[k][1]] for _, k in reps}
    cnt = {k: collections.Counter(v) for k, v in ops.items()}
    near = 0
    for i, (li, ki) in enumerate(reps):
        if li < 12:
            continue
        for lj, kj in reps[i + 1:]:
            if lj > li * 1.35:
                break
            need = 0.9 if li < 40 else 0.82
            if 2 * sum((cnt[ki] & cnt[kj]).values()) / (li + lj) < need:
                continue
            sm = difflib.SequenceMatcher(None, ops[ki], ops[kj], autojunk=False)
            ratio = sm.ratio()
            if ratio < need:
                continue
            near += 1
            blocks = sm.get_matching_blocks()
            a, b = fn[ki], fn[kj]
            # how many of the lined-up instructions agree completely
            agree = sum(a[1][x + d] == b[1][y + d] for x, y, n in blocks for d in range(n)) / lj
            for x1 in bodies[a[3]]:
                for x2 in bodies[b[3]]:
                    if x1[0] == x2[0]:
                        continue
                    vote(x1, x2, 200 * ratio + 200 * agree)
                    if agree < 0.5:
                        continue
                    for x, y, n in blocks:
                        for d in range(n):
                            r1, r2 = fn[x1][2][x + d], fn[x2][2][y + d]
                            if r1 and r2 and a[1][x + d] == b[1][y + d]:
                                vote((x1[0], r1), (x2[0], r2), 1)
    print(len(bodies), "different bodies,", near, "near pairs,", len(votes), "pairs of symbols")
    # constrained joining
    parent, members, given = {}, {}, {}

    def find(x):
        if x not in parent:
            parent[x], members[x] = x, {x[0]: x[1]}
            n = byaddr[x[0]].get(x[1])
            given[x] = n
            if n:
                # everything with this name already is one set
                for o in OVERLAYS:
                    for a in names[n].get(o, ()):
                        parent[(o, a)] = x
                        members[x][o] = a
        while parent[x] != x:
            x = parent[x]
        return x

    names = collections.defaultdict(lambda: collections.defaultdict(list))
    for o in OVERLAYS:
        for a, n in byaddr[o].items():
            names[n][o].append(a)
    isfunc = set(fn)
    for (x, y), w in sorted(votes.items(), key=lambda v: (-v[1], v[0])):
        if (x in isfunc) != (y in isfunc) or w < 1:
            continue
        rx, ry = find(x), find(y)
        if rx == ry or (given[rx] and given[ry]):
            continue
        if set(members[rx]) & set(members[ry]):
            continue
        parent[ry] = rx
        members[rx].update(members[ry])
        given[rx] = given[rx] or given[ry]
    new = {o: {} for o in OVERLAYS}
    for x in list(parent):
        if find(x) != x or len(members[x]) < 2:
            continue
        n = given[x]
        if not n:
            ref = next(o for o in REF_ORDER if o in members[x])
            n = f"{'s' if x in isfunc else 'sd'}_{ref}_{members[x][ref]:08X}"
        for o, a in members[x].items():
            if a not in byaddr[o]:
                new[o][a] = n
    for o in OVERLAYS:
        used = set(byaddr[o].values())
        for a in [a for a, n in new[o].items() if n in used]:
            print(f"{o}: {new[o][a]} is taken, {a:08X} not named")
            del new[o][a]
    nf = sum((o, a) in isfunc for o in new for a in new[o])
    print(f"{sum(map(len, new.values()))} new names, {nf} of them functions")
    if "--dry" in sys.argv:
        return
    for o in OVERLAYS:
        if not new[o]:
            continue
        path = f"ovl/{o}.symbols.txt"
        text = open(path).read()
        lines = [f"{n} = 0x{a:08X};" + (" // type:func" if (o, a) in isfunc else "")
                 for a, n in sorted(new[o].items())]
        if BEGIN in text:
            text = text.replace(END, "\n".join(lines) + "\n" + END)
        else:
            block = "\n".join([BEGIN] + lines + [END]) + "\n"
            i = text.index(OLD_BEGIN) if OLD_BEGIN in text else len(text)
            text = text[:i] + block + text[i:]
        open(path, "w", newline="\n").write(text)
    # groups: the same text with the same names
    def full(k):
        o, _ = k
        v = fn[k]
        out = []
        for l, r in zip(v[1], v[2]):
            n = byaddr[o].get(r) or new[o].get(r) or (f"{o}:{r:X}" if r else "")
            out.append(l + " " + n)
        return "\n".join(out)
    name = lambda k: byaddr[k[0]].get(k[1]) or new[k[0]].get(k[1])  # noqa: E731
    path = "docs/shared_groups.txt"
    rows = [l.rstrip("\n") for l in open(path)]
    key = {}  # (name, text) -> row
    starts = collections.defaultdict(dict)
    for k in fn:
        if name(k):
            starts[name(k)][k[0]] = k
    for i, l in enumerate(rows):
        p = l.split()
        if l.startswith("#") or len(p) < 3 or p[0] not in starts:
            continue
        for o in p[2:]:
            if o in starts[p[0]]:
                key.setdefault((p[0], full(starts[p[0]][o])), i)
    fresh = []
    for n, per in sorted(starts.items()):
        groups = collections.defaultdict(list)
        for o, k in per.items():
            if k[1] in new[o]:
                groups[full(k)].append(o)
        if not groups:
            continue
        for text, ovls in groups.items():
            i = key.get((n, text))
            if i is not None:
                p = rows[i].split()
                rows[i] = " ".join(p[:2] + sorted(set(p[2:]) | set(ovls)))
            else:
                fresh.append(f"{n} {text.count(chr(10)) + 1} {' '.join(sorted(ovls))}")
    if fresh:
        rows += ["# twins found by tools/name_twins.py"] + fresh
    open(path, "w", newline="\n").write("\n".join(rows) + "\n")
    # sources
    group_of = {}
    for o in OVERLAYS:
        for m in re.finditer(r'#include "ovl/shared/(\w+)\.c"', open(f"src/ovl/{o}.c").read()):
            group_of.setdefault(m.group(1), o)

    def rename(path, o):
        s = open(path, newline="").read()
        t = re.sub(r"\b(?:func|D)_(800[0-9A-F]{5})\b",
                   lambda m: new[o].get(int(m.group(1), 16), m.group(0)), s)
        if t != s:
            open(path, "w", newline="").write(t)
    for o in OVERLAYS:
        rename(f"src/ovl/{o}.c", o)
    for path in glob.glob("src/ovl/shared/*.c"):
        o = group_of.get(os.path.basename(path)[:-2])
        if o:
            rename(path, o)


if __name__ == "__main__":
    main()
