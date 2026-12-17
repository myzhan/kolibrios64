#!/usr/bin/env python3
"""Verify Rainbow color names, wraparound and native fullscreen presentation."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
AC97SND = runpy.run_path(str(HERE / 'check-ac97snd.py'))
MATCH = AC97SND['mp3info']['matches']
ROOT = HW['REPO']


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=files)[0])
    serial = art / 'serial.log'

    def palette(name, rgb, fullscreen=False):
        color = bytes.fromhex(rgb)
        ink = b'\x00' * 3 if sum(color) >= 384 else b'\xff' * 3
        w = 1024 if fullscreen else 315
        x = (w - len(name) * 8) // 2 + (0 if fullscreen else 300)
        y = 376 if fullscreen else 396
        point = (950, 690) if fullscreen else (320, 344)
        return lambda frame: (DESKTOP['pixels'](frame, [point]) == (tuple(color),) and
                              MATCH(frame, x, y, name, ink, color))

    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}'):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        AC97SND['run_command'](ui, 'rainbow')
        ui.wait('first color and black label', palette('aliceblue', 'f0f8ff'))
        ui.key('left')
        ui.wait('previous wraps to last color', palette('yellowgreen', '9acd32'))
        ui.key('pgdn')
        ui.wait('next wraps to first color', palette('aliceblue', 'f0f8ff'))
        for _ in range(7):
            ui.key('down')
        ui.wait('black swatch and white label', palette('black', '000000'))
        ui.key('f5')
        ui.wait('fullscreen swatch', palette('black', '000000', fullscreen=True))
        ui.key('pgup')
        ui.wait('fullscreen navigation', palette('bisque', 'ffe4c4', fullscreen=True))
        ui.key('esc')
        ui.wait('Escape restores the same color in the window', palette('bisque', 'ffe4c4'))
        ui.key('esc')
        ui.wait('Escape closes the window', lambda frame: not palette('bisque', 'ffe4c4')(frame))
    print('PASS: Rainbow labels, swatch contrast, wraparound and fullscreen round trip')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-rainbow.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
