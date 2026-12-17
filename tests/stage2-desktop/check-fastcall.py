#!/usr/bin/env python3
"""Validate FASTCALL's native TSC samples and baseline correction in QEMU."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
AC97 = runpy.run_path(str(HERE / 'check-ac97snd.py'))
INK, PAPER = bytes.fromhex('e9edf2'), bytes.fromhex('10171f')


def console(frame, status):
    def match(x, y, text):
        return AC97['mp3info']['matches'](frame, x, y, text, INK, PAPER)
    for x, y in ((204, 234), (332, 354), (332, 350)):
        for row in range(17):
            if match(x, y + row * 16, f'[Program exited] Status {status}'):
                return x, y


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/FASTCALL.BIN', '/PROGRAMS/TERM.BIN')
    disk, serial = work / 'desktop.img', work / 'serial.log'
    disk.write_bytes(builder['build_image'](manifest={p: files[p] for p in paths})[0])
    with HW['machine'](work, bin_dir, disk, memory=256, serial=f'file:{serial}'):
        ui = DESKTOP['Desktop'](work)
        ui.wait('boot', lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        AC97['run_command'](ui, 'fastcall -q')
        frame = ui.wait('native benchmark', lambda f: f if console(f, 0) else None)
        x, y = console(frame, 0)

        def locate(text, offset=0):
            for row in range(17):
                if AC97['mp3info']['matches'](frame, x + offset * 8, y + row * 16, text, INK, PAPER):
                    return y + row * 16
            raise AssertionError(text)

        def total(text):
            top = locate(text, 16)
            digits = ''.join(next(c for c in '0123456789ABCDEF'
                                  if AC97['mp3info']['matches'](frame, x + i * 8, top, c, INK, PAPER))
                             for i in range(16))
            return int(digits, 16)

        locate('Please wait - 4096 calls to PROCESS_SELF')
        baseline = total(' <- Empty loop (TSC, hex)')
        elapsed = total(' <- Fast call (SYSCALL, TSC, hex)')
        assert elapsed and baseline
        if elapsed > baseline:
            locate(f'After baseline: {(elapsed - baseline) // 4096} TSC ticks per call')
        else:
            locate('After baseline: measurement noise exceeds signal')
        locate('unsupported      <- Fast call (SYSENTER)')
        locate('unsupported      <- Interrupt (int 40h)')
        ui.key('esc')
        AC97['run_command'](ui, 'fastcall -x')
        frame = ui.wait('bad option', lambda f: f if console(f, 1) else None)
        x, y = console(frame, 1)
        locate('Usage: fastcall [-q]')
    print('PASS FASTCALL, 64-bit syscall cycles, baseline arithmetic and invalid option')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fastcall-test-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
