#!/usr/bin/env python3
"""Solve the opening Fridge puzzle and check its PNGs after every click."""
import argparse
from pathlib import Path
import runpy

from PIL import Image

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']
X, Y = 215, 124
CELLS = [(x, y) for y in range(4) for x in range(4)]
START = {(3, 0), (2, 1), (3, 2), (0, 3)}


def cross(x, y):
    return {(i, j) for i, j in CELLS if x == i or y == j}


def check(art):
    tiles = {}
    for name in ('h', 'v'):
        with Image.open(helpers['ROOT']/'user/fridge'/(name+'.png')) as tile:
            assert tile.size == (44, 44)
            tiles[tile.convert('RGB').tobytes()] = name
    assert len(tiles) == 2

    def board(frame):
        image = Image.frombytes('RGB', (1024, 768), frame)
        vertical = set()
        for x, y in CELLS:
            left, top = X+15+44*x, Y+5+44*y
            kind = tiles.get(image.crop((left, top, left+44, top+44)).tobytes())
            if not kind:
                return None
            if kind == 'v':
                vertical.add((x, y))
        return vertical

    def strip(frame, x, y, n):
        start = 3*((Y+y)*1024+X+x)
        return frame[start:start+n*3]

    ui = helpers['Desktop'](art)
    # FOUNDATION-OK can precede the first desktop scanout. The firmware
    # or boot frame is never the expected background after closing.
    base = (helpers['ROOT']/'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    background = Image.frombytes('RGB', (1024, 768), base, 'raw', 'BGRX')
    wallpaper = background.crop((X+10, Y+85, X+205, Y+86)).tobytes()
    ui.wait('desktop wallpaper', lambda f: strip(f, 10, 85, 195) == wallpaper)
    run_command(ui, 'fridge')
    ui.move(480, 350)
    ui.wait('stock fridge field and original PNGs', lambda f: board(f) == START)
    ui.click(X+5, Y+10)
    ui.move(480, 350)
    ui.wait('outside the handles', lambda f: board(f) == START)

    # On an even square grid the cross-flip transform is its own inverse.
    # XOR the crosses of all vertical handles to get the winning clicks.
    solution = set()
    for x, y in START:
        solution ^= cross(x, y)
    expected = START.copy()
    for x, y in sorted(solution):
        ui.click(X+15+44*x+22, Y+5+44*y+22)
        ui.move(480, 350)
        expected ^= cross(x, y)
        if expected:
            ui.wait(f'cross flip {x},{y}', lambda f: board(f) == expected)
    assert not expected
    ui.wait('victory and restart button', lambda f:
            strip(f, 65, 173, 130) == bytes([0x9a])*390 and board(f) is None)
    ui.click(X+130, Y+158)
    ui.move(480, 350)
    ui.wait('restarted field with 16 handles', lambda f: board(f) is not None)
    ui.key('esc')
    ui.wait('Fridge closed', lambda f: strip(f, 10, 85, 195) == wallpaper)
    print('PASS Fridge original handles, cross flips, victory, restart and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art.resolve())
