#!/usr/bin/env python3
"""Compare the original Life Screen seeds against a scalar Conway model."""
import argparse
from collections import Counter
from pathlib import Path
import runpy

image = runpy.run_path(str(Path(__file__).with_name('check-virtdisk.py')))
desktop = image['desktop']
BLUE = bytes.fromhex('0000ff')
SEED = {(200,120), (201,120), (200,121), (199,121), (200,122)}


def step(cells):
    counts = Counter((x+dx,y+dy) for x,y in cells for dx in (-1,0,1) for dy in (-1,0,1)
                     if (dx,dy) != (0,0))
    return {(x,y) for (x,y), count in counts.items() if count == 3 or (count == 2 and (x,y) in cells)}


def check(art):
    ui = image['ImageDesktop'](art)
    runtime = desktop['runtime']
    title = 'Open a program'
    glyphs = runtime['glyph_line'](title, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
    width = len(title) * 24

    def run_dialog(frame):
        for x,y in ((214,252), (342,372)):
            start = 3*(1024*y+x)
            if all(frame[start+j*3072:start+j*3072+width] == glyphs[j*width:(j+1)*width]
                   for j in range(16)):
                return x,y
        return None

    ui.key('meta_l-r')
    x,y = ui.wait('Run dialog', run_dialog)
    path = '/demos/life'
    ui.type_line(path)
    ui.text('Life Screen command', x+2, y+73, path, 'e9edf2', '263b4c')
    ui.key('ret')
    ui.move(800,650)

    states = {}
    cells = SEED
    for generation in range(72):
        states[frozenset(cells)] = generation
        cells = step(cells)

    def pixel(frame,x,y):
        offset = 3*((74+y)*1024+50+x)
        return frame[offset:offset+3]

    def generation(frame):
        a = frozenset((x,y) for y in range(95,153) for x in range(175,236)
                      if pixel(frame,x,y) == BLUE)
        b = frozenset((x,y) for y in range(95,153) for x in range(45,106)
                      if pixel(frame,x,y) == BLUE)
        if a not in states or b != {(x-130,y) for x,y in a}:
            return None
        if sum(pixel(frame,x,y) == BLUE for y in range(166,186) for x in range(220,250)) < 3:
            return None
        return states[a] + 1

    first = ui.wait('two live seeds and seeded field', generation)
    ui.wait('identical seeds evolve together', lambda frame: (generation(frame) or 0) > first)
    ui.key('esc')
    ui.wait('desktop restored', lambda frame: pixel(frame,200,100) != bytes(3))
    print('PASS Life Screen 512x512 field, two original seeds, automatic Conway generations and Escape')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    check(parser.parse_args().path.resolve())
