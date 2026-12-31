#!/usr/bin/env python3
"""Exchange real images between the two installed editors, without aliases."""
import argparse
from io import BytesIO
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from PIL import Image
from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
model = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))
ICON, ANI = '/SYS/MEDIA/ICONEDIT', '/SYS/MEDIA/ANIMAGE'
INPUT = '/pan me.bmp'


def other_slots(work):
    # Two later clipboard entries must not mask the most recent usable
    # image. The malformed image claims more pixels than it actually has.
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    source, binary = work/'slots.asm', work/'slots'
    source.write_text(f"""
use64
include '{ROOT}/user/common/clipboard.inc'
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
start:
        mov     edi,SYSTEM_CLIP_PUSH
        lea     rsi,[broken]
        mov     edx,31
        mov     r10d,CLIPBOARD_IMAGE
        mov     eax,13
        syscall
        mov     edi,SYSTEM_CLIP_PUSH
        lea     rsi,[sample_text]
        mov     edx,4
        mov     r10d,CLIPBOARD_TEXT
        mov     eax,13
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
broken  dd 31,1,4000,4000,24,0,0
        db 0,0,0
sample_text db 'text'
""")
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", source, binary], check=True,
                   env=dict(os.environ, INCLUDE=str(fork/'include')))
    return binary


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {path: files[path] for path in (ICON, ANI, '/PROGRAMS/RUN.BIN',
                '/LIB/BOXLIB.K64', '/LIB/UNICODE.K64', '/LIB/LIBIMG.K64',
                '/LIB/PROC_LIB.K64', '/SYS/ICONS18.PNG')}
    manifest['/slots'] = other_slots(work)
    # Odd source width exercises padded BMP input. Include high coordinate
    # bits so a wrapped 8-bit pan cannot produce the expected full raster.
    pattern = Image.new('RGB',(965,571))
    pattern.putdata([((x*3+y)%256,(y*5+x)%256,(x//11+y//3)%256)
                     for y in range(pattern.height) for x in range(pattern.width)])
    bmp = work/'input.bmp'
    pattern.save(bmp)
    manifest[INPUT] = bmp
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])

    def read(path):
        return model['Fat32'](disk.read_bytes(), long_names=True).read(path)

    with setup['machine'](work/'vm', bin_dir, disk, pcie=True, memory=256) as ui:
        def type_text(s):
            for ch in s:
                ui.key({' ': 'spc', '/': 'slash', '.': 'dot', '"': 'shift-apostrophe'}.get(ch,ch))

        def run(command):
            ui.open_run()
            type_text(command.lower())
            ui.key('ret')
            ui.move(949,690)

        def pixel(label, x, y, rgb):
            ui.move(949,690)
            ui.wait(label,lambda f: setup['DESKTOP']['pixels'](f,[(x,y)])==(rgb,))

        def verify(path, expected):
            def available(_):
                try:
                    data = read(path)
                    with Image.open(BytesIO(data)) as saved:
                        assert saved.size==expected.size, (path,saved.size,expected.size)
                        assert saved.format==path[-3:].upper(), saved.format
                        assert saved.convert('RGB').tobytes()==expected.tobytes(), path
                    return True
                except (model['Fat32Error'], KeyError, OSError):
                    return False
            ui.wait(path,available)
            print('PASS',path,expected.size,'all pixels')

        def icon_save(path, expected):
            ui.key('f4')
            type_text(path)
            ui.key('ret')
            ui.key('f2')
            verify(path,expected)

        run(f'{ICON} "{INPUT}"')
        pixel('large canvas origin',135,157,pattern.getpixel((0,0)))
        ui.key('end')
        pan = (965-410,571-447)
        pixel('large canvas end',544,603,pattern.getpixel((964,570)))
        ui.key('s')
        ui.drag((529,507),(154,177))
        ui.key('ctrl-k')
        part = pattern.crop((pan[0]+19,pan[1]+20,pan[0]+395,pan[1]+351))
        pixel('reverse drag in panned view',152,215,part.getpixel((0,0)))
        ui.key('ctrl-z')
        pixel('undo large crop',135,157,pattern.getpixel((0,0)))
        ui.key('ctrl-y')
        pixel('redo crop',152,215,part.getpixel((0,0)))
        icon_save('/one.png',part)
        ui.key('ctrl-c')
        ui.key('esc')
        ui.key('esc')
        run('/slots')

        run(ANI)
        pixel('new ANIMAGE canvas',54,149,(255,255,255))
        ui.click(302,106)
        ui.drag((53+83,148+31),(53+343,148+258))
        ui.key('ctrl-v')
        pixel('paste with original source pitch',137,180,part.getpixel((1,1)))
        ui.key('ctrl-k')
        second = part.crop((0,0,261,228))
        pixel('ANIMAGE cropped canvas',53,148,second.getpixel((0,0)))
        ui.key('ctrl-z')
        pixel('undo crop restores stride',137,180,second.getpixel((1,1)))
        pixel('outside cropped region',397,180,(255,255,255))
        ui.key('ctrl-y')
        pixel('redo restores dimensions',53,148,second.getpixel((0,0)))
        ui.key('ctrl-shift-s')
        ui.key('delete')
        type_text('/two.bmp')
        ui.key('ret')
        verify('/two.bmp',second)
        ui.key('ctrl-a')
        ui.key('ctrl-c')
        ui.key('esc')
        ui.key('esc')
        run('/slots')

        run(f'{ICON} /one.png')
        pixel('PNG reopen',152,215,part.getpixel((0,0)))
        ui.key('s')
        ui.drag((170,233),(252,291))
        ui.key('ctrl-v')
        clipped = part.copy()
        clipped.paste(second.crop((0,0,83,59)),(18,18))
        icon_save('/clip.png',clipped)
        ui.key('ctrl-shift-v')
        icon_save('/back.png',second)
        assert read(INPUT)==bmp.read_bytes()
        print('PASS',ICON,ANI,'quoted path, pan, crops, undo/redo, clipboard history and clipped round trip')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-imgedit.', dir='/tmp') as d:
        check(Path(d), parser.parse_args().bin_dir.resolve())
