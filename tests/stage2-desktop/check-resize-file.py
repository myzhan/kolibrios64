#!/usr/bin/env python3
"""Verify native FAT32 resize and positioned writes, including disk-full behavior."""

import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
NATIVE = runpy.run_path(str(HERE / 'check-native.py'))
Fat32 = NATIVE['Fat32']
TARGET = '/Resize fixture long.bin'
GROW = '/GROW.BIN'
PATCH = '/Patch fixture.bin'
STAMP = '/STAMP.BIN'


def check(art, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', str(ROOT.parent / 'fasm2'))).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    probe = art / 'resize.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", str(HERE / 'resize-probe.asm'), str(probe)],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = builder['load_manifest'](ROOT / 'user/desktop-manifest.json')
    manifest['/PROGRAMS/RESIZE.BIN'] = probe
    desktop = art / 'desktop.img'
    desktop.write_bytes(builder['build_image'](manifest=manifest)[0])

    source = art / 'source.bin'
    source.write_bytes(bytes(range(256))*6 + b'\x80')
    sample = art / 'sample.bin'
    sample.write_bytes(b'payload')
    files = {TARGET: source, GROW: sample, PATCH: source, STAMP: sample,
             '/LOCKED.BIN': sample, '/SAMPLES/NOTE.TXT': sample}
    options = dict(writable_paths=(TARGET, GROW, PATCH, STAMP), include_roms=False)
    initial = Fat32(builder['build_image'](manifest=files, **options)[0])
    free = initial.clusters - len(NATIVE['allocated'](initial))
    filler = art / 'filler.bin'
    with filler.open('wb') as stream:
        stream.truncate((free-3)*initial.cluster_bytes)
    files['/FILLER.BIN'] = filler
    disk = art / 'data.img'
    disk.write_bytes(builder['build_image'](manifest=files, **options)[0])
    before = Fat32(disk.read_bytes(), long_names=True)
    free = before.clusters - len(NATIVE['allocated'](before))
    prefix_clusters = len(before.cluster_chain(before.resolve(TARGET).cluster))
    grow_clusters = len(before.cluster_chain(before.resolve(GROW).cluster))

    guest = art / 'guest'
    serial = guest / 'serial.log'
    drive = f'if=none,id=data,format=raw,file={disk}'
    with HW['machine'](guest, bin_dir, desktop, serial=f'file:{serial}', cpus=2, memory=256,
                       devices=('virtio-blk-pci,drive=data',), drives=(drive,)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = DESKTOP(guest)
        ui.click(854, 160)
        ui.click(854, 160)
        special = {' ': 'spc', '/': 'slash', '.': 'dot'}
        for char in 'run /programs/resize.bin':
            ui.key(special.get(char, char))
        ui.key('ret')
        glyphs = [HW['glyph_line'](f'Exit status: {code}', b'\xe9\xed\xf2', b'\x10\x17\x1f')
                  for code in range(5)]

        def status(frame):
            for row in range(17):
                line = HW['crop'](frame, 204, 234 + row*16, 14*8, 16)
                if line in glyphs:
                    code = glyphs.index(line)
                    if code:
                        raise ValueError(f'resize probe failed at stage {code}')
                    return True
            return False

        HW['wait_frame'](guest, 'resize-status', status)

    after = Fat32(disk.read_bytes(), long_names=True)
    NATIVE['check_mirrors'](after)
    assert len(NATIVE['allocated'](after)) == after.clusters, 'volume must be full'
    assert after.read(TARGET) == bytes(1025)
    final_clusters = len(after.cluster_chain(after.resolve(TARGET).cluster))
    grown_capacity = (grow_clusters + free + prefix_clusters - final_clusters)*after.cluster_bytes
    assert after.read(GROW) == b'payload' + bytes(1400 - 7) + bytes([0xc7])*(grown_capacity - 1400)
    original = source.read_bytes()
    assert after.read(PATCH) == (original[:509] + bytes([0xc7])*522 + original[1031:] +
                                 bytes(1670-len(original)) + bytes([0xc7])*333)
    assert after.read(STAMP) == b'payload'
    touched = after.resolve(STAMP)
    assert touched.modified != before.resolve(STAMP).modified
    assert touched.accessed == touched.modified >> 16
    assert after.read('/LOCKED.BIN') == b'payload'
    assert after.resolve(TARGET).attr == before.resolve(TARGET).attr
    print('PASS: resize, offset writes, zero-filled gap, timestamp update, disk-full count and FAT mirrors')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-resize.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
