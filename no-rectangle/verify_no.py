"""Checks that six pieces tile no rectangle. Needs python-sat, and sweep.cpp / allwidths.cpp built here as ./sweep and ./allwidths."""
import os,sys,subprocess
HERE=os.path.dirname(os.path.abspath(__file__));sys.path.insert(0,os.path.join(HERE,'..','rectifiable-16'))
from lib import *
def ostr(id): return '|'.join(' '.join(f'{x},{y}' for x,y in c) for o,c in orients(parse(id)))
def run(*a): return subprocess.run([os.path.join(HERE,a[0]),*map(str,a[1:])],capture_output=True,text=True,check=True).stdout.strip()
good=True
for id,D in (('fcc0c0c0',20),('xfff0.8000.8000',14),('xff80.e000.e000',19),('xfff8.8000.8000',16),('xfffc.8000.8000',17),('xfffe.8000.8000',18)):
    P,cl=build(id,D,D,openR=True,openB=True);sat={}
    for name in('cadical195','glucose4','minisat22'):
        with Solver(name=name,bootstrap_with=cl) as s: sat[name]='UNSAT' if s.solve() is False else 'SAT'
    n=len(parse(id)); st=[run('sweep','strict',h,n,20000000,ostr(id),'noshortcut') for h in range(1,D)]
    aw=run('allwidths',200,2000000,20,ostr(id))
    A=all(v=='UNSAT' for v in sat.values()) and all(x.startswith('IMPOSSIBLE') for x in st); good&=A and not aw.startswith('RECT')
    print(f"{id}: corner {D}x{D} {sat} | heights 1..{D-1} impossible at every width: {all(x.startswith('IMPOSSIBLE') for x in st)} | all-widths automaton: {aw if aw.startswith('EMPTY') else 'not finished'} | {'PROVED' if A else 'NOT PROVED'}",flush=True)
print('ALL OK' if good else 'PROBLEM')
