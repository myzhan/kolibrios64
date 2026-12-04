#!/usr/bin/env python3
"""Check three-dimensional gear geometry, lighting, animation and paused camera controls."""
import argparse
from pathlib import Path
import runpy
import time

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))


def check(art):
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


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir',type=Path)
    check(parser.parse_args().art_dir.resolve())
