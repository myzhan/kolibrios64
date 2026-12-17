#!/usr/bin/env python3
"""Verify native 70.2 create/rewrite counts and disk-full behavior on FAT32."""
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


def free_count(volume):
    return sum(not volume.fat_entry(c) for c in range(2, volume.clusters + 2))


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'rewrite-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={'/PROGRAMS/RUN.BIN': probe})[0])

    target = '/Rewrite fixture long.bin'
    source = work / 'source.bin'
    source.write_bytes(b'payload'*100)
    files = {target: source, '/OTHER.BIN': source, '/GUARD.BIN': source,
             '/LOCKED.BIN': source, '/SAMPLES/NOTE.TXT': source}
    options = dict(writable_paths=(target, '/OTHER.BIN', '/GUARD.BIN'), include_roms=False)
    initial = FAT['Fat32'](builder['build_image'](manifest=files, **options)[0])
    assert initial.cluster_bytes == 512
    filler = work / 'filler.bin'
    with filler.open('wb') as stream:
        stream.truncate((free_count(initial)-2)*initial.cluster_bytes)
    files['/FILLER.BIN'] = filler
    data_disk = work / 'data.img'
    data_disk.write_bytes(builder['build_image'](manifest=files, **options)[0])
    before = FAT['Fat32'](data_disk.read_bytes(), long_names=True)
    assert free_count(before) == 2
    guest = work / 'guest'
    serial = guest / 'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'

    def done(_):
        try:
            status = FAT['Fat32'](disk.read_bytes()).read('/RESULT.TXT')
        except FAT['Fat32Error']:
            return False
        stage, result, count = struct.unpack('<cqq', status)
        if stage != b'0':
            raise ValueError(f'rewrite probe failed at stage {stage!r}, RAX={result}, RDX={count}')
        return True

    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2,
                       devices=('virtio-blk-pci,drive=desktop', 'ide-hd,bus=ide.0,unit=1,drive=data'),
                       drives=(drive, f'if=none,id=data,format=raw,file={data_disk}')):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = Desktop(guest)
        ui.key('meta_l-r')
        HW['wait_frame'](guest, 'rewrite', done)

    volume = FAT['Fat32'](data_disk.read_bytes(), long_names=True)
    pattern = bytes(range(256))*8
    assert volume.read(target) == pattern
    assert volume.resolve(target).cluster == before.resolve(target).cluster
    assert volume.read('/New long name.bin') == pattern[3:703]
    for path in ('/OTHER.BIN', '/ZERO.BIN', '/EMPTY.BIN'):
        assert volume.read(path) == b'' and volume.resolve(path).cluster == 0
    for path in ('/LOCKED.BIN', '/GUARD.BIN', '/SAMPLES/NOTE.TXT'):
        assert volume.read(path) == source.read_bytes()
    assert free_count(volume) == 0
    start = volume.fat_start
    size = volume.spf * volume.bps
    assert volume.nfats == 2
    assert volume.data[start:start+size] == volume.data[start+size:start+size*2]
    print('PASS: 70.2 rewrite, short counts, reuse, truncation, guards and FAT mirrors')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-rewrite.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
