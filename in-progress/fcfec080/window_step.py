import os,sys;sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),"..","..","rectifiable-16"))
"""Local form of the induction step for fcfec080. Window columns 0..Wd-1; the first failure of K at row 8 is at column p."""
from lib import *; import sys,itertools
ID='fcfec080';A=(3,3,3,3,3,3,1,0);B=(0,0,0,0,0,0,1,3);EL=[A,B];ER=[A[::-1],B[::-1]]
N=[];nid={}
def st(k):
    if k not in nid: nid[k]=len(N);N.append([])
    return nid[k]
def path(x,e,y):
    x=st(x)
    for i,l in enumerate(e):
        if i+1==len(e): z=st(y)
        else: z=len(N);N.append([])
        N[x].append((l,z)); x=z
SEAMS={(0,0)} # (right block, left block) pairs allowed next to each other: 0 = A type, 1 = B type
st('S')
for i in(0,1):
    path('S',EL[i],('L',i))
    for j in(0,1): path(('L',j),EL[i],('L',i))
    N[st(('L',i))].append((0,st(('F',i,1))))
    for k in range(4): N[st(('F',i,k))].append((0,st(('F',i,(k+1)%4))))
    path(('F',i,2),ER[1-i],('R',1-i))         # n = 2 mod 4 and opposite innermost types
    for j in(0,1):
        path(('R',j),ER[i],('R',i))
        if (j,i) in SEAMS: path(('R',j),EL[i],('L',i))
ACC={st(('R',0)),st(('R',1))}
# determinize
KD=[];S={frozenset([0]):0};Q=[frozenset([0])];acc=[]
for k in Q:
    m={}
    for x in k:
        for a,y in N[x]: m.setdefault(a,set()).add(y)
    acc.append(bool(k&ACC));t={}
    for a,v in sorted(m.items()):
        v=frozenset(v)
        if v not in S: S[v]=len(Q);Q.append(v)
        t[a]=S[v]
    KD.append(t)
def step(L,R,J,name='cadical195',ret=False,T=8):
    p=L;Wd=L+R+1;H=T+J;top=[0]
    def new(): top[0]+=1;return top[0]
    cl=[];ors=[(o,c,max(x for x,y in c)+1,max(y for x,y in c)+1) for o,c in orients(parse(ID))]
    # walls: ins[x] true if column x lies inside the strip; inside columns form an interval containing p, or ending exactly at p-1
    ins=[new() for _ in range(Wd)];endp=new() # endp: right wall sits exactly at column p
    for x in range(1,p): cl.append([-ins[x-1],ins[x]])
    if p: cl.append([ins[p-1]])
    cl.append([ins[p],endp]);cl.append([-ins[p],-endp])
    for x in range(p,Wd-1): cl.append([-ins[x+1],ins[x]])
    e0=[[new() for b in range(2)] for x in range(Wd)] # starting edge bits
    PL=[];cov={}
    for o,c,w,h in ors:
        for X in range(-w+1,Wd):
            for Y in range(H):
                v=new();PL.append((v,o,X,Y,c))
                for a,b in c:
                    if 0<=X+a<Wd:
                        cov.setdefault((X+a,Y+b),[]).append(v);cl.append([-v,ins[X+a]])
                if X<0: cl.append([-v,ins[0]])       # sticking out left needs no wall inside the window's left end
                if X+w>Wd: cl.append([-v,ins[Wd-1]])
    def amo(Ls):
        Ls=list(Ls)
        while len(Ls)>5:
            t=new();ch=Ls[:4];cl.extend([-a,-b] for a,b in itertools.combinations(ch,2));cl.extend([-a,t] for a in ch);Ls=Ls[4:]+[t]
        cl.extend([-a,-b] for a,b in itertools.combinations(Ls,2))
    for (x,y),v in cov.items():
        lits=v+([e0[x][y]] if y<2 else [])
        if y<H: cl.append(lits+[-ins[x]])
        amo(lits)
    # the starting edge follows an accepted path of K
    ed=[(q,a,r) for q in range(len(N)) for a,r in N[q]]
    s=[[new() for q in range(len(N))] for x in range(Wd+1)]
    for x in range(Wd+1): amo(s[x])
    for x in range(Wd):
        t=[new() for _ in ed];cl.append(t+[-ins[x]]);
        for i,(q,a,r) in enumerate(ed): cl+=[[-t[i],s[x][q]],[-t[i],s[x+1][r]],[-t[i],e0[x][0] if a&1 else -e0[x][0]],[-t[i],e0[x][1] if a&2 else -e0[x][1]]]
        cl+=[[ins[x],-e0[x][0]],[ins[x],-e0[x][1]]]
    for x in range(1,Wd): 
        if x<=p: cl.append([ins[x-1],-ins[x],s[x][0]])      # left wall just before x: start state
        if x>=p: cl.append([-ins[x-1],ins[x]]+[s[x][q] for q in ACC])      # right wall at x: accepting state
    # edge at row T
    f=[]
    for x in range(Wd):
        row=[]
        for b in range(6):
            z=new();L1=[v for v,o,X,Y,c in PL if Y<T and any(X+a==x and Y+d==T+b for a,d in c)]
            cl.append([-z]+L1);cl.extend([-v,z] for v in L1);row.append(z)
        f.append(row)
    def eq(x,a): return [f[x][b] if a>>b&1 else -f[x][b] for b in range(6)]
    d=[[new() for _ in KD] for x in range(p+1)]
    for x in range(p+1): amo(d[x])
    KE=[(q,a,r) for q in range(len(KD)) for a,r in KD[q].items()]
    for x in range(p):
        t=[new() for _ in KE];cl.append(t+[-ins[x]])
        for i,(q,a,r) in enumerate(KE):
            cl+=[[-t[i],d[x][q]],[-t[i],d[x+1][r]]]+[[-t[i],l] for l in eq(x,a)]
        if x: cl.append([ins[x-1],-ins[x],d[x][0]])
    if p==0: pass
    cl.append(d[p][:]) 
    for q in range(len(KD)):
        for a in KD[q]: cl.append([-d[p][q],endp]+[-l for l in eq(p,a)])   # letter at p is not allowed
        if acc[q]: cl.append([-d[p][q],-endp])                             # or the strip ends in a non-accepting state
    with Solver(name=name,bootstrap_with=cl) as sv:
        if not sv.solve(): return None
        m=set(v for v in sv.get_model() if v>0)
    g=[[' ' if ins[x] not in m else '?' for x in range(Wd)] for y in range(H)]
    for x in range(Wd):
        for y in range(2):
            if e0[x][y] in m: g[y][x]='*'
    for i,(v,o,X,Y,c) in enumerate(PL):
        if v in m:
            for a,b in c:
                if 0<=X+a<Wd and Y+b<H: g[Y+b][X+a]='ABCDEFGH'[o] if (X+Y)%2 else 'abcdefgh'[o]
    return '\n'.join(''.join(r) for r in g)
if __name__=='__main__':
    print('K automaton',len(N),'states, deterministic',len(KD))
    t0=time.time()
    for L,R,J in((16,16,8),(24,24,12),(28,28,14),(32,32,16),(32,32,20)):
        t=time.time();r=step(L,R,J);print('window',L,R,'lookahead',J,'NO ESCAPE' if r is None else 'escape:\n'+r,round(time.time()-t),flush=True)
        if r is None or time.time()-t0>400: break
