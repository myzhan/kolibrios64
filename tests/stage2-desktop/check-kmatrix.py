#!/usr/bin/env python3
"""Check KMatrix full-screen rain, colors, options and screen saver exit."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
DIALOG = runpy.run_path(str(HERE / 'check-runod.py'))
ROOT = HW['REPO']
COMMAND = '/kolibrios/demos/kmatrix'


def rain(rgb, background, foreground):
    if rgb.count(bytes.fromhex(background)) > 650_000 and rgb.count(bytes.fromhex(foreground)) > 20:
        return rgb
    return None


def launch(ui, args=''):
    ui.click(32, 754)
    ui.click(100, 699)
    match = DIALOG['MATCH']
    ui.wait('Run', lambda frame: any(match(frame, x, y, 'Open a program',
                                          bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
                                     for x, y in ((214, 252), (342, 372))))
    keys = {'/': 'slash', ' ': 'spc', '-': 'minus', '@': 'shift-2', ',': 'comma'}
    for char in COMMAND + args:
        ui.key('shift-' + char.lower() if char.isupper() else keys.get(char, char))
    ui.key('ret')


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}'):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        desktop = ui.wait('capture desktop', lambda frame: frame[:3072 * 50])
        launch(ui)
        first = ui.wait('green rain', lambda frame: rain(frame, '000000', '008000'))
        ui.wait('falling characters',
                lambda frame: rain(frame, '000000', '008000') and frame != first)
        ui.key('2')
        ui.wait('red foreground', lambda frame: rain(frame, '000000', '800000'))
        ui.key('grave_accent')
        ui.key('5')
        ui.wait('blue background', lambda frame: rain(frame, '000080', '800000'))
        ui.key('esc')
        ui.wait('Escape restores the desktop', lambda frame: frame[:len(desktop)] == desktop)
        launch(ui, ' @ss -F 255,0,255 -B 0,0,63 -S 20')
        ui.wait('screen saver uses RGB options', lambda frame: rain(frame, '00003f', 'ff00ff'))
        ui.move(150, 640)
        ui.wait('mouse movement restores desktop', lambda frame: frame[:len(desktop)] == desktop)
        launch(ui, ' --shell -F purple -B blue')
        ui.wait('windowed console layout with named colors', lambda frame:
                frame.count(bytes.fromhex('000080')) > 200_000
                and frame.count(bytes.fromhex('800080')) > 20
                and frame[:len(desktop)] == desktop)
        ui.key('esc')
        ui.wait('console layout closes', lambda frame: frame.count(bytes.fromhex('000080')) < 200_000)
    print('PASS KMatrix rain, palette hotkeys, RGB screen saver and named-color console layout')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-kmatrix.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
