import re,glob,os,collections
d=collections.defaultdict(list)
for f in glob.glob("src/ovl/*.c"):
    o=os.path.basename(f)[:-2]
    for n in re.findall(r'^INCLUDE_ASM\("[^"]+", (\w+)\)',open(f,encoding="utf-8").read(),re.M):
        p=f"asm/ovl/{o}/nonmatchings/{o}/{n}.s"
        sz=0
        if os.path.exists(p):
            m=re.search(r'nonmatching \w+, 0x([0-9A-Fa-f]+)',open(p).read()); sz=int(m.group(1),16)//4 if m else 0
        d[n].append((o,sz))
sh=[(v[0][1],n,[o for o,_ in v]) for n,v in d.items() if len(v)>1]
un=[(v[0][1],n,v[0][0]) for n,v in d.items() if len(v)==1]
print("shared",len(sh),"instr",sum(x[0] for x in sh)," single",len(un),"instr",sum(x[0] for x in un))
for x in sorted(sh): print(x[0],x[1],*x[2])
print(collections.Counter(x[2] for x in un))
