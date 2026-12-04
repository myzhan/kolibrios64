#!/usr/bin/env python3
"""Load disk meshes through View3DS and check counts, rendering modes and input."""
import argparse
from fixture_manifest import fixture_manifest
from pathlib import Path
import runpy
import struct
import tempfile

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
CASES = {'house': (196,354), 'asc': (8,12), 'stl': (6,2), 'multi': (6,2), 'bad': (0,0), 'files': (6,2)}
POINTS = [(-1.,-1.,0.), (1.,-1.,0.), (0.,1.,0.)]


def chunk(tag, payload):
    return struct.pack('<HI', tag, len(payload)+6) + payload


def object3ds(name, x):
    vertices = b''.join(struct.pack('<3f', a+x,b,c) for a,b,c in POINTS)
    faces = struct.pack('<5H',1,0,1,2,0)
    mesh = chunk(0x4120, faces) + chunk(0x4110, b'\x03\0'+vertices)
    return chunk(0x4000, name+b'\0'+chunk(0x4100, mesh))


def prepare(disk, case):
    root = h['ROOT']
    build = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(build, root/'user/desktop-manifest.json')
    if case == 'files':
        payload = b'solid test\r\n'
        for offset in (-1, 1):
            payload += b'  facet normal 0 0 1\r\n    outer loop\r\n'
            for x,y,z in POINTS:
                payload += f'      vertex {x+offset:.4e} {y:.4e} {z:g}\r\n'.encode()
            payload += b'    endloop\r\n  endfacet\r\n'
        payload += b'endsolid test\r\n'
    elif case == 'asc':
        payload = (Path(__file__).with_name('box.asc')).read_bytes()
    elif case == 'stl':
        facet = struct.Struct('<12fH')
        payload = b'solid binary'.ljust(80,b'\0') + struct.pack('<I',2)
        for offset in (-1,1):
            coords = [p for x,y,z in POINTS for p in (x+offset,y,z)]
            payload += facet.pack(0,0,1,*coords,0)
    else:
        payload = chunk(0x4d4d,chunk(0x3d3d,object3ds(b'L',-1)+object3ds(b'R',1)))
        if case == 'bad':
            payload = payload[:-2]
    with tempfile.TemporaryDirectory() as folder:
        path = Path(folder)/'model'
        path.write_bytes(payload)
        if case == 'files':
            files['/MODELS/TRI.STL'] = str(path)
            ini = path.with_name('games.ini')
            ini.write_bytes(b'[Config]\r\ntitle=Test\r\ndefault_icon=35\r\n'
                            b'[Models]\r\nBrowse=/PROGRAMS/FILES.BIN|/MODELS,34\r\n')
            files['/SETTINGS/GAMES.INI'] = str(ini)
        else:
            files['/3D/HOUSE.3DS'] = str(path)
        image,_ = build['build_image'](manifest=files)
        disk.write_bytes(image)


def check(art, case):
    d = h['Desktop'](art)
    a = (h['ROOT']/'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    sample = [(70,190),(400,240)]
    desktop = tuple(tuple(a[i:i+3][::-1]) for x,y in sample for i in [4*(1024*y+x)])
    d.wait('desktop', lambda f:h['pixels'](f,sample)==desktop)
    def files_visible(f):
        return h['pixels'](f,[(322,347),(322,393)])==((24,37,50),(48,75,101))
    if case == 'files':
        d.click(32,754)
        d.click(100,596)
        d.wait('custom panel',lambda f:h['pixels'](f,[(145,285)])==((240,240,240),))
        d.key('home')
        d.key('ret')
        d.wait('Files',lambda f: files_visible(f))
        d.key('f3')
        d.key('backspace')
        d.click(400,393)
        d.click(400,393)
    else:
        d.menu(2,4)
    ox,oy = 20,56
    def has_text(f, x, y, value):
        data=h['runtime']['glyph_line'](str(value), bytes.fromhex('ddeeff'), bytes(3))
        w=len(str(value))*8*3
        i=3*((y+oy)*1024+x+ox)
        return all(f[i+j*3072:i+j*3072+w] == data[j*w:(j+1)*w] for j in range(16))
    font=(h['ROOT']/'user/charsets/fonts/cp866-6x9.raw').read_bytes()
    def small_text(f,x,y,text):
        return all(h['pixels'](f,[(ox+x+i*6+dx,oy+y+dy)])[0] ==
                   ((221,238,255) if font[ord(ch)*9+dy] & (1<<dx) else (0,0,0))
                   for i,ch in enumerate(str(text)) for dy in range(9) for dx in range(6))
    if case=='bad':
        d.wait('malformed mesh error',lambda f:has_text(f,32,100,'Cannot read model'))
    else:
        nv,nf=CASES[case]
        d.wait('disk model vertex and face counts',lambda f:small_text(f,627,22,nv) and small_text(f,627,54,nf))
        coords=[(ox+x,oy+y) for y in range(4,508,4) for x in range(4,508,4)]
        def scene(f):
            pixels=h['pixels'](f,coords)
            return pixels if sum(b>0 for r,g,b in pixels)>100 else None
        initial=d.wait('lit geometry',scene)
        if case=='house':
            d.wait('automatic rotation',lambda f:(p:=scene(f)) and p!=initial)
            for _ in range(2):
                d.click(560,oy+7)
            pose=d.wait('manual rotation',scene)
            d.click(560,oy+142)
            mirrored=d.wait('mirror x',lambda f:(p:=scene(f)) and p!=pose and p)
            d.click(560,oy+142)
            d.wait('lossless inverse mirror',lambda f:scene(f)==pose)
            d.click(560,oy+127)
            d.wait('blurred surface',lambda f:(p:=scene(f)) and p!=pose and p!=mirrored)
            for _ in range(5):
                d.click(560,oy+127)
            d.wait('blur off',lambda f:scene(f)==pose)
            d.key('pgup')
            d.wait('rotated model',lambda f:(p:=scene(f)) and p!=pose)
            d.click(560,oy+22)
            d.wait('Gouraud surface',lambda f:(p:=scene(f)) and len(set(p))>30)
            d.click(560,oy+22)
            dots=d.wait('nodes',lambda f: sum(1 for c in h['pixels'](f,coords) if c==(175,206,255)))
            d.click(560,oy+22)
            d.wait('edges',lambda f:sum(c==(175,206,255) for c in h['pixels'](f,coords))>dots+35)
    d.key('esc')
    if case=='files':
        d.wait('closed viewer, Files exposed',lambda f:files_visible(f))
    else:
        d.wait('closed viewer',lambda f:h['pixels'](f,sample)==desktop)
    print(f'PASS: View3DS {case} disk model and viewer')


if __name__ == '__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('path',type=Path)
    p.add_argument('case',choices=CASES)
    p.add_argument('--prepare',action='store_true')
    args=p.parse_args()
    (prepare if args.prepare else check)(args.path.resolve(),args.case)
