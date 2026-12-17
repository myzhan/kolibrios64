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
    py -= ((py-65536)//sines[900])*sines[900]
    # Each relative packet is consumed exactly once. A second packet
    # starts from the same center, including after a blocked movement.
    def motion(dx, dy):
        helpers['runtime']['monitor'](art, f'mouse_move {dx} {dy}')

    motion(-50, 0)
    state('relative left', 50, px, py)
    motion(50, 0)
    state('relative right', 0, px, py)
    motion(0, -18)
    state('double stride', 0, px, py + 2*sines[900])
    motion(0, -36)
    state('quadruple stride', 0, px, py + 6*sines[900])
    motion(0, -52)
    state('maximum stride', 0, px, py + 14*sines[900])
    d.key('spc')
    motion(75, 0)
    d.key('spc')
    d.key('left')
    state('recapture ignores released motion', 50, px, py + 14*sines[900])
    # Run has keyboard focus. A background game must not consume the
    # pointer, nor replay the displacement when focus returns.
    d.key('meta_l-r')
    text = runpy.run_path(str(Path(__file__).with_name('check-mp3info.py')))['matches']
    d.wait('foreground dialog', lambda f: any(text(f, x, y, 'Open a program',
                                                   bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
                                              for x, y in ((214, 252), (342, 372))))
    motion(70, 0)
    d.key('esc')
    state('focus restored', 50, px, py + 14*sines[900])
    d.key('right')
    state('no stale motion', 0, px, py + 14*sines[900])
    d.key('esc')
    d.wait('desktop restored', lambda rgb: observe(rgb) == desktop)
    print('PASS: FREE3D wall projection, textures, movement, collision, relative steering, focus and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    check(parser.parse_args().art_dir.resolve())
