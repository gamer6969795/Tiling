"""Checks that f8e0e0, fefe80, fefe8080c0 and fcf0f0 need exactly 4 colors.
Usage: verify4.py <path to RectifiablePolyominoes checkout>   (needs python-sat; build ../rectifiable-16/band.cpp as ../rectifiable-16/band,
and packed.cpp here as ./packed)"""
import sys,os,glob,json,subprocess
HERE=os.path.dirname(os.path.abspath(__file__));sys.path.insert(0,os.path.join(HERE,'..','rectifiable-16'))
from lib import *
def band(id,mode,h,K,prog=os.path.join(HERE,'..','rectifiable-16','band')):
    s='|'.join(' '.join(f'{x},{y}' for x,y in c) for o,c in orients(parse(id)))
    return subprocess.run([prog,mode,str(h),str(K),'20000000',s],capture_output=True,text=True,check=True).stdout.strip()
def place(id,o):
    c=parse(id)
    for _ in range(o%4): c=[(-y,x) for x,y in c]
    if o>=4: c=[(-x,y) for x,y in c]
    mx=min(x for x,y in c);my=min(y for x,y in c); return [(x-mx,y-my) for x,y in c]
def colorable(id,d,K):
    g={}
    for i,p in enumerate(d['placements']):
        for x,y in place(id,p['o']):
            q=(p['x']+x,p['y']+y); assert 0<=q[0]<d['width'] and 0<=q[1]<d['height'] and q not in g; g[q]=i
    assert len(g)==d['width']*d['height']
    E={tuple(sorted((g[p],g[q]))) for p in g for q in((p[0]+1,p[1]),(p[0],p[1]+1)) if q in g and g[p]!=g[q]}
    cl=[[i*K+k+1 for k in range(K)] for i in range(len(d['placements']))]+[[-(a*K+k+1),-(b*K+k+1)] for a,b in E for k in range(K)]
    with Solver(name='cadical195',bootstrap_with=cl) as s: return s.solve()
good=True
for id,D,h in (('f8e0e0',10,9),('fefe80',12,15),('fefe8080c0',11,11),('fcf0f0',None,7)):
    d=json.load(open(sorted(glob.glob(f'{sys.argv[1]}/data/tilings/{id}/*.json'))[0]))
    up=colorable(id,d,4)
    top=max(D or 0,h)
    thin=[band(id,'strict',g,3) for g in range(1,top)]; wide=band(id,'open',h,3)
    P=os.path.join(HERE,'packed')
    second=all(band(id,'strict',g,3,P).startswith('IMP') for g in range(1,top)) and band(id,'open',h,3,P).startswith('IMP')
    ok=up and second and wide.startswith('IMP') and all(x.startswith('IMP') for x in thin)
    corner='not used'
    if D:
        imp=solve(id,D,D,openR=True,openB=True,colors=3) is None; ctl=solve(id,D,D,openR=True,openB=True,colors=4) is not None
        ok=ok and imp and ctl; corner=f'{D}x{D}: 3 colors impossible {imp}, 4 colors possible {ctl}'
    good&=bool(ok)
    print(f"{id}: {d['width']}x{d['height']} tiling 4-colorable {up} | corner {corner} | heights 1..{top-1} states {[int(x.split('=')[1]) if 'IMP' in x else x for x in thin]} | band {h}: {wide} | second sweep program agrees {second}",flush=True)
print('ALL OK' if good else 'NOT ALL CONFIRMED')
