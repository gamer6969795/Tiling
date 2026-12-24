"""Checks that f8e0e0, fefe80 and fefe8080c0 need exactly 4 colors.
Usage: verify4.py <path to RectifiablePolyominoes checkout>   (needs python-sat; build ../rectifiable-16/band.cpp as ../rectifiable-16/band)"""
import sys,os,glob,json,subprocess
HERE=os.path.dirname(os.path.abspath(__file__));sys.path.insert(0,os.path.join(HERE,'..','rectifiable-16'))
from lib import *
def band(id,mode,h,K):
    s='|'.join(' '.join(f'{x},{y}' for x,y in c) for o,c in orients(parse(id)))
    return subprocess.run([os.path.join(HERE,'..','rectifiable-16','band'),mode,str(h),str(K),'20000000',s],capture_output=True,text=True,check=True).stdout.strip()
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
for id,D,h in (('f8e0e0',10,9),('fefe80',12,15),('fefe8080c0',11,11)):
    d=json.load(open(sorted(glob.glob(f'{sys.argv[1]}/data/tilings/{id}/*.json'))[0]))
    up=colorable(id,d,4)
    corner=solve(id,D,D,openR=True,openB=True,colors=3) is None
    control=solve(id,D,D,openR=True,openB=True,colors=4) is not None
    thin=[band(id,'strict',g,3) for g in range(1,max(D,h))]; wide=band(id,'open',h,3)
    a=corner and all(s.startswith('IMP') for s in thin); b=wide.startswith('IMP') and all(s.startswith('IMP') for s in thin)
    good&=bool(up and control and a and b)
    print(f"{id}: {d['width']}x{d['height']} tiling 4-colorable {up} | corner {D}x{D}: 3 colors impossible {corner}, 4 colors possible {control} | heights 1..{max(D,h)-1} states {[int(s.split('=')[1]) if 'IMP' in s else s for s in thin]} | band {h}: {wide}",flush=True)
print('ALL OK' if good else 'NOT ALL CONFIRMED')
