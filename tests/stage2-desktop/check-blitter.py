#!/usr/bin/env python3
"""Verify native function 73 clipped copies against the displayed pixels."""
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


def reference():
    # Deliberately test each pixel against the two rectangles rather than
    # implementing the kernel's interval intersection a second time.
    canvas = bytearray.fromhex('294689') * (320 * 200)
    for dx, dy, w, h, sx, sy, reverse in (
            (8, 10, 7, 3, 2, 1, False),
            (-4, -1, 11, 6, -2, 2, False),
            (20, 30, 10, 9, -3, -2, False),
            (100, 22-24, 6, 7, 3, 0, False),
            (317, 198, 0xffffffff, 0xffffffff, 1, 2, False),
            (40, 50, 9, 6, 4, 5, True)):
        for y in range(8):
            for x in range(12):
                if not (0 <= x-sx < w and 0 <= y-sy < h):
                    continue
                cx, cy = dx+x-sx, dy+y-sy
                if 0 <= cx < 320 and 0 <= cy < 200:
                    pos = (cy*320 + cx) * 3
                    index = (7-y if reverse else y)*14 + x
                    color = 0x8100f100 + index*0x10101
                    canvas[pos:pos+3] = color.to_bytes(4, 'big')[1:]
    for y in range(3):
        for x in range(33):
            color = 0x8100f100 + ((2-y)*33+x)*0x10101
            pos = ((103+y)*320+257+x)*3
            canvas[pos:pos+3] = color.to_bytes(4, 'little')[:3][::-1]
    return canvas


def wide_reference():
    canvas = bytearray.fromhex('294689') * (720 * 307)
    for y in range(297):
        start = ((y+5)*720+3)*3
        row = b''.join((((296-y)*711+x)*0x192d65 & 0xffffff).to_bytes(3, 'big')
                       for x in range(711))
        canvas[start:start+len(row)] = row
    return canvas


def check(work, bin_dir, wide=False, high=False):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'blitter.bin'
    flags = ['-iWIDE_UPLOAD = 1'] if wide else []
    if high:
        flags.append('-iHIGH_UPLOAD = 1')
    subprocess.run([assembler, *flags, "-iInclude 'fasm2.inc'", HERE / 'blitter-probe.asm', probe],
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
            raise ValueError(f'blitter probe failed at stage {status!r}')
        return True

    # Route the last 64 MiB above the PCI hole without a multi-GiB guest.
    board = dict(machine='q35,max-ram-below-4g=1G', memory=1088) if high else {}
    with HW['machine'](guest, bin_dir, **board, serial=f'file:{serial}', cpus=4 if wide else 2, drives=(drive,),
                       devices=('virtio-blk-pci,drive=desktop',)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        Desktop(guest).key('meta_l-r')
        HW['wait_frame'](guest, 'blitter-status', done)
        expected = wide_reference() if wide else reference()
        area = (110, 48, 720, 307) if wide else (110, 134, 320, 200)
        HW['wait_frame'](guest, 'blitter-pixels',
                         lambda frame: HW['crop'](frame, *area) == expected)
    if high:
        print('PASS: 3 MiB high heap, reversed upload across two PTs and rejection after release')
        return
    if wide:
        print('PASS: old and new display snapshots, size and mapping guards, upload ring wrap')
        print('PASS: four CPUs, real user pages, reversed 2851-byte pitch, partial stripe and borders')
        return
    print('PASS: native 73 clipping, frame and client origins, reversed odd pitch, split pixels and guards')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-blitter.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
    with tempfile.TemporaryDirectory(prefix='k64-wide-blitter.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), wide=True)
    with tempfile.TemporaryDirectory(prefix='k64-high-blitter.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), wide=True, high=True)
