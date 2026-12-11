#!/usr/bin/env python3
"""Boot a writable disk and check native AUTORUN.DAT ordering and delays."""

import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
import time


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))


def check(art, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = art / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'autorun-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    config = art / 'autorun.dat'
    config.write_bytes(
        b'\xef\xbb\xbf# Ignore this comment\r\n'
        b'"/PROGRAMS/BOOT PROBE.BIN" "wait # child" -1\r\n'
        b'/PROGRAMS/MISSING.BIN "" -1\n'
        b'"/PROGRAMS/BOOT PROBE.BIN" "unterminated 0\n'
        b'"/PROGRAMS/BOOT PROBE.BIN" skipped 0 stray\r'
        b'"/PROGRAMS/BOOT PROBE.BIN" "next action" 50 # wait before last\n'
        b'"/PROGRAMS/BOOT PROBE.BIN" "" 0\n'
        b'"/PROGRAMS/BOOT PROBE.BIN" last 0'
    )
    build = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = build['load_manifest'](ROOT / 'user/desktop-manifest.json')
    manifest.update({'/PROGRAMS/BOOT PROBE.BIN': probe, '/SETTINGS/AUTORUN.DAT': config})
    disk = art / 'desktop.img'
    disk.write_bytes(build['build_image'](manifest=manifest)[0])
    guest = art / 'guest'
    serial = guest / 'serial.log'
    with HW['machine'](guest, bin_dir, serial=f'file:{serial}',
                       drives=(f'if=none,id=desktop,format=raw,file={disk}',),
                       devices=('virtio-blk-pci,drive=desktop',)):
        deadline = time.monotonic() + 35
        while time.monotonic() < deadline:
            try:
                record = FAT['Fat32'](disk.read_bytes()).read('/BOOT.LOG')
            except FAT['Fat32Error']:
                time.sleep(.1)
                continue
            if len(record) >= 5*32:
                break
            time.sleep(.1)
        else:
            raise ValueError('AUTORUN did not write its final record')
    record = FAT['Fat32'](disk.read_bytes()).read('/BOOT.LOG')
    events = [(tick, label.split(b'\0', 1)[0]) for tick, label in struct.iter_unpack('<Q24s', record)]
    assert [event for _, event in events] == [b'wait # child', b'wait done', b'next action', b'', b'last'], events
    assert events[1][0] - events[0][0] >= 35, events
    assert events[2][0] >= events[1][0], events
    assert events[3][0] - events[2][0] >= 50, events
    print('PASS: native AUTORUN paths and arguments, wait for child, timed delay and malformed lines')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-autorun.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
