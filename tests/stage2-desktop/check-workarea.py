#!/usr/bin/env python3
"""Test native 48.6 layout and 48.5 queries across maximized window changes."""
import argparse
from contextlib import contextmanager
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DEMO = runpy.run_path(str(HERE / 'demo-session.py'))
Desktop = DEMO['Desktop']
pixels = DEMO['pixels']


@contextmanager
def probe_session(work, bin_dir, source):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / source, probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest = {'/PROGRAMS/RUN.BIN': probe}
    disk = work / 'test.img'
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = work / 'guest'
    serial = guest / 'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2, drives=(drive,),
                       devices=('virtio-blk-pci,drive=desktop',)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = Desktop(guest)
        ui.key('meta_l-r')
        yield ui


def check(work, bin_dir):
    with probe_session(work, bin_dir, 'workarea-probe.asm') as ui:
        normal = (0x22, 0x33, 0x44)
        shaped = (0x11, 0x66, 0x33)
        restored = (0x66, 0x22, 0x44)
        ui.wait('normal client', lambda rgb: pixels(rgb, [(200, 184), (455, 311)]) == (normal,)*2)
        ui.click(420, 172)
        ui.move(950, 640)
        ui.wait('maximized inside work area', lambda rgb:
                pixels(rgb, [(80, 88), (879, 487)]) == (normal,)*2 and
                normal not in pixels(rgb, [(79, 88), (880, 487), (879, 488)]))
        ui.key('n')
        ui.wait('offset half mask', lambda rgb:
                pixels(rgb, [(180, 138), (479, 437), (180, 137)]) == (shaped, shaped, (0, 0, 0)) and
                all(c not in (shaped, normal) for c in pixels(rgb, [(480, 200), (81, 89)])))
        ui.key('n')
        ui.wait('full desktop restored', lambda rgb:
                pixels(rgb, [(0, 126), (1023, 637)]) == (restored,)*2)
    print('PASS 48.5/6 work area clipping, maximize, owner, masks and restore')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-workarea.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
