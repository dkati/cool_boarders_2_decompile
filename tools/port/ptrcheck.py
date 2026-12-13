"""Find places where a pointer is kept in a number, which a 64-bit program would cut in half.
1. clang's warnings when src is compiled for 64-bit
2. calls through declarations without parameters: a pointer where the function takes a number,
   or the other way round (the compiler says nothing about these)
Both should find nothing. Usage, from the project's folder: python tools/port/ptrcheck.py"""
import subprocess,os,json,re,sys
CL=os.path.expanduser('~/.local/share/retcomm/toolchains/cmake-clang-v1/latest/bin/clang')
OV="init mode_sel main_sel bp comb ending free hp omt sbc1 sbc2 tm vs".split()
F="-std=gnu89 -DNON_MATCHING -DPORT -fno-builtin -Iinclude -Isrc -w -Wno-error=int-conversion -Wno-error=incompatible-pointer-types".split()
def cls(t):
    t=t.get('desugaredQualType') or t['qualType']
    if t.endswith('*') or '(*)' in t or t.endswith(']'): return 'P'
    if '(' in t: return 'P'
    if '__int64' in t or 'long long' in t: return 'L'
    return 'I'
defs={};calls=[];casts=set()
def walk(n,st,u):
    loc=n.get('loc') or {}; 
    for k in (loc,(n.get('range') or {}).get('begin') or {}):
        for q in (k,k.get('expansionLoc') or {}):
            if q.get('file'): st['f']=q['file']
            if q.get('line'): st['l']=q['line']
    k=n.get('kind')
    if k=='FunctionDecl':
        st['fn']=n['name']; body=any(c.get('kind')=='CompoundStmt' for c in n.get('inner',[]))
        ps=[c for c in n.get('inner',[]) if c.get('kind')=='ParmVarDecl']
        ret=n['type']['qualType'].split('(')[0]
        if body or ps: defs.setdefault((u,n['name']),([cls(p['type']) for p in ps],'P' if '*' in ret else 'I',body))
    if k=='CallExpr':
        c=n['inner']; e=c[0]
        while e.get('inner'): e=e['inner'][0]
        r=e.get('referencedDecl')
        if r and r['kind']=='FunctionDecl':
            t=r['type']['qualType']; args=[]
            for a in c[1:]:
                zero=False;b=a
                while b.get('kind') in('ImplicitCastExpr','ParenExpr','CStyleCastExpr') and b.get('inner'): b=b['inner'][0]
                zero=b.get('kind')=='IntegerLiteral' and b.get('value')=='0'
                args.append('0' if zero else cls(a['type']))
            calls.append((u,r['name'],args,st['f'],st['l'],st['fn'],'*' in t.split('(')[0]))
    for c in n.get('inner',[]): walk(c,st,u)
sys.setrecursionlimit(100000)
for u in ['game']+OV:
    src='src/game.c' if u=='game' else f'src/ovl/{u}.c'
    w=subprocess.run([CL,'--target=x86_64-w64-mingw32',*[f for f in F if f!='-w'],'-Wno-everything','-Wint-to-pointer-cast','-Wpointer-to-int-cast','-Wvoid-pointer-to-int-cast','-ferror-limit=0','-Wint-conversion','-fsyntax-only',src],capture_output=True,text=True).stderr
    casts|=set(re.findall(r'^src\S*: (?:warning|error): .*',w,re.M))
    o=subprocess.run([CL,'--target=x86_64-w64-mingw32',*F,'-Xclang','-ast-dump=json','-fsyntax-only',src],capture_output=True,text=True,encoding='utf-8').stdout
    walk(json.loads(o),{'f':src,'l':0,'fn':''},u)
seen=set()
for u,n,args,f,l,fn,rp in calls:
    d=defs.get((u,n)) 
    if not d or not d[2]: d=defs.get(('game',n)) or d
    if not d: continue
    for i,(a,b) in enumerate(zip(args,d[0])):
        if a!=b and a in'PI' and b in 'PI':
            m=(f.replace('\\','/'),fn,n,i+1,f'{a}->{b}')
            if m not in seen: seen.add(m); print(f'{m[0]}:{l} {fn} calls {n}: argument {i+1} is {"a pointer" if a=="P" else "a number"}, wanted {"a pointer" if b=="P" else "a number"}')
    if d[2] and (d[1]=='P')!=rp and (f,fn,n) not in seen: seen.add((f,fn,n)); print(f'{f}:{l} {fn}: result of {n}: declared {"pointer" if rp else "number"}, is {d[1]}')
print(*sorted(casts),sep='\n')
print(len(casts),'casts,',len(seen),'calls')
