#!/usr/bin/env python3
"""Verify EditBox's four fields, selection, overwrite and scrolling in QEMU."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
FONT = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()
TITLE = 'EDITBOX optimization and retype <Lrz> date 23.07.2008'


def pixel(rgb, x, y):
    pos = (1024 * (54 + y) + 50 + x) * 3
    return rgb[pos:pos+3]


def field(row, text, caret=None, selected=()):
    top = 10 + 20 * row
    black, white, green = bytes(3), b'\xff' * 3, bytes.fromhex('6a9480')

    def match(rgb):
        if pixel(rgb, 6, top + 1) != (green if 0 in selected else white):
            return False
        if caret is not None and pixel(rgb, 6 + caret * 6, top + 2) != black:
            return False
        for col, char in enumerate(text):
            for y in range(9):
                bits = FONT[ord(char) * 9 + y]
                for x in range(5):
                    color = black if bits & (1 << x) else green if col in selected else white
                    if pixel(rgb, 7 + 6 * col + x, top + 4 + y) != color:
                        return False
        return True

    return match


def check(work, bin_dir):
    run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
    desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk.write_bytes(builder['build_image'](manifest={p: manifest[p] for p in
                     ('/PROGRAMS/RUN.BIN', '/PROGRAMS/EDITBOX.BIN')})[0])

    with HW['machine'](work, bin_dir, disk, serial=f'file:{serial}'):
        ui = desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        run(ui, 'editbox')
        ui.wait('original title and scroll offset', field(1, TITLE[-41:], 41))
        ui.key('home')
        ui.wait('scroll home', field(1, TITLE[:41], 0))
        ui.key('shift-end')
        ui.wait('select entire field', field(1, TITLE[-41:], 41, range(41)))
        for c in 'abcd':
            ui.key(c)
        ui.wait('replace selection', field(1, 'abcd ', 4))
        for key in ('home', 'right', 'insert', 'z'):
            ui.key(key)
        ui.wait('overwrite', field(1, 'azcd ', 2))
        ui.drag((56+6, 91), (56+18, 91))
        ui.move(500, 190)
        ui.wait('drag selection', field(1, 'azcd ', 3, (1, 2)))
        ui.key('delete')
        ui.wait('delete selection', field(1, 'ad ', 1))
        for row, keys, result in ((0, 'a1x2', '12'), (2, '1234567890', '56789'), (3, '98', '9')):
            ui.click(57, 70 + row * 20)
            ui.move(500, 190)
            for c in keys:
                ui.key(c)
            ui.wait(f'field {row} numeric filter and limit', field(row, result, len(result)))
        ui.click(300, 160)
        ui.key('3')
        ui.wait('blur preserves contents', lambda rgb: pixel(rgb, 5, 30) == bytes.fromhex('aabbcc')
                and field(0, '12 ')(rgb) and field(1, 'ad ')(rgb) and field(3, '9 ')(rgb))
        ui.key('esc')
        ui.wait('closed', lambda rgb: not field(1, 'ad ')(rgb))
    print('PASS EditBox focus, numeric limits, selection, horizontal scroll and overwrite')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-editbox-test-', dir='/tmp') as directory:
        check(Path(directory), args.bin_dir.resolve())
