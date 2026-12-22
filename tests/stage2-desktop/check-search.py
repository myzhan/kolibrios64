#!/usr/bin/env python3
"""Search nested FAT32 paths and open the result in Files."""

import argparse
from pathlib import Path
import runpy
import tempfile
import time

REPO = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
monitor = runtime['monitor']
crop = runtime['crop']
glyph_line = runtime['glyph_line']

BACK = bytes.fromhex('182532')
TITLE = bytes.fromhex('ade8f4')
TEXT = bytes.fromhex('e9edf2')
SELECTED = bytes.fromhex('365672')
MUTED = bytes.fromhex('acbccd')


def prepare(disk):
    builder = runpy.run_path(str(REPO / 'tools/build-fat32-image.py'))
    manifest = builder['load_manifest'](REPO / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        local = Path(tmp)
        for path, data in (('/DOCS/NEEDLE2.BIN', b'second'),
                           ('/DOCS/DEEP/NEEDLE.TXT', b'deep content'),
                           ('/DOCS/DEEP/OTHER.TXT', b'other'),
                           ('/DOCS/Long Folder/File With Spaces.txt', b'long file')):
            file = local / path.split('/')[-1]
            file.write_bytes(data)
            manifest[path] = str(file)
        image, _ = builder['build_image'](manifest=manifest)
    disk.write_bytes(image)


def check(art):
    def wait(label, probe):
        until = time.monotonic() + 15
        while time.monotonic() < until:
            if probe():
                return
            time.sleep(0.10)
        raise ValueError(f'missing expected output in {label}')

    serial = art / 'serial.log'
    wait('boot', lambda: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
    wait('scanout', lambda: runtime['parse_ppm'](
        runtime['capture'](art, name='search-scanout.ppm'))[:2] == (2048, 1536))

    mouse_x, mouse_y = 517, 387

    def click(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(0.05)
        for button in (1, 0):
            monitor(art, f'mouse_button {button}')
            time.sleep(0.16)

    def keys(*names):
        for name in names:
            if 'invalid parameter' in monitor(art, f'sendkey {name} 30').lower():
                raise ValueError(f'QEMU rejected {name}')
            time.sleep(0.13)

    def has_text(image, x, y, value, ink=TITLE, bg=BACK):
        return crop(image, x, y, len(value) * 8, 16) == glyph_line(value, ink, bg)

    def frame(name, probe):
        wait(name, lambda: probe(runtime['logical_capture'](art, f'search-{name}.ppm')))

    click(32, 754)
    click(110, 674)
    frame('open', lambda image: has_text(image, 216, 238, 'Search'))
    keys(*'needle', 'ret')
    frame('two', lambda image: has_text(image, 216, 518, '2')
          and has_text(image, 222, 327, '/DOCS/NEEDLE2.BIN', TEXT, SELECTED)
          and has_text(image, 222, 345, '/DOCS/DEEP/NEEDLE.TXT', TEXT)
          and has_text(image, 361, 518, 'F9 opens the result in Files.', MUTED))
    keys('down', 'f9')
    frame('preview', lambda image: has_text(image, 332, 352, '/DOCS/DEEP/NEEDLE.TXT')
          and has_text(image, 732, 380, 'deep content', TEXT))
    keys('backspace')
    frame('parent', lambda image: has_text(image, 332, 352, '/DOCS/DEEP'))
    keys('esc')
    frame('back', lambda image: has_text(image, 216, 238, 'Search'))
    keys('delete', *'spaces', 'ret')
    frame('long-path', lambda image: has_text(image, 216, 518, '1')
          and has_text(image, 222, 327, '/DOCS/Long Folder/File With Spaces.txt', TEXT, SELECTED)
          and has_text(image, 361, 518, 'F9 opens the result in Files.', MUTED))
    keys('tab', 'delete', 'slash', *'missing', 'ret')
    frame('invalid-path', lambda image: has_text(
        image, 361, 518, 'Cannot open the starting directory.', MUTED))
    keys('esc')
    print('PASS: recursive case-insensitive results, Files entry-point preview, parent directory and invalid root')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    try:
        if args.prepare:
            prepare(args.path.resolve())
        else:
            check(args.path.resolve())
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')
