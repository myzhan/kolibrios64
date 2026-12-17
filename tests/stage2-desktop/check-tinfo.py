#!/usr/bin/env python3
"""Validate the native thread info ABI and its desktop viewer."""

import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']


def check(art, bin_dir, cpus):
    fork = Path(os.environ.get('FASM2_DIR', str(ROOT.parent / 'fasm2'))).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    probe = art / 'tprobe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", str(HERE / 'thread-info-probe.asm'), str(probe)],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest = builder['load_manifest'](os.environ.get('K64_TEST_DESKTOP_MANIFEST', ROOT / 'user/desktop-manifest.json'))
    manifest['/PROGRAMS/TPROBE.BIN'] = probe
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = art / 'guest'
    serial = guest / 'serial.log'
    with HW['machine'](guest, bin_dir, disk, serial=f'file:{serial}', cpus=cpus):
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

        statuses = [HW['glyph_line'](f'Exit status: {code}', b'\xe9\xed\xf2', b'\x10\x17\x1f')
                    for code in range(10)]

        def passed(frame):
            for row in range(17):
                pixels = HW['crop'](frame, 204, 234 + 16*row, 8*14, 16)
                if pixels in statuses:
                    code = statuses.index(pixels)
                    if code:
                        raise ValueError(f'thread info probe failed at stage {code}')
                    return True
            return False

        command('run /programs/tprobe.bin')
        HW['wait_frame'](guest, 'thread-info-syscall', passed)
        if cpus > 1:
            assert 'K64-SMP-APP-OK' in serial.read_text()

        def launch(text):
            ui.click(32, 754)
            ui.click(100, 699)
            command(text)

        def shows(label, x, y, ink):
            expected = HW['glyph_line'](label, bytes.fromhex(ink), bytes.fromhex('182532'))
            HW['wait_frame'](guest, label.replace(' ', '-').replace('.', ''), lambda frame: any(
                HW['crop'](frame, left+x, top+y, len(label)*8, 16) == expected
                for left, top in ((192, 224), (320, 344), (256, 284), (384, 404))))

        launch('tinfo')
        shows('Thread Info', 16, 16, 'ade8f4')
        shows('Priority', 332, 16, 'acbccd')
        shows('Global slot', 332, 40, 'acbccd')
        shows('0', 444, 16, 'e9edf2')
        shows('Running', 128, 72, 'e9edf2')
        shows('Normal', 128, 96, 'e9edf2')
        shows('Thread ID', 16, 288, 'acbccd')
        shows('46116860', 128, 288, 'e9edf2')
        ui.key('esc')
        launch('tinfo s 1')
        shows('Global slot', 332, 40, 'acbccd')
        shows('1', 444, 40, 'e9edf2')
        ui.key('esc')
        launch('tinfo 9999')
        shows('Thread unavailable.', 16, 48, 'e9edf2')
    print(f'PASS: Thread Info on {cpus} CPU(s), native validation, live worker and desktop')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--cpus', type=int, default=2)
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tinfo.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve(), options.cpus)
