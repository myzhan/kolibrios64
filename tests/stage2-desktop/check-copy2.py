#!/usr/bin/env python3
"""Test Systree File Copier on a private FAT32 desktop image."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

ui = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
root = ui['ROOT']
model = runpy.run_path(str(root / 'tests/stage2-fs/fat32_model.py'))
font = (root / 'kernel/desktop/assets/classic-font.raw').read_bytes()
source = bytes(range(256)) * 357 + b'partial final cluster'
fixtures = {'/FIRST.BIN': source, '/OLD.BIN': b'keep until confirmed', '/ZERO.BIN': b''}


def prepare(disk):
    builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        for name, data in fixtures.items():
            path = Path(tmp) / name[1:]
            path.write_bytes(data)
            manifest[name] = path
        disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=fixtures)[0])


def check(art, disk):
    guest = ui['Desktop'](art)

    def type_text(value):
        for char in value:
            guest.key({'/': 'slash', '.': 'dot'}.get(char, char))

    def status(text, ink=0xbb0000):
        points = [(180+n*6+x, 257+y) for n in range(len(text)) for y in range(9) for x in range(6)]
        expected = tuple(tuple((ink if font[ord(c)*9+y] & (1<<x) else 0xdddddd).to_bytes(3, 'big'))
                         for c in text for y in range(9) for x in range(6))
        guest.wait(text, lambda frame: ui['pixels'](frame, points) == expected, timeout=8)

    def contents(path, expected):
        until = time.monotonic() + 5
        while time.monotonic() < until:
            try:
                if model['Fat32'](disk.read_bytes()).read(path) == expected:
                    return
            except model['Fat32Error']:
                pass
            time.sleep(.1)
        raise ValueError(f'Unexpected contents of {path}')

    guest.click(32, 754)
    guest.click(100, 699)
    type_text('copy2')
    guest.key('ret')
    status('Tab: switch', 0)
    type_text('/first.bin')
    guest.key('tab')
    type_text('/new.bin')
    guest.key('ret')
    status('Success!', 0x006633)
    contents('/NEW.BIN', source)
    guest.key('ctrl-a')
    type_text('/old.bin')
    guest.click(270, 242)
    guest.move(602, 320)  # keep the pointer clear of the status line
    status('Destination exists.')
    contents('/OLD.BIN', fixtures['/OLD.BIN'])
    guest.key('n')
    status('Cancelled.')
    contents('/OLD.BIN', fixtures['/OLD.BIN'])
    guest.key('f5')
    status('Destination exists.')
    guest.click(456, 242)
    status('Success!', 0x006633)
    contents('/OLD.BIN', source)
    guest.click(302, 202)
    guest.key('ctrl-a')
    type_text('/missing.bin')
    guest.key('f5')
    status('Source file or destination directory not found.')
    contents('/OLD.BIN', source)
    guest.key('ctrl-a')
    type_text('/zero.bin')
    guest.key('f5')
    status('Destination exists.')
    guest.key('y')
    status('Success!', 0x006633)
    contents('/OLD.BIN', b'')
    guest.key('tab')
    guest.key('ctrl-a')
    type_text('/zero.bin')
    guest.key('ret')
    status('Destination exists.')
    guest.key('y')
    status('Invalid file path or source and destination are the same.')
    contents('/ZERO.BIN', b'')
    contents('/FIRST.BIN', source)
    guest.key('esc')
    print('PASS Copy2: multi-cluster copy, collision cancel/replace, missing source and empty file')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.path)
    elif args.disk is None:
        parser.error('checking a running guest requires its disk')
    else:
        check(args.path, args.disk)
