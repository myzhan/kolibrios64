#!/usr/bin/env python3
"""Compile the KTCC BUF2D client in the guest and compare its complete canvas."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))


def rgb(x, y):
    if x == y:
        return 0xff6600
    if x in (0, 159) or y in (0, 95):
        return 0x556677
    if 32 <= x < 128 and 24 <= y < 72:
        return 0x40d080
    return 0x112233


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or
                p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN',
                      '/PROGRAMS/TCC.BIN', '/LIB/BUF2D.K64')}
    manifest['/B.C'] = HERE / 'ktcc-buf2d.c'
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        run('tcc -Werror -o /b.bin /b.c')
        line('TCC: /b.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        run('term --exec /b.bin')
        line('BUF2D exports OK')
        line('[Program exited] Status 0')
        ui.key('esc')
        print('PASS KTCC BUF2D geometry, ownership, pixel formats, blending, text and dithering')

        expected = [b''.join(rgb(x, y).to_bytes(3, 'big') for x in range(160))
                    for y in range(96)]

        def visible(frame):
            return setup['RUNTIME']['caption_at'](frame, 'KTCC BUF2D', 58, 54)

        def canvas(frame):
            if not visible(frame):
                return False
            start = ((50 + 24 + 12) * 1024 + 50 + 16) * 3
            return all(frame[start + y * 3072:start + y * 3072 + 480] == row
                       for y, row in enumerate(expected))

        run('/b.bin draw')
        ui.wait('KTCC BUF2D 160x96 canvas at client offset 16,12', canvas)
        ui.key('a')
        ui.key('b')

        def pending(frame):
            return setup['RUNTIME']['caption_at'](frame, 'BUF2D pending', 58, 54)

        ui.wait('unread key queued', pending)
        ui.click(230, 60)
        ui.wait('BUF2D client closed', lambda frame: not pending(frame) and not visible(frame))
    fat = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))
    assert fat['Fat32'](disk.read_bytes()).read('/PEEK.OK') == b'OK'
    print('PASS guest BUF2D draw, all 160x96 pixels, close with unread key and preserved peek')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-buf2d.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
