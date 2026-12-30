#!/usr/bin/env python3
"""Check the three TinyGL quadric examples from the stock assembly tree."""
import argparse
from pathlib import Path
import runpy
import time
from zlib import crc32

here = Path(__file__).parent
h = runpy.run_path(str(here/'demo-session.py'))
run = runpy.run_path(str(here/'check-ac97snd.py'))['run_command']


def check(art, original=False):
    d = h['Desktop'](art)
    ref = (h['ROOT']/'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    i = 4*(213*1024+113)
    bg = tuple(ref[i:i+3][::-1])

    def desktop(frame):
        return h['pixels'](frame, [(113,213)])[0] == bg

    d.wait('desktop', desktop)
    demos = (1, 2) if original else (0, 1, 2)
    for demo in demos:
        run(d, f'/kolibrios/3d/test_glu{demo}' if original else f'glu{demo}')
        d.move(900,690)
        w,y0,height = (500,154,400) if demo else (320,124,245)

        def stats(frame):
            pixels = b''.join(frame[p:p+3*w] for y in range(y0,y0+height) for p in [3*(y*1024+100)])
            base = 63 if demo else 127
            area = len(pixels)//3-pixels[::3].count(base)
            if not 100<area<w*height*.8:
                return None
            if demo and pixels[:35*w*3].count(b'\xff\xff\x00')<150:
                return None
            return crc32(pixels), area, len(set(pixels[::3]))

        def observe(label,condition):
            return d.wait(f'glu{demo} '+label,lambda f: (s:=stats(f)) and condition(s) and s)

        initial = observe('filled',lambda s:s[1]>(18000 if demo else 10000))
        def materials(frame):
            pixels = b''.join(frame[p:p+3*w] for y in range(y0+35,y0+height) for p in [3*(y*1024+100)])
            red,blue,yellow = set(),set(),set()
            for r,g,b in zip(pixels[::3],pixels[1::3],pixels[2::3]):
                if r>g+20 and r>b+20:
                    red.add(r)
                if b>g+20 and b>r+20:
                    blue.add(b)
                if r>b+20 and g>b+20:
                    yellow.add(r)
            return min(map(len,(red,blue,yellow)))>=(10 if demo else 1)
        d.wait('red, blue and yellow materials',materials)
        d.key('left')
        observe('rotate',lambda s:s[0]!=initial[0])
        d.key('right')
        observe('restore',lambda s:s==initial)
        if demo:
            d.click(115,135)
            points = observe('points',lambda s:s[1]<initial[1]*.2)
            d.click(145,135)
            observe('wireframe',lambda s:points[1]*2<s[1]<initial[1]*.85)
            d.click(175,135)
            observe('fill',lambda s:s==initial)
            d.click(205,135)
        else:
            d.key('equal')
        observe('zoom in',lambda s:s[1]>initial[1]*1.1)
        if demo:
            d.click(235,135)
        else:
            d.key('minus')
        observe('zoom out',lambda s:s==initial)
        if demo:
            d.move(300,330)
            h['runtime']['monitor'](art,'mouse_button 1')
            time.sleep(.25)
            d.move(350,380)
            time.sleep(.25)
            h['runtime']['monitor'](art,'mouse_button 0')
            d.move(900,690)
            observe('drag',lambda s:s[0]!=initial[0])
        d.key('esc')
        d.wait('desktop restored', desktop)
    print('PASS GLU sphere, disk, cylinder, styles, keyboard, zoom and drag')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art)
