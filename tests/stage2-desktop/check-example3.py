#!/usr/bin/env python3
"""Exercise all original Example3 menu actions in QEMU."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
FONT = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()


def matches(frame, x, y, text, paper):
    for col, char in enumerate(text):
        for row in range(9):
            bits = FONT[ord(char) * 9 + row]
            offset = ((y + 74 + row) * 1024 + x + 50 + col * 6) * 3
            for i in range(6):
                color = bytes(3) if bits & (1 << i) else paper
                if frame[offset+i*3:offset+i*3+3] != color:
                    return False
    return True


def status(value):
    return lambda frame: matches(frame, 70, 158, str(value).zfill(3), bytes.fromhex('aaaaaa'))


def check(work, bin_dir):
    run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
    desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk.write_bytes(builder['build_image'](manifest={p: manifest[p] for p in
                     ('/PROGRAMS/RUN.BIN', '/PROGRAMS/EXAMPLE3.BIN')})[0])

    with HW['machine'](work, bin_dir, disk, serial=f'file:{serial}'):
        ui = desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        run(ui, 'example3')
        ui.wait('original status bar', lambda f: status(0)(f) and
                matches(f, 5, 158, 'Button N:', bytes.fromhex('6688dd')))
        paper = bytes.fromhex('ddd7cf')
        ui.click(89, 82)
        ui.wait('File open', lambda f: matches(f, 10, 23, 'Load', paper))
        ui.click(82, 126)
        ui.move(390, 170)
        ui.wait('separator is inert', lambda f: matches(f, 10, 57, 'Quit', paper) and status(0)(f))
        ui.move(133, 82)
        ui.wait('switch to Edit', lambda f: matches(f, 54, 23, 'Copy', paper))
        ui.click(385, 190)
        ui.wait('dismiss outside', lambda f: not matches(f, 54, 23, 'Copy', paper))
        for menu, actions in enumerate(((110, 111, 112), (120, 121), (130, 131, 132, 133, 134, 134),
                                        (140, 141))):
            for index, value in enumerate(actions):
                ui.click(70 + menu * 44, 82)
                if value == 134 and index == 5:
                    ui.wait('Test 6 present', lambda f: matches(f, 98, 103, 'Test 6', paper))
                ui.click(75 + menu * 44, 101 + 16 * index + (2 if value == 112 else 0))
                ui.wait(f'button {value}', status(value))
                if value == 134 and index == 5:
                    ui.wait('duplicate 134 also closes menu', lambda f: not matches(f, 98, 103, 'Test 6', paper))
        for key in ('f10', 'up', 'ret'):
            ui.key(key)
        ui.wait('navigate backward over File separator', status(112))
        for key in ('f10', 'left', 'ret'):
            ui.key(key)
        ui.wait('wrap to Help', status(140))
        ui.key('esc')
        ui.wait('closed', lambda f: not status(140)(f))
    print('PASS Example3 all menu IDs, separator, hover, dismissal and keyboard selection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-example3-test-', dir='/tmp') as directory:
        check(Path(directory), args.bin_dir.resolve())
