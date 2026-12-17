#!/usr/bin/env python3
"""Exercise the stock TinyGL display list and two-texture examples in K64."""
import argparse
from pathlib import Path
import runpy
from zlib import crc32

here = Path(__file__).parent
h = runpy.run_path(str(here/'demo-session.py'))
run = runpy.run_path(str(here/'check-ac97snd.py'))['run_command']


def check(art):
    d = h['Desktop'](art)
    ref = (h['ROOT']/'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    i = 4*(213*1024+113)
    bg = tuple(ref[i:i+3][::-1])

    def desktop(frame):
        return h['pixels'](frame, [(113,213)])[0] == bg

    def body(frame):
        return b''.join(frame[p:p+1200] for y in range(124,524) for p in [3*(y*1024+100)])

    def wire(frame):
        pixels = body(frame)
        red = pixels[::3]
        size = len(red)-red.count(0)
        if 400<size<5000 and max(red)>230 and len(set(red))>12:
            return crc32(pixels)

    d.wait('desktop', desktop)
    run(d, 'spin')
    first = d.wait('spin display list', wire)
    d.wait('rotating box', lambda f: (s:=wire(f)) and s!=first)
    d.key('esc')
    d.wait('return from spin', desktop)
    run(d, 'texobj')

    def textured(frame):
        pixels = body(frame)
        left = b''.join(pixels[i:i+600] for i in range(0,len(pixels),1200))
        if pixels.count(b'\xff\xff\xff')<9000:
            return None
        red, green = left[::3].count(255), left[1::3].count(255)
        if abs(red-green)>1500:
            return red>green, crc32(pixels)
    start = d.wait('texture on left quad', textured)
    d.wait('rotating textured quads', lambda f: (s:=textured(f)) and s[0]==start[0] and s[1]!=start[1])
    d.wait('texture objects exchanged', lambda f: (s:=textured(f)) and s[0]!=start[0])
    d.key('q')
    d.wait('return from texobj', desktop)
    run(d, 'array0')

    def polygon(frame):
        pixels = b''.join(frame[p:p+1260] for y in range(124,494) for p in [3*(y*1024+100)])
        red = pixels[::3]
        area = len(red)-red.count(0)
        if 50000<area<100000 and min(len(set(pixels[c::3])) for c in range(3))>90:
            return crc32(pixels), area
    start = d.wait('array polygon with interpolated colors', polygon)
    for key,undo in [('left','right'), ('up','down')]:
        d.key(key)
        d.wait('array '+key, lambda f: (s:=polygon(f)) and s[0]!=start[0])
        d.key(undo)
        d.wait('array '+undo, lambda f: polygon(f)==start)
    d.key('equal')
    d.wait('array zoom', lambda f: (s:=polygon(f)) and s[1]>start[1]*1.1)
    d.key('minus')
    d.wait('array restore', lambda f: polygon(f)==start)
    d.key('esc')
    d.wait('return from array0', desktop)
    print('PASS TinyGL display lists, transforms, texture exchange and vertex/color arrays')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art)
