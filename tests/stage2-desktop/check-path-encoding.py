#!/usr/bin/env python3
"""Exercise CP866, UTF-16LE and UTF-8 file paths on a private FAT32 disk."""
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


def run_probe(work, bin_dir, source, extra_programs=(), *, readonly_media=()):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'path.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / source, probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk = work / 'test.img'
    programs = dict.fromkeys(('/PROGRAMS/RUN.BIN', *extra_programs), probe)
    disk.write_bytes(builder['build_image'](manifest=programs)[0])
    guest = work / 'guest'
    serial = guest / 'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'

    def done(_):
        try:
            status = FAT['Fat32'](disk.read_bytes()).read('/RESULT.TXT')
        except FAT['Fat32Error']:
            return False
        if status != b'0':
            raise ValueError(f'path encoding probe failed at stage {status!r}')
        return True

    drives = [drive]
    devices = ['virtio-blk-pci,drive=desktop']
    for index, medium in enumerate(readonly_media):
        drives.append(f'if=none,id=ro{index},format=raw,readonly=on,file={medium}')
        devices.append(f'virtio-blk-pci,drive=ro{index}')
    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2, drives=tuple(drives),
                       devices=tuple(devices)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        Desktop(guest).key('meta_l-r')
        HW['wait_frame'](guest, 'encoded-paths', done)
    return FAT['Fat32'](disk.read_bytes(), long_names=True)


def check(work, bin_dir):
    volume = run_probe(work, bin_dir, 'path-encoding-probe.asm')
    assert volume.read('/文😀.txt') == b'DATA'
    assert 'Тест.txt' not in {entry.name for entry in volume.readdir('/')}
    assert volume.read('/Ё/文😀.txt') == b'DATA'
    assert len(volume.readdir('/Ё')) == 1
    print('PASS: 68.27/28 and 70/80 paths, OPEN/SEEK/READ/STAT, directory encodings, rename and page bounds')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fs-path.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
