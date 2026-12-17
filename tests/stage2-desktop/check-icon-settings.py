#!/usr/bin/env python3
"""Verify the desktop icon settings API and its persistence across two boots."""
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
SIZE = 8 + 64*288
CFG = '/SETTINGS/ICONS64.CFG'


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'icon-settings-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    bad = work / 'invalid.cfg'
    bad.write_bytes(struct.pack('<4sI', b'KIC1', 65).ljust(SIZE, b'\0'))
    disk = work / 'test.img'
    raw = bytearray(builder['build_image'](manifest={
        '/PROGRAMS/RUN.BIN': probe, CFG: bad, '/SETTINGS/ICON.INI': ROOT / 'user/settings/icon.ini'})[0])
    # Image input files may be read-only. This one is an editable preference.
    entry = raw.index(b'ICONS64 CFG')
    raw[entry+11] &= ~1
    disk.write_bytes(raw)

    def boot(number):
        guest = work / f'guest{number}'
        serial = guest / 'serial.log'

        def done(_):
            try:
                data = FAT['Fat32'](disk.read_bytes()).read('/STAGE.BIN')
            except FAT['Fat32Error']:
                return False
            stage, result = struct.unpack('<cq', data)
            if stage not in (b'1', b'2'):
                raise ValueError(f'icon settings stage {stage!r}, RAX={result}')
            return stage == str(number).encode()

        with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2,
                           devices=('virtio-blk-pci,drive=desktop',),
                           drives=(f'if=none,id=desktop,format=raw,file={disk}',)):
            HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                             'K64-FOUNDATION-OK' in serial.read_text())
            Desktop(guest).key('meta_l-r')
            HW['wait_frame'](guest, 'settings', done)
        return FAT['Fat32'](disk.read_bytes())

    first = boot(1)
    assert first.read(CFG) == probe.read_bytes()[-SIZE:]
    initial = first.read('/DEFAULT.BIN')
    assert initial[:4] == b'KIC1' and 0 < int.from_bytes(initial[4:8], 'little') <= 64
    second = boot(2)
    assert second.read(CFG) == initial == second.read('/RESET.BIN')
    print('PASS icon settings validation, invalid boot record, persist, restore and reset')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-icons.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
