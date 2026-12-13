#!/usr/bin/env python3
"""Take library functions out of recompiled C (all of them, with everything they call) and write
them as one C file, for tools/port/gtetest.sh.
    gtetest.py OUT.c NAMES.txt MAIN_00.c MAIN_01.c ..."""
import re, sys

out, names, files = sys.argv[1], sys.argv[2], sys.argv[3:]
want = [l.split()[0] for l in open(names) if l.strip() and l[0] != '#']
body, name_of = {}, {}
for f in files:
    for m in re.finditer(r'^void (f_[0-9A-F]{8})\(CPU \*c\) /\* (\S+) \*/\n\{.*?^\}\n', open(f).read(), re.M | re.S):
        body[m[1]] = m[0]
        name_of[m[2]] = m[1]
# libgpu's functions (the tester has its own) and a patch of the PS1's system are not run
SPECIAL = ['ClearOTagR', 'ResetGraph', 'PutDrawEnv', 'PutDispEnv', 'SetDispMask', 'DrawOTag', 'GetGraphType']
for n in SPECIAL + ['_patch_gte']:
    body[name_of[n]] = 'void ovr_%s(CPU *c);\nvoid %s(CPU *c) { %s; }\n' % (n, name_of[n], '(void)c' if n[0] == '_' else 'ovr_%s(c)' % n)
# GsSortObject4 finds its drawing functions in a table
drawers = [f for n, f in name_of.items() if re.match('GsTMD(fast|div)', n)] + [
    'f_8003319C', 'f_800333D4', 'f_800342BC', 'f_80034500', 'f_80024A48', 'f_80034C38']
todo, used = [name_of[n] for n in want + ['InitClip']] + drawers, set()
while todo:
    f = todo.pop()
    if f in used or f not in body:
        continue
    used.add(f)
    todo += re.findall(r'\b(f_[0-9A-F]{8})\(c\)', body[f])
text = ''.join(body[f] for f in sorted(used))
calls = set(re.findall(r'\b(f_[0-9A-F]{8})\(c\)', text))
with open(out, 'w') as o:
    o.write('#include "native.h"\n#include "gtetest.h"\n')
    o.writelines('void %s(CPU *c);\n' % f for f in sorted(calls | used))
    o.writelines('void %s(CPU *c) { (void)c; }\n' % f for f in sorted(calls - used))
    o.write(text)
    for n in want:
        o.write('FROM_PS1(%s)\n' % n)
    o.writelines('FROM_PS1(%s)\n' % n for n in SPECIAL + ['InitClip'])
    o.write('void orig_InitClip(CPU *c) { %s(c); }\n' % name_of['InitClip'])
    o.write('const Drawer drawers[] = {\n')
    o.writelines('    {0x%s, %s},\n' % (f[2:], f) for f in drawers)
    o.write('};\nconst int drawer_count = sizeof drawers / sizeof drawers[0];\n')
    o.write('const Test tests[] = {\n')
    for l in open(names):
        if l.strip() and l[0] != '#':
            n, sig = l.split()
            o.write('    {"%s", "%s", %s, ovr_%s},\n' % (n, sig, name_of[n], n))
    o.write('};\nconst int test_count = sizeof tests / sizeof tests[0];\n')
