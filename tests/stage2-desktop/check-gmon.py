#!/usr/bin/env python3
"""Exercise Ghost Monitor's native data, graph, tabs and stress worker."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
AC97SND = runpy.run_path(str(HERE / 'check-ac97snd.py'))
MATCH = AC97SND['mp3info']['matches']
ROOT = HW['REPO']


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}', cpus=2):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        AC97SND['run_command'](ui, 'gmon')

        def text(label, x, y, ink='ffffff', back='5080d0'):
            return lambda frame: MATCH(frame, 300 + x, 174 + y, label,
                                       bytes.fromhex(ink), bytes.fromhex(back))

        ui.wait('Info tab shows two scheduled CPUs', text('2', 150, 286))
        ui.wait('initial graph legend', text('CPU load', 12, 10, 'efff65'))
        ui.click(586, 190)
        ui.wait('CPU graph color changes', text('CPU load', 12, 10, '92ffad'))
        ui.key('f3')
        ui.wait('original interval', text('300', 12, 275))
        ui.click(419, 456)
        ui.wait('shorter interval', text('290', 12, 275))
        ui.key('f4')
        ui.wait('About tab', text('Original by Ilia Mihailov', 12, 264))
        ui.key('f2')
        for index, profile in enumerate(('Integer', 'x87', 'SSE2', 'Memory')):
            ui.click(340 + index * 72, 438)
            ui.wait(f'{profile} selected', text(profile, 18 + index * 72, 246, back='28549e'))
            ui.wait(f'{profile} ready', text('Ready', 126, 284))
            ui.key('ret')
            ui.wait(f'{profile} verifies its result', text('Passed', 126, 284))
        ui.key('esc')
        ui.wait('monitor closes', lambda frame: not text('CPU load', 12, 10, '92ffad')(frame))
    print('PASS: Ghost Monitor data, graph colors, interval, tabs and four native stress profiles')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-gmon.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
