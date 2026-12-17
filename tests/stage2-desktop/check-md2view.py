#!/usr/bin/env python3
"""Exercise the original APP+ M2View entry and its disk-backed MD2 scene."""
import argparse
from pathlib import Path
import runpy
import time
import struct
from fixture_manifest import fixture_manifest
from zlib import crc32

here = Path(__file__).parent
h = runpy.run_path(str(here/'demo-session.py'))


def prepare(disk):
    root = h['ROOT']
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder,root/'user/desktop-manifest.json')
    # One YZ triangle, a palette-indexed PCX with padded 3-pixel scanlines.
    header = struct.pack('<4s16I',b'IDP2',8,3,2,52,0,3,3,1,0,1,68,68,80,92,144,144)
    coords = struct.pack('<6h',0,0,2,0,1,1)
    face = struct.pack('<6H',0,1,2,0,1,2)
    pose = struct.pack('<6f16s12B',1,1,1,0,0,0,b'pose',0,0,0,0,0,80,0,0,0,40,80,0)
    model = header+coords+face+pose
    pcx = bytearray(128)
    pcx[:4] = bytes([10,5,1,8])
    struct.pack_into('<HH',pcx,8,2,1)
    pcx[65:68] = bytes([1,4,0])
    palette = bytearray(768)
    palette[3:6] = bytes([225,35,117])
    image = pcx+bytes([195,1,0,195,1,0,12])+palette
    for name,data in {
        'TEST.CFG': b' # scene\r\n/models/test.md2 skin.pcx # override\r\n',
        'MODELS/TEST.MD2': model, 'MODELS/SKIN.PCX': image,
        'BAD.MD2': model[:80]+struct.pack('<H',3)+model[82:],
        'BAD.CFG': b'models/test.md2 bad.pcx',
        'MODELS/BAD.PCX': image[:128]+bytes([197])+image[129:],
    }.items():
        path = disk.parent/Path(name).name
        path.write_bytes(data)
        files['/'+name] = path
    disk.write_bytes(builder['build_image'](manifest=files)[0])


def check_files(d):
    run = runpy.run_path(str(here/'check-ac97snd.py'))['run_command']
    ref = (h['ROOT']/'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    i = 4*(213*1024+113)
    bg = tuple(ref[i:i+3][::-1])
    def desktop(frame):
        return h['pixels'](frame, [(113,213)])[0]==bg
    d.wait('desktop',desktop)
    run(d,'md2view /test.cfg')
    d.wait('custom MD2 triangle and relative PCX override',
           lambda f:h['pixels'](f,[(332,340),(345,360)])==((225,35,117),)*2)
    d.key('esc')
    d.wait('close custom scene',desktop)
    run(d,'open /models/test.md2')
    d.wait('MD2 association and untextured fallback',
           lambda f: all(min(rgb)>235 for rgb in h['pixels'](f,[(332,340),(345,360)])))
    d.key('esc')
    d.wait('close standalone file',desktop)
    for bad in ('bad.md2','bad.cfg'):
        run(d,'md2view /'+bad)
        def failed(frame):
            strip = b''.join(frame[i:i+198] for y in range(136,145) for i in [3*(1024*y+110)])
            return strip.count(b'\xff\xff\xff')>70 and h['pixels'](frame,[(340,310)])==((0,0,0),)
        d.wait('reject '+bad,failed)
        d.key('esc')
        d.wait('close error window',desktop)


def check(art):
    d = h['Desktop'](art)
    check_files(d)
    h['open_additional_panel'](d)
    h['launch_additional_app'](d, 'M2View')
    d.move(900, 690)

    def scene(frame, full=False):
        x,y,w,height = (0,0,1024,768) if full else (100,124,480,400)
        body = b''.join(frame[i:i+w*3] for row in range(y+40,y+height)
                        for i in [3*(1024*row+x)])
        ink = len(body)//3-body[::3].count(0)
        if not 100<ink<w*height*.8:
            return None
        text = sum(frame[i:i+1080].count(b'\xff\xff\xff') for row in range(y,y+39)
                   for i in [3*(1024*row+x)])
        return crc32(body),ink,len(set(body[::3])),text

    def observe(label,condition,full=False):
        return d.wait(label, lambda f: (s:=scene(f,full)) and condition(s) and s)

    first = observe('textured model',lambda s:s[1]>8000 and s[2]>20 and s[3]>150)
    observe('animation',lambda s:s[0]!=first[0] and s[2]>20)
    d.key('spc')
    time.sleep(.35)
    still = observe('paused',lambda s:s[2]>20)
    time.sleep(.35)
    observe('stable pose',lambda s:s==still)
    d.key('left')
    observe('rotate camera',lambda s:s[0]!=still[0])
    d.key('right')
    observe('restore camera',lambda s:s[:3]==still[:3])
    d.key('t')
    observe('hide text',lambda s:s[3]==0 and s[0]==still[0])
    d.key('l')
    lines = observe('wireframe',lambda s:s[2]<8 and s[1]<still[1])
    d.key('p')
    observe('vertices',lambda s:s[1]<lines[1]//2)
    d.key('s')
    observe('restore texture',lambda s:s[0]==still[0])
    d.key('t')
    d.key('f')
    observe('fullscreen',lambda s:s[1]>still[1]*2 and s[2]>20,True)
    d.key('f')
    observe('return to client',lambda s:s[0]==still[0])
    d.key('spc')
    observe('resume',lambda s:s[0]!=still[0])
    d.key('esc')
    d.wait('back to APP+',lambda f:h['pixels'](f,[(145,285)])==((240,240,240),))
    print('PASS M2View animation, camera, text, wireframe, points, textures and fullscreen')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art',type=Path)
    parser.add_argument('--prepare',action='store_true')
    args=parser.parse_args()
    (prepare if args.prepare else check)(args.art)
