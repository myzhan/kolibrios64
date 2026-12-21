#!/usr/bin/env python3
"""Verify supervised starts, suspend/resume and detach on a private FAT32 volume."""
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


def check(work, bin_dir, cpus):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'suspended-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    invalid = work / 'bad.bin'
    invalid.write_bytes(bytes(256))
    disk = work / 'test.img'
    manifest = {'/PROGRAMS/RUN.BIN': probe, '/BAD.BIN': invalid}
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = work / 'guest'
    serial = guest / 'serial.log'

    def done(_):
        image = FAT['Fat32'](disk.read_bytes())
        if 'RAN.BIN' in {item.name for item in image.root()}:
            raise ValueError('terminated suspended child reached user code')
        try:
            data = image.read('/STATUS.BIN')
        except FAT['Fat32Error']:
            return False
        stage, result = struct.unpack('<cq', data)
        if stage != b'P':
            raise ValueError(f'child supervision probe failed at {stage!r}, RAX={result}')
        return True

    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=cpus,
                       devices=('virtio-blk-pci,drive=desktop',),
                       drives=(f'if=none,id=desktop,format=raw,file={disk}',)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        Desktop(guest).key('meta_l-r')
        HW['wait_frame'](guest, 'child', done)
    print(f'PASS {cpus} CPUs supervised launch, single step, multi-address stops, run-to cancellation, register edits, child memory, isolation, suspended event, detach and exit cleanup')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--cpus', type=int, default=4)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-child.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.cpus)
