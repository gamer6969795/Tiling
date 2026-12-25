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
def outward(ctx,R,J,wall,name='cadical195',T=8):
    """Left context: ctx blocks, each a left block at row 0 and again (aligned) at row T. Question: can the NEXT 8 columns at row T
    fail to be a left block, when at row 0 they start either another left block or the flat stretch?  wall: strip starts at column 0."""
    q=8*ctx;Wd=q+8+R;H=T+J;top=[0]
    def new(): top[0]+=1;return top[0]
    cl=[];ors=[(o,c,max(x for x,y in c)+1,max(y for x,y in c)+1) for o,c in orients(parse(ID))]
    ins=[new() for _ in range(Wd)]
    for x in range(q+8): cl.append([ins[x]])
    for x in range(q+8,Wd): cl.append([-ins[x],ins[x-1]])
    e0=[[new() for b in range(2)] for x in range(Wd)];PL=[];cov={}
    for o,c,w,h in ors:
        for X in range(0 if wall else -w+1,Wd):
            for Y in range(H):
                v=new();PL.append((v,o,X,Y,c))
                for a,b in c:
                    if 0<=X+a<Wd: cov.setdefault((X+a,Y+b),[]).append(v);cl.append([-v,ins[X+a]])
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
    ed=[(q_,a,r) for q_ in range(len(N)) for a,r in N[q_]]
    s=[[new() for _ in range(len(N))] for x in range(Wd+1)]
    for x in range(Wd+1): amo(s[x])
    for x in range(Wd):
        t=[new() for _ in ed];cl.append(t+[-ins[x]])
        for i,(q_,a,r) in enumerate(ed): cl+=[[-t[i],s[x][q_]],[-t[i],s[x+1][r]],[-t[i],e0[x][0] if a&1 else -e0[x][0]],[-t[i],e0[x][1] if a&2 else -e0[x][1]]]
        cl+=[[ins[x],-e0[x][0]],[ins[x],-e0[x][1]]]
        if x>q: cl.append([-ins[x-1],ins[x]]+[s[x][z] for z in ACC])
    Lst=[nid[('L',0)],nid[('L',1)]]
    for k in range(1,ctx+1): cl.append([s[8*k][z] for z in Lst])
    if wall: cl.append([s[0][nid['S']]])
    elif ctx: cl.append([s[0][z] for z in Lst]+([s[0][nid[('R',0)]]] if ctx<2 else []))
    # the queried 8 columns at row 0: a left block, or the flat stretch
    fl=[nid[('F',i,k)] for i in(0,1) for k in range(4)]
    cl.append([s[q+8][z] for z in Lst]+([s[q+1][z] for z in fl] if ctx else []))
    f=[]
    for x in range(q+8):
        row=[]
        for b in range(6):
            z=new();L1=[v for v,o,X,Y,c in PL if Y<T and any(X+a==x and Y+d==T+b for a,d in c)]
            cl.append([-z]+L1);cl.extend([-v,z] for v in L1);row.append(z)
        f.append(row)
    def lits(x0,e): return [f[x0+i][b] if e[i]>>b&1 else -f[x0+i][b] for i in range(8) for b in range(6)]
    for k in range(ctx):
        t=[new(),new()];cl.append(t)
        for z,e in zip(t,EL): cl+=[[-z,l] for l in lits(8*k,e)]
    # copies started in rows 0..T-1 must not cross the block lines on the left (hypothesis, part of what is proved)
    def cross(x): return [v for v,o,X,Y,c in PL if Y<T and any(X+a<x for a,b in c) and any(X+a>=x for a,b in c)]
    if not wall:
        for k in range(ctx+1): cl.extend([-v] for v in cross(8*k))
    else:
        for k in range(1,ctx+1): cl.extend([-v] for v in cross(8*k))
    cr=new();cl.append([-cr]+cross(q+8))      # cr: the next line is crossed
    for e in EL: cl.append([cr]+[-l for l in lits(q,e)])   # failure = crossed, or not a left block
    with Solver(name=name,bootstrap_with=cl) as sv:
        if not sv.solve(): return None
        m=set(v for v in sv.get_model() if v>0)
    g=[[' ' if ins[x] not in m else '?' for x in range(Wd)] for y in range(H)]
    for x in range(Wd):
        for y in range(2):
            if e0[x][y] in m: g[y][x]='*'
    for v,o,X,Y,c in PL:
        if v in m:
            for a,b in c:
                if 0<=X+a<Wd and Y+b<H: g[Y+b][X+a]='ABCDEFGH'[o] if (X+Y)%2 else 'abcdefgh'[o]
    return '\n'.join(''.join(r) for r in g)
if __name__=='__main__':
    for ctx,wall in((0,True),(1,True),(1,False),(2,False),(3,False)):
        for R,J in((32,12),(40,16),(40,20),(48,24)):
            t=time.time();r=outward(ctx,R,J,wall);print('context',ctx,'wall' if wall else 'open','right',R,'lookahead',J,'ALWAYS ALIGNED' if r is None else 'exception',round(time.time()-t),flush=True)
            if r is None: break
        if r: print(r,flush=True)
