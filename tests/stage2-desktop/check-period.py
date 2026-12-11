#!/usr/bin/env python3
"""Check that all Period series select the matching element and properties."""

import argparse
from pathlib import Path
import runpy
import tempfile


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
INK = bytes.fromhex('151515')
PAPER = bytes.fromhex('f0f0f0')


def check(guest, bin_dir):
    serial = guest / 'serial.log'
    disk = ROOT / 'build/fs-v1/disk-desktop.img'
    font = (ROOT / 'user/charsets/fonts/Unicode-8x16.raw').read_bytes()

    def cyrillic(label):
        return b''.join(INK if font[ord(ch)*16+row] & (1 << col) else PAPER
                        for row in range(16) for ch in label for col in range(8))

    def properties(number, russian, english, mass, color_sample=None):
        labels = (str(number), russian, english, mass)
        expected = [HW['glyph_line'](label, INK, PAPER) if label.isascii() else cyrillic(label)
                    for label in labels]

        def matches(frame):
            if color_sample:
                x, y = color_sample
                if HW['crop'](frame, x, y, 1, 1) != bytes.fromhex('254870'):
                    return False
            return all(HW['crop'](frame, 370, 300 + i*16, len(label)*8, 16) == value
                       for i, (label, value) in enumerate(zip(labels, expected)))

        HW['wait_frame'](guest, f'element-{number}-{english.lower()}', matches)

    with HW['machine'](guest, bin_dir, disk, serial=f'file:{serial}', memory=256):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = DESKTOP(guest)
        ui.click(854, 160)
        ui.click(854, 160)
        special = {' ': 'spc', '/': 'slash'}
        for char in 'run /kolibrios/utils/period':
            ui.key(special.get(char, char))
        ui.key('ret')
        properties(1, 'Водород', 'Hydrogen', '1.00794', (102, 91))

        for col, y, atomic, russian, english, mass in (
            (7, 98, 26, 'Железо', 'Iron', '55.847'),
            (2, 140, 57, 'Лантан', 'Lanthanum', '138.91'),
            (15, 190, 71, 'Лютеций', 'Lutetium', '174.97'),
            (2, 161, 89, 'Актиний', 'Actinum', '(227)'),
            (15, 211, 103, 'Лоуренсий', 'Lawrencium', '(262)'),
            (17, 161, 118, 'Оганесон', 'Oganesson', '294,214'),
        ):
            left, top = 100 + col*26, 54 + y
            ui.click(left+12, top+9)
            ui.move(630, 230)
            properties(atomic, russian, english, mass, (left+2, top+2))

        ui.click(173, 96)              # empty part of period I
        properties(118, 'Оганесон', 'Oganesson', '294,214')
        ui.key('esc')
        HW['wait_frame'](guest, 'period-closed',
                         lambda frame: HW['crop'](frame, 102, 91, 1, 1) != bytes.fromhex('e19123'))
    print('PASS: Period startup, Russian/English properties, series, blank cells and close')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-period.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
