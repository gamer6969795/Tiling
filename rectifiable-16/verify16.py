"""Re-checks all 16 results. Needs python-sat and g++ builds of band.cpp and rect_tiler.cpp (the latter from the catalogue repo, tools/cpp).
Usage: verify16.py <path to RectifiablePolyominoes checkout>"""
import sys,glob,json,subprocess,time,itertools,os
from lib import *
from pysat.solvers import Solver
REPO=sys.argv[1]
C="f040 e0c040 f060 f8f020 f0f8c080 f8fc80 ff7e3c18 fffefc1810 xff00.ff80.c000.8000 xff80.7e00.7800.2000 xffc0.ff80.3f00.3e00.0c00.0800 xfff0.ffe0.3fc0.3f80.0f00.0e00".split()
B={"xfff8.fffc.8000":(13,16),"xffff80.ffffc0.800000":(17,20),"xfffff8.fffffc.800000":(21,24),"xffffff80.ffffffc0.80000000":(25,28)}
def ostr(id): return '|'.join(' '.join(f'{x},{y}' for x,y in c) for o,c in orients(parse(id)))
def band(id,mode,h,K): return subprocess.run(['./band',mode,str(h),str(K),'8000000',ostr(id)],capture_output=True,text=True,check=True).stdout.strip()
def full(id):
    out={}
    for o in range(8):
        c=parse(id)
        for _ in range(o%4): c=[(-y,x) for x,y in c]
        if o>=4: c=[(-x,y) for x,y in c]
        mx=min(x for x,y in c);my=min(y for x,y in c); out[o]=[(x-mx,y-my) for x,y in c]
    return out
def grid(id,W,H,pl):
    O=full(id);g={}
    for i,(o,X,Y) in enumerate(pl):
        for x,y in O[o]:
            p=(X+x,Y+y); assert 0<=p[0]<W and 0<=p[1]<H and p not in g; g[p]=i
    assert len(g)==W*H; return g
def colorable(g,n,K):
    E={tuple(sorted((g[p],g[q]))) for p in g for q in((p[0]+1,p[1]),(p[0],p[1]+1)) if q in g and g[p]!=g[q]}
    cl=[[i*K+k+1 for k in range(K)] for i in range(n)]+[[-(a*K+k+1),-(b*K+k+1)] for a,b in E for k in range(K)]
    with Solver(name='cadical195',bootstrap_with=cl) as s: return s.solve()
bad=0
print("PART 1: fewest colors = 3")
for id in C:
    up=None
    for f in sorted(glob.glob(f'{REPO}/data/tilings/{id}/*.json')):
        d=json.load(open(f));pl=[(p['o'],p['x'],p['y']) for p in d['placements']]
        if colorable(grid(id,d['width'],d['height'],pl),len(pl),3): up=f"{d['width']}x{d['height']}";break
    for h in range(1,16):
        r=band(id,'open',h,2)
        if r.startswith('IMPOSSIBLE'): break
    st=[band(id,'strict',g,2) for g in range(1,h)]
    ok=up and r.startswith('IMPOSSIBLE') and all(s.startswith('IMPOSSIBLE') for s in st); bad+=not ok
    print(id,'3-colored tiling',up,'| band height',h,r,'| strips 1..%d'%(h-1),[int(s.split('=')[1]) if 'IMP' in s else s for s in st],'OK' if ok else 'FAIL',flush=True)
print("PART 2: orders")
for id,(ref,order) in B.items():
    n=len(parse(id));w0=min(max(x for x,y in c) for _,c in orients(parse(id)))+1;cnt=0;und=[];hits=[]
    for k in range(1,order+1):
        for h in range(w0,int((n*k)**.5)+1):
            if n*k%h: continue
            W=n*k//h; s=solve(id,W,h)
            if k==order:
                if s: grid(id,W,h,s);hits.append((W,h))
                continue
            t=json.loads(subprocess.run(['./rect_tiler','--width',str(W),'--height',str(h),'--orientations',ostr(id),'--budget','30000000','--cache-mb','512'],capture_output=True,text=True,check=True).stdout)
            cnt+=1
            if s or t['result']=='found': print('CONTRADICTION',id,k,W,h);bad+=1
            elif t['result']!='exhausted': und.append((W,h))
    bad+=not hits
    print(id,f'n={n}: {cnt} rectangles with fewer than {order} copies: SAT rules out all; second program agrees on {cnt-len(und)}, undecided {und}; tiling at {order} copies: {hits}',flush=True)
print('ALL OK' if not bad else f'{bad} PROBLEMS')
