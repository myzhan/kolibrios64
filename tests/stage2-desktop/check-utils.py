#!/usr/bin/env python3
"""Exercise the dynamically loaded UTILS.K64 library and original TBYTE example."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/UTILS.BIN', '/LIB/UTILS.K64', '/PROGRAMS/TERM.BIN')}
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with HW['machine'](work, bin_dir, disk, serial=f'file:{serial}'):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def run(args):
            ui.click(32, 754)
            ui.click(100, 699)
            for ch in 'utils ' + args:
                ui.key({' ': 'spc', '/': 'slash', '.': 'dot', '-': 'minus', 'O': 'shift-o'}.get(ch, ch))
            ui.key('ret')

        def line(text, copies=1):
            glyphs = HW['runtime']['glyph_line'](text, bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))
            width = len(text)*24

            def visible(frame):
                for x, y in ((204, 234), (332, 354), (332, 350)):
                    found = 0
                    for i in range(17):
                        at = ((y+16*i)*1024+x)*3
                        if all(frame[at+3072*r:at+3072*r+width] == glyphs[r*width:(r+1)*width]
                               for r in range(16)):
                            found += 1
                            if found == copies:
                                return True
                return False
            ui.wait(text, visible)

        run('')
        line('-5.02556267e+605', 2)
        line('random: ')
        line('[Program exited] Status 0')
        ui.key('esc')
        run('-12.345 7e15 3.2e-2 1e-4600 0')
        for item in ('-12.345', '7000000000000000', '0.032', '1.0e-4600', 'random: '):
            line(item)
        line('[Program exited] Status 0')
        ui.key('esc')
        for arg in ('.e3', '1e999999'):
            run(arg)
            line('Invalid decimal or exponent')
            line('[Program exited] Status 1')
            ui.key('esc')
    print('PASS UTILS.K64 TBYTE round trip, exponents, decimal output, random range and errors')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-utils-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
