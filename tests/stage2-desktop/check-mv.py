#!/usr/bin/env python3
"""MeView BMP conversion, info, error paths and wallpaper actions."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
setup = runpy.run_path(str(here/'check-setup.py'))
root = setup['ROOT']
pixels_at = setup['DESKTOP']['pixels']


def pixel(frame, x, y):
    return pixels_at(frame, [(x,y)])[0]


def launch(ui, command):
    ui.key('meta_l-r')
    # Match the same full prompt at each origin accepted by Desktop.open_run.
    ui.wait('Run', lambda f: any(
        setup['MATCH'](f, x, y, 'Open a program', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
        for x, y in ((214, 252), (342, 372), (342, 368))))
    for c in command:
        ui.key({' ': 'spc', '/': 'slash', '.': 'dot', chr(92): 'backslash'}.get(c, c))
    ui.key('ret')
    ui.move(850, 400)


font = (root/'kernel/desktop/assets/classic-font.raw').read_bytes()


def bmp(depth, rows, height=2, rle=False, width=3):
    # Three pixels wide to exercise padding, bit order and odd nibble counts.
    palette = b'' if depth == 24 else bytes.fromhex('0000ff00 00ff0000')
    start = 54 + len(palette)
    return struct.pack('<2sI4xIIiiHHII8xI4x', b'BM', start+len(rows), start,
                       40, width, height, 1, depth, int(rle), len(rows), len(palette)//4) + palette + rows


def check(work, bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, root/'user/desktop-manifest.json')
    cases = {
        'a': bmp(24, bytes.fromhex('0000ff 00ff00 0000ff 000000 00ff00 0000ff 00ff00 000000'), -2),
        'b': bmp(1, bytes.fromhex('a0 000000 40 000000')),
        'c': bmp(4, bytes.fromhex('10 10 0000 01 00 0000')),
        'd': bmp(8, bytes.fromhex('01 00 01 00 00 01 00 00')),
        'e': bmp(8, bytes.fromhex('00 03 01 00 01 00 0000 01 00 01 01 01 00 0001'), rle=True),
        'f': bmp(8, bytes.fromhex('00 02 01 00 01 01 0001'), rle=True),
        'g': bmp(8, bytes.fromhex('04 00 0001'), rle=True),
        'h': bmp(4, bytes.fromhex('f0 00 0000 00 00 0000')),
        'i': bmp(24, bytes(23)),
        'w': bmp(1, (bytes(128)+bytes([255])*128)*800, 800, width=2048),
        'j': bmp(8, bytes.fromhex('00 02 01'), rle=True),
    }
    for key, data in cases.items():
        path = work/(key+'.bmp')
        path.write_bytes(data)
        manifest['/'+path.name.upper()] = path
    manifest['/SYS/BGR.BMP'] = manifest['/A.BMP']
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        def text(label, x, y, ink=0xddeeff, bg=0x780078, *, offset=(0,0)):
            ox, oy = (80,104) if y in (11,32) else (95,94)
            ox += offset[0]
            oy += offset[1]
            points = [(ox+x+6*i+dx,oy+y+dy) for i in range(len(label)) for dy in range(9) for dx in range(6)]
            colors = tuple(tuple((ink if font[9*ord(ch)+dy]&(1<<dx) else bg).to_bytes(3,'big'))
                           for ch in label for dy in range(9) for dx in range(6))
            ui.wait(label,lambda frame: setup['DESKTOP']['pixels'](frame,points)==colors,timeout=8)

        red, green = (255,0,0), (0,255,0)

        def picture(key):
            points = [(85+x,135+y) for y in range(2) for x in range(3)]
            pixels = (red,red,red,red,green,red) if key=='f' else (red,green,red,green,red,green)
            ui.wait(key+'.bmp',lambda frame: setup['DESKTOP']['pixels'](frame,points)==pixels,timeout=8)

        launch(ui,'mv /a.bmp')
        picture('a')
        ui.click(205,119)
        text('File info',15,36)
        for i,n in enumerate((len(cases['a']),3,2,24)):
            text(str(n),116,51+14*i)
        # A moved auxiliary window must be reused when INFO is pressed again.
        ui.drag((140,112),(540,312))
        text('File info',15,36,offset=(400,200))
        ui.click(135,92)
        ui.move(850,400)
        text('File info',15,36,offset=(400,200))
        ui.key('3')
        text('File info',15,36,offset=(400,200))
        ui.click(818,312)
        text('FILE',21,11)
        picture('a')
        for key in 'bcdefghij':
            ui.key('1')
            text('File',15,37)
            for char in ('slash',key,'dot','b','m','p','ret'):
                ui.key(char)
            ui.wait('filename accepted', lambda f: pixel(f,104,140)==(255,255,255),timeout=8)
            ui.key('2')
            if key<'g':
                picture(key)
                ui.key('3')
                text(str(len(cases[key])),116,51)
                text(str(cases[key][28]),116,93)
                ui.key('esc')
                text('FILE',21,11)
                picture(key)
            else:
                text('Invalid or unsupported BMP.',5,32,0xac0000,0xffffff)
                ui.key('3')
                text('File info',15,36)
                text(str(len(cases['f'])),116,51)
                ui.key('esc')
                text('FILE',21,11)
                picture('f')
        ui.key('4')
        text('SET AS BACKGROUND:',46,38)
        ui.key('down')
        text('x',72,68,0,0xe0e0e0)
        ui.key('ret')
        ui.wait('stretch',lambda frame: pixel(frame,500,500)==green,timeout=8)
        ui.key('esc')
        launch(ui,'mv')
        text('FILE',21,11)
        ui.key('2')
        picture('a')
        ui.move(850,550)
        ui.key('4')
        text('TILED',86,53)
        ui.click(195,186)
        ui.wait('tile',lambda f: pixel(f,501,500)==red and pixel(f,502,500)==green,timeout=8)
        ui.key('esc')
        launch(ui, r'mv \s  /f.bmp')
        ui.wait('CLI stretch',lambda f: pixel(f,500,500)==green,timeout=8)
        launch(ui, 'mv boot')
        ui.wait('BOOT tile',lambda f: pixel(f,501,500)==red and pixel(f,502,500)==green,timeout=8)
        launch(ui, r'mv \s  /w.bmp')
        ui.wait('large stretch',lambda f: pixel(f,501,500)==red and pixel(f,702,500)==green,timeout=8)
        launch(ui, r'mv \t  /w.bmp')
        ui.wait('large tile',lambda f: pixel(f,501,500)==red and pixel(f,702,500)==red,timeout=8)
    print('MeView BMP 1/4/8/24, RLE8, file input, info and wallpaper checks passed')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-mv-',dir='/tmp') as directory:
        check(Path(directory),args.bin_dir.resolve())
