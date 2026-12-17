#!/usr/bin/env python3
"""Round-trip Docky and Hot Angles v1/v2 settings through the native ABI."""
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
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'action-settings-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    dock = '/SETTINGS/DOCKY64.CFG'
    angles = '/SETTINGS/HA64.CFG'
    records = {dock: struct.pack('<4sIII40x128s128s', b'KDK1', 0, 0, 1, b'/test', b'old').ljust(4752, b'\0'),
               angles: struct.pack('<4sIII128s128s', b'KHA1', 0, 57, 10, b'/test', b'old').ljust(1040, b'\0')}
    for version, width in ((2, 4096), (1, 128)):
        manifest = {'/PROGRAMS/RUN.BIN': probe}
        for name, data in records.items():
            file = work / Path(name).name
            file.write_bytes(data)
            manifest[name] = file
        disk = work / 'test.img'
        disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=records)[0])
        guest = work / f'boot-{version}'
        serial = guest / 'serial.log'

        def done(_):
            try:
                status = FAT['Fat32'](disk.read_bytes()).read('/RESULT.TXT')
            except FAT['Fat32Error']:
                return False
            assert status[:1] == b'0', (version, status[:1], status[1], struct.unpack_from('<i',status,2))
            return True

        with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2,
                           drives=(f'if=none,id=desktop,format=raw,file={disk}',),
                           devices=('virtio-blk-pci,drive=desktop',)):
            HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                             'K64-FOUNDATION-OK' in serial.read_text())
            Desktop(guest).key('meta_l-r')
            HW['wait_frame'](guest, 'action-records', done)
        fs = FAT['Fat32'](disk.read_bytes())
        for name, prefix, count, magic in ((dock, 40, 16, b'KDK'), (angles, 0, 4, b'KHA')):
            data = records[name] = fs.read(name)
            assert data[:4] == magic + str(version).encode()
            assert len(data) == 16 + (prefix + 2 * width) * count
            offset = 16 + prefix
            assert data[offset:offset+6] == b'/test\0'
            value = data[offset+width:offset+2*width]
            assert value == (b'x'*4095 + b'\0' if version == 2 else b'new'.ljust(128, b'\0'))
    print('PASS Docky and Hot Angles settings migration, width boundaries, rollback and old readers')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-actions.', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
