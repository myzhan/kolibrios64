#!/usr/bin/env python3
"""Check native forwarded exports and reject malformed module graphs."""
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
    probe = work / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'forward-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    files = {path.upper(): payload for path, payload in files.items()}
    manifest = {path: files[path] for path in (
        '/PROGRAMS/FORWARD.BIN', '/PROGRAMS/FORWARDED.K64', '/PROGRAMS/FORWARDER.K64')}
    manifest['/PROGRAMS/RUN.BIN'] = probe
    original = (ROOT / manifest['/PROGRAMS/FORWARDER.K64']).read_bytes()
    # Two exports, no relocations, one dependency, two imports.
    for key, offset, value in (('IDX', 40, 0x80000002), ('RW', 72, 4096), ('ORD', 80, 0x80000002)):
        payload = bytearray(original)
        struct.pack_into('<I', payload, offset, value)
        if key == 'RW':
            payload.extend(bytes(8))
            for field in (8, 20):
                struct.pack_into('<I', payload, field, len(payload))
        path = work / (key + '.K64')
        path.write_bytes(payload)
        manifest['/' + path.name] = path
    disk = work / 'test.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = work / 'guest'
    serial = guest / 'serial.log'

    def done(_):
        try:
            report = FAT['Fat32'](disk.read_bytes()).read('/FWDTEST.BIN')
        except FAT['Fat32Error']:
            return False
        stage, status = struct.unpack_from('<4sq', report)
        assert stage == b'PASS' and status > 0, (stage, status)
        assert len(report) == 12 + status * 2
        log = bytes(ch for source, ch in struct.iter_unpack('BB', report[12:]) if source == 1)
        assert b'Hello from forward_by_name!\r\nHello from forward_by_ordinal!\r\n' in log, log[-128:]
        return True

    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2,
                       drives=(f'if=none,id=desktop,format=raw,file={disk}',),
                       devices=('virtio-blk-pci,drive=desktop',)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        Desktop(guest).key('meta_l-r')
        HW['wait_frame'](guest, 'forward', done)
    print('PASS native forwarded exports by name and ordinal, rollback and graph release')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-forward.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
