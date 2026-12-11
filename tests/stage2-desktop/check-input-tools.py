#!/usr/bin/env python3
"""Launch the packaged keyboard and mouse diagnostics and check their live values."""

import argparse
from pathlib import Path
import runpy
import tempfile


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']


def check(guest, bin_dir):
    serial = guest / 'serial.log'
    disk = ROOT / 'build/fs-v1/disk-desktop.img'
    with HW['machine'](guest, bin_dir, disk, serial=f'file:{serial}', memory=256):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = DESKTOP(guest)
        ui.click(854, 160)
        ui.click(854, 160)

        def command(text):
            special = {' ': 'spc', '/': 'slash', '.': 'dot'}
            for char in text:
                ui.key(special.get(char, char))
            ui.key('ret')

        def written(frame, x, y, text, ink, paper):
            expected = HW['glyph_line'](text, bytes.fromhex(ink), bytes.fromhex(paper))
            return HW['crop'](frame, x, y, len(text)*8, 16) == expected

        def key_values(label, ascii_dec, scan_dec, ascii_hex, scan_hex):
            values = ((255, 253, ascii_dec), (330, 253, scan_dec),
                      (255, 276, ascii_hex), (330, 276, scan_hex))
            HW['wait_frame'](guest, label, lambda frame: all(
                written(frame, x, y, text, '224466', 'ffffff') for x, y, text in values))

        command('run /programs/keyascii.bin')
        key_values('keyboard-open', '000', '000', '000', '000')
        ui.key('shift-a')
        key_values('shifted-a', '065', '030', '041', '01E')
        ui.key('alt-2')
        ui.key('f')
        key_values('russian-oem-byte', '160', '033', '0A0', '021')
        ui.key('alt-1')
        ui.key('up')
        key_values('extended-up', '000', '328', '000', '148')
        ui.key('esc')
        key_values('escape-is-a-key', '027', '001', '01B', '001')
        ui.click(436, 212)

        command('run /sys/develop/mstate')

        def buttons(label, bits, colors):
            HW['wait_frame'](guest, label, lambda frame:
                             written(frame, 496, 448, f'{bits:010b}', 'efefef', '7c7c96') and
                             written(frame, 512, 464, f'{bits:08X}', 'efefef', '7c7c96') and
                             all(HW['crop'](frame, x, y, 1, 1) == bytes.fromhex(color)
                                 for (x, y), color in zip(((434, 280), (581, 280), (505, 325)), colors)))

        idle = ('8293a4', '8293a4', 'a48293')
        buttons('mouse-open', 0, idle)
        ui.move(970, 450)
        for name, bits, colors in (
            ('left', 1, ('568ec7', idle[1], idle[2])),
            ('right', 2, (idle[0], '568ec7', idle[2])),
            ('middle', 4, (idle[0], idle[1], 'c7568e')),
            ('all', 7, ('568ec7', '568ec7', 'c7568e')),
        ):
            HW['monitor'](guest, f'mouse_button {bits}')
            buttons('mouse-' + name, bits, colors)
        HW['monitor'](guest, 'mouse_button 0')
        buttons('mouse-released', 0, idle)
        ui.click(591, 259)
        HW['wait_frame'](guest, 'mouse-closed',
                         lambda frame: HW['crop'](frame, 434, 280, 1, 1) != bytes.fromhex(idle[0]))
    print('PASS: keyboard ASCII and Set 1 codes, mouse button colors and masks, window close')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-input.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
