#!/usr/bin/env python3
"""Build a KTCC keyboard client in the guest and drive it through USB HID."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, builder, fat = (suite[name] for name in ('ROOT', 'builder', 'fat'))
LIB = suite['SDK']+'LIB/'


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', LIB+'LIBC.A')
    manifest = {p: f for p, f in files.items() if p in apps or '/TCC/INCLUDE/' in p}
    manifest['/KEY.C'] = HERE/'ktcc-keyboard.c'
    manifest['/CRT.O'] = files[LIB+'CRT0.O']
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])

    def stage(target):
        deadline = time.monotonic() + 25
        step = key = 0
        while time.monotonic() < deadline:
            time.sleep(.15)
            try:
                data = fat['Fat32'](disk.read_bytes(), long_names=True).read('/KEYS.DAT')
            except fat['Fat32Error']:
                continue
            if len(data) != 8:
                continue
            step, key = struct.unpack('<iI', data)
            if step < 0:
                raise AssertionError(f'ktcc-keyboard.c:{-step} failed, last key {key:#010x}')
            if step == target:
                return
        raise TimeoutError(f'waiting for stage {target}, saw {step} with key {key:#010x}')

    art = work/'vm'
    with suite['setup']['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = suite['ktcc']['compiler_session'](art, disk)
        for mode, args in [('embedded', '/key.c'), ('libc.a', '-nostdlib /crt.o /key.c -lc')]:
            run(f'tcc -Werror -o /key.bin {args}')
            line('TCC: /key.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            run('/key.bin')
            for index, keys in enumerate((('a', 'shift-a', 'alt-a', 'ctrl-b'),
                                          ('b', 'up'), ('ctrl_r-f6', 'f7')), 1):
                stage(index)
                for key in keys:
                    ui.key(key)
            stage(4)
            print('PASS', mode, 'KTCC layout tables, independent languages, USB ASCII,')
            print('     thread-local Set 1 E0 make/break and background hotkey snapshots')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-keys.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
