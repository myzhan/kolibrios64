#!/usr/bin/env python3
"""Follow the stock Blocks panel link through Eolite to the native BJS renderer."""
import argparse
from pathlib import Path
import runpy
from zlib import crc32

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
matches = runpy.run_path(str(Path(__file__).with_name('check-mp3info.py')))['matches']


def check(art):
    d = h['Desktop'](art)
    h['open_additional_panel'](d)
    h['launch_additional_app'](d, 'Blocks')

    def model_list(frame, row):
        if not h['runtime']['caption_at'](frame, 'Eolite File Manager 5.34', 108, 34):
            return False
        start = 3*((112+19*row)*1024+310)
        return frame[start:start+800].count(bytes.fromhex('92b1d9')) > 190

    # Eolite lists the parent directory first. Verify the full path from
    # the selected row's property sheet before following its association.
    d.wait('Eolite parent row', lambda f:model_list(f,0))
    d.key('down')
    d.wait('first BJS row', lambda f:model_list(f,1))
    d.key('f1')
    model = '/kolibrios/3D/blocks/models/model_8911_bird.bjs'

    def properties(f):
        return matches(f,119,255,model,bytes.fromhex('e9edf2'),bytes.fromhex('263b4c'))

    d.wait('Bird model properties',properties)
    d.key('esc')
    d.wait('model selection restored',lambda f:model_list(f,1) and not properties(f))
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
    d.wait('return to models', lambda f:model_list(f,1))
    print('PASS Blocks APP+, Eolite bird model selection, BJS association, rotation, assembly steps and level control')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path)
    check(p.parse_args().art)
