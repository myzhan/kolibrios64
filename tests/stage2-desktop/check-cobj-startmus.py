#!/usr/bin/env python3
"""Check native library export listings and the original startup melody."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
PIANO = runpy.run_path(str(HERE / 'check-piano.py'))
TERMINAL_TEXT = runpy.run_path(str(HERE / 'check-whois.py'))['terminal_text']
ROOT = HW['REPO']


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    ordinal = art / 'ordinal.k64'
    ordinal.write_bytes(struct.pack('<8sIII', b'K64LIB01', 21, 1, 20) + b'\xc3')
    manifest['/LIB/ORDINAL.K64'] = ordinal
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    recording = art / 'startmus.wav'
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}', speaker_audio=recording):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        keys = {' ': 'spc', '/': 'slash', '.': 'dot'}

        def run(command):
            ui.click(32, 754)
            ui.click(100, 699)
            for char in command:
                ui.key(keys.get(char, char))
            ui.key('ret')

        run('cobj /lib/unicode.k64')
        ui.wait('first named export', TERMINAL_TEXT('utf8.count_codepoints'))
        ui.wait('last named export', TERMINAL_TEXT('utf8.validate'))
        ui.key('esc')
        run('cobj /lib/ordinal.k64')
        ui.wait('anonymous export', TERMINAL_TEXT('ordinal 0'))
        ui.key('esc')
        run('cobj /lib/missing.k64')
        ui.wait('missing library', TERMINAL_TEXT('cObj: could not load the native library.'))
        ui.key('esc')
        run('startmus')
        time.sleep(9)

    # The initial four notes and the low note at the tail must appear in order.
    # The tail is past the original native 32-record queue limit.
    pitches = iter(PIANO['measure_tones'](recording, .04))
    for divisor in (0x4742 >> 3, 0x3f7c >> 3, 0x388f >> 3, 0x3562 >> 3, 0x3562 >> 1):
        target = 1193182 / divisor
        assert any(abs(pitch / target - 1) < .025 for pitch in pitches), f'missing Startmus note {target:.1f} Hz'
    print('PASS: cObj named and ordinal exports, missing library and the original Startmus melody')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cobj-startmus.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
