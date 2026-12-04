#!/usr/bin/env python3
"""Play Flood-it on the two stock board sizes and verify actual win and loss screens."""
import argparse
from pathlib import Path
import runpy

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
COLORS = (0xf18db6, 0x605ca8, 0xfddc80, 0xdc4a20, 0x46b1e2, 0x7e9d1e)
PALETTE = {tuple(n.to_bytes(3, 'big')): i for i, n in enumerate(COLORS)}
KEYS = 'qweasd'


def board(rgb, n):
    x, y, size = (444, 205, 28) if n == 14 else (348, 61, 24)
    xy = [(x + (i%n)*size + size//2, y + (i//n)*size + size//2) for i in range(n*n)]
    try:
        return tuple(PALETTE[c] for c in helpers['pixels'](rgb, xy))
    except KeyError:
        return ()


def neighbors(area, n):
    left = sum(1 << i for i in range(0, n*n, n))
    right = left << (n-1)
    return ((area & ~left) >> 1) | ((area & ~right) << 1) | (area >> n) | (area << n)


def grow(area, color, n):
    while True:
        new = area | (neighbors(area, n) & color)
        if new == area:
            return area
        area = new


def solve(cells, n=14):
    colors = [sum(1 << i for i, c in enumerate(cells) if c == target) for target in range(6)]
    first = grow(1, colors[cells[0]], n)
    states = {first: ()}
    for _ in range(25):
        candidates = {}
        for area, path in states.items():
            for c, bits in enumerate(colors):
                changed = grow(area, bits, n)
                if changed == area or changed in candidates:
                    continue
                if changed.bit_count() == n*n:
                    return (*path, c)
                candidates[changed] = (*path, c)
        states = dict(sorted(candidates.items(), key=lambda pair: pair[0].bit_count(),
                             reverse=True)[:64])
    return ()


def result(name):
    text = (helpers['ROOT'] / 'user/flood-it/results.inc').read_text().split(name+'_matrix:\n')[1]
    return tuple(int(v) for line in text.splitlines()[:14] for v in line.split('db ')[1].split(','))


def check(art):
    d = helpers['Desktop'](art)
    ref = (helpers['ROOT'] / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    i = 4*(270*1024 + 500)
    desktop = lambda rgb: bytes(helpers['pixels'](rgb, [(500,270)])[0]) == ref[i:i+3][::-1]
    d.wait('desktop', desktop)
    for _ in range(2):
        d.click(166, 630)
    cells = d.wait('14x14 field', lambda rgb: board(rgb,14))
    target = (cells[0]+1)%6
    area = grow(1, sum(1<<i for i,c in enumerate(cells) if c == cells[0]), 14)
    wanted = tuple(target if area & (1<<i) else c for i,c in enumerate(cells))
    d.click(300+17+36*(target%3)+15, 200+15+36*(target//3)+15)
    d.wait('only the connected region changes', lambda rgb: board(rgb,14) == wanted)
    for step in range(24):
        d.key(KEYS[(target + (step%2==0))%6])
    lost = result('loss')
    d.wait('25-turn loss', lambda rgb: board(rgb,14) == lost)
    for _ in range(8):
        d.key('f2')
        cells = d.wait('fresh board', lambda rgb: (v:=board(rgb,14)) and len(set(v)) == 6 and v)
        path = solve(cells)
        if path:
            break
    else:
        raise ValueError('could not find a small board solution within 25 turns')
    for c in path:
        d.key(KEYS[c])
    d.wait('victory pattern', lambda rgb: board(rgb,14) == result('win'), timeout=60)
    d.click(411, 576)
    larger = d.wait('28x28 field', lambda rgb: (v:=board(rgb,28)) and len(set(v))==6 and v)
    c = (larger[0]+1)%6
    d.key(KEYS[c])
    d.wait('large board input', lambda rgb: (v:=board(rgb,28)) and v[0]==c)
    d.key('f1')
    d.wait('help', lambda rgb: (18,18,18) in helpers['pixels'](rgb,[(x,y) for y in range(236,252)
                          for x in range(407,550)]))
    d.key('esc')
    d.wait('return to large board', lambda rgb: board(rgb,28))
    d.key('esc')
    d.wait('desktop restored', desktop)
    print('PASS: Flood-it connected component, restart, loss, solved board, 28x28 mode and Help')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    check(parser.parse_args().art_dir.resolve())
