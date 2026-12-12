#!/usr/bin/env python3
"""Check shared C files that have several overlays' versions in them.

A file that starts with /* for: bp hp sbc2 */ serves overlays whose original
code differs in some numbers or names (see RO and BY_RIDER in shared.h). This
compiles it once per overlay with the PS1 compiler (the NON_MATCHING code) and
checks that two versions differ in the same numbers as the original assembly.
"BAD" is not always a mistake: the compiler may split a number in two, and
overlays with extra instructions are not compared. Needs WSL, like the build.
Usage (repo root): python tools/check_variants.py [NAME...]
"""
import re,glob,os,subprocess,sys,collections
os.makedirs("build/cvar",exist_ok=True)
jobs=[]
want=sys.argv[1:]
for p in sorted(glob.glob("src/ovl/shared/*.c")):
    h=re.match(r"/\* for: ([\w ]+) \*/",open(p).read()); n=os.path.basename(p)[:-2]
    if not h or (want and n not in want): continue
    for o in h.group(1).split():
        open(f"build/cvar/{n}@{o}.c","w").write(f'#define OVL_{o.upper()}\n#include "ovl/shared.h"\n#define OVL_ASM_DIR ""\n#include "ovl/shared/{n}.c"\n')
    jobs.append((n,h.group(1).split()))
sh='''cd "/mnt/c/Users/Administrator/Desktop/current projects/cool_boarders_2_decompile"
FL=$(make -pn check 2>/dev/null | sed -n 's/^CPP_FLAGS := //p'); CC=$(make -pn check 2>/dev/null | sed -n 's/^CC1 := //p')
ls build/cvar/*.c | xargs -P8 -I{} sh -c "cpp $FL -DNON_MATCHING '{}' 2>'{}.err' | $CC -quiet -O2 -G0 -mcpu=3000 -mgas -msoft-float -fno-builtin -o '{}.s' 2>>'{}.err'"
'''
open("build/cvar.sh","w",newline="\n").write(sh)
env=dict(os.environ,MSYS_NO_PATHCONV="1")
subprocess.run(["wsl","-d","Ubuntu","-u","root","--","bash","/mnt/c/Users/Administrator/Desktop/current projects/cool_boarders_2_decompile/build/cvar.sh"],env=env)
def cc(n,o):
    f=f"build/cvar/{n}@{o}.c.s"
    if not os.path.exists(f): return None
    out=[];on=False
    for l in open(f):
        if re.match(r"\w+:",l): on=True; continue
        if re.match(r"\s*\.end",l): on=False
        l=l.split("#")[0]+"\n"
        if on and re.match(r"\t[a-z#]",l) and not l.startswith("\t."): out.append(re.sub(r"\$L\d+","L",l.strip().replace("\t"," ")))
    return out
def sx(x):
    v=int(x,0); return v-(1<<32) if v>=1<<31 else v
def vals(pairs):
    s=collections.Counter()
    for l,m in pairs:
        p,q=re.findall(r"-?(?:0x[0-9A-Fa-f]+|\b\d+)\b(?!\w)",re.sub(r"\$\w+","R",l)),re.findall(r"-?(?:0x[0-9A-Fa-f]+|\b\d+)\b(?!\w)",re.sub(r"\$\w+","R",m))
        sy=re.findall(r"\b(?:s|sd|func|D)_\w+",l),re.findall(r"\b(?:s|sd|func|D)_\w+",m)
        if sy[0]!=sy[1]: s[tuple(map(tuple,sy))]+=1
        elif p!=q: s[tuple((sx(x),sx(y)) for x,y in zip(p,q) if sx(x)!=sx(y))]+=1
    return s
def body(o,n):
    out=[]
    for l in open(f"asm/ovl/{o}/nonmatchings/{o}/{n}.s"):
        m=re.match(r"\s*/\*.*?\*/\s+(.*)",l)
        if m: out.append(re.sub(r"\s+"," ",re.sub(r"jtbl_\w+","J",re.sub(r"\.L[0-9A-F]+","L",m.group(1)))).strip())
    return [x for x in out if x and x!="nop"]
for n,ovs in jobs:
    er=[l for o in ovs for l in open(f"build/cvar/{n}@{o}.c.err") if re.search(r":\d+: (?!warning)",l)]
    if er: print("ERROR",n,er[0].strip()); continue
    b=ovs[0]; cb=cc(n,b)
    if not cb: print("NOCOMPILE",n,open(f"build/cvar/{n}@{b}.c.err").read()[:200]); continue
    ab=body(b,n); bad=[]
    for t in ovs[1:]:
        ct=cc(n,t); at=body(t,n)
        if not ct: bad.append(f"{t}: no output"); continue
        if len(ab)!=len(at): bad.append(f"{t}: original has other lines"); continue
        if len(ct)!=len(cb): bad.append(f"{t}: compiled lines {len(cb)} / {len(ct)}"); 
        A=vals([(x,y) for x,y in zip(ab,at) if x!=y]); C=vals([(x,y) for x,y in zip(cb,ct) if x!=y])
        if set(A)!=set(C):
            f=lambda S:" ".join("/".join(f"{x[0]:#x}>{x[1]:#x}" if isinstance(x[0],int) else str(x) for x in k) for k in S)
            bad.append(f"{t}: only original [{f(set(A)-set(C))[:300]}] only C [{f(set(C)-set(A))[:300]}]")
    print("good" if not bad else "BAD ",n,*bad,sep="  " if not bad else "\n      ")
