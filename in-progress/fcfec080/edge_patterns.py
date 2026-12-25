import os,sys;sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),"..","..","rectifiable-16"))
from lib import *; import collections
ID='fcfec080';O=dict(orients(parse(ID)))
def edge(sol,W,y):
    m=[0]*W
    for o,X,Y in sol:
        for x,yy in O[o]:
            if Y<y and Y+yy>=y: m[X+x]|=1<<(Y+yy-y)
    return m
def show(m): return ' '.join('.' if v==0 else str(v) for v in m)
if __name__=='__main__':
    for W,y,H in((42,8,26),(58,8,30),(58,16,34)):
        P,cl=build(ID,W,H,openB=True);t=time.time();seen=[];pre=collections.Counter()
        with Solver(name='cadical153',bootstrap_with=cl) as s:
            while time.time()-t<60:
                if not s.solve(): seen.append('COMPLETE');break
                sol=[(P[v-1][:3],v) for v in s.get_model() if 0<v<=len(P)]
                e=edge([q for q,_ in sol],W,y);seen.append(show(e))
                # forbid this exact set of crossing copies
                s.add_clause([-v for (o,X,Y),v in sol if Y<y and Y+max(b for a,b in O[o])>=y])
        print('W',W,'y',y,'H',H,'edges',len(seen),round(time.time()-t));print('\n'.join(seen[:12]+seen[-1:]),flush=True)
