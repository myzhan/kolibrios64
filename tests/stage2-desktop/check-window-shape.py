#!/usr/bin/env python3
"""Verify shaped frame pixels, click-through, mask replacement and maximization."""

import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DEMO = runpy.run_path(str(HERE / 'demo-session.py'))
RED = bytes.fromhex('b02820')
BLUE = bytes.fromhex('1d58b2')
GREEN = bytes.fromhex('228c49')
AMBER = bytes.fromhex('a27616')


def check(art, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', str(ROOT.parent / 'fasm2'))).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    probe = art / 'sprobe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'",
                    str(HERE / 'window-shape-probe.asm'), str(probe)],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = builder['load_manifest'](ROOT / 'user/desktop-manifest.json')
    manifest['/PROGRAMS/SPROBE.BIN'] = probe
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = art / 'guest'
    serial = guest / 'serial.log'
    with HW['machine'](guest, bin_dir, disk, serial=f'file:{serial}', cpus=2, memory=256):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = DEMO['Desktop'](guest)
        ui.click(854, 160)
        ui.click(854, 160)
        special = {' ': 'spc', '/': 'slash', '.': 'dot'}
        for char in 'run /programs/sprobe.bin':
            ui.key(special.get(char, char))
        ui.key('ret')
        glyphs = [HW['glyph_line'](f'Exit status: {code}', b'\xe9\xed\xf2', b'\x10\x17\x1f')
                  for code in range(6)]

        def exit_status(frame):
            for row in range(17):
                line = HW['crop'](frame, 204, 234 + row * 16, 14 * 8, 16)
                if line in glyphs:
                    code = glyphs.index(line)
                    if code:
                        raise ValueError(f'window shape probe failed at stage {code}')
                    return True
            return False

        def layered(frame, *samples):
            exit_status(frame)
            return all(HW['crop'](frame, x, y, 1, 1) == color for x, y, color in samples)

        HW['wait_frame'](guest, 'normal-shape', lambda frame:
                         layered(frame, (880, 404, BLUE), (915, 404, RED), (915, 344, RED)))
        ui.click(919, 400)
        HW['wait_frame'](guest, 'normal-hit-through', lambda frame:
                         layered(frame, (915, 404, GREEN)))
        ui.click(951, 338)
        ui.move(760, 399)
        HW['wait_frame'](guest, 'maximized-shape-and-hit-through', lambda frame:
                         layered(frame, (500, 400, BLUE), (778, 400, AMBER)))
        ui.key('c')
        HW['wait_frame'](guest, 'shape-probe-exit', exit_status)
    print('PASS: opaque tiles, transparent chrome and client, click-through, maximize and reset')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-win-shape.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
