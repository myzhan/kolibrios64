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
import zlib

from fixture_manifest import fixture_manifest


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))


def check(art, bin_dir, original):
    art.mkdir()
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = art / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'autorun-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    config = art / 'autorun.dat'
    long_path = '/PROGRAMS/' + 'я'*112 + ' test.bin'
    config.write_bytes(
        b'\xef\xbb\xbf# Ignore this comment\r\n'
        b'"/PROGRAMS/BOOT PROBE.BIN" "wait # child" -1\r\n'
        b'/PROGRAMS/MISSING.BIN "" -1\n'
        b'"/PROGRAMS/BOOT PROBE.BIN" "unterminated 0\n'
        b'"/PROGRAMS/BOOT PROBE.BIN" skipped 0 stray\r'
        b'"/PROGRAMS/BOOT PROBE.BIN" "next action" 50 # wait before last\n'
        b'"/PROGRAMS/BOOT PROBE.BIN" "" 0\n'
        + (f'"{long_path}" "wide' + 'x'*4090 + '!" -1\n').encode()
        + b'"/PROGRAMS/BOOT PROBE.BIN" last 0'
    )
    build = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(build, ROOT / 'user/desktop-manifest.json')
    manifest = {'/PROGRAMS/BOOT PROBE.BIN': probe, long_path: probe}
    for path in ('/PROGRAMS/SYSPANEL.BIN', '/PROGRAMS/CEDIT.BIN'):
        manifest[path] = files[path]
    if original:
        config.write_bytes(b'\xef\xbb\xbf#' + b'x'*65536 + b'\n' + b'/SYS/@RESHARE "" 0\n'
                           + config.read_bytes()[3:] + b'\n/SYS/@RESHARE "" 0\n')
        other = art / 'other.dat'
        other.write_text('"/PROGRAMS/BOOT PROBE.BIN" wrong 0\n')
        manifest.update({'/SYS/@RESHARE': files['/SYS/@RESHARE'],
                         '/SYS/LAUNCHER': files['/SYS/LAUNCHER'],
                         '/SYS/SETTINGS/AUTORUN.DAT': config, '/SETTINGS/AUTORUN.DAT': other})
    else:
        manifest.update({'/PROGRAMS/LAUNCHER.BIN': files['/PROGRAMS/LAUNCHER.BIN'],
                         '/SETTINGS/AUTORUN.DAT': config})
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
            if len(record) >= 6*32:
                break
            time.sleep(.1)
        else:
            raise ValueError('AUTORUN did not write its final record')
        if original:
            # No /PROGRAMS/RESHARE.BIN is installed here. The viewer needs
            # the first @RESHARE process to have published the shared sheet.
            data = zlib.decompress((ROOT / 'user/reshare/assets/icons32.bgra.z').read_bytes())
            samples = [(i % 32, i // 32, data[4*i:4*i+3][::-1])
                       for i in range(1024) if data[4*i+3] == 255]
            assert len(samples) > 10
            HW['wait_frame'](guest, 'shared-icons', lambda f: all(
                HW['crop'](f, 136+x, 152+y, 1, 1) == rgb for x, y, rgb in samples))
        ui = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop'](guest)
        text = runpy.run_path(str(HERE / 'check-hot-angles.py'))['text']
        if original:
            ui.key('esc')
        ui.click(990, 161)
        ui.click(990, 161)
        HW['wait_frame'](guest, 'system-panel', lambda f: text(f, 424, 229, 'KolibriOS System Panel', paper='dce0e7'))
        ui.click(230, 303)
        name = 'AUTORUN.DAT' if original else 'autorun.dat'
        HW['wait_frame'](guest, 'autorun-editor', lambda f: text(f, 158, 150, name, '000000', 'ffffff'))
    record = FAT['Fat32'](disk.read_bytes()).read('/BOOT.LOG')
    events = [(tick, label.split(b'\0', 1)[0]) for tick, label in struct.iter_unpack('<Q24s', record)]
    assert [event for _, event in events] == [b'wait # child', b'wait done', b'next action', b'', b'wide', b'last'], events
    assert events[1][0] - events[0][0] >= 35, events
    assert events[2][0] >= events[1][0], events
    assert events[3][0] - events[2][0] >= 50, events
    trace = FAT['Fat32'](disk.read_bytes()).read('/BOARD.LOG')[1::2]
    assert b'L: result=-3 /PROGRAMS/MISSING.BIN' in trace, trace[-500:]
    assert long_path.encode() in trace and b'wait # child' not in trace
    print('PASS AUTORUN', 'original' if original else 'native', 'long fields, delays, BOARD and invalid records')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-autorun.', dir='/tmp') as work:
        for name in ('native', 'original'):
            check(Path(work)/name, args.bin_dir.resolve(), name == 'original')
