#!/usr/bin/env python3
"""Exercise Color Lines from the original Game Center using the guest framebuffer."""
import argparse
from collections import Counter
from pathlib import Path
import runpy
import subprocess

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE / 'demo-session.py'))
colors = [0xb8c2d3, 0x804000, 0xff0000, 0xffff00, 0x008000, 0x00ffff, 0x0000ff, 0x800080]
palette = {tuple(color.to_bytes(3, 'big')): i for i, color in enumerate(colors)}
points = [(120 + x*37, 190 + y*37) for x in range(9) for y in range(9)]
preview = [(231 + i*37, 148) for i in range(3)]


def sample(frame, coords):
    return tuple(palette.get(p, -1) for p in helpers['pixels'](frame, coords))


def opening(frame):
    board = sample(frame, points)
    return board if min(board) >= 0 and board.count(0) == 76 else False


def check(art):
    rules_test = art / 'lines-rules'
    subprocess.run(['cc', '-std=c99', '-o', rules_test, HERE / 'lines-rules.c'], check=True)
    subprocess.run([rules_test], check=True)
    d = helpers['Desktop'](art)
    d.click(32,754)
    d.click(100,596)
    d.key('end')
    d.key('left')
    d.key('ret')
    d.move(800,550)
    rendered = runpy.run_path(str(HERE / 'check-ftpc.py'))['rendered']
    d.wait('readable score and record', lambda f:
           rendered(f,(100,124),15,24,'00000000000',0xffffff,0) and
           rendered(f,(100,124),237,24,'00000000025',0xffffff,0))
    # Use an opening where this turn cannot clear a line, whatever the spawn positions.
    for _ in range(30):
        initial = d.wait('five opening pieces', opening)
        forecast = d.wait('three announced colours', lambda f: p if min(p := sample(f,preview)) > 0 else False)
        if max((initial + forecast).count(color) for color in range(1,8)) < 5:
            break
        d.key('f2')
    else:
        raise AssertionError('could not find a non-scoring opening')
    # Choose an adjacent empty square so the move is legal for every opening.
    src, dest = next((i,j) for i,v in enumerate(initial) if v
                     for j,w in enumerate(initial) if not w and
                     abs(i//9-j//9)+abs(i%9-j%9) == 1)
    x,y = points[src]
    border = [(x-13,y-13)]
    for expected in [(0,0,0), tuple(colors[0].to_bytes(3,'big')), (0,0,0)]:
        d.click(x,y)
        d.move(800,550)
        d.wait('selection toggle', lambda f: helpers['pixels'](f,border) == (expected,))
    d.click(*points[dest])
    d.move(800,550)
    def moved(f):
        b = sample(f,points)
        if b[dest] != initial[src] or min(b) < 0:
            return False
        if b.count(0) != 73:
            return False
        return Counter(b) == Counter(initial) + Counter(forecast) - Counter({0:3})
    d.wait('move and insertion of the three preview pieces', moved)
    d.key('f2')
    d.wait('F2 opening', opening)
    d.key('esc')
    d.wait('return to Game Center', lambda f: min(sample(f,points)) < 0)
    print('PASS Color Lines rules, stock launcher, opening, selection, move, preview, F2 and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art)
