#!/usr/bin/env python3
"""Compile the x64 renderer. The source tree is only needed to re-import art."""
import argparse
import os
from pathlib import Path
import re
import shutil
import struct
import sys
import tempfile

APP = Path(__file__).resolve().parent
sys.path.insert(0, str(APP.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source


def import_scene(root):
    from PIL import Image
    source = (root/'3DETX60B.ASM').read_text(encoding='cp866')
    def records(start, end):
        part = source.split('\n'+start+':',1)[1].split('\n'+end+':',1)[0]
        for fields in re.findall(r'(?m)^dd +([^;\n]+)',part):
            yield from (s.strip() for s in fields.split(','))
    names = ['bunker','outpost','cannon','red_flag','repear','tree','tank','gqfa']
    data = ['// Pavlushin Evgeni, 3DETX60B.ASM. Original 8.8 sine table and model data.']
    sine = list(records('SinCos','textured_triangle'))
    sine = list(sine[:256])
    assert len(sine)==256
    data.append('static const int sine[256]={')
    for i in range(0,256,16):
        data.append('    '+','.join(sine[i:i+16])+',')
    data.append('};')
    for name, stop in zip(names,names[1:]+['skip_mdata']):
        fields = list(records(name,stop))
        n,m = map(int,[s.replace('6*2','12').replace('8*2','16').replace('12+10','22')
                       for s in fields[:2]])
        assert n<=20 and len(fields)==2+3*n+4*m
        data.append(f'static const Mesh {name}={{{n},{m},{{')
        for i in range(2,2+3*n,3):
            data.append('    {'+','.join(fields[i:i+3])+'},')
        data.append('},{')
        for i in range(2+3*n,len(fields),4):
            assert all(0<=int(s)<n for s in fields[i:i+3]) and 1<=abs(int(fields[i+3]))<=256
            data.append('    {'+','.join(fields[i:i+4])+'},')
        data.append('}};')
    placements = list(records('model_mas_start','skip_moddata'))
    assert len(placements)==1+8*int(placements[0]) and int(placements[0])==12
    data.append('static const Model initial[]={')
    for i in range(1,len(placements),8):
        x,y,z,rx,ry,rz,unused,name = placements[i:i+8]
        data.append(f'    {{{{{x},{y},{z}}},{{{rx},{ry},{rz}}},&{name}}},')
    data.append('};')
    (APP/'models.h').write_text('\n'.join(data)+'\n')
    # Store a compact indexed atlas. BMP entries are material IDs, not RGB.
    atlas = Image.open(root/'texpack.gif')
    height = Image.open(root/'map.gif').convert('RGB')
    texture = Image.open(root/'texmap.bmp')
    assert height.size==(129,129) and texture.size==(128,128) and atlas.size==(512,512)
    palette = atlas.getpalette()
    blob = bytearray()
    for i in range(256):
        r,g,b = palette[i*3:i*3+3] if i*3<len(palette) else (0,0,0)
        blob += struct.pack('<BBBB',b,g,r,0)
    blob += bytes((-(sum(height.getpixel((x,y)))//3))&255 for y in range(129) for x in range(129))
    blob += texture.tobytes()
    tiles = []
    for i in range(256):
        x,y = (i%16)*32,(i//16)*32
        tile = atlas.crop((x,y,x+32,y+32)).tobytes()
        if tile not in tiles:
            tiles.append(tile)
        blob.append(tiles.index(tile))
    (APP/'scene.idx').write_bytes(blob+b''.join(tiles))


def generate(clang):
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(shutil.copy(APP/'engine.c',tmp))
        asm = compile_c(src,clang,extra_flags=('-I'+str(APP),'-O2','-fno-vectorize','-fno-slp-vectorize'))
        return fasm_source(asm,'etx','RGB_DATA_END',read_only_tables=True)


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--original',type=Path,help='Refresh assets from programs/demos/3detx60b')
    parser.add_argument('--clang',default=os.getenv('CLANG','clang'))
    args = parser.parse_args()
    if args.original:
        import_scene(args.original)
    (APP/'core.inc').write_text(generate(args.clang))
