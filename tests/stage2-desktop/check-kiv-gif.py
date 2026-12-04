#!/usr/bin/env python3
"""Exercise GIF LZW, interlace, palette and frame composition on a FAT32 desktop."""

import argparse
from io import BytesIO
from pathlib import Path
import runpy
import struct
import tempfile
import time

from PIL import Image

shared = runpy.run_path(str(Path(__file__).with_name('check-kiv.py')))
ROOT = shared['ROOT']
runtime = shared['runtime']
monitor = shared['monitor']
builder = shared['builder']
BLACK, RED, BLUE, WHITE = (bytes.fromhex(v) for v in ('000000', 'ff0000', '0000ff', 'ffffff'))
GREEN = bytes.fromhex('00ff00')
PALETTE = BLACK + RED + BLUE + WHITE


def packed(codes):
    result = bytearray()
    bits = 0
    length = 0
    for code, width in codes:
        bits |= code << length
        length += width
        while length >= 8:
            result.append(bits & 255)
            bits >>= 8
            length -= 8
    if length:
        result.append(bits)
    # One-byte sub-blocks split several LZW codes across boundaries.
    return bytes(value for octet in result for value in (1, octet)) + b'\0'


def frame_data(x, y, width, height, pixels, disposal=1, transparent=False, local=b''):
    control = (b'\x21\xf9\x04' + bytes((disposal * 4 + transparent,))
               + struct.pack('<H', 85) + b'\x00\x00')
    descriptor = b',' + struct.pack('<4HB', x, y, width, height, 0x81 if local else 0)
    codes = [(code, 3) for pixel in pixels for code in (4, pixel)] + [(5, 3)]
    return control + descriptor + local + b'\x02' + packed(codes)


def screened(width, height, version=b'89a'):
    return b'GIF' + version + struct.pack('<HHBBB', width, height, 0x81, 0, 0) + PALETTE


def make_fixture(disk):
    gif = (screened(2, 2) + b'\x21\xff\x0bNETSCAPE2.0\x03\x01\x01\x00\x00'
           + frame_data(0, 0, 2, 2, [1, 1, 1, 1])
           + frame_data(1, 0, 1, 1, [2], disposal=3)
           + frame_data(1, 1, 1, 1, [2], disposal=2, local=BLACK + RED + GREEN + WHITE)
           + frame_data(0, 1, 2, 1, [3, 0], transparent=True)
           + b';')
    lzw = (screened(4, 1, b'87a') + b',' + struct.pack('<4HB', 0, 0, 4, 1, 0)
           + b'\x02' + packed([(4, 3), (1, 3), (6, 3), (2, 3), (5, 4)]) + b';')
    infinite = (screened(2, 2) + b'\x21\xff\x0bNETSCAPE2.0\x03\x01\x00\x00\x00'
                + frame_data(0, 0, 2, 2, [1] * 4) + frame_data(0, 0, 2, 2, [2] * 4) + b';')
    # Fill the 12-bit dictionary with literal codes, then continue without a clear.
    code_width, next_code = 9, 258
    codes = [(256, code_width)]
    for y in range(48):
        for x in range(96):
            codes.append((2 * (y >= 24) + (x >= 48), code_width))
            if len(codes) > 2 and next_code < 4096:
                next_code += 1
                if next_code == 1 << code_width and code_width < 12:
                    code_width += 1
    wide_table = (b'GIF89a' + struct.pack('<HHBBB', 96, 48, 0x87, 0, 0)
                  + PALETTE + bytes(256 * 3 - len(PALETTE)))
    saturated = (wide_table + b',' + struct.pack('<4HB', 0, 0, 96, 48, 0)
                 + b'\x08' + packed(codes + [(257, code_width)]) + b';')
    indexed = Image.new('P', (640, 480))
    indexed.putpalette(PALETTE + bytes(256 * 3 - len(PALETTE)))
    indexed.putdata([1 + (y >= 240) + (x >= 320 and y >= 240)
                     if x < 320 or y >= 240 else 3
                     for y in range(480) for x in range(640)])
    # Expected quadrants on the 640x480 interlaced image: red, white, blue, white.
    buffer = BytesIO()
    indexed.save(buffer, format='GIF', interlace=True, optimize=False)
    interlaced = buffer.getvalue()
    start = 13 + 3 * 2 ** ((interlaced[10] & 7) + 1)
    if interlaced[start] != 0x2c or not interlaced[start + 9] & 0x40:
        raise ValueError('Pillow failed to create an interlaced GIF fixture')
    broken = (screened(2, 2) + b',' + struct.pack('<4HB', 0, 0, 2, 2, 0)
              + b'\x02' + packed([(4, 3), (1, 3), (5, 3)]) + b';')
    records = {'/MOVIE.GIF': gif, '/LZW.GIF': lzw, '/LARGE.GIF': interlaced,
               '/LOOP.GIF': infinite, '/FULLDICT.GIF': saturated,
               '/BROKEN.GIF': broken, '/PICS/A.GIF': lzw,
               '/PICS/B.PPM': b'P6\n2 2\n255\n' + GREEN * 4}
    manifest = builder['load_manifest'](ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as folder:
        for index, (name, data) in enumerate(records.items()):
            source = Path(folder) / str(index)
            source.write_bytes(data)
            manifest[name] = source
        image, _ = builder['build_image'](manifest=manifest)
    disk.write_bytes(image)


def check(art):
    mx, my = 517, 387

    def click(x, y):
        nonlocal mx, my
        while (mx, my) != (x, y):
            dx, dy = (max(-127, min(127, step)) for step in (x - mx, y - my))
            monitor(art, f'mouse_move {dx} {dy}')
            time.sleep(0.04)
            mx += dx
            my += dy
        monitor(art, 'mouse_button 1')
        time.sleep(0.12)
        monitor(art, 'mouse_button 0')
        time.sleep(0.12)

    def key(*keys):
        for name in keys:
            monitor(art, f'sendkey {name} 30')
            time.sleep(0.08)

    def open_path(path, initial=False):
        if not initial:
            key('f3')
        names = {'/': 'slash', '.': 'dot'}
        key(*(names.get(c, c) for c in path), 'ret')

    def wait(label, probe, seconds=15):
        deadline = time.monotonic() + seconds
        while time.monotonic() < deadline:
            if probe():
                return
            time.sleep(0.11)
        raise ValueError(f'missing expected output in {label}')

    def pixel(rgb, x, y):
        pos = (y * 1024 + x) * 3
        return rgb[pos:pos + 3]

    def frame(label, probe, seconds=15):
        def matches():
            try:
                data = runtime['logical_capture'](art, f'gif-{label}.ppm')
            except ValueError:
                return False
            return probe(runtime['parse_ppm'](data)[2])
        wait(label, matches, seconds)

    def quadrants(label, colors, seconds=15):
        points = ((425, 303), (575, 303), (425, 452), (575, 452))
        frame(label, lambda rgb: [pixel(rgb, x, y) for x, y in points] == colors, seconds)

    serial = art / 'serial.log'
    wait('boot', lambda: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
    click(32, 754)
    click(100, 410)
    click(300, 570)
    open_path('/movie.gif', initial=True)
    quadrants('animation-start', [RED] * 4)
    quadrants('dispose-restore', [RED, BLUE, RED, RED])
    quadrants('local-palette', [RED, RED, RED, GREEN])
    ended = [RED, RED, WHITE, BLACK]
    quadrants('transparent-dispose', ended)
    quadrants('repeat', [RED] * 4)
    quadrants('second-cycle-end', ended)
    time.sleep(1.1)
    quadrants('finite-loop-stop', ended, seconds=2)
    print('PASS: animated GIF timing, finite repeat, local palette, transparency and disposal 2/3')

    open_path('/broken.gif')
    expected = runtime['glyph_line']('Could not open', bytes.fromhex('acbccd'), bytes.fromhex('182532'))
    frame('rejected', lambda rgb: b''.join(pixel(rgb, x, y) for y in range(525, 541)
                                         for x in range(208, 320)) == expected)
    quadrants('previous-unchanged', ended)
    open_path('/pics/a.gif')
    frame('kwkwk', lambda rgb: [pixel(rgb, x, 383) for x in (233, 380, 535, 712)]
          == [RED, RED, RED, BLUE])
    key('right')
    quadrants('mixed-directory', [GREEN] * 4)
    open_path('/fulldict.gif')
    quadrants('deferred-clear', [BLACK, RED, BLUE, WHITE])
    open_path('/large.gif')
    quadrants('interlaced-large', [RED, WHITE, BLUE, WHITE])
    key('esc')
    click(32, 754)
    click(100, 410)
    click(300, 570)
    open_path('/large.gif', initial=True)
    quadrants('workspace-relaunch', [RED, WHITE, BLUE, WHITE])
    print('PASS: GIF87a, LZW width changes, interlace, mixed browsing, malformed input and workspace relaunch')

    open_path('/loop.gif')
    quadrants('infinite-start', [RED] * 4)
    key('f11')
    frame('fullscreen-blue', lambda rgb: pixel(rgb, 800, 650) == BLUE)
    frame('fullscreen-red', lambda rgb: pixel(rgb, 800, 650) == RED)
    frame('fullscreen-blue-again', lambda rgb: pixel(rgb, 800, 650) == BLUE)
    key('esc')
    print('PASS: deferred LZW clear and continuous full-screen GIF playback')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        make_fixture(args.path)
    else:
        check(args.path.resolve())
