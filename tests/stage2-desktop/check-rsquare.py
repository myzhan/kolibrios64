#!/usr/bin/env python3
"""Compare the live Red Square board to an independent two-colour Life model."""
import argparse
from pathlib import Path
import runpy

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
SIZE = 49
COLORS = {bytes.fromhex(k): v for k,v in [('008000',0),('000000',1),('ff0000',2),('a00000',2)]}


def levels():
    data = (h['ROOT']/'user/rsquare/rlevels.bin').read_bytes()
    off = 0
    while data[off:off+2] != b'\x00\x00':
        header = int.from_bytes(data[off:off+2], 'little')
        length = header & 32767
        color, cells = header >> 15, []
        for run in data[off+2:off+length]:
            cells.extend([color]*run)
            if run == 0:
                cells.extend((2,2))
            if run != 255:
                color ^= 1
        assert len(cells) == SIZE**2 and cells.count(2) == 4
        yield cells
        off += length
    assert off+2 == len(data)


def evolve(cells, dx=0, dy=0):
    board = cells.copy()
    def index(x,y):
        return (y%SIZE)*SIZE + x%SIZE
    if dx or dy:
        for i,old in enumerate(cells):
            if old==2:
                board[i]=0
        for i,old in enumerate(cells):
            if old==2:
                board[index(i%SIZE+dx,i//SIZE+dy)]=2
    result=[]
    for i,c in enumerate(board):
        x,y=i%SIZE,i//SIZE
        around=[board[index(x+a,y+b)] for b in (-1,0,1) for a in (-1,0,1) if a or b]
        n=8-around.count(0)
        result.append(c if n==2 else (1+(around.count(2)>1)) if n==3 else 0)
    return result


def check(art):
    maps=list(levels())
    assert len(maps)==21
    board=maps[0]
    d=h['Desktop'](art)
    d.click(32,754)
    d.click(100,596)
    d.key('home')
    for _ in range(7):
        d.key('right')
    d.key('ret')
    # Sample away from both diagonals of the moving white cross.
    indices=[(128+8*y+2)*3072+(108+8*x+1)*3 for y in range(SIZE) for x in range(SIZE)]
    def matches(f):
        return all(COLORS.get(f[i:i+3])==v for i,v in zip(indices,board))
    d.wait('original first packed level',matches)
    d.key('p')
    def overlay(f,x,y):
        return h['pixels'](f,[(x,y)])==((245,222,179),)
    d.wait('pause panel',lambda f:overlay(f,114,475))
    d.click(470,480)
    d.wait('resume with mouse',matches)
    d.key('h')
    d.wait('original help panel',lambda f:overlay(f,114,210))
    d.key('esc')
    d.move(690,490)
    d.wait('return to first level',matches)
    for key,dx,dy in [('left',-1,0),('up',0,-1),('right',1,0),('down',0,1),('spc',0,0)]:
        d.key(key)
        board=evolve(board,dx,dy)
        d.wait('all 2,401 cells after '+key,matches,timeout=4)
    board=evolve(board)
    d.wait('timed generation',matches,timeout=5)
    print('PASS: Red Square original level, four moves, timed two-colour Life, help and pause')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path)
    check(p.parse_args().art)
