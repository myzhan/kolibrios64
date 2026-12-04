#!/usr/bin/env python3
"""Drive the native Table processor and check the saved files on FAT32."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
desktop = runpy.run_path(str(HERE / 'demo-session.py'))
ROOT = desktop['ROOT']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']
FONT = (ROOT / 'user/charsets/fonts/cp866-8x16.raw').read_bytes()
WIDTHS = ','.join(['82'] * 98 + ['113']).encode()
HEIGHTS = ','.join(['21'] * 98 + ['27']).encode()
HEADER = b'KolibriTable File\n' + WIDTHS + b'\n' + HEIGHTS + b'\n'
SOURCE = HEADER + b'1 1:2\n2 1:=A1*3\n3 1:note\n4 1:=SUM(A1:B1)\n5 1:=F1\n6 1:=E1\n'


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as temporary:
        directory = Path(temporary)
        for name, data in {'STOCK.TBL': SOURCE, 'BAD.TBL': HEADER + b'100 10:Bad\n',
                           'QUOTED.CSV': b'"a;b";"a""b";"=2+3"\r\n'}.items():
            file = directory / name
            file.write_bytes(data)
            manifest['/' + name] = file
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art, disk):
    ui = desktop['Desktop'](art)

    def text(x, y, content, color='ffffff', height=16):
        background = bytes.fromhex(color)
        expected = b''.join(b'\0\0\0' if FONT[ord(ch) * 16 + row] & (1 << col) else background
                            for row in range(height) for ch in content for col in range(8))
        size = len(content) * 24
        start = (1024 * y + x) * 3
        ui.wait(content, lambda rgb: all(rgb[start+i*3072:start+i*3072+size] ==
                                        expected[i*size:(i+1)*size] for i in range(height)))

    def cell(col, row, content, selected=False):
        text(184+col*82, 143+row*21, content, 'e0e0ff' if selected else 'ffffff')

    def path(key, name):
        ui.key(key)
        ui.key('ctrl-a')
        for ch in '/' + name.lower():
            ui.key({'/': 'slash', '.': 'dot'}.get(ch, ch))
        ui.key('ret')

    def file(name):
        return Fat32(disk.read_bytes()).read('/' + name)

    def drag(start, finish):
        ui.move(*start)
        desktop['runtime']['monitor'](art, 'mouse_button 1')
        time.sleep(.15)
        ui.move(*finish)
        time.sleep(.15)
        desktop['runtime']['monitor'](art, 'mouse_button 0')

    ui.click(32,754)
    ui.click(96,518)
    ui.click(300,649)
    ui.move(940,480)
    text(155,575,'Filename:', 'e9e7e3')
    path('f3', 'STOCK.TBL')
    cell(0,0,'2',True)
    cell(1,0,'6')
    cell(3,0,'8')
    cell(4,0,'#')
    cell(5,0,'#')
    ui.key('4')
    ui.key('ret')
    cell(1,0,'12')
    cell(3,0,'16')
    for key in ('right','ctrl-c','down','ctrl-v','left','5','ret'):
        ui.key(key)
    cell(1,1,'15')
    ui.key('ctrl-f')
    cell(1,1,'=A2*3')
    ui.key('ctrl-f')

    path('f4', 'RESULT.TBL')
    text(155,595,'File saved.', 'e9e7e3', height=14)
    expected = SOURCE.replace(b'1 1:2\n',b'1 1:4\n') + b'1 2:5\n2 2:=A2*3\n'
    assert file('RESULT.TBL') == expected
    path('f3', 'BAD.TBL')
    text(155,595,'Could not load the table.', 'e9e7e3', height=14)
    cell(1,1,'15')
    path('f4', 'RESULT.CSV')
    text(155,595,'CSV exported.', 'e9e7e3', height=14)
    assert file('RESULT.CSV') == b'"4","12","note","16","#","#"\n"5","15",,,,\n'
    path('f3', 'QUOTED.CSV')
    cell(0,0,'a;b',True)
    cell(1,0,'a"b')
    cell(2,0,'5')
    ui.key('esc')

    ui.click(34,28)
    ui.click(34,28)
    names = [entry.name for entry in Fat32(disk.read_bytes()).root()]
    index = names.index('RESULT.TBL')
    for _ in range(index // 11):
        ui.key('right')
    for _ in range(index % 11):
        ui.key('down')
    ui.key('ret')
    cell(0,0,'4',True)
    cell(1,1,'15')
    ui.key('pgdn')
    ui.key('ctrl-home')
    ui.key('down')
    ui.key('down')
    keys = {'=': 'equal', '(': 'shift-9', ')': 'shift-0', '+': 'shift-equal'}
    for ch in '=sqrt(81)+cos(0)':
        ui.key(keys.get(ch, ch))
    ui.key('ret')
    cell(0,2,'10',True)
    ui.click(291,172)
    drag((342,179), (300,192))
    cell(1,2,'30',True)
    drag((261,130), (277,130))
    path('f4', 'DIM.TBL')
    text(155,595,'File saved.', 'e9e7e3', height=14)
    assert file('DIM.TBL') == (expected.replace(b'\n82,',b'\n98,',1) +
                              b'1 3:=sqrt(81)+cos(0)\n2 3:=A3*3\n')
    print('PASS: Table menu and Files association, formulas, relative paste and fill, column resize, invalid-file rollback and CSV round trip')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.path)
    else:
        check(args.path, args.disk)
