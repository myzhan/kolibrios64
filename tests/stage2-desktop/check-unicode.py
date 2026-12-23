#!/usr/bin/env python3
"""Exercise the dynamically loaded UNICODE.K64 library and original console example."""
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
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/UNICODE.BIN', '/LIB/UNICODE.K64', '/PROGRAMS/TERM.BIN')}
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with HW['machine'](work, bin_dir, disk, serial=f'file:{serial}'):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        ui.click(32, 754)
        ui.click(100, 699)
        for ch in 'unicode':
            ui.key(ch)
        ui.key('ret')
        lines = ['Console loaded successfully!', 'Total Codepoints: 7', 'Total  Graphemes: 4',
                 'Total Codepoints: 13', 'Total  Graphemes: 9', 'Total Codepoints: 5',
                 'Total  Graphemes: 4']
        glyphs = HW['runtime']['glyph_line']

        def rows(s):
            raw = glyphs(s, bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))
            w = len(s)*24
            return [raw[i*w:(i+1)*w] for i in range(16)]

        expected = [rows(s) for s in lines]

        def visible(frame):
            for x,y in ((204,234), (332,354), (332,350)):
                for i in range(11):
                    start = ((y+16*i)*1024+x)*3
                    if all(frame[start+j*3072*16+r*3072:start+j*3072*16+r*3072+len(row)] == row
                           for j,line in enumerate(expected) for r,row in enumerate(line)):
                        return True
            return False

        ui.wait('unicode-original-samples', visible)
    print('PASS UNICODE.K64 console code point and grapheme counts')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-unicode-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
