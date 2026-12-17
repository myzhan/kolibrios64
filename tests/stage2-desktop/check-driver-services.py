#!/usr/bin/env python3
"""Exercise native driver registration, synchronous control and unload via Ring 3."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'client.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'driver-services-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    fixtures = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    fixtures = {path.upper(): payload for path, payload in fixtures.items()}
    manifest = {path: fixtures[path.upper()] for path in (
        '/SYS/DRIVERS/asm_drv.sys', '/SYS/DRIVERS/c_drv.dll',
        '/SYS/DRIVERS/SOUND.SYS', '/SETTINGS/SYSTEM.INI',
        '/SYS/DRIVERS/test_drv.sys', '/PROGRAMS/LOADDRV.BIN')}
    fixture = work / 'oneshot.sys'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'driver-exit-fixture.asm', fixture],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/SYS/DRIVERS/oneshot.sys'] = fixture
    manifest['/PROGRAMS/RUN.BIN'] = probe
    disk = work / 'test.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = work / 'guest'
    serial = guest / 'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'

    def done(_):
        try:
            record = FAT['Fat32'](disk.read_bytes()).read('/DRVTEST.BIN')
        except FAT['Fat32Error']:
            return False
        stage, status, count = struct.unpack('<4sqq', record)
        if stage != b'PASS':
            raise ValueError(f'probe failed at {stage!r}, RAX={status}, RDX={count}')
        return True

    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2, drives=(drive,),
                       devices=('virtio-blk-pci,drive=desktop',)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        Desktop(guest).key('meta_l-r')
        HW['wait_frame'](guest, 'driver-services', done)
    volume = FAT['Fat32'](disk.read_bytes()).read('/SETTINGS/VOLUME.DAT')
    assert struct.unpack('<II', volume) == (7, 0)
    print('PASS: SOUND master volume, SYS/DLL driver lifetimes, access checks, IOCTL, service list, LoadDrv -u, long arguments and service exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-drivers.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
