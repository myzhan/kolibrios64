#!/usr/bin/env python3
"""Check original FLI Player controls and indexed animation on the desktop."""

import argparse
from pathlib import Path
import runpy
import struct
import tempfile
import time

from fixture_manifest import fixture_manifest


DESKTOP = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = DESKTOP['ROOT']
PIXELS = DESKTOP['pixels']


def chunk(kind, data=b''):
    if len(data) & 1:
        data += b'\0'
    return struct.pack('<IH', 6+len(data), kind) + data


def frame(*chunks, delay=0):
    data = b''.join(chunks)
    return struct.pack('<IHHH6x', 16+len(data), 0xf1fa, len(chunks), delay) + data


def film(kind, width, height, speed, frames, prefix=b''):
    body = prefix + b''.join(frames)
    header = struct.pack('<I6HI', 128+len(body), kind, len(frames),
                         width, height, 8, 3, speed)
    return header.ljust(128, b'\0') + body


def prepare(disk):
    colors64 = chunk(11, b'\1\0\1\2\x3f\0\0\0\x3f\0')
    brun = chunk(15, bytes((3, 100, 1, 100, 1, 120, 1))*200)
    lc_line = bytes((3, 0, 156, 2, 0, 156, 2, 0, 136, 2))
    lc = chunk(12, struct.pack('<HH', 0, 200) + lc_line*200)
    fli = film(0xaf11, 320, 200, 105, [frame(colors64, brun), frame(lc), frame(chunk(13))])

    colors256 = chunk(4, b'\1\0\1\3\xff\0\0\0\xff\0\0\0\xff')
    copy = chunk(16, b'\1'*15)
    # Skip row zero, set the odd last pixel, and repeat one green/blue pair.
    ss2 = chunk(7, struct.pack('<4H', 1, 0xffff, 0x8002, 1) + b'\0\xfe\2\3')
    flc = film(0xaf12, 5, 3, 1300, [frame(colors256, copy), frame(ss2, delay=2000)],
               prefix=chunk(0xf100, bytes(10)))
    malformed = film(0xaf12, 5, 3, 20, [frame(chunk(15, b'\1\x7f\1'))])
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as directory:
        for name, data in (('SAMPLE.FLI', fli), ('WORDS.FLC', flc), ('BAD.FLC', malformed)):
            fixture = Path(directory) / name
            fixture.write_bytes(data)
            manifest['/' + name] = fixture
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art, disk):
    ui = DESKTOP['Desktop'](art)

    def run(command):
        ui.click(32, 754)
        ui.click(100, 699)
        special = {' ': 'spc', '/': 'slash', '.': 'dot'}
        for char in command:
            ui.key(special.get(char, char))
        ui.key('ret')
        ui.move(700, 650)

    center = [(180, 350)]
    red = ((252, 0, 0),)
    green = ((0, 252, 0),)
    black = ((0, 0, 0),)
    original = ui.wait('desktop', lambda image: PIXELS(image, center))

    run('fliplayer /sample.fli')
    ui.wait('BRUN and 6-bit palette', lambda image: PIXELS(image, center) == red)
    ui.click(78, 250)
    time.sleep(1.7)

    def paused(image):
        assert PIXELS(image, center) == red, 'paused frame advanced'
        return True

    ui.wait('pause retains the old frame', paused)
    ui.click(78, 250)
    ui.wait('LC delta frame', lambda image: PIXELS(image, center) == green)
    ui.wait('BLACK frame', lambda image: PIXELS(image, center) == black)
    ui.wait('loop to first frame', lambda image: PIXELS(image, center) == red)
    ui.click(108, 250)
    ui.wait('stop button', lambda image: PIXELS(image, center) == black)
    ui.key('esc')
    ui.wait('Escape closes player', lambda image: PIXELS(image, center) == original)

    ui.click(34, 28)
    ui.click(34, 28)
    glyph_line = DESKTOP['runtime']['glyph_line']
    root_label = glyph_line('/', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
    start = 3*(232*1024+204)
    ui.wait('Files root', lambda image: all(
        image[start+r*3072:start+r*3072+24] == root_label[r*24:(r+1)*24]
        for r in range(16)))
    fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']
    index = next(i for i, item in enumerate(fat32(disk.read_bytes()).root()) if item.name == 'WORDS.FLC')
    for _ in range(index//11):
        ui.key('right')
    for _ in range(index%11):
        ui.key('down')
    ui.key('ret')
    ui.move(700, 650)
    row = [(60, 365), (130, 365), (320, 365), (60, 300)]
    ui.wait('FLC prefix and COPY', lambda image: PIXELS(image, row) == ((255,0,0),)*4)
    ui.wait('SS2 word run, line skip and last pixel', lambda image: PIXELS(image, row) ==
            ((0,255,0), (0,0,255), (0,255,0), (255,0,0)))
    ui.key('esc')
    ui.wait('closed FLC', lambda image: PIXELS(image, center) == original)
    ui.key('esc')

    run('fliplayer /bad.flc')
    expected = DESKTOP['runtime']['glyph_line']('Damaged animation frame.', b'\xff'*3, bytes(3))
    stride = len('Damaged animation frame.')*24

    def error_text(image):
        for y in range(277, 290):
            for x in range(34, 41):
                start = 3*(y*1024+x)
                if image[start:start+stride] == expected[:stride] and all(
                    image[start+r*3072:start+r*3072+stride] == expected[r*stride:(r+1)*stride]
                    for r in range(1, 16)
                ):
                    return True

    ui.wait('reject invalid frame', error_text)
    print('PASS: native FLI Player, FLI/FLC chunks, playback, pause, stop, loop and invalid frame')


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
