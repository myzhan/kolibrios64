#!/usr/bin/env python3
"""Exercise the BGI font viewer, keyboard transforms and rendering through the desktop in QEMU."""
import argparse
import os
import subprocess
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']


def check(work, bin_dir):
    app = ROOT / 'user/bgitest'
    subprocess.run([os.environ.get('CC', 'cc'), '-I../libgfx', '-std=c11', '-Wall',
                    '-Wextra', '-Werror', 'check.c', '-lm', '-o', work/'check'], cwd=app, check=True)
    subprocess.run([work/'check'], cwd=app, check=True)
    tools = runpy.run_path(str(HERE / 'check-ac97snd.py'))
    run = tools['run_command']
    matches = tools['mp3info']['matches']
    desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk.write_bytes(builder['build_image'](manifest={p: manifest[p] for p in
                     ('/PROGRAMS/RUN.BIN', '/PROGRAMS/BGITEST.BIN', '/LIB/LIBGFX.K64',
                      *(f'/SYS/FONTS/{f.name}' for f in sorted((ROOT / 'user/bgitest/fonts').glob('*.CHR'))))})[0])



    def canvas(frame):
        return b''.join(frame[(y*1024+10)*3:(y*1024+720)*3] for y in range(124,604))

    def sample(frame):
        image = canvas(frame)
        if image.count(bytes.fromhex('4b331a')) > 650 and image.count(bytes.fromhex('b800e7')) > 300:
            return image

    with HW['machine'](work, bin_dir, disk, memory=256, serial=f'file:{serial}'):
        ui = desktop(work)
        ui.wait('boot', lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        run(ui, 'bgitest')
        ui.move(800, 650)
        ui.wait('loaded CHR rows', lambda f: canvas(f).count(bytes.fromhex('00f000')) > 1000)
        ui.wait('automatic help', lambda f: canvas(f).count(bytes.fromhex('4ba010')) > 5000)
        ui.key('spc')
        original = ui.wait('LCOM glyphs', sample)
        ui.key('left')
        ui.wait('rotation', lambda f: sample(f) and canvas(f) != original)
        ui.key('right')
        ui.wait('original angle', lambda f: canvas(f) == original)
        ui.key('b')
        count = original.count(bytes.fromhex('b800e7'))
        ui.wait('bold strokes', lambda f: canvas(f).count(bytes.fromhex('b800e7')) > count)
        for key in ('i', 'h', 'v', 'a', 'bracket_right', 'f3', 'f11'):
            ui.key('r')
            ui.wait('reset', lambda f: canvas(f) == original)
            ui.key(key)
            ui.wait(key, lambda f: sample(f) and canvas(f) != original)
        ui.key('spc')
        ui.wait('font list', lambda f: canvas(f).count(bytes.fromhex('00f000')) > 1000)
        ui.key('esc')
        ui.wait('closed', lambda f: canvas(f).count(bytes.fromhex('261212')) < 10000)
    # Missing CHR files must leave the help page readable in the bitmap font.
    empty = work / 'empty'
    empty.mkdir()
    disk, serial = empty / 'desktop.img', empty / 'serial.log'
    disk.write_bytes(builder['build_image'](manifest={p: manifest[p] for p in
                     ('/PROGRAMS/RUN.BIN', '/PROGRAMS/BGITEST.BIN', '/LIB/LIBGFX.K64')})[0])
    with HW['machine'](empty, bin_dir, disk, memory=256, serial=f'file:{serial}'):
        ui = desktop(empty)
        ui.wait('boot', lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        run(ui, 'bgitest')
        ui.move(800, 650)
        bg = bytes.fromhex('261212')
        ui.wait('missing fonts', lambda f: matches(f, 430, 329, 'Check /SYS/FONTS and restart.',
                                                  bytes.fromhex('ff0000'), bg))
        ui.key('spc')
        ui.wait('raster help', lambda f: matches(f, 270, 184, 'HOT KEYS:',
                                                 bytes.fromhex('4ba010'), bg))
        ui.key('esc')
        ui.wait('closed', lambda f: canvas(f).count(bg) < 10000)
    print('PASS BGITEST font list, rotation, styles, alignment, scale, reset and raster help')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-bgi-test.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
