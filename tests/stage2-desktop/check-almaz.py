#!/usr/bin/env python3
"""Exercise RU095's Almaz maze, bullets, movement and diamond pickup."""
import argparse
import os
import subprocess
import tempfile
from fixture_manifest import fixture_manifest
from pathlib import Path
import runpy
from zlib import crc32

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']


def area(frame,x,y,w,h):
    start = ((74+y)*1024+100+x)*3
    return b''.join(frame[i:i+3*w] for i in range(start,start+h*3072,3072))


def tile(frame,col,row):
    return crc32(area(frame,col*32,row*32,32,32))


def check(ui):
    ui.move(920,685)
    desktop = ui.wait('desktop',lambda f: area(f,0,0,128,32))
    run_command(ui,'almaz')
    ui.move(920,685)
    # Checksums of original BMP tiles and GIF sprites over oldkirpich.bmp.
    ui.wait('brick border, ladder, door, player and diamond',lambda f:
            tile(f,0,0)==0x13a02e4c and tile(f,1,0)==0xa3aa4fe9 and
            tile(f,7,14)==0x2b9cb954 and tile(f,11,14)==0xb2b38415 and
            tile(f,1,14)==0xccf5c94e and
            tile(f,4,14) in (0x69b9b2d8,0xf51c5e53,0x977c4b88))
    ui.key('x')
    ui.wait('bullet travels right along bottom corridor',lambda f:
            bytes.fromhex('ff0000')*8 in area(f,80,464,384,1),interval=.03)
    ui.key('right')
    ui.wait('hero has crossed the first gem',lambda f:
            tile(f,1,14)==tile(f,4,14)==0xc2961d4d and
            tile(f,7,14)==0x2b9cb954)
    ui.key('left')
    ui.wait('return to wall with diamond still collected',lambda f:
            tile(f,1,14)==0xccf5c94e and tile(f,4,14)==0xc2961d4d)
    ui.key('esc')
    ui.wait('close',lambda f: area(f,0,0,128,32)==desktop)
    print('PASS Almaz original tiles, animated player, shot, gem pickup, turn and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art',type=Path,nargs='?')
    parser.add_argument('--bin-dir',type=Path)
    args = parser.parse_args()
    if args.bin_dir:
        root = helpers['ROOT']
        fork = Path(os.environ.get('FASM2_DIR',root.parent/'fasm2')).resolve()
        builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
        files = fixture_manifest(builder,root/'user/desktop-manifest.json')
        machine = runpy.run_path(str(HERE/'check-volume.py'))['machine']
        with tempfile.TemporaryDirectory(prefix='k64-almaz-',dir='/tmp') as folder:
            work = Path(folder)
            probe = work/'probe.bin'
            assembler = os.environ.get('FASMG')
            command = [assembler, "-iInclude 'fasm2.inc'"] if assembler else [fork/'fasm2']
            subprocess.run([*command,HERE/'almaz-levels.asm',probe],check=True,
                           env=dict(os.environ, INCLUDE=str(fork/'include')))
            files = {'/PROGRAMS/RUN.BIN': files['/PROGRAMS/RUN.BIN'], '/PROGRAMS/ALMAZ.BIN': probe}
            disk = work/'disk.img'
            disk.write_bytes(builder['build_image'](manifest=files,include_roms=False)[0])
            with machine(work/'vm',args.bin_dir.resolve(),disk) as ui:
                check(ui)
            print('PASS Almaz level thresholds, last map and restart')
    elif args.art:
        check(helpers['Desktop'](args.art.resolve()))
    else:
        parser.error('supply the session path or --bin-dir')
