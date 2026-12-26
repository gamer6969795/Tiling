"""Second, independent check of all sixteen color results, with the colored all-widths automaton. Build colw.cpp here as ./colw."""
import os,sys,subprocess
HERE=os.path.dirname(os.path.abspath(__file__));sys.path.insert(0,os.path.join(HERE,'..','rectifiable-16'))
from lib import *
def run(id,K):
    s='|'.join(' '.join(f'{x},{y}' for x,y in q) for o,q in orients(parse(id)))
    return subprocess.run([os.path.join(HERE,'colw'),str(K),'60','3000000','120',s],capture_output=True,text=True,check=True).stdout.strip()
good=True
print('No tiling with 2 colors:')
for id in 'f040 e0c040 f060 f8f020 f0f8c080 f8fc80 ff7e3c18 fffefc1810 xff00.ff80.c000.8000 xff80.7e00.7800.2000 xffc0.ff80.3f00.3e00.0c00.0800 xfff0.ffe0.3fc0.3f80.0f00.0e00'.split():
    r=run(id,2);good&=r.startswith('EMPTY');print(' ',id,r,flush=True)
print('No tiling with 3 colors:')
for id in 'f8e0e0 fefe80 fefe8080c0 fcf0f0'.split():
    r=run(id,3);good&=r.startswith('EMPTY');print(' ',id,r,flush=True)
print('Controls, 3-colored rectangles exist:')
for id in 'f060 f8f020 f0f8c080 f8fc80 f040 xff00.ff80.c000.8000 xff80.7e00.7800.2000 fffefc1810 ff7e3c18'.split():
    r=run(id,3);good&=r.startswith('RECTANGLE');print(' ',id,r,flush=True)
print('ALL OK' if good else 'PROBLEM')
