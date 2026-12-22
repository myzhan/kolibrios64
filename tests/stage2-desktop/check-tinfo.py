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

        def classic(label, x, row, ink='000000'):
            bg = 'f4f4f4' if row%2 else 'eaeaea'
            expected = HW['glyph_line'](label, bytes.fromhex(ink), bytes.fromhex(bg))
            HW['wait_frame'](guest, 'classic-'+str(row)+'-'+str(x), lambda frame:
                HW['crop'](frame, 283+x, 188+13+22*row, len(label)*8, 16) == expected)

        launch('/sys/tinfo')
        classic('Name',13,0)
        classic('running',237,1)
        classic('SCAN + text',237,4)
        # CPU usage counts TSC ticks. A label alone would not catch a
        # missing value or a refresh that only blinks the indicator.
        digits = {HW['glyph_line'](str(i),bytes(3),bytes.fromhex('f4f4f4')):i
                  for i in range(10)}
        readings = []
        def advancing(frame):
            n = 0
            for i in range(12):
                digit = digits.get(HW['crop'](frame,412+8*i,311,8,16))
                if digit is None:
                    break
                n = 10*n + digit
            if n:
                readings.append(n)
            return len(readings)>1 and readings[-1]>readings[0]

        HW['wait_frame'](guest,'runtime-advances',advancing)
        classic('46116860',237,8)
        classic('Client Size Y',13,17)
        # Check both phases, regardless of which one the first capture saw.
        for color in ('000fa0','0af000'):
            HW['wait_frame'](guest,'indicator-'+color,lambda frame:
                HW['crop'](frame,734,192,3,3)==bytes.fromhex(color)*9)
        ui.key('esc')
        launch('/sys/tinfo 1')
        classic('Slot 1',237,0)
        classic('Identifier',13,8)
        ui.key('esc')
        # Last worker slot of the terminal is empty, unlike its main slot.
        launch('/sys/tinfo 16')
        classic('Slot 16',237,0)
        classic('slot is free',237,1)
        ui.key('esc')
        launch('/sys/tinfo 0')
        expected = HW['glyph_line']('Usage:',bytes(3),bytes.fromhex('ffffff'))
        HW['wait_frame'](guest,'invalid-slot',lambda frame:
            HW['crop'](frame,296,201,48,16)==expected)
        ui.key('esc')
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
