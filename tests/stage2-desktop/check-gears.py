#!/usr/bin/env python3
"""Check TinyGL Gears controls and the standalone GCC Gears fullscreen cycle."""
import argparse
from pathlib import Path
import runpy
import time

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
run_command = runpy.run_path(str(Path(__file__).with_name('check-ac97snd.py')))['run_command']


def check_gcc(d):
    pixels = helpers['pixels']
    black = (0, 0, 0)
    # Probe both sides of the window edges and the 24-pixel title/client seam.
    outside = [(300, 99), (99, 324), (500, 324), (300, 524)]
    title = [(420, 100), (420, 112), (420, 123)]
    client = [(100, 124), (300, 124), (499, 124), (100, 523), (499, 523)]
    screen = [(0, 0), (1023, 0), (0, 767), (1023, 767), (512, 767)]
    probes = outside + title + client + screen
    background = d.wait('desktop before GCC Gears', lambda rgb: pixels(rgb, probes))
    run_command(d, '/kolibrios/3d/gears')
    d.move(922, 710)

    def scene(rgb, full=False):
        if full:
            if pixels(rgb, screen) != (black,) * len(screen):
                return None
            x, y, w, h = 0, 0, 1024, 768
        else:
            if pixels(rgb, outside) != background[:len(outside)]:
                return None
            bar = pixels(rgb, title)
            if bar[0] == background[len(outside)] or black in bar:
                return None
            if pixels(rgb, client) != (black,) * len(client):
                return None
            x, y, w, h = 100, 124, 400, 400

        # Track each material's silhouette, excluding the FPS overlay.
        gears = (set(), set(), set())
        for row in range(y + 24, y + h, 4):
            for col in range(x, x + w, 4):
                i = 3 * (row * 1024 + col)
                r, g, b = rgb[i:i+3]
                if r > 2 * max(g, b):
                    gears[0].add(i)
                elif g > 2 * max(r, b):
                    gears[1].add(i)
                elif b > 2 * max(r, g):
                    gears[2].add(i)
        if min(map(len, gears)) > 100:
            return gears
        return None

    first = d.wait('GCC Gears at (100,100), 24px title and 400x400 client', scene)
    d.wait('all three GCC gears rotate', lambda rgb:
           (now := scene(rgb)) and all(a != b for a, b in zip(first, now)))

    def fullscreen(rgb):
        gears = scene(rgb, full=True)
        return gears and all(len(a) > 2 * len(b) for a, b in zip(gears, first))

    d.key('f')
    d.wait('GCC Gears fills logical 1024x768 screen', fullscreen)
    d.key('f')
    d.wait('GCC Gears restores original window', scene)
    d.key('f')
    d.wait('GCC Gears re-enters fullscreen', fullscreen)
    d.key('esc')
    d.wait('Escape exits GCC Gears from fullscreen', lambda rgb: pixels(rgb, probes) == background)
    print('PASS: GCC Gears window geometry, RGB animation, fullscreen toggle and fullscreen exit')


def check(art, original=False):
    d = helpers['Desktop'](art)
    grid = [(x,y) for y in range(73,450,3) for x in range(52,449,3)]
    def scene(rgb):
        colors = helpers['pixels'](rgb,grid)
        counts = [0,0,0]
        shades = [set(),set(),set()]
        for r,g,b in colors:
            if r==g==b==0:
                continue
            if r>g>0 and b==0:
                i=0
            elif g>b>0 and r==0:
                i=1
            elif b>r==g>0:
                i=2
            else:
                return None
            counts[i]+=1
            shades[i].add((r,g,b))
        if min(counts) > 100 and min(map(len,shades))>7:
            return colors
        return None
    ref = (helpers['ROOT']/'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    x,y = 113,213
    bg=tuple(ref[4*(y*1024+x):4*(y*1024+x)+3][::-1])
    desktop=lambda rgb: helpers['pixels'](rgb,[(x,y)])[0] == bg
    d.wait('desktop',desktop)
    if original:
        run_command(d, '/sys/3d/gears')
    else:
        d.menu(2,5)
    first=d.wait('three lit gear meshes',scene)
    d.wait('counter-rotating gears',lambda rgb:(v:=scene(rgb)) and v!=first)
    d.key('p')
    time.sleep(.4)
    paused=d.wait('paused view',scene)
    time.sleep(.5)
    d.wait('stable paused geometry',lambda rgb:scene(rgb)==paused)
    d.key('left')
    turned=d.wait('rotate camera while paused',lambda rgb:(v:=scene(rgb)) and v!=paused and v)
    area=sum(any(c) for c in turned)
    d.key('equal')
    d.wait('perspective zoom',lambda rgb:(v:=scene(rgb)) and sum(any(c) for c in v)>area*1.12)
    d.key('minus')
    d.wait('reverse zoom',lambda rgb:scene(rgb)==turned)
    d.key('p')
    d.wait('resumed animation',lambda rgb:(v:=scene(rgb)) and v!=turned)
    d.key('esc')
    d.wait('desktop restored',desktop)
    print('PASS: gear surfaces and shading, rotation, pause, camera, zoom, resume and exit')
    if not original:
        check_gcc(d)


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir',type=Path)
    check(parser.parse_args().art_dir.resolve())
