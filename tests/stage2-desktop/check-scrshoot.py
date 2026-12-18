#!/usr/bin/env python3
"""Exercise the native Screenshooter BMP settings and interval captures."""
import argparse
import os
import subprocess
from io import BytesIO
from pathlib import Path
import runpy
import tempfile

from PIL import Image
from fixture_manifest import fixture_manifest

SETUP = runpy.run_path(str(Path(__file__).with_name('check-setup.py')))
ROOT = SETUP['ROOT']
FAT = SETUP['FAT']


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    keep = work/'keep'
    keep.write_bytes(b'untouched')
    manifest = {name: files[name] for name in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/SCRSHOOT.BIN')}
    manifest['/shots/my shot 007.bmp'] = keep
    cjk = ROOT/'user/charsets/fonts/CJK16.RAW'
    manifest['/FONTS/CJK16.RAW'] = cjk
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    fixture = work/'seed.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", Path(__file__).with_name('scrshoot-clipboard.asm'),
                    fixture], env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    manifest['/PROGRAMS/SEED.BIN'] = fixture
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with SETUP['machine'](work/'guest', bin_dir, disk) as ui:
        def text(label, x=24, y=36, ink='acbccd', bg='182532'):
            ui.wait(label, lambda f: SETUP['MATCH'](f, x+cx, y+cy, label,
                                                    bytes.fromhex(ink), bytes.fromhex(bg)), timeout=60)

        def type_string(s):
            for c in s:
                ui.key({'/':'slash', ' ':'spc', '*':'shift-8', '.':'dot'}.get(c,c))

        def settings():
            ui.key('f3')
            text('Screenshooter settings',24,16,'ade8f4')

        def saved(index):
            name = f'/shots/my shot {index:03d}.bmp'
            text(name)
            fs = FAT(disk.read_bytes(), long_names=True)
            with Image.open(BytesIO(fs.read(name))) as img:
                assert img.format == 'BMP' and img.size == (1024,768)
                img.load()
                return img.getpixel((cx+26,cy+19))

        SETUP['AC97SND']['run_command'](ui, 'seed')
        ui.wait('clipboard helper exited', lambda f: not any(
            SETUP['MATCH'](f,x,y,'Open a program',bytes.fromhex('ade8f4'),bytes.fromhex('182532'))
            for x,y in ((214,252),(342,372))))
        SETUP['AC97SND']['run_command'](ui, 'scrshoot')
        def origin(frame):
            for x,y in ((192,224),(320,344)):
                if SETUP['MATCH'](frame, x+24, y+18, 'Screenshooter',
                                  bytes.fromhex('ade8f4'), bytes.fromhex('182532')):
                    return x,y
        cx,cy = ui.wait('Screenshooter', origin)
        ui.key('down')
        ui.key('ret')
        text('Preview ready. Press F2 to save.')
        ui.key('f2')
        text('/SHOT0001.BMP')
        settings()
        type_string('/shots/bad**.bmp')
        ui.key('ret')
        text('Check the absolute path',24,224,'ade8f4')
        ui.key('esc')
        settings()
        text('/SHOT*.BMP',194,66,'e9edf2','365672')
        type_string('/shots/my shot *.bmp')
        for number in ('7','3','100'):
            ui.key('tab')
            type_string(number)
        ui.key('ret')
        text('Ready')
        ui.key('f4')
        text('Autosave: on',238,285,'e9edf2','365672')
        ui.key('ret')
        hidden = saved(8)
        text('9',500,18,'e9edf2')
        ui.key('f5')
        text('Stop autoshoot',436,285,'e9edf2','365672')
        shown = saved(9)
        saved(10)
        ui.click(cx+494,cy+291)
        ui.move(80,650)
        text('Start autoshoot',436,285,'e9edf2','365672')
        text('Ready')
        assert shown != hidden, 'automatic frames should include the visible capture window'
        settings()
        type_string('/single.bmp')
        ui.key('ret')
        text('Ready')
        ui.key('f5')
        text('Autoshoot needs a *')
        ui.key('ret')
        text('/single.bmp')
        settings()
        ui.key('ctrl-v')
        # Check both CJK bitmaps in the editable path and the two-cell caret.
        font = cjk.read_bytes()
        points, colors = [], []
        for n,char in enumerate('截图'):
            offset = (ord(char)-0x3000)*32
            for row in range(16):
                bits = int.from_bytes(font[offset+2*row:offset+2*row+2], 'big')
                for col in range(16):
                    points.append((cx+202+n*16+col,cy+66+row))
                    colors.append((233,237,242) if bits & (0x8000>>col) else (54,86,114))
        points.append((cx+234,cy+66))
        colors.append((173,232,244))
        ui.wait('CJK name and caret', lambda frame:
                SETUP['DESKTOP']['pixels'](frame, points) == tuple(colors))
        for k in ('ctrl-a','ctrl-c','backspace','ctrl-v','left','alt-2','z','f',
                  'backspace','alt-1','end'):
            ui.key(k)
        type_string('.bmp')
        ui.key('ret')
        text('Ready')
        ui.key('ret')
        text('/',24,36)
        settings()
        type_string('/edge*.bmp')
        for number in ('9','1','10'):
            ui.key('tab')
            type_string(number)
        ui.key('ret')
        text('Ready')
        ui.key('f5')
        text('Could not save the screenshot')
        text('Start autoshoot',436,285,'e9edf2','365672')
        ui.key('esc')
    volume = FAT(disk.read_bytes(), long_names=True)
    assert volume.read('/shots/my shot 007.bmp') == b'untouched'
    assert volume.read('/SHOT0001.BMP').startswith(b'BM')
    assert volume.read('/SINGLE.BMP').startswith(b'BM')
    assert volume.read('/截я图.bmp').startswith(b'BM')
    assert volume.read('/EDGE9.BMP').startswith(b'BM')
    assert not any(e.name.upper() == 'EDGE0.BMP' for e in volume.root())
    assert {e.name.lower() for e in volume.readdir('/shots')} == {
        f'my shot {i:03d}.bmp' for i in range(7,11)}
    print('PASS Screenshooter settings, long paths, collision handling, automatic BMPs and stop')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-shots.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
