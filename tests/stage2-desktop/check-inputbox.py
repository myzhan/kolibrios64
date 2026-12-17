#!/usr/bin/env python3
"""Exercise the original InputBox library and BCC example through the desktop in QEMU."""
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
                     ('/PROGRAMS/RUN.BIN', '/PROGRAMS/INPUTBOX.BIN', '/LIB/INPUTBOX.K64')})[0])

    def crop(frame, x, y, width, height):
        return b''.join(frame[(row*1024+x)*3:(row*1024+x+width)*3] for row in range(y,y+height))

    def patch(frame,x,y,color):
        return crop(frame,x,y,4,4)==bytes.fromhex(color)*16

    def parent(frame,x,y):
        return (patch(frame,x+10,y+86,'ff0000') and patch(frame,x+106,y+86,'00ff00')
                and patch(frame,x+201,y+86,'ffff00'))

    def dialog(x,y):
        ui.wait('Input', lambda f: patch(f,x+114,y+86,'9fbad2') and patch(f,x+185,y+86,'b9c9d8'))

    with HW['machine'](work, bin_dir, disk, cpus=2, memory=256, serial=f'file:{serial}'):
        ui=desktop(work)
        ui.wait('boot',lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        run(ui,'inputbox')
        ui.wait('test',lambda f: parent(f,100,70))
        # Parent-relative, selected default replaced by keyboard input.
        ui.click(145,170)
        dialog(129,113)
        for key in '240':
            ui.key(key)
        ui.key('ret')
        ui.wait('left',lambda f: parent(f,240,70))
        # Screen-relative, cancel first, then accept via OK.
        ui.click(380,170)
        dialog(384,327)
        ui.key('2')
        ui.key('esc')
        ui.wait('cancelled',lambda f: not patch(f,498,413,'9fbad2') and parent(f,240,70))
        ui.click(380,170)
        dialog(384,327)
        for key in '210':
            ui.key(key)
        ui.click(529,423)
        frame=ui.wait('top',lambda f: f if parent(f,240,210) else None)
        before=crop(frame,248,213,140,16)
        # Mouse-relative, edit UTF-8 text and change the parent caption.
        ui.click(485,310)
        dialog(357,253)
        for key in ('a','b','left','x','ret'):
            ui.key(key)
        ui.move(630,450)
        ui.wait('caption',lambda f: parent(f,240,210) and crop(f,248,213,140,16)!=before)
        ui.click(485,310)
        dialog(357,253)
        ui.click(570,349)
        ui.wait('default caption',lambda f: parent(f,240,210) and crop(f,248,213,140,16)==before)
        # Overflow must not relocate the application or retire the parent.
        ui.click(285,310)
        dialog(269,253)
        for key in '18446744073709551616':
            ui.key(key)
        ui.key('ret')
        ui.move(630,450)
        ui.wait('overflow',lambda f: parent(f,240,210) and bytes.fromhex('b00000') in
                crop(f,248,354,40,16))
        ui.click(543,220)
        ui.wait('closed',lambda f: not parent(f,240,210))
    print('PASS INPUTBOX.K64, native modal threads, positioning, confirm, cancel and overflow')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-inputbox.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
