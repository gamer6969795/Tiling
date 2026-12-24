from lib import *
import sys
from multiprocessing import Pool
ids="f040 e0c040 f060 f8f020 f0f8c080 f8fc80 ff7e3c18 xff00.ff80.c000.8000 xff80.7e00.7800.2000 fffefc1810 xffc0.ff80.3f00.3e00.0c00.0800 xfff0.ffe0.3fc0.3f80.0f00.0e00".split()
def job(id):
    t=time.time()
    for D in range(4,40,2):
        if solve(id,D,D,openR=True,openB=True,colors=2) is None: break
        if time.time()-t>200: return id,'corner SAT up to',D
    else: return id,'none'
    bad=[]
    for h in range(1,D):
        for L in (D,D+4,D+8,D+16):
            r=solve(id,L,h,openR=True,colors=2)
            if r is None: break
        else: bad.append(h);continue
        for w in range(h,L):
            r=solve(id,w,h,colors=2)
            if r: return id,'FOUND 2col',w,h,r
    return id,'2 colors impossible' if not bad else ('strips left',bad),D,round(time.time()-t,1)
if __name__=='__main__':
    with Pool(2) as p:
        for r in p.imap_unordered(job,ids): print(*r,flush=True)
