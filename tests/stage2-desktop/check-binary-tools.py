#!/usr/bin/env python3
"""Verify the Hex editor's actual FAT32 writes and Diff Tool visual alignment."""

import argparse
from fixture_manifest import fixture_manifest
from pathlib import Path
import runpy
import tempfile
import time

REPO = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
native = runpy.run_path(str(Path(__file__).with_name('check-native.py')))
monitor = runtime['monitor']
crop = runtime['crop']
glyph_line = runtime['glyph_line']

LEFT = b'alpha\r\nsame\nold\ntrailer\n'
RIGHT = b'alpha\nadded\nsame\nnew\ntrailer\n'
HIGH_BYTES = bytes((0x80, 0xc0, 0xe0))
HISTOGRAM_INPUT = b'\0' * 4096 + b'A' * 64 + b'\xfe' * 8 + b'\xff'
BACK = bytes.fromhex('182532')
TITLE = bytes.fromhex('ade8f4')
TEXT = bytes.fromhex('e9edf2')
SELECTED = bytes.fromhex('365672')
GAINED = bytes.fromhex('204c3e')
CHANGED = bytes.fromhex('2e344a')


def prepare(disk):
    builder = runpy.run_path(str(REPO / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, REPO / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as obj:
        root = Path(obj)
        for name, data in (('LEFT.TXT', LEFT), ('RIGHT.TXT', RIGHT),
                           ('CODES.BIN', HIGH_BYTES), ('HIST.BIN', HISTOGRAM_INPUT),
                           ('EMPTY.BIN', b'')):
            file = root / name
            file.write_bytes(data)
            manifest[f'/{name}'] = str(file)
        image, _ = builder['build_image'](manifest=manifest)
    disk.write_bytes(image)


def check(art, disk):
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
        runtime['capture'](art, name='binary-tools-scanout.ppm'))[:2] == (2048, 1536))

    mouse_x, mouse_y = 517, 387

    def click(x, y, delay=0.18):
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
            time.sleep(delay)

    def keys(*names):
        for name in names:
            if 'invalid parameter' in monitor(art, f'sendkey {name} 30').lower():
                raise ValueError(f'QEMU rejected {name}')
            time.sleep(0.12)

    def has_text(image, x, y, value, ink=TITLE, bg=BACK):
        return crop(image, x, y, len(value) * 8, 16) == glyph_line(value, ink, bg)

    def frame(name, probe):
        wait(name, lambda: probe(runtime['logical_capture'](art, f'binary-tools-{name}.ppm')))

    def path(stem, suffix='txt'):
        keys('slash', *stem, 'dot', *suffix, 'ret')

    click(922, 161, 0.10)
    click(922, 161, 0.10)
    frame('hex', lambda image: has_text(image, 210, 238, 'Hex editor'))
    keys('ctrl-o')
    path('codes', 'bin')

    def codepage(name, font):
        def pixels(image):
            expected = b''.join(TEXT if font[(byte - 128) * 16 + row] & (128 >> col) else BACK
                                for row in range(16) for byte in HIGH_BYTES for col in range(8))
            return (has_text(image, 590, 238, name, bytes.fromhex('acbccd'))
                    and crop(image, 689, 303, len(HIGH_BYTES) * 8, 16) == expected)
        frame(name, pixels)

    cp866 = (REPO / 'user/charsets/fonts/cp866-8x16.raw').read_bytes()[2048:]
    cp1251 = (REPO / 'user/heed/fonts/cp1251-8x16.raw').read_bytes()
    koi8 = (REPO / 'user/heed/fonts/koi8-r-8x16.raw').read_bytes()
    codepage('CP866', cp866)
    keys('grave_accent')
    codepage('CP1251', cp1251)
    keys('shift-grave_accent')
    codepage('KOI8-R', koi8)
    keys('shift-grave_accent')
    codepage('CP1251', cp1251)
    print('PASS: Hex editor code-page keys render the original glyphs and restore the previous page')
    keys('ctrl-o')
    path('left')
    frame('hex-opened', lambda image: has_text(image, 210, 503, 'Opened.')
          and has_text(image, 689, 303, 'alpha', TEXT))
    keys('4', '1', 'tab', 'shift-l')
    frame('hex-edited', lambda image: has_text(image, 689, 303, 'AL', TEXT))
    keys('f6', '6', 'f', 'spc', '6', 'c', 'spc', '6', '4', 'ret')
    frame('found', lambda image: has_text(image, 785, 303, 'o', TEXT, SELECTED))
    keys('f5', '0', 'ret', 'ctrl-b', 'right', 'right', 'ctrl-c', 'ctrl-b', 'ctrl-end', 'ctrl-v')
    keys('f4')
    path('edit', 'bin')
    frame('saved', lambda image: has_text(image, 210, 503, 'Saved.'))
    keys('esc')
    frame('hex-closed', lambda image: not has_text(image, 210, 238, 'Hex editor'))
    volume = native['Fat32'](disk.read_bytes())
    if volume.read('/EDIT.BIN') != b'AL' + LEFT[2:] + b'AL' or volume.read('/LEFT.TXT') != LEFT:
        raise ValueError('Hex editor persisted incorrect bytes')
    print('PASS: Hex editor opens binary data, edits both columns, searches, copies, pastes and saves')

    click(32, 754)
    click(100, 466)
    click(300, 622)
    frame('diff', lambda image: has_text(image, 212, 238, 'Diff Tool'))
    keys('f3')
    path('left')
    keys('f4')
    path('right')
    frame('aligned', lambda image: has_text(image, 250, 320, 'alpha', TEXT)
          and has_text(image, 558, 336, 'added', TEXT, GAINED)
          and has_text(image, 250, 352, 'same', TEXT)
          and has_text(image, 250, 368, 'old', TEXT, CHANGED)
          and has_text(image, 558, 368, 'new', TEXT, CHANGED))
    keys('f7')
    frame('first-change', lambda image: crop(image, 198, 338, 1, 1) == TITLE)
    keys('f7')
    frame('next-change', lambda image: crop(image, 198, 370, 1, 1) == TITLE)
    keys('f8')
    frame('previous-change', lambda image: crop(image, 198, 338, 1, 1) == TITLE)
    keys('esc')
    print('PASS: Diff Tool aligns CRLF/LF lines, highlights inserted and changed rows, and navigates differences')

    click(32, 754)
    click(100, 699)
    frame('run-entropy', lambda image: has_text(image, 214, 252, 'Open a program'))
    keys(*'entropyv', 'spc', 'slash', *'hist', 'dot', *'bin', 'ret')
    entropy_x, entropy_y = 320, 344
    axis_x, axis_y = entropy_x + 64, entropy_y + 280

    def histogram(image):
        if not has_text(image, entropy_x + 18, entropy_y + 12, 'EntropyView'):
            return False
        if not has_text(image, entropy_x + 112, entropy_y + 58, str(len(HISTOGRAM_INPUT)), TEXT):
            return False
        for byte, height in ((0, 84), (65, 42), (254, 21)):
            x, y = axis_x + 2 * byte, axis_y - height
            if crop(image, x, y, 1, height) != TITLE * height or crop(image, x, y - 1, 1, 1) != BACK:
                return False
        return (crop(image, axis_x + 510, axis_y - 1, 1, 1) == BACK
                and crop(image, axis_x + 510, axis_y, 1, 1) == bytes.fromhex('d05555'))

    frame('entropy-histogram', histogram)
    keys('f3')
    path('missing', 'bin')
    frame('entropy-error', lambda image: histogram(image)
          and has_text(image, entropy_x + 18, entropy_y + 302,
                       'Could not read the file.', bytes.fromhex('acbccd')))
    keys('f3')
    path('empty', 'bin')
    frame('entropy-empty', lambda image: has_text(image, entropy_x + 112, entropy_y + 58, '0', TEXT)
          and crop(image, axis_x, axis_y - 84, 1, 84) == BACK * 84)
    keys('esc')
    print('PASS: EntropyView opens through Run, streams multiple reads and plots exact logarithmic bars')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('disk', type=Path)
    parser.add_argument('--prepare', action='store_true')
    parser.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    try:
        if args.prepare:
            prepare(args.disk.resolve())
        elif args.art_dir:
            check(args.art_dir.resolve(), args.disk.resolve())
        else:
            parser.error('--art-dir is required when checking a guest')
    except (OSError, ValueError, native['Fat32Error']) as error:
        parser.exit(1, f'FAIL: {error}\n')
