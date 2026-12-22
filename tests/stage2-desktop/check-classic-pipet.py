#!/usr/bin/env python3
"""Exercise the original /SYS/DEVELOP/PIPET picker on the QEMU desktop."""

import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
run_command = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
YELLOW = bytes.fromhex('fef977')
BLACK = bytes(3)
RED = bytes.fromhex('ff0000')


def pixel(frame, x, y):
    offset = 3 * (1024 * y + x)
    return frame[offset:offset + 3]


def grid(frame, x, y, step):
    return [pixel(frame, x + dx * step, y + dy * step)
            for dy in range(-3, 4) for dx in range(-3, 4)]


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk, serial = work / 'desktop.img', work / 'serial.log'
    disk.write_bytes(builder['build_image'](manifest=files)[0])
    with HW['machine'](work, bin_dir, disk, memory=256, serial=f'file:{serial}'):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        run_command(ui, 'kruler')
        ruler = ui.wait('KRuler left edge', lambda f:
                        pixel(f, 15, 80) == BLACK and pixel(f, 16, 80) == YELLOW and f)
        sample = grid(ruler, 16, 80, 1)
        edge = grid(ruler, 3, 3, 1)
        run_command(ui, '/sys/develop/pipet')
        ui.move(16, 80)

        # The center cell starts at client (154, 50). Locate its two-pixel
        # red border so the checks do not depend on the skin's title height.
        def locate(frame):
            for row in range(145, 205):
                start = 3 * (1024 * row + 240)
                at = frame.find(RED * 12, start, start + 3 * 52)
                if at >= 0 and at % 3 == 0:
                    left = (at - start) // 3 + 240
                    if pixel(frame, left + 6, row + 6) == YELLOW:
                        return left - 154, row - 50

        x, y = ui.wait('classic Pipet center selection', locate)

        def selected(frame, expected, column=3):
            left = x + 118 + 12 * column
            color = expected[21 + column]
            return (pixel(frame, x + 60, y + 24) == color
                    and pixel(frame, left + 5, y + 50) == RED
                    and pixel(frame, left + 11, y + 56) == RED
                    and grid(frame, x + 160, y + 56, 12) == expected)

        ui.wait('live 7x7 sample', lambda f: selected(f, sample))
        ui.click(16, 80)
        ui.move(402, 180)
        ui.wait('frozen ruler sample', lambda f: selected(f, sample))
        HW['text'](work,'classic-hex',x+34,y+49,'FEF977','000000','ffffff')
        for i,(value,ink) in enumerate([('254','ff0000'),('249','008000'),('119','0000ff')]):
            HW['text'](work,'channel-'+str(i),x+14+32*i,y+81,value,ink,'ffffff')
        ui.click(x + 40, y + 88)  # RGB button
        time.sleep(.6)  # Both copy handlers sleep for 50 ticks while showing "Copied".
        ui.click(x + 148, y + 56)  # One pixel left of the sampled point
        ui.move(402, 180)
        ui.wait('black neighbor selected', lambda f: selected(f, sample, 2))
        ui.key('c')
        time.sleep(.6)
        ui.key('p')
        ui.wait('P resets selection', lambda f: pixel(f, x + 160, y + 50) == RED)
        ui.move(0, 0)
        ui.wait('clamped top-left sample', lambda f: selected(f, edge))
        ui.key('esc')
        ui.wait('Pipet closed', lambda f: pixel(f, x + 160, y + 50) != RED)
        ui.click(40, 80)
        ui.key('esc')

        ui.click(32, 754)
        ui.click(100, 492)
        ui.click(300, 544)
        HW['text'](work, 'classic-pipet-rgb', 424, 278, '254,249,119', 'e9edf2', '182532')
        HW['text'](work, 'classic-pipet-hex', 424, 298, '000000', 'e9edf2', '182532')
    print('PASS classic Pipet sampling, freeze, cell selection, edge clamping and RGB/HEX clipboard')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-classic-pipet.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
