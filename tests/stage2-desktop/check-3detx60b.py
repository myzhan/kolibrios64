#!/usr/bin/env python3
"""Check the native terrain renderer, then compare its guest output and controls."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
from zlib import crc32

from fixture_manifest import fixture_manifest

HERE=Path(__file__).resolve().parent
SETUP=runpy.run_path(str(HERE/'check-setup.py'))
ROOT=SETUP['ROOT']
APP=ROOT/'user/3detx60b'


def host(work):
    probe=work/'probe'
    subprocess.run([os.environ.get('CLANG','clang'),'-std=c11','-O2',APP/'probe.c','-o',probe],check=True)
    raw=subprocess.check_output([probe],input=(APP/'scene.idx').read_bytes())
    assert len(raw)==800*600*4
    rgb=bytearray(800*600*3)
    for i in range(3):
        rgb[i::3]=raw[2-i::4]
    assert crc32(rgb)==3894067004,crc32(rgb)
    print('PASS 3DETX60B original scene, wrapping, depth-tested rotation, waves, pause and mipmaps')
    return rgb


def crop(rgb,x,y,w,h,guest=True):
    width=1024 if guest else 800
    at=3*((y+(24 if guest else 0))*width+x)
    return b''.join(rgb[i:i+3*w] for i in range(at,at+h*width*3,width*3))


def guest(work,bin_dir,reference):
    builder=runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files=fixture_manifest(builder,ROOT/'user/desktop-manifest.json')
    manifest={path:files[path] for path in ('/PROGRAMS/RUN.BIN','/PROGRAMS/3DETX60B.BIN')}
    disk=work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    with SETUP['machine'](work/'terrain',bin_dir,disk) as ui:
        def label(frame,x,value,ink='00ff00'):
            return SETUP['MATCH'](frame,x,26,value,bytes.fromhex(ink),bytes(3))
        def landscape(frame):
            return crop(frame,40,55,260,121)
        def water(frame):
            return crop(frame,588,173,65,62)
        coast=crop(reference,40,55,260,121,False)
        SETUP['AC97SND']['run_command'](ui,'/programs/3detx60b.bin')
        ui.move(920,660)
        initial=ui.wait('original terrain and models',lambda f:
                        label(f,448,'Auto off') and landscape(f)==coast and water(f))
        ui.wait('animated water',lambda f: water(f)!=initial and landscape(f)==coast)
        ui.key('spc')
        paused=ui.wait('pause',lambda f: label(f,648,'Paused','ffffff') and water(f))
        ui.key('i')
        ui.wait('mipmaps',lambda f: label(f,536,'Mip on') and water(f)==paused)
        ui.key('t')
        # The held-key bias can advance more than once during sendkey.
        ui.wait('mip bias',lambda f: any(label(f,608,str(i),'ffffff') for i in range(1,6))
                and landscape(f)!=coast)
        ui.key('i')
        ui.wait('original textures',lambda f: label(f,536,'Mip off') and landscape(f)==coast)
        ui.key('up')
        moved=ui.wait('camera forward',lambda f: landscape(f)!=coast and landscape(f))
        ui.key('left')
        turned=ui.wait('camera heading',lambda f: landscape(f)!=moved and landscape(f))
        ui.key('w')
        ui.wait('height',lambda f: landscape(f)!=turned)
        ui.key('a')
        ui.wait('autorotation armed',lambda f: label(f,448,'Auto on'))
        ui.key('spc')
        rotating=ui.wait('running',lambda f: label(f,648,'Running','ffffff') and landscape(f))
        ui.wait('world rotation',lambda f: landscape(f)!=rotating)
        ui.key('h')
        ui.wait('hide overlay',lambda f: not label(f,448,'Auto on'))
        ui.key('h')
        ui.wait('show overlay',lambda f: label(f,448,'Auto on'))
        ui.key('esc')
        ui.wait('exit',lambda f: not label(f,448,'Auto on'))
    print('PASS 3DETX60B QEMU landscape matches host, animated lake and keyboard controls')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    parser.add_argument('--host-only',action='store_true')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-3detx60b.',dir='/tmp') as tmp:
        work=Path(tmp)
        reference=host(work)
        if not args.host_only:
            guest(work,args.bin_dir.resolve(),reference)
