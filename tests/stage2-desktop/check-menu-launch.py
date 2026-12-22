#!/usr/bin/env python3
"""Launch Eolite, KFM2 and KFar through the classic desktop and the MENU.DAT application."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
UI = runpy.run_path(str(HERE / 'demo-session.py'))
run_command = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
ROOT = HW['REPO']


def check(art, bin_dir, disk):
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, disk, memory=256, serial=f'file:{serial}'):
        ui = UI['Desktop'](art)
        ui.wait('desktop', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def kfar(rgb):
            return rgb.count(bytes.fromhex('000080')) > 160000 and rgb.count(bytes.fromhex('008080')) > 12000

        def menu(rgb):
            return rgb.count(bytes.fromhex('ddd7cf'))

        def kfm2(rgb):
            return (rgb.count(bytes.fromhex('01699c')) > 3000 and
                    rgb.count(bytes.fromhex('f3efe9')) > 12000)

        def active_path(rgb, x):
            # KFM2 colors the current pane's path bar blue.
            return sum(rgb[(y*1024+x)*3:(y*1024+x+240)*3].count(bytes.fromhex('01699c'))
                       for y in range(140, 190)) > 3000

        def eolite_row(rgb, row):
            # Eolite's single file list starts after the device sidebar.
            return sum(rgb[(y*1024+300)*3:(y*1024+625)*3].count(bytes.fromhex('92b1d9'))
                       for y in range(row, row+16)) > 2000

        ui.click(102, 25)
        ui.click(102, 25)
        ui.wait('desktop-eolite', lambda f: eolite_row(f, 112))
        ui.key('down')
        ui.wait('eolite-selection', lambda f: eolite_row(f, 132) and not eolite_row(f, 112))
        ui.key('alt-f4')
        ui.wait('eolite-exit', lambda f: not eolite_row(f, 132))
        ui.click(34, 25)
        ui.click(34, 25)
        ui.wait('desktop-kfm2', lambda f: kfm2(f) and active_path(f, 240))
        ui.key('tab')
        ui.wait('switch-pane', lambda f: active_path(f, 640) and not active_path(f, 240))
        ui.key('alt-f4')
        ui.wait('kfm2-exit', lambda f: not kfm2(f))
        ui.click(161, 24)
        ui.click(161, 24)
        ui.wait('desktop-kfar', kfar)
        ui.key('f10')
        ui.wait('kfar-exit', lambda f: not kfar(f))
        run_command(ui, 'menu')
        root = ui.wait('menu', lambda f: menu(f) if menu(f) > 48000 else None)
        ui.click(32,754)
        ui.key('esc')
        ui.wait('launcher dismissed by system menu', lambda f: menu(f)<48000)
        run_command(ui, 'menu')
        root = ui.wait('reopened launcher', lambda f: menu(f) if menu(f)>48000 else None)
        for _ in range(6):
            ui.key('down')
        ui.key('right')
        second = ui.wait('system', lambda f: menu(f) if menu(f) > root + 25000 else None)
        ui.key('right')
        ui.wait('file-managers', lambda f: menu(f) > second + 12000)
        ui.key('down')
        ui.key('down')
        ui.key('ret')
        ui.wait('menu-kfar', kfar)
        ui.key('f10')
        ui.wait('return-to-desktop', lambda f: not kfar(f) and menu(f) < 48000)
    print('PASS desktop Eolite, KFM2 and KFar shortcuts, MENU.DAT cascading System and File Managers, KFar and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--disk', type=Path, default=ROOT / 'build/fs-v1/disk-desktop.img')
    parser.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    if args.art_dir:
        check(args.art_dir.resolve(), args.bin_dir.resolve(), args.disk.resolve())
    else:
        with tempfile.TemporaryDirectory(prefix='k64-menu.') as work:
            check(Path(work), args.bin_dir.resolve(), args.disk.resolve())
