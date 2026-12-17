#!/usr/bin/env python3
"""Exercise the original Graphics Board Library and its 24-bit example through the desktop in QEMU."""
import argparse
from hashlib import sha256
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
                     ('/PROGRAMS/RUN.BIN', '/PROGRAMS/GBLIB.BIN', '/LIB/GBLIB.K64')})[0])


    # RGB digest produced by the original programs/develop/libraries/gblib
    # functions on the example's zero-initialized 300x200 BGR buffer.
    digest = '3d3775df2b0515fcded12c9434efb00b6762ef982c20cc47c6dfc9e9d563ba0e'

    def picture(frame, left, top):
        x, y = left + 3, top + 24 + 3
        pixels = b''.join(frame[i:i+900] for row in range(y, y+200)
                          for i in [(row*1024+x)*3])
        return sha256(pixels).hexdigest() == digest

    with HW['machine'](work, bin_dir, disk, memory=256, serial=f'file:{serial}'):
        ui = desktop(work)
        ui.wait('boot', lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        run(ui, 'gblib')
        ui.move(510, 370)
        ui.wait('GBLIB original 300x200', lambda f: picture(f, 50, 50))
        ui.drag((157, 60), (257, 160))
        ui.wait('GBLIB moved', lambda f: picture(f, 150, 150))
        ui.click(488, 159)
        ui.wait('closed', lambda f: not picture(f, 150, 150))
    print('PASS GBLIB.K64 native example, all 60000 pixels match the original library')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-gblib.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
