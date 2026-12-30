#!/usr/bin/env python3
"""Exercise the installed EntropyView and Charsets Viewer with Run and ClipView."""

import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
runner = runpy.run_path(str(HERE / 'check-runod.py'))
ROOT = runner['ROOT']
desktop = runner['DESKTOP']
text = runner['text']
pixels = desktop['pixels']
FONT = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()
TITLE = 'ade8f4'
BACK = '182532'
ORIGINS = ((192, 224), (320, 344))
ENTROPY = '/SYS/DEVELOP/ENTROPYV'
CHARSETS = '/SYS/DEVELOP/CHARSETS'
PREFIX = '/' + 'source' * 21
LONG_NAME = PREFIX + ' copy.bin'


def launch(ui, command):
    ui.open_run()
    runner['type_line'](ui, command)
    ui.key('ret')


def origin(ui, title, x, y):
    def locate(frame):
        return next(((a, b) for a, b in ORIGINS if text(title, a+x, b+y, TITLE)(frame)), None)
    return ui.wait(title, locate)


def notice(frame, value, y, color=255):
    expected = tuple((color,)*3 if FONT[9*ord(char)+row] & (1 << bit) else (34,)*3
                     for char in value for row in range(9) for bit in range(5))
    return pixels(frame, ((850 + 6*i + bit, y + row) for i in range(len(value))
                          for row in range(9) for bit in range(5))) == expected


def check_entropy(ui):
    launch(ui, ENTROPY.lower())
    ui.wait('two-line usage notification', lambda f:
            notice(f, 'Use from shell like:', 27) and notice(f, 'entropyview somefile.txt', 39, 208))
    ui.click(990, 24)
    launch(ui, ENTROPY.lower() + ' /missing.bin')
    ui.wait('failed launch reports the file error', lambda f: notice(f, 'File not found', 27))
    ui.click(990, 24)

    # The 127-byte prefix is a different, existing file. Use a quoted FAT long name.
    launch(ui, f'{ENTROPY.lower()} "{LONG_NAME}"')
    x, y = origin(ui, 'EntropyView', 18, 12)

    def histogram(frame):
        if not (text('...' + LONG_NAME[-72:], x+18, y+34)(frame)
                and text('4169', x+112, y+58)(frame)):
            return False
        for byte, height in ((0, 84), (65, 42), (254, 21), (255, 0)):
            points = ((x+64+byte*2, y+280-h) for h in range(1, height+2))
            if pixels(frame, points) != (tuple(bytes.fromhex(TITLE)),)*height + (tuple(bytes.fromhex(BACK)),):
                return False
        return True

    ui.wait('long path and full logarithmic histogram', histogram)
    ui.key('f3')
    runner['type_line'](ui, '/missing.bin')
    ui.key('ret')
    ui.wait('failed reload keeps previous data', lambda f:
            histogram(f) and text('Could not read the file.', x+18, y+302, 'acbccd')(f))
    ui.key('esc')
    ui.wait('closed histogram', lambda f: not text('EntropyView', x+18, y+12, TITLE)(f))
    print('PASS /SYS/DEVELOP/ENTROPYV usage, errors, quoted long path, histogram and failed reload')


def check_charsets(ui):
    launch(ui, CHARSETS.lower())
    x, y = origin(ui, 'Charsets Viewer', 24, 15)

    def click(px, py):
        ui.click(x+px, y+py)

    def code(value):
        ui.wait(f'code {value:04X}', lambda f: text(f'{value:04X}', x+490, y+216)(f)
                and text(f'{value:05d}', x+554, y+216)(f))

    def tool(n):
        click(410+36*n, 70)

    click(580, 47)  # UTF-8
    tool(0)
    code(0xff41)
    tool(1)
    code(0x41)
    for _ in range(4):
        tool(2)
    code(0x441)
    tool(4)
    glyph = (ROOT / 'user/charsets/fonts/Unicode-8x16.raw').read_bytes()[0x441*16:0x442*16]
    expected = tuple(tuple(bytes.fromhex('e9edf2' if row & (1 << col) else '263b4c'))
                     for row in glyph for _ in range(5) for col in range(8) for _ in range(5))
    ui.wait('zoomed Unicode glyph', lambda f: pixels(f, ((x+478+i, y+87+j)
            for j in range(80) for i in range(40))) == expected)
    tool(3)
    click(564, 222)
    click(499, 222)
    tool(5)  # Read a real key and freeze the result.
    ui.key('b')
    code(0x62)
    tool(5)
    ui.wait('raw scan code', lambda f: text('0030', x+482, y+260)(f)
            and text('00048', x+554, y+260)(f))
    click(564, 266)
    click(499, 266)
    ui.key('esc')
    ui.wait('closed Charsets', lambda f: not text('Charsets Viewer', x+24, y+15, TITLE)(f))
    launch(ui, 'clipview')
    x, y = origin(ui, 'Clipboard Viewer', 24, 14)
    for index, value in enumerate(('01089', '0441', '00048', '0030')):
        row = y+54+20*index
        ui.wait('clipboard text ' + value, lambda f: text('CP866', x+152, row)(f)
                and text(str(len(value)), x+88, row)(f) and text(value, x+232, row)(f))
    print('PASS /SYS/DEVELOP/CHARSETS mouse paging, zoom, key capture and four real clipboard records')


def check(art, bin_dir, tools):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    for alias in ('CHARSETS', 'ENTROPYV', 'ENTROPYVIEW'):
        files.pop('/PROGRAMS/' + alias + '.BIN', None)
    if tools:
        files[ENTROPY] = tools / 'entropyview.bin'
        files[CHARSETS] = tools / 'charsets.bin'
    files[PREFIX] = art / 'prefix.bin'
    files[PREFIX].write_bytes(b'wrong file')
    files[LONG_NAME] = art / 'histogram.bin'
    files[LONG_NAME].write_bytes(bytes(4096) + b'A'*64 + b'\xfe'*8 + b'\xff')
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=files)[0])
    serial = art / 'serial.log'
    with runner['HW']['machine'](art, bin_dir, disk, serial=f'file:{serial}'):
        ui = desktop['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        check_entropy(ui)
        check_charsets(ui)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--tools', type=Path, help='isolated directory containing entropyview.bin and charsets.bin')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-entchr.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve(), args.tools)
