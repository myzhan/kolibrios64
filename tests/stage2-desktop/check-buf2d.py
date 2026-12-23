#!/usr/bin/env python3
"""Exercise native BUF2D.K64 imports with the original example scenes."""
import argparse
import hashlib
import os
import subprocess
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

here=Path(__file__).resolve().parent
launch=runpy.run_path(str(here/'check-ac97snd.py'))['run_command']
volume=runpy.run_path(str(here/'check-volume.py'))
root=volume['root']
pixels=volume['desktop']['pixels']


def host_checks(work):
    app=root/'user/buf2d'
    for name in ('check-core','check-voxel'):
        binary=work/name
        subprocess.run([os.environ.get('CLANG','clang'),'-std=c11','-O2',app/(name+'.c'),
                        app/'library.c','-o',binary],check=True)
        subprocess.run([binary],check=True)


def fixture(work):
    builder=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files=fixture_manifest(builder,root/'user/desktop-manifest.json')
    paths=('/PROGRAMS/RUN.BIN','/PROGRAMS/BUF2D.BIN','/LIB/BUF2D.K64',
           '/LIB/CNV_PNG.K64','/LIB/CNV_JPEG.K64')
    exports=Path(files['/LIB/BUF2D.K64']).read_bytes()
    assert exports[:8]==b'K64LIB02'
    count=struct.unpack_from('<I',exports,12)[0]
    names=[exports[struct.unpack_from('<I',exports,36+i*8)[0]:].split(b'\0',1)[0]
           for i in range(count)]
    assert names[0]==b'lib_init' and names[30]==b'buf2d_filter_dither'
    assert len(set(names))==count==41 and names[-1]==b'buf2d_vox_obj_draw_3g_shadows'
    disk=work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest={p:files[p] for p in paths},include_roms=False)[0])
    return disk


def check(ui):
    def colors(label,*checks):
        locations=[(x,y) for x,y,color in checks]
        expected=tuple(tuple(c.to_bytes(3,'big')) for _,_,c in checks)
        ui.wait(label,lambda frame:pixels(frame,locations)==expected)
        print('PASS',label)
    launch(ui,'buf2d')
    ui.move(900,600)
    # e0 and e1 put their image at (20,10) inside a (50,30) window.
    colors('lines, circle and Bezier',(70,64,0x80),(80,84,0xff),(110,134,0xff0000),
           (225,154,0xffffff),(195,154,0xffff00))
    ui.key('spc')
    colors('half-scale and clipped copy',(70,64,0xffffff),(85,74,0x80),(180,129,0x80))
    ui.key('2')
    colors('BGR and alpha composite',(135,311,0x585557),(335,411,0x585557),(535,311,0xff8080))
    ui.key('3')
    colors('font atlas and vertical matrix',(104,59,0x20d020),(36,68,0xff8080))
    ui.wait('CP866 glyphs',lambda f:sum(p==(64,64,255) for p in pixels(f,[
        (x,y) for y in range(219,228) for x in range(95,300)]))>100)
    ui.key('4')
    colors('drawing canvas',(139,153,0xffffff),(523,362,0xffffff))
    ui.click(139,153)
    ui.move(900,600)
    colors('ten-pixel brush',(139,153,0xff0000),(148,162,0xff0000),(149,163,0xffffff))
    ui.key('5')
    colors('normal and smooth lines',(80,74,0xff0000),(170,139,0xff0000),(260,204,0xff0000))
    ui.click(175,102)
    ui.move(900,600)
    colors('line endpoint moved',(175,102,0xff0000),(170,139,0xffffff))
    def voxel(frame,w,h):
        rgb=b''.join(frame[(1024*y+55)*3:(1024*y+55+w)*3] for y in range(59,59+h))
        return hashlib.sha256(rgb).hexdigest()
    # Compare the guest's complete VAZ-2106 image to the native host render.
    for page,w,h,expected in (
        (6,256,256,'6c6bcb7976227b26b1b1470744575196d5795175995d24a38f36e807c9799993'),
        (7,384,448,'f88f284d1675c63d16badedbb37625c3c11a4610bea9173f7da62bc1e4ff85a8')):
        ui.key(str(page))
        ui.wait(f'voxel page {page}',lambda f:voxel(f,w,h)==expected)
        print('PASS voxel page',page)
    ui.key('8')
    colors('original filter input',(125,141,0x585557))
    def filtered(f):
        def sample(x):
            return pixels(f,[(x+i,244+j) for i in range(60,130,2) for j in range(40,140,2)])
        a,b=sample(25),sample(230)
        return (all(c in (0,255) for p in a+b for c in p) and len(set(a))>2 and
                len(set(b))>2 and sum(x!=y for x,y in zip(a,b))>50)
    ui.wait('Burkes and Heavyiron_mod dithering',filtered)
    ui.key('esc')
    ui.wait('closed',lambda f:not filtered(f))
    print('PASS BUF2D filters and cleanup')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-buf2d.',dir='/tmp') as tmp:
        work=Path(tmp)
        host_checks(work)
        with volume['machine'](work/'guest',args.bin_dir.resolve(),fixture(work)) as ui:
            check(ui)
