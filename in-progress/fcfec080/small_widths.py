import os,sys;sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),"..","..","rectifiable-16"))
from lib import *; from edge_patterns import edge,show,O
import re,sys
A=(3,3,3,3,3,3,1,0);B=(0,0,0,0,0,0,1,3);EL=[A,B];ER=[A[::-1],B[::-1]];ID='fcfec080'
def words(W): # all K words of width W as tuples of tokens
    out=set()
    def rec(w,st,word,sig):
        if w==0:
            if st=='R': out.add((word,sig))
            return
        if w>=8:
            if st in('S','L','R'):
                for i,e in enumerate(EL): rec(w-8,'L',word+e,sig+'AB'[i])
            if st in('L','F','R'):
                for i,e in enumerate(ER): rec(w-8,'R',word+e,sig+'ab'[i])
        if st in('L','F'): rec(w-1,'F',word+(0,),sig+'.')
    rec(W,'S',(),'');return sorted(out,key=lambda t:t[1])
def inK(e):
    st={'S'};pos={0:{'S'}}
    for i in range(len(e)+1):
        for q in list(pos.get(i,())):
            c=tuple(e[i:i+8])
            if q in'SLR' and c in EL: pos.setdefault(i+8,set()).add('L')
            if q in'LFR' and c in ER: pos.setdefault(i+8,set()).add('R')
            if q in'LF' and i<len(e) and e[i]==0: pos.setdefault(i+1,set()).add('F')
    return 'R' in pos.get(len(e),())
def survive(word,D,avoidK=8,limit=200):
    W=len(word);H=D;P,cl=build(ID,W,H,openB=True)
    pre={(x,y) for x,m in enumerate(word) for y in range(2) if m>>y&1}
    # remove covered cells: rebuild clauses
    n=len(parse(ID));bad=[v for v,(o,X,Y,c) in enumerate(P,1) if any((X+a,Y+b) in pre for a,b in c)]
    cov={}
    for v,(o,X,Y,c) in enumerate(P,1):
        for a,b in c: cov.setdefault((X+a,Y+b),[]).append(v)
    big=[c for i,c in enumerate(cl) if not(i<W*H)]
    cl2=[cov.get((x,y),[]) for y in range(H) for x in range(W) if (x,y) not in pre]+big+[[-v] for v in bad]
    if any(not c for c in cl2): return None
    with Solver(name='cadical153',bootstrap_with=cl2) as s:
        for _ in range(limit):
            if not s.solve(): return None
            sol=[(P[v-1][:3],v) for v in s.get_model() if 0<v<=len(P)]
            e=edge([q for q,_ in sol],W,avoidK)
            if not inK(e): return e,[q for q,_ in sol]
            s.add_clause([-v for (o,X,Y),v in sol if Y<avoidK and Y+max(b for a,b in O[o])>=avoidK])
        return 'many',None
if __name__=='__main__':
    for D in(20,28):
        t=time.time();print('depth',D)
        for W in range(16,46):
            for w,sig in words(W):
                r=survive(w,D)
                if r: print(W,sig,'->',show(r[0]) if r[1] else r,flush=True)
            if time.time()-t>220: print('stopped at width',W);break
