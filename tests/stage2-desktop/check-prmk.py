#!/usr/bin/env python3
"""Exercise PrMK's original MKP sample, keys, program editor and state export."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
font = (ROOT / 'user/charsets/fonts/cp866-6x9.raw').read_bytes()


def lcd(f, s):
    # Wait until STOP has run, not merely the preceding arithmetic instruction.
    for i, ch in enumerate(b'AUTO'):
        for row in range(9):
            bits = font[ch*9+row]
            start = 3*((232+row)*1024+173+i*6)
            for col in range(6):
                if f[start+3*col] != (0 if bits & (1<<col) else 218):
                    return False
    for i, ch in enumerate(s.ljust(15).encode('ascii')):
        for row in range(9):
            bits = font[ch*9+row]
            start = 3*((254+row)*1024+180+i*6)
            for col in range(6):
                if f[start+3*col] != (0 if bits & (1<<col) else 255):
                    return False
    return True


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/PRMK.BIN')}
    manifest['/A.MKP'] = ROOT / 'user/prmk/area.mkp'
    bad = work / 'bad.mkp'
    bad.write_bytes(manifest['/A.MKP'].read_bytes()[:170])
    manifest['/B.MKP'] = bad
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with HW['machine'](work, bin_dir, disk, serial=f'file:{serial}'):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        run(ui, 'prmk /a.mkp')

        def press(index):
            ui.click(181+36*(index%5), 324+42*(index//5))

        def keys(*seq):
            for name in seq:
                ui.key(name)

        ui.wait('initial X', lambda f: lcd(f, '2'))
        press(4)
        ui.wait('circle area', lambda f: lcd(f, '12.566371'))
        press(29)
        press(21)
        press(24)
        press(22)
        press(14)
        ui.wait('2 Enter 3 +', lambda f: lcd(f, '5'))
        # Replace the first two bytes, then rewind and execute 22 (square), 50 (stop).
        keys(*'sk002250sk00', 'ret')
        ui.wait('hex entry and seek', lambda f: lcd(f, '25'))
        keys('ctrl-s','slash','t','dot','m','k','p','ret')
        press(29)
        ui.wait('clear', lambda f: lcd(f, '0'))
        keys('ctrl-l','ret')
        ui.wait('saved MKP', lambda f: lcd(f, '25'))
        keys('ctrl-l','slash','b','dot','m','k','p','ret','esc')
        press(3)
        press(4)
        ui.wait('bad MKP preserves X and program', lambda f: lcd(f, '625'))
        press(0)
        press(19)
        ui.wait('F sqrt', lambda f: lcd(f, '25'))
        ui.click(321, 277)  # degrees
        press(29)
        press(12)
        press(25)
        press(0)
        press(10)
        ui.wait('sin 90 degrees', lambda f: lcd(f, '1'))
        # Store 3 in R0, increment X three times, call X^2 and return.
        keys(*'sk0003400d0e01105d03530b502252sk00', 'ret')
        ui.wait('loop and subroutine', lambda f: lcd(f, '9'))
        ui.key('esc')
    print('PASS PrMK MKP import, RPN, hex program, export, reload, validation and x87')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-prmk-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
