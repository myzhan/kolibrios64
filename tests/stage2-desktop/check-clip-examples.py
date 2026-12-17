#!/usr/bin/env python3
"""Drive both original clipboard examples and verify format selection and bounds."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']


def check(work, bin_dir):
    run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
    desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
    font = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {path: files[path] for path in
                ('/PROGRAMS/RUN.BIN', '/PROGRAMS/CLIP_GET.BIN', '/PROGRAMS/CLIP_PUT.BIN')}
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    fixture = work / 'clipdata.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'clip-fixture.asm', fixture],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/PROGRAMS/CLIPDATA.BIN'] = fixture
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])

    def status(name, value):
        HW['text'](work, name, 225, 77, f'{value:08X}', '000000', 'ffffff')

    def items(name, checks):
        expected = {row: b''.join(bytes.fromhex('000000' if font[ord(c)*9+y] & (1 << x) else 'ffffff')
                                  for y in range(9) for c in value.ljust(98) for x in range(6))
                    for row, value in checks.items()}
        HW['wait_frame'](work, name, lambda f: all(
            HW['crop'](f, 10, 70+15*row, 98*6, 9) == line for row, line in expected.items()))

    with HW['machine'](work, bin_dir, disk, memory=256, serial=f'file:{serial}'):
        HW['wait_frame'](work, 'boot', lambda _:
                         serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        ui = desktop(work)
        run(ui, 'clip_put')
        status('writer', 0)
        ui.click(270, 51)
        status('empty', 1)
        ui.click(90, 51)
        status('write', 0)
        ui.click(270, 51)
        status('delete', 0)
        ui.click(270, 51)
        status('empty-again', 1)
        ui.click(90, 51)
        status('write-again', 0)
        ui.click(372, 12)
        run(ui, 'clipdata')
        run(ui, 'clip_get')
        items('not-read', {0: ''})
        ui.click(90, 51)
        first = {0: 'Test message to the clipboard', 1: '<NO TEXT>', 2: '<NO 866>', 21: '<NO 866>'}
        items('read', first)
        ui.key('pgdn')
        items('page', {0: '<NO TEXT>', 20: '<NO 866>', 21: 'Q'*98})
        ui.key('home')
        items('home', first)
        ui.click(588, 12)


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-clip-examples.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
    print('PASS CLIP_PUT and CLIP_GET, push/pop, CP866, raw and UTF-8 slots, pagination and clipping')
