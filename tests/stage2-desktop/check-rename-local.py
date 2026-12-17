#!/usr/bin/env python3
"""Verify native 70.10 relative and partition-root rename on a secondary FAT32 disk."""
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


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'rename-local-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={'/PROGRAMS/RUN.BIN': probe})[0])

    files = {}
    for name in ('/A/B/OLD.TXT', '/A/B/LOCK.TXT', '/A/B/OTHER.TXT',
                 '/A/FOLDER/SUB/KEEP', '/A/C/KEEP', '/K/KEEP'):
        payload = work / f'payload-{len(files)}'
        payload.write_bytes(name.encode()*70)
        files[name] = payload
    data_disk = work / 'data.img'
    data_disk.write_bytes(builder['build_image'](
        manifest=files, writable_paths=('/A/B/OLD.TXT', '/A/B/OTHER.TXT'),
        include_roms=False)[0])
    before = FAT['Fat32'](data_disk.read_bytes(), long_names=True)
    guest = work / 'guest'
    serial = guest / 'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'

    def done(_):
        try:
            status = FAT['Fat32'](disk.read_bytes()).read('/RESULT.TXT')
        except FAT['Fat32Error']:
            return False
        stage, result = struct.unpack('<cq', status)
        if stage != b'0':
            raise ValueError(f'rename-local probe failed at stage {stage!r}, RAX={result}')
        return True

    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2,
                       devices=('virtio-blk-pci,drive=desktop', 'ide-hd,bus=ide.0,unit=1,drive=data'),
                       drives=(drive, f'if=none,id=data,format=raw,file={data_disk}')):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = Desktop(guest)
        ui.key('meta_l-r')
        HW['wait_frame'](guest, 'rename-local', done)

    volume = FAT['Fat32'](data_disk.read_bytes(), long_names=True)
    moved = {'/A/B/OLD.TXT': '/A/C/Long target.txt',
             '/A/B/OTHER.TXT': '/K/ROOT.TXT',
             '/A/FOLDER/SUB/KEEP': '/A/C/Renamed folder/SUB/KEEP'}
    for old, payload in files.items():
        path = moved.get(old, old)
        assert volume.read(path) == payload.read_bytes()
        assert volume.resolve(path).cluster == before.resolve(old).cluster
    assert {entry.name for entry in volume.readdir('/A/B')} == {'LOCK.TXT'}
    assert {entry.name for entry in volume.readdir('/A')} == {'B', 'C'}
    # FAT32 directory moves must retarget the on-disk .. record.
    folder = volume.resolve('/A/C/Renamed folder')
    assert folder.cluster == before.resolve('/A/FOLDER').cluster
    offset = volume.cluster_off(folder.cluster) + 32
    assert volume.data[offset:offset+11] == b'..         '
    high, low = struct.unpack_from('<H4xH', volume.data, offset+20)
    assert (high << 16 | low) == volume.resolve('/A/C').cluster
    print('PASS: 70.10 relative and absolute targets, tagged names, directory moves and guards')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-rename-local.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
