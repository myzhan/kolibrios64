#!/usr/bin/env python3
"""Follow the stock Blocks panel link through Files to the native BJS renderer."""
import argparse
from pathlib import Path
import runpy
from zlib import crc32

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))


def check(art):
    d = h['Desktop'](art)
    h['open_additional_panel'](d)
    h['launch_additional_app'](d, 'Blocks')
    files = lambda f: h['pixels'](f,[(322,347),(322,393)])==((24,37,50),(48,75,101))
    d.wait('Files at Blocks/models', files)
    d.key('ret')
    d.move(900,690)

    def scene(frame, single):
        if h['pixels'](frame,[(23,70),(328,77)])!=((240,240,240),((0,0,0) if single else (255,255,255))):
            return None
        rgb=b''.join(frame[i:i+1920] for y in range(93,544) for i in [3*(y*1024+10)])
        red=rgb[::3]
        area=len(red)-red.count(51)
        if area<100 or area>240000:
            return None
        return crc32(rgb),area,len(set(red))

    def observe(label,condition,single=False):
        return d.wait(label,lambda f:(s:=scene(f,single)) and condition(s) and s,timeout=60)

    initial=observe('lit Blocks scene',lambda s:s[1]>5000 and s[2]>20)
    d.key('left')
    observe('camera turn',lambda s:s[0]!=initial[0])
    d.key('right')
    observe('camera restore',lambda s:s==initial)
    d.click(135,73)
    base=observe('step zero',lambda s:s[0]!=initial[0])
    d.click(300,73)
    combined=observe('add one step',lambda s:s[0]!=base[0])
    d.click(385,72)
    observe('active level only',lambda s:s[1]<combined[1],single=True)
    d.click(385,72)
    observe('restore combined levels',lambda s:s==combined)
    d.key('end')
    observe('restore final assembly',lambda s:s==initial)
    # Odd dimensions exercise TinyGL's 32-bit colour and 16-bit depth strides.
    d.drag((647,541),(758,622))
    d.move(900,690)
    d.wait('larger viewport', lambda f: h['pixels'](f,[(758,622)])==((120,134,144),)
           and (s:=scene(f,False)) and s[1]>initial[1]*1.15, timeout=60)
    d.drag((758,622),(647,541))
    d.move(900,690)
    observe('restore view after resize',lambda s:s==initial)
    d.key('esc')
    d.wait('return to models', files)
    print('PASS Blocks APP+, BJS association, rotation, assembly steps and level control')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path)
    check(p.parse_args().art)
