#!/usr/bin/env python3
"""Compare native TRUETYPE.K64 output with the host build of stb 1.02."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

helpers=runpy.run_path(str(Path(__file__).with_name('check-skincfg.py')))
lettering=runpy.run_path(str(Path(__file__).with_name('check-desktop-icons.py')))['lettering']
setup=helpers['SETUP']
root=helpers['ROOT']
app=root/'user/truetype'


def host(work):
    subprocess.run([os.environ.get('CC','cc'),'-O1','-Wall','-Wno-unused-function',
                    '-Wno-unused-but-set-variable','-fsanitize=address,undefined','-fwrapv',
                    '-ffp-contract=off',app/'library.c',app/'check.c','-lm','-o',work/'check'],check=True)
    subprocess.run([work/'check',app/'IstokWeb.ttf',app/'DroidSansMono.ttf'],cwd=work,check=True)


def check(work,bin_dir):
    builder=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files=fixture_manifest(builder,root/'user/desktop-manifest.json')
    paths=('/PROGRAMS/OPEN.BIN','/SETTINGS/ASSOC.INI','/PROGRAMS/RUN.BIN','/PROGRAMS/FILES.BIN','/PROGRAMS/TTFVIEW.BIN','/LIB/TRUETYPE.K64',
           '/FONTS/ISTOKWEB.TTF','/FONTS/DROIDSANSMONO.TTF')
    manifest={p:files[p] for p in paths}
    bad=work/'bad.ttf'
    bad.write_bytes(b'\0\1\0\0invalid')
    manifest['/BAD.TTF']=bad
    disk=work/'test.img'
    disk.write_bytes(builder['build_image'](40,manifest,include_roms=False)[0])
    entries=helpers['FAT'](disk.read_bytes(),long_names=True).root()
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        def line(name,top=39):
            data=(work/name).read_bytes()
            w,h=struct.unpack_from('<II',data)
            rgb=bytearray(data[8:])
            rgb[::3],rgb[2::3]=rgb[2::3],rgb[::3]
            if name=='cyrillic':
                # Alphabet rows use dark ink. Recover coverage from the red
                # channel of the blue reference picture.
                for i in range(0,len(rgb),3):
                    a=255-rgb[i]
                    rgb[i:i+3]=bytes((c*a+255*(255-a))//255 for c in (28,48,65))
            def equal(frame):
                for y in range(h):
                    start=3*((44+top+y)*1024+38)
                    if frame[start:start+3*w]!=rgb[3*y*w:3*(y+1)*w]:
                        return False
                return True
            ui.wait('TrueType '+name,equal,timeout=15)
            if top==39:
                ink=bytes.fromhex('005a9b')
                ui.wait('font size and sample width',lambda f:
                        lettering(f,485,58,str(h),ink) and lettering(f,660,516,str(w),ink),timeout=5)

        setup['AC97SND']['run_command'](ui,'open /fonts/droidsansmono.ttf')
        ui.move(900,650)
        line('mono')
        ui.key('f1')
        line('istok')
        line('direct',418)
        line('cyrillic',311)
        ui.key('f2')
        line('mono')
        ui.click(140,62)
        line('istok')
        ui.key('up')
        ui.key('x')
        line('edited')
        ui.key('ret')
        line('istok')
        ui.key('f3')
        ui.wait('Open font',lambda f:any(helpers['HW']['runtime']['caption_at'](f,'Open file',x,y)
                                         for x,y in ((200,204),(328,324))))
        index=next(i for i,e in enumerate(entries) if e.name=='BAD.TTF')
        for _ in range(index):
            ui.key('down')
        ui.key('ret')
        ui.wait('Font rejection',lambda f:helpers['pixel'](f,34,516)==bytes.fromhex('b00000')
                or bytes.fromhex('b00000') in f[3*(516*1024+34):3*(517*1024+200)])
        line('istok')
        ui.key('esc')
    print('PASS TRUETYPE.K64, both fonts, direct display, resize, edit, reset and invalid font recovery')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    parser.add_argument('--host-only',action='store_true')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-truetype-',dir='/tmp') as tmp:
        work=Path(tmp)
        host(work)
        if not args.host_only:
            check(work,args.bin_dir.resolve())
