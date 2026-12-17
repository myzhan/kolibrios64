#!/usr/bin/env python3
"""Exercise the original FlatWav path, animation and both controls."""
import argparse
from collections import Counter
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
ROOT = HW['REPO']
CLIENT_X, CLIENT_Y = 120, 144
INACTIVE = bytes.fromhex('888888')
ACTIVE = bytes.fromhex('365672')


def wave(frame):
    return b''.join(frame[start:start + 220*3] for start in (
        (y*1024 + CLIENT_X + 5)*3 for y in range(CLIENT_Y + 21, CLIENT_Y + 280)
    ))


def colors(image):
    return Counter(zip(image[::3], image[1::3], image[2::3]))


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}'):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        run_command = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
        run_command(ui, '/3d/flatwav')

        def button(frame, x):
            offset = ((CLIENT_Y + 3)*1024 + CLIENT_X + x)*3
            return frame[offset:offset + 3]

        def shaded(frame):
            mesh = wave(frame)
            palette = colors(mesh)
            shades = {g for (r, g, b) in palette if r == 0 and g == b and g != 0}
            if button(frame, 120) == INACTIVE and palette[(0, 0, 0)] > 30000 and len(shades) >= 12:
                return mesh
            return None

        first = ui.wait('depth-shaded mesh', shaded)
        ui.wait('mesh changes during rotation', lambda f: bool(shaded(f)) and wave(f) != first)
        ui.click(CLIENT_X + 140, CLIENT_Y + 10)

        def flag(frame):
            palette = colors(wave(frame))
            return (button(frame, 120) == ACTIVE
                    and palette[(255, 0, 0)] > 150 and palette[(255, 255, 255)] > 150)

        ui.wait('red and white flag', flag)
        ui.click(CLIENT_X + 188, CLIENT_Y + 10)
        ui.wait('fast mode preserves flag colors', lambda f: button(f, 168) == ACTIVE and flag(f))
        ui.click(CLIENT_X + 188, CLIENT_Y + 10)
        ui.wait('normal speed restored', lambda f: button(f, 168) == INACTIVE and flag(f))
        ui.click(CLIENT_X + 140, CLIENT_Y + 10)
        ui.wait('depth colors restored', shaded)
        ui.key('esc')
        ui.wait('returned to desktop', lambda f: button(f, 120) not in (INACTIVE, ACTIVE))
    print('PASS FlatWav original path, depth shading, rotation, Color, Speed and Escape')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-flatwav.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
