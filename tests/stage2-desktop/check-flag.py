#!/usr/bin/env python3
"""Check the native Flag demo at its original path and exercise pause."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
ROOT = HW['REPO']
BACKGROUND = bytes.fromhex('8c8c96')


def view(rgb):
    return b''.join(rgb[start:start + 600 * 3] for y in range(74, 454)
                    for start in [(y * 1024 + 50) * 3])


def has_logo(rgb):
    field = view(rgb)
    shades = {r for r, g, b in zip(field[::3], field[1::3], field[2::3]) if r and g == b == 0}
    if len(shades) > 8 and field.count(BACKGROUND) > 100_000:
        return field
    return None


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=files)[0])
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}'):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        launch = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
        launch(ui, '/kolibrios/demos/flag')
        first = ui.wait('stippled logo', has_logo)
        ui.wait('wave animation', lambda frame: (field := has_logo(frame)) and field != first)
        ui.key('p')
        paused = ui.wait('visible paused logo', has_logo)
        time.sleep(0.3)
        actual = ui.wait('same frame after pause', has_logo)
        assert paused == actual
        ui.key('p')
        ui.wait('wave resumes', lambda frame: (field := has_logo(frame)) and field != paused)
        ui.key('esc')
        ui.wait('Escape closes Flag', lambda frame: not has_logo(frame))
    print('PASS Flag original path, animation, pause, resume and Escape')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-flag.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
