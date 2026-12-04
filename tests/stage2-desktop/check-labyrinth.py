#!/usr/bin/env python3
"""Check the original FREE3D maze, texture projection, collisions and controls."""
import argparse
import math
from pathlib import Path
import runpy
import struct

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
source = helpers['ROOT'] / 'user/free3d04'
maze = bytes(int(v) for row in (source / 'maze.inc').read_text().splitlines()
             if row.strip().startswith('db ') for v in row.split('db ')[1].split(','))
atlas = (source / 'textures.idx').read_bytes()
angle = struct.unpack('<f', struct.pack('<f', math.pi/1800))[0]
sines = [round(6553.5 * math.sin(i * angle)) for i in range(3600)]
points = [(x, y) for x in range(6, 640, 19) for y in (235, 239, 241, 244)]


def walls(heading, px, py):
    result = []
    for x, y in points:
        dx = sines[(heading + 320 - x) % 3600] >> 4
        dy = sines[(heading + 1220 - x) % 3600] >> 4
        xx, yy = px, py
        length, stride = 0, 1
        while True:
            length += stride
            if length in (32, 512, 1024):
                stride *= 2
                dx *= 2
                dy *= 2
            xx, yy = xx+dx, yy+dy
            tile = maze[(yy >> 16)*32 + (xx >> 16)]
            if tile:
                break
        h = 32000 // length
        tx = ((xx >> 10) + (yy >> 10)) % 64
        ty = (64*(240+h-y)//(2*h)) % 64
        index = atlas[1024 + (tile-1)*4096 + ty*64 + tx]
        b, g, r = atlas[index*4:index*4+3]
        dim = max(0, (51-h)*4)
        result.append(tuple(max(0, c-dim) for c in (r, g, b)))
    return tuple(result)


def check(art):
    d = helpers['Desktop'](art)
    screen = [(50+x, 74+y) for x, y in points]
    asset = (helpers['ROOT'] / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    desktop = tuple(tuple(asset[4*(1024*y+x):4*(1024*y+x)+3][::-1]) for x, y in screen)
    observe = lambda rgb: helpers['pixels'](rgb, screen)
    d.wait('desktop', lambda rgb: observe(rgb) == desktop)
    d.menu(2, 1)
    def state(label, heading, x, y):
        wanted = walls(heading, x, y)
        d.wait(label, lambda rgb: observe(rgb) == wanted)
    px = py = 0x1ffff
    state('initial walls and shading', 0, px, py)
    d.key('left')
    state('turn left', 50, px, py)
    d.key('right')
    state('turn right', 0, px, py)
    d.key('up')
    state('move forward', 0, px, py + sines[900])
    d.key('down')
    state('move backward', 0, px, py)
    for _ in range(12):
        d.key('down')
    # The northern boundary blocks the next step from this position.
    state('wall collision', 0, px, py - ((py-65536)//sines[900])*sines[900])
    before = walls(0, px, py - ((py-65536)//sines[900])*sines[900])
    d.move(590, 310)
    d.wait('mouse steers', lambda rgb: observe(rgb) not in (before, desktop))
    d.key('esc')
    d.wait('desktop restored', lambda rgb: observe(rgb) == desktop)
    print('PASS: FREE3D wall projection, textures, movement, collision, mouse steering and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    check(parser.parse_args().art_dir.resolve())
