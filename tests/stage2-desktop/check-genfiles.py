#!/usr/bin/env python3
"""Check stock GenFiles behavior from the original path and inspect its FAT32 output."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

image_test = runpy.run_path(str(Path(__file__).with_name('check-virtdisk.py')))
root = image_test['ROOT']


def prepare(disk):
    builder = image_test['builder']
    manifest = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as temp:
        payload = Path(temp) / 'sentinel'
        payload.write_bytes(b'existing file')
        for name in ('/BATCH/10', '/BATCH/12', '/KEEP'):
            manifest[name] = payload
        disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=('/BATCH/10',))[0])


def base36(number):
    digits = '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ'
    if number < 36:
        return digits[number]
    return base36(number // 36) + digits[number % 36]


def check(art, disk):
    ui = image_test['ImageDesktop'](art)
    ui.key('meta_l-r')
    title = 'Open a program'
    glyphs = image_test['desktop']['runtime']['glyph_line'](title, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
    width = len(title) * 24

    def run_dialog(frame):
        for x, y in ((214, 252), (342, 372)):
            offset = (y * 1024 + x) * 3
            if all(frame[offset + row * 3072:offset + row * 3072 + width] ==
                   glyphs[row * width:(row + 1) * width] for row in range(16)):
                return x, y
        return None

    x, y = ui.wait('Run dialog', run_dialog)
    path = '/sys/develop/genfiles'
    ui.type_line(path)
    ui.text('original application path', x + 2, y + 73, path, 'e9edf2', '263b4c')
    ui.key('ret')
    ui.text('GenFiles path field', 58, 87, 'Path:', '000000', 'ffffff')
    ui.type_line('/batch')
    ui.key('tab')
    ui.type_line('37')
    ui.click(360, 95)
    ui.text('completed batch', 58, 128, 'Done', '000000', 'ffffff')

    Fat32 = image_test['Fat32']
    written = disk.read_bytes()
    volume = Fat32(written)
    expected = {base36(number) for number in range(1, 38)}
    assert {entry.name for entry in volume.readdir('/BATCH')} == expected | {'12'}
    assert all(volume.read('/BATCH/' + name) == b'' for name in expected)
    assert volume.read('/BATCH/12') == volume.read('/KEEP') == b'existing file'

    ui.key('ctrl-a')
    ui.type_line('38')
    ui.key('ret')
    ui.text('stop at the read-only file', 58, 128, 'Could not write the next file', '000000', 'ffffff')
    assert disk.read_bytes() == written

    ui.key('ctrl-a')
    ui.type_line('4294967296')
    ui.key('ret')
    ui.text('reject overflowing count', 58, 128, 'Invalid count', '000000', 'ffffff')
    ui.key('ctrl-a')
    ui.type_line('1')
    ui.key('tab')
    ui.type_line('/missing')
    ui.key('ret')
    ui.text('reject missing target folder', 58, 128, 'Invalid folder', '000000', 'ffffff')
    assert disk.read_bytes() == written
    print('PASS: GenFiles produced base-36 names, respected read-only files, and rejected invalid input')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.path.resolve())
    else:
        check(args.path.resolve(), args.disk.resolve())
