#!/usr/bin/env python3
"""Play the native 15 puzzle from its classic shortcut."""
import argparse
from pathlib import Path
import runpy

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
GREEN = (40, 195, 20)
TILE = (175, 187, 85)
HOLE = (170, 187, 204)


def check(art):
    d = helpers['Desktop'](art)
    grid = [(219+(i%4)*63, 235+(i//4)*63) for i in range(16)]
    observe = lambda rgb: helpers['pixels'](rgb, grid)
    asset = (helpers['ROOT'] / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    base = tuple(tuple(asset[i:i+3][::-1]) for x, y in grid for i in [(1024*y+x)*4])
    d.wait('desktop', lambda rgb: observe(rgb) == base)
    for _ in range(2):
        d.click(986, 560)

    def board(label, hole, misplaced=()):
        expected = tuple(HOLE if i == hole else TILE if i in misplaced else GREEN for i in range(16))
        d.wait(label, lambda rgb: observe(rgb) == expected)
    board('original first task', 15)
    d.key('down')
    board('arrow slides a tile', 11, (15,))
    d.click(423, 440)
    board('click restores puzzle', 15)
    d.key('down')
    board('victory locks tiles', 15)
    d.click(218, 485)
    board('task 2', 0)
    d.key('ret')
    board('spiral task', 9)
    d.key('spc')
    d.wait('400 legal shuffle moves', lambda rgb: observe(rgb).count(TILE) >= 4 and
           observe(rgb).count(HOLE) == 1 and set(observe(rgb)) <= {GREEN,TILE,HOLE})
    d.click(461, 211)
    d.wait('desktop', lambda rgb: observe(rgb) == base)
    print('PASS: original 15 shortcut, three tasks, click and arrows, victory lock and shuffle')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    check(parser.parse_args().art_dir.resolve())
