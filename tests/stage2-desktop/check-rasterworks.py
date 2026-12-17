#!/usr/bin/env python3
"""Exercise the original ktcc RasterWorks styles and Cyrillic rendering through the desktop in QEMU."""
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
                     ('/PROGRAMS/RUN.BIN', '/PROGRAMS/RASTERWORKS.BIN', '/LIB/RASTERWORKS.K64')})[0])

    def bitmap(frame):
        # Original window at 50,50, native 24px title, bitmap at 10,10.
        origin = (84*1024+60)*3
        def row(y):
            start = origin + y*3072
            return frame[start:start+768*3]
        if row(235) != b'\xff'*(768*3):
            return
        return [row(y) for y in range(256)]

    with HW['machine'](work, bin_dir, disk, memory=256, serial=f'file:{serial}'):
        ui = desktop(work)
        ui.wait('boot', lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        run(ui, 'rasterworks')
        ui.move(900, 570)
        rows = ui.wait('RasterWorks example', bitmap)
        samples = [b''.join(rows[i*32:i*32+24]) for i in range(5)]
        assert len(set(samples)) == 5
        assert samples[1].count(0) > samples[0].count(0)
        # Conventional and enlarged styles include both Cyrillic and Latin.
        for top, width in ((0,12), (160,20)):
            for i in range(14):
                start=(5+i*width)*3
                ink=b''.join(row[start:start+width*3] for row in rows[top:top+2*width])
                assert min(ink)<128 and any(0<x<255 for x in ink), (top,i)
        for y in [96+23,128+12,160+39,160+20]:
            assert rows[y][15:15+168*3] == bytes(168*3), y
        ui.key('esc')
        ui.wait('closed', lambda f: not bitmap(f))
    print('PASS RASTERWORKS.K64, original ktcc sample, UTF-8, six styles and subpixel filtering')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-rasterworks.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
