import sys,json,time,itertools
from pysat.solvers import Solver
def parse(id):
    rows=id[1:].split('.') if id[0]=='x' else [id[i:i+2] for i in range(0,len(id),2)]
    return [(x,y) for y,r in enumerate(rows) for x in range(len(r)*4) if int(r,16)>>(len(r)*4-1-x)&1]
def orients(cells):
    out=[];seen=set()
    for o in range(8):
        c=cells
        for _ in range(o%4): c=[(-y,x) for x,y in c]
        if o>=4: c=[(-x,y) for x,y in c]
        mx=min(x for x,y in c);my=min(y for x,y in c)
        c=tuple(sorted((x-mx,y-my) for x,y in c))
        if c not in seen: seen.add(c); out.append((o,c))
    return out
def build(id,W,H,openR=False,openB=False,colors=0,parity=None):
    """cells of W x H region all covered exactly once. openR/openB: copies may stick out right/bottom."""
    P=[];cov=[[] for _ in range(W*H)];
    for o,c in orients(parse(id)):
        w=max(x for x,y in c)+1;h=max(y for x,y in c)+1
        for X in range((W if openR else W-w+1)):
            for Y in range((H if openB else H-h+1)):
                P.append((o,X,Y,c)); v=len(P)
                for x,y in c:
                    if X+x<W and Y+y<H: cov[(Y+y)*W+X+x].append(v)
    cl=[];top=len(P)
    outc={}
    if openR or openB: # exactness outside region too (at most one)
        for v,(o,X,Y,c) in enumerate(P,1):
            for x,y in c:
                if X+x>=W or Y+y>=H: outc.setdefault((X+x,Y+y),[]).append(v)
        # drop placements not touching region automatically impossible (X<W,Y<H bbox) - harmless
    for L in cov: cl.append(list(L))
    for L in itertools.chain(cov,outc.values()):
        if len(L)<=6:
            cl+=[[-a,-b] for a,b in itertools.combinations(L,2)]
        else: # ladder product: commander-free sequential (chunked)
            L=list(L)
            while len(L)>6:
                top+=1; ch=L[:4]; 
                cl+=[[-a,-b] for a,b in itertools.combinations(ch,2)]+[[-a,top] for a in ch]
                L=L[4:]+[top]
            cl+=[[-a,-b] for a,b in itertools.combinations(L,2)]
    if colors:
        base=top; col=lambda x,y,k: base+1+(y*W+x)*colors+k
        top+=W*H*colors
        for y in range(H):
            for x in range(W):
                cl.append([col(x,y,k) for k in range(colors)])
                cl+=[[-col(x,y,a),-col(x,y,b)] for a,b in itertools.combinations(range(colors),2)]
        adj={}
        for v,(o,X,Y,c) in enumerate(P,1):
            s=set(c)
            for x,y in c:
                for dx,dy in((1,0),(0,1)):
                    if (x+dx,y+dy) in s and X+x+dx<W and Y+y+dy<H:
                        adj.setdefault((X+x,Y+y,dx,dy),[]).append(v)
        for y in range(H):
            for x in range(W):
                for dx,dy in((1,0),(0,1)):
                    if x+dx<W and y+dy<H:
                        L=adj.get((x,y,dx,dy),[])
                        top+=1;s=top # same tile
                        cl.append([-s]+L); cl+=[[-v,s] for v in L]
                        for k in range(colors):
                            a,b=col(x,y,k),col(x+dx,y+dy,k)
                            cl+=[[s,-a,-b],[-s,-a,b],[-s,a,-b]]
        # corner tile color 0
        cl.append([col(0,0,0)])
    return P,cl
def solve(id,W,H,**kw):
    n=len(parse(id))
    if not kw.get('openR') and not kw.get('openB') and W*H%n: return None
    P,cl=build(id,W,H,**kw)
    if any(not c for c in cl): return None
    with Solver(name='cadical195',bootstrap_with=cl) as s:
        if not s.solve(): return None
        m=s.get_model(); return [P[v-1][:3] for v in m if 0<v<=len(P)]
