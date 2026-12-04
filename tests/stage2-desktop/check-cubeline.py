#!/usr/bin/env python3
"""Launch the stock APP+ Cubeline entry and inspect both rendering modes."""
import argparse
from pathlib import Path
import runpy
from zlib import crc32

here = Path(__file__).resolve().parent
h = runpy.run_path(str(here/'demo-session.py'))
rendered = runpy.run_path(str(here/'check-ftpc.py'))['rendered']


def check(art):
    d = h['Desktop'](art)
    d.click(237,94)
    d.click(237,94)
    d.key('tab')
    d.key('ret')
    panel = lambda f: h['pixels'](f,[(145,285)]) == ((240,240,240),)
    d.wait('APP+ catalogue', panel)
    d.key('home')
    for _ in range(11):
        d.key('right')
    d.key('ret')
    d.move(922,710)
    def cube(frame,full):
        x,y,w,height = (0,0,1024,768) if full else (100,124,400,400)
        if not rendered(frame,(x,y),8,8,'TinyGL in KolibriOS',0xffffff,0): return False
        # Read inside the projection, excluding the overlay and the desktop.
        rows=[frame[3*((y+j)*1024+x+w//4):3*((y+j)*1024+x+3*w//4)]
              for j in range(height//4,3*height//4,2)]
        rgb=b''.join(rows)
        colors={rgb[i:i+3] for i in range(0,len(rgb),3)}
        if len(colors)<150 or b'\0\0\0' not in colors: return False
        return crc32(rgb)
    initial = d.wait('windowed coloured grid', lambda f:cube(f,False))
    d.wait('rotation',lambda f:(v:=cube(f,False)) and v!=initial)
    d.key('f')
    d.wait('full-screen grid',lambda f:cube(f,True))
    d.key('f')
    d.wait('return to 400-pixel window',lambda f:cube(f,False))
    d.key('esc')
    d.wait('back to APP+',panel)
    print('PASS Cubeline stock APP+ entry, rotating RGB grid, fullscreen round trip and Escape')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path)
    check(p.parse_args().art)
