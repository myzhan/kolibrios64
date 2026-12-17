#!/usr/bin/env python3
"""Launch Caritas from the stock APP+ entry and exercise its rendering controls."""
import argparse
from pathlib import Path
import runpy
from zlib import crc32

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))


def check(art):
    d = h['Desktop'](art)
    h['open_additional_panel'](d)
    h['launch_additional_app'](d, '3dsHeart')
    d.move(900, 690)

    def stats(frame):
        if h['pixels'](frame, [(461, 150), (461, 165), (461, 345)]) != ((102, 136, 221),)*3:
            return None
        body = b''.join(frame[j:j+1050] for y in range(124, 474) for j in [3*(y*1024+100)])
        red = body[::3]
        size = len(red)-red.count(0)
        if size < 500 or max(red)<100:
            return None
        # Flat triangles have long constant runs. Bump mapping gives
        # more local variation than interpolated vertex lighting.
        changes = sum(red[i]!=red[i+1] for i in range(len(red)-1))
        return crc32(body), size, max(body[1::3]), changes/size

    def observe(label, condition):
        return d.wait(label, lambda f: (s:=stats(f)) and condition(s) and s)

    first = observe('environment map', lambda s: s[1]>15000 and s[2]<=25)
    observe('rotation', lambda s: s[0]!=first[0])
    d.click(492, 170)
    bump = observe('bump map', lambda s: s[3]>.55)
    d.click(492, 170)
    flat = observe('flat triangles', lambda s: s[3]<.38)
    d.click(492, 170)
    observe('Gouraud interpolation', lambda s: s[3]>flat[3]+.15)
    d.click(492, 170)
    d.click(490, 304)
    observe('green increment', lambda s: s[2]>25)
    d.click(492, 349)
    d.click(492, 155)
    d.click(492, 199)
    d.click(492, 199)
    small = observe('painter, new axis and smaller mesh', lambda s: s[1]<first[1]*.52)
    d.click(492, 214)
    d.click(492, 214)
    observe('zoom in', lambda s: s[1]>small[1]*1.5)
    d.key('esc')
    d.wait('back to APP+', lambda f: h['pixels'](f, [(145,285)]) == ((240,240,240),))
    print('PASS: 3dsHeart rotation, four shaders, colour, painter mode and zoom')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art',type=Path)
    check(parser.parse_args().art)
