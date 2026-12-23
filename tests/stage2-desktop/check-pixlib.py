#!/usr/bin/env python3
"""Check PixLib handles, clipped drawing, and all three native SDK demos."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

here=Path(__file__).resolve().parent
setup=runpy.run_path(str(here/'check-setup.py'))
root=setup['ROOT']
app=root/'user/pixlib'
launch=setup['AC97SND']['run_command']
caption=setup['RUNTIME']['caption_at']
work_color=bytes.fromhex('d4d0c8')


def fixture(work):
    builder=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files=fixture_manifest(builder,root/'user/desktop-manifest.json')
    names=['/LIB/PIXLIB.K64','/PROGRAMS/RUN.BIN']
    names.extend('/PROGRAMS/PXDEMO%d.BIN'%n for n in range(1,4))
    manifest={name:files[name] for name in names}
    data=Path(manifest['/LIB/PIXLIB.K64']).read_bytes()
    exports=[data[struct.unpack_from('<I',data,36+8*i)[0]:].split(b'\0',1)[0].decode()
             for i in range(struct.unpack_from('<I',data,12)[0])]
    assert exports==('START version CreatePixmap DestroyPixmap LockPixmap UnlockPixmap GetPixmapPitch '
                     'CreateHatch CreateMonoBrush DestroyBrush ClearPixmap Line DrawRect FillRect '
                     'Blit TransparentBlit BlitAlpha').split()
    # Make an independent uncompressed atlas with a central transparent hole.
    header=[0x20534444,124,0x100f,384,640,2560]+[0]*13
    header.extend([32,65,0,32,0xff0000,0xff00,255,0xff000000,0x1000,0,0,0,0])
    dds=work/'test.dds'
    solid=bytes.fromhex('563412ff')
    row=solid*16+bytes.fromhex('000000ff')*32+solid*16
    dds.write_bytes(struct.pack('<32I',*header)+row*10*384)
    manifest['/TEST.DDS']=dds
    disk=work/'test.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    return disk


def area(frame,x,y,w,h):
    start=(y*1024+x)*3
    return b''.join(frame[i:i+w*3] for i in range(start,start+3072*h,3072))


def check(work,bin_dir):
    subprocess.run([os.environ.get('CC','cc'),'-O2',app/'library.c',app/'check.c',
                    '-o',work/'check'],check=True)
    subprocess.run([work/'check'],check=True)
    with setup['machine'](work/'guest',bin_dir,fixture(work)) as ui:
        def run(cmd,name,pos):
            launch(ui,cmd)
            ui.move(900,710)
            ui.wait(cmd,lambda f:caption(f,name,pos+8,pos+4),timeout=10)

        def close():
            ui.key('esc')

        run('pxdemo1','Draw rect demo',100)
        def rectangles(f):
            block=area(f,100,124,320,216)
            return block.count(bytes(3))>100 and len(set(block))>15 and block
        first=ui.wait('colored rectangles',rectangles,timeout=8)
        ui.wait('next rectangles',lambda f:rectangles(f) and rectangles(f)!=first,timeout=8)
        close()

        run('pxdemo2','Hatches',100)
        for i,mask in enumerate((0x1122448811224488,0xff111111ff111111,0xff000000ff000000,
                                 0x4422118844221188,0x0182442810284482,0x2222222222222222)):
            x=10+(i%3)*103
            y=10+(i//3)*103
            bits=mask.to_bytes(8,'little')
            expected=b''.join(bytes(3) if bits[(y+r)%8] & (128>>c) else b'\xff'*3
                              for r in range(8,16) for c in range(8))
            ui.wait('hatch '+str(i),lambda f:area(f,100+x+8,124+y+8,8,8)==expected,timeout=5)
        close()

        run('pxdemo3','Transparent blit',200)
        def tile(f):
            block=area(f,200,224,64,64)
            return block.count(work_color)>1200 and len(set(block))>30 and block
        first=ui.wait('lit torus',tile,timeout=8)
        ui.wait('rotating torus',lambda f:tile(f) and tile(f)!=first,timeout=8)
        close()
        run('pxdemo3 /test.dds','Transparent blit',200)
        ink=bytes.fromhex('123456')
        expected=(ink*16+work_color*32+ink*16)*64
        ui.wait('transparent DDS tiles',lambda f:area(f,200,224,64,64)==expected,timeout=8)
        close()
    print('PASS SDK rectangles, six hatches, torus and transparent DDS blit')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-pixlib.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
