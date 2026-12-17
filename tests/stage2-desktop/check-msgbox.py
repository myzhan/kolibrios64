#!/usr/bin/env python3
"""Exercise the original MsgBox library and USE_MB example through the desktop in QEMU."""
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
                     ('/PROGRAMS/RUN.BIN', '/PROGRAMS/USE_MB.BIN', '/LIB/MSGBOX.K64')})[0])

    def crop(frame, x, y, width, height):
        return b''.join(frame[(row*1024+x)*3:(row*1024+x+width)*3] for row in range(y,y+height))


    font = (ROOT / 'user/charsets/fonts/cp866-6x9.raw').read_bytes()

    def match(frame, x, y, text):
        block = crop(frame, x, y, 6*len(text), 9)
        background = block[-3:]
        return all((block[i*3:i*3+3] != background) == bool(font[ord(c)*9+j] & (1 << bit))
                   for j in range(9) for n, c in enumerate(text) for bit in range(6)
                   for i in [j*6*len(text)+n*6+bit])

    def result(row, value):
        # Focus has returned before the parent has necessarily repainted.
        ui.move(300, 300)
        ui.wait(f'row {row}={value}', lambda f: match(f, 75, 69+25*row, str(value)))

    def show(row, first, lines=1):
        ui.click(65, 74+25*row)
        y = 376-5*(lines-1)
        ui.wait(first, lambda f: match(f, 367, y, first))

    with HW['machine'](work, bin_dir, disk, cpus=2, memory=256, serial=f'file:{serial}'):
        ui = desktop(work)
        ui.wait('boot', lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        run(ui, 'use_mb')
        ui.wait('Simple', lambda f: match(f, 100, 69, 'Simple'))
        show(0, 'Example')
        ui.click(512, 401)
        result(0, 1)
        show(1, '3 buttons example')
        ui.key('left')
        ui.key('ret')
        result(1, 3)
        ui.wait('callback', lambda f: match(f, 160, 79, 'Help...') and match(f, 200, 94, '1'))
        # Reopen with button 3 focused. Right wraps, Tab moves to Cancel.
        show(1, '3 buttons example')
        ui.key('right')
        ui.key('tab')
        ui.key('ret')
        result(1, 2)
        show(2, 'Line 1', 3)
        ui.wait('third line', lambda f: match(f, 367, 386, 'Line 3'))
        ui.key('tab')
        ui.key('ret')
        result(2, 1)
        show(3, '  @@@@@@@@@@@@', 19)
        ui.key('left')
        ui.key('ret')
        result(3, 7)
        show(4, 'Running process ...')
        ui.wait('reinit', lambda f: match(f, 367, 376, 'All finished'))
        ui.click(512, 401)
        result(4, 1)
        show(0, 'Example')
        ui.click(650, 356)
        result(0, 0)
        ui.click(238, 39)
        ui.wait('closed', lambda f: not match(f, 100, 69, 'Simple'))
    print('PASS MSGBOX.K64, USE_MB five records, wrap, clicks, callback, reinit and close')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-msgbox.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
