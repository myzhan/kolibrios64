#!/usr/bin/env python3
"""Verify native function 65 image formats against the displayed pixels."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))


def pixels(depth, width=11, height=3, reverse=False):
    data = bytes((i * 37 + 13) & 255 for i in range(160))
    bits = {9: 8, 15: 16}.get(depth, depth)
    pitch = (11 * bits + 7) // 8 + 3
    result = bytearray()
    for y in range(height):
        start = (height - 1 - y if reverse else y) * pitch
        for x in range(width):
            offset = start + x * bits // 8
            if depth <= 8:
                index = data[offset] >> (8 - bits - x * bits % 8) & ((1 << bits) - 1)
                result.extend(index ^ channel for channel in (0xbc, 0x12, 0x34))
            elif depth == 9:
                result.extend([data[offset]] * 3)
            elif depth in (15, 16):
                value = int.from_bytes(data[offset:offset+2], 'little')
                green = depth - 10
                result.extend(((value >> (green + 5) & 31) << 3,
                               (value >> 5 & ((1 << green) - 1)) << (8 - green),
                               (value & 31) << 3))
            else:
                result.extend(data[offset:offset+3][::-1])
    return result


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'put-image.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'put-image-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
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
        if status != b'0':
            raise ValueError(f'put-image probe failed at stage {status!r}')
        return True

    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2, drives=(drive,),
                       devices=('virtio-blk-pci,drive=desktop',)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        Desktop(guest).key('meta_l-r')
        HW['wait_frame'](guest, 'image-status', done)
        def verify(ppm):
            for row, depth in enumerate((1, 2, 4, 8, 9, 15, 16, 24, 32), 1):
                actual = HW['crop'](ppm, 118, 134 + row*10, 11, 3)
                if actual != pixels(depth):
                    return False
            return (HW['crop'](ppm, 423, 332, 7, 2) == pixels(4, 7, 2) and
                    HW['crop'](ppm, 118, 234, 11, 3) == pixels(24, reverse=True))

        HW['wait_frame'](guest, 'image-pixels', verify)
    print('PASS: nine put-image formats, stride, clipping, bottom-up rows and invalid buffers')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-image.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
