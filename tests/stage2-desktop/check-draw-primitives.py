#!/usr/bin/env python3
"""Verify native pixel, rectangle and line drawing against the displayed pixels."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))


def fixture():
    canvas = bytearray(320 * 200 * 3)
    commands = bytearray()

    def request(op, x, y, color):
        commands.extend(struct.pack('<4I', op, x, y, color))

    def plot(x, y, color):
        if 0 <= x < 320 and 0 <= y < 200:
            offset = 3 * (320*y + x)
            if color & 0x1000000:
                for i in range(3):
                    canvas[offset+i] ^= 255
            else:
                canvas[offset:offset+3] = (color & 0xffffff).to_bytes(3, 'big')

    def rect(x, y, w, h, color):
        request(157, x << 16 | w, y << 16 | h, color)
        for row in range(y, min(y+h, 200)):
            ink = color & 0xffffff
            if color >> 31:
                ink -= min(row-y, ink & 255)
            for col in range(x, min(x+w, 320)):
                plot(col, row, ink)

    def line(x, y, x2, y2, color):
        request(158, x << 16 | x2, y << 16 | y2, color)
        steep = abs(y2-y) > abs(x2-x)
        (a, b), (c, d) = sorted(((y, x), (y2, x2)) if steep else ((x, y), (x2, y2)))
        step = 0
        if a != c and b != d:
            # Original __sys_draw_line divides signed 16.16 deltas and
            # compares the doubled remainder as an unsigned dword.
            q, r = divmod(abs(d-b)*65536, c-a)
            step = q if d > b else -q
            if r == 0 or (d > b and r*2 <= c-a):
                step += 1
        for i in range(a, min(c+1, 200 if steep else 320)):
            minor = d if i == c else (b*65536 + (i-a)*step + 32768) // 65536
            plot(minor, i, color) if steep else plot(i, minor, color)

    rect(0, 0, 320, 200, 0x193652)
    rect(2, 6, 12, 51, 0x80ef3910)
    rect(318, 193, 65535, 65535, 0x80df33dd)
    rect(23, 28, 0, 180, 0xffffff)
    rect(65535, 0, 8, 8, 0xffffff)
    for n, (dx, dy) in enumerate(((83, 41), (41, 83), (-41, 83), (-83, 41),
                                  (-83, -41), (-41, -83), (41, -83), (83, -41))):
        line(160, 100, 160+dx, 100+dy, 0x1031bf31+n*0x130014)
    line(7, 100, 319, 100, 0x100002a)
    line(120, 199, 120, 0, 0x907215)
    line(29, 21, 29, 21, 0x13933aa)
    line(315, 190, 65535, 65535, 0x448800)
    line(65535, 16, 0, 165, 0xe25543)
    line(21, 30, 61, 70, 0x1030303)
    line(61, 70, 21, 30, 0x1f1f1f1)
    for x, y, color in ((0, 0, 0x112233), (319, 199, 0x1ab00ff),
                        (320, 0, 0xffffff), (0, 200, 0x1830022),
                        (0xffffffff, 0xffffffff, 0xffffff)):
        request(156, x, y, color)
        plot(x, y, color)
    return commands + bytes(16), canvas


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'draw-primitives.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'draw-primitives-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    commands, expected = fixture()
    with probe.open('ab') as stream:
        stream.write(commands)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk = work / 'test.img'
    disk.write_bytes(builder['build_image'](manifest={'/PROGRAMS/RUN.BIN': probe})[0])
    guest = work / 'guest'
    serial = guest / 'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'

    def done(_):
        try:
            status = FAT['Fat32'](disk.read_bytes()).read('/RESULT.TXT')
        except FAT['Fat32Error']:
            return False
        if struct.unpack('<i', status)[0] != -2:
            raise ValueError(f'draw-primitives probe failed at stage {status!r}')
        return True

    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2, drives=(drive,),
                       devices=('virtio-blk-pci,drive=desktop',)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        Desktop(guest).key('meta_l-r')
        HW['wait_frame'](guest, 'draw-primitives-status', done)
        HW['wait_frame'](guest, 'draw-primitives-pixels',
                         lambda frame: HW['crop'](frame, 110, 134, 320, 200) == expected)
    print('PASS: pixel inversion, gradient fill, all line octants, endpoints and clipping')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-draw-primitives.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
