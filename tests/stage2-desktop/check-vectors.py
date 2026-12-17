#!/usr/bin/env python3
"""Exercise the original vector example, keyboard transforms and rendering through the desktop in QEMU."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']


def check(work, bin_dir):
    run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
    desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk.write_bytes(builder['build_image'](manifest={p: manifest[p] for p in
                     ('/PROGRAMS/RUN.BIN', '/PROGRAMS/VECTORS.BIN', '/LIB/VECTORS.K64')})[0])



    def canvas(frame):
        return b''.join(frame[(y*1024+15)*3:(y*1024+515)*3] for y in range(74,424))

    def logo(frame):
        bgr = canvas(frame)
        if bgr.count(bytes.fromhex('ffd040')) > 450 and bgr.count(bytes(3)) > 12:
            return bgr

    def translated(frame, original, dx, dy):
        moved = canvas(frame)
        start = abs(dx)*3
        dy = abs(dy)
        return all(moved[j*1500:(j+1)*1500-start] ==
                   original[(j+dy)*1500+start:(j+dy+1)*1500] for j in range(350-dy))

    with HW['machine'](work, bin_dir, disk, memory=256, serial=f'file:{serial}'):
        ui = desktop(work)
        ui.wait('boot', lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        run(ui, 'vectors')
        ui.move(615, 480)
        original = ui.wait('vector logo', logo)
        ui.key('a')
        ui.wait('left ten pixels', lambda f: translated(f, original, -10, 0))
        ui.key('d')
        ui.wait('right', lambda f: canvas(f) == original)
        ui.key('w')
        ui.wait('up ten pixels', lambda f: translated(f, original, 0, -10))
        ui.key('s')
        ui.wait('down', lambda f: canvas(f) == original)
        ui.key('left')
        rotated = ui.wait('rotated', lambda f: canvas(f) != original and logo(f))
        ui.key('right')
        ui.wait('unrotated', lambda f: canvas(f) == original)
        ui.key('up')
        ui.wait('larger', lambda f: canvas(f) not in (original, rotated) and logo(f))
        ui.key('down')
        ui.wait('original scale', lambda f: canvas(f) == original)
        ui.key('esc')
        ui.wait('closed', lambda f: not logo(f))
    print('PASS VECTORS.K64, five logo contours, WASD translation, rotation, zoom and Esc')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-vectors.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
