#!/usr/bin/env python3
"""Check the desktop Console Board modes, colors and appended FAT32 log."""

import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import time

from fixture_manifest import fixture_manifest


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))
BOOT = 'K64-FOUNDATION-OK'
WARNING = 'W: split warning'
SUCCESS = 'S: ready'


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'colorprobe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'dbgboard-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    prior = work / 'console.log'
    prior.write_bytes(b'Prior session\n')
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest.update({'/PROGRAMS/COLORPROBE.BIN': probe, '/CONSOLE.LOG': prior})
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=('/CONSOLE.LOG',))[0])
    guest = work / 'guest'
    serial = guest / 'serial.log'

    def pixels(frame, x, y, value, ink, background):
        expected = HW['glyph_line'](value, bytes.fromhex(ink), bytes.fromhex(background))
        return HW['crop'](frame, x, y, len(value)*8, 16) == expected

    def line(frame, value, ink):
        return any(pixels(frame, 192, y, value, ink, '182532') for y in range(120, 632, 16))

    def wait(label, predicate):
        HW['wait_frame'](guest, label, predicate)

    def select_mode(label, includes, excludes):
        wait(label, lambda frame: pixels(frame, 620, 92, label, 'ade8f4', '365672') and
             all(line(frame, *item) for item in includes) and
             all(not line(frame, *item) for item in excludes))

    with HW['machine'](guest, bin_dir, serial=f'file:{serial}',
                       drives=(f'if=none,id=desktop,format=raw,file={disk}',),
                       devices=('virtio-blk-pci,drive=desktop',)):
        wait('boot', lambda _: serial.is_file() and BOOT in serial.read_text())
        ui = DESKTOP(guest)
        ui.click(922, 25)
        ui.click(922, 25)
        kernel = (BOOT, 'ffff55')
        messages = ((WARNING, 'ff55ff'), (SUCCESS, '55ff55'))
        select_mode('Both', (kernel,), messages)
        ui.click(32, 754)
        ui.click(100, 699)
        for key in 'loggroups':
            ui.key(key)
        ui.key('ret')
        ui.key('meta_l-r')
        for key in 'colorprobe':
            ui.key(key)
        ui.key('ret')
        wait('first-fragment', lambda f: line(f, 'W: split', 'ff55ff'))
        wait('second-fragment', lambda f: all(line(f, *item) for item in messages))
        ui.key('tab')
        select_mode('User', messages, (kernel,))
        ui.key('tab')
        select_mode('Kernel', (kernel,), messages)
        ui.key('tab')
        select_mode('Both', (kernel, *messages), ())
        ui.key('f2')
        wait('cedit', lambda f: pixels(f, 158, 150, 'CONSOLE.LOG', '000000', 'ffffff') or
             pixels(f, 158, 150, 'console.log', '000000', 'ffffff'))
        deadline = time.monotonic() + 5
        while time.monotonic() < deadline:
            content = FAT['Fat32'](disk.read_bytes()).read('/CONSOLE.LOG')
            if content.endswith(f'{WARNING}\n{SUCCESS}\n'.encode()):
                break
            time.sleep(.1)
        else:
            raise ValueError('Console Board did not append both message fragments')
        assert content.startswith(b'Prior session\n') and content.count(BOOT.encode()) == 1
        assert content.count(b'W: split ') == 1
        lines = content.splitlines()
        expected = [b'1 flow', b'2 flow', b'3 flow', b'3 calc', b'2 send', b'3 send', b'2 blah', b'3 blah']
        assert [line for line in lines if line[2:] in (b'flow', b'calc', b'send', b'blah')] == expected, lines[-18:]
        assert b'FDO OK 123456789ABCDEF0 -9223372036854775808 18446744073709551615 %' in lines
        ui.key('esc')
        ui.key('esc')
        ui.click(990, 161)
        ui.click(990, 161)
        wait('system-panel', lambda f: pixels(f, 424, 229, 'KolibriOS System Panel', '121212', 'dce0e7'))
        ui.key('pgdn')
        wait('monitoring', lambda f: pixels(f, 172, 306, 'Monitoring', '121212', 'f0f0f0'))
        ui.click(714, 346)
        select_mode('Both', (kernel, *messages), ())
    print('PASS: Console Board shortcut, System Panel, mode filters, colors, CEdit and appending to FAT32')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-dbgboard.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
