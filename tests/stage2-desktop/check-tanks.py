#!/usr/bin/env python3
"""Exercise Tanks v1.15, using checksums of the original decoded 20x20 tiles."""
import argparse
from pathlib import Path
import runpy
import time
import zlib

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']
X, Y = 100, 74


def rect(frame, x, y, w, h):
    i = ((Y+y)*1024+X+x)*3
    return b''.join(frame[p:p+3*w] for p in range(i,i+3072*h,3072))


def tile(frame, x, y):
    return zlib.crc32(rect(frame, x, y+20, 20, 20))


def check(art):
    ui = helpers['Desktop'](art)
    ui.move(920, 685)
    background = ui.wait('clean desktop', lambda f: rect(f, 10, 100, 90, 10))
    run_command(ui, 'tanks')
    ui.move(920, 685)
    number = lambda f: rect(f, 345, 235, 18, 9)
    # The first red brick of the T sits on the gray title background.
    initial = ui.wait('TANKS artwork and level 000', lambda f:
                      number(f) if tile(f, 25, 100)==0xd67c7842 and tile(f, 20, 20)==0xe8ad823c
                      and bytes.fromhex('ff0200') in number(f) else None)
    ui.key('left')
    ui.wait('wrap to 015', lambda f: number(f)[:6*3] == initial[:6*3] and
            rect(f, 351, 235, 6, 9) != rect_from_number(initial, 1) and
            rect(f, 357, 235, 6, 9) != rect_from_number(initial, 2))
    ui.key('right')
    ui.wait('wrap to 000', lambda f: number(f) == initial)
    ui.key('ret')
    # First level, two animation phases over sand. Other terrain checks
    # avoid the mobile enemy tanks and the trails of their projectiles.
    ui.wait('level zero with player, border and sand', lambda f:
            tile(f, 0, 0)==0xe8ad823c and tile(f, 20, 20)==0x907f9775 and
            tile(f, 100, 100) in (0x25fe5460, 0x42785393) and
            bytes.fromhex('3558ff') in rect(f, 260, 5, 54, 9))
    ui.key('left')
    facing_left = lambda f: tile(f, 20, 100) in (0x2205a68c, 0x498000b3)
    ui.wait('turn left, travel to the solid border and stop', facing_left)
    # A wall flash can finish between two screendumps on busy CI hosts.
    # Fire again only after the stationary player tile is visible again.
    next_shot = 0
    def impact(frame):
        nonlocal next_shot
        if rect(frame, 20, 120, 20, 20).count(bytes.fromhex('ffff80')) >= 5:
            return True
        if time.monotonic() >= next_shot and facing_left(frame):
            helpers['runtime']['monitor'](art, 'sendkey spc 35')
            next_shot = time.monotonic() + .6
        return False
    ui.wait('impact on the left wall', impact, interval=.02)
    ui.wait('explosion clears', facing_left)
    ui.key('down')
    # Monitor the horizontal center stripe as the tank drives south.
    stripe = bytes.fromhex('ff0080ff0080ff8040ff8040ff8040ff8040ff8040ff8040ff0080ff0080')
    ui.wait('rotate south and move', lambda f: any(
        rect(f, 25, y+30, 10, 1)==stripe for y in range(125,361,5)))
    ui.key('esc')
    ui.wait('close to desktop', lambda f: rect(f, 10, 100, 90, 10)==background)
    print('PASS Tanks menu, wraparound, original tiles, movement, wall impact and exit')


def rect_from_number(number, index):
    return b''.join(number[i:i+18] for i in range(18*index,len(number),54))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art.resolve())
