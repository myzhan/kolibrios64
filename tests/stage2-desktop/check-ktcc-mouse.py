#!/usr/bin/env python3
"""Compile a guest pointer client, compare rendered cursors and mix USB input."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, builder, fat, setup = (suite[name] for name in ('ROOT', 'builder', 'fat', 'setup'))
cursor = runpy.run_path(str(HERE/'check-cursor-load.py'))
caption = setup['RUNTIME']['caption_at']


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in paths}
    manifest['/M.C'] = HERE/'ktcc-mouse.c'
    cur, expected = cursor['fixture'](32)
    manifest['/A.CUR'] = work/'a.cur'
    manifest['/A.CUR'].write_bytes(cur)
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = suite['ktcc']['compiler_session'](art, disk)
        run('tcc -Werror -o /m.bin /m.c')
        line('TCC: /m.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        run('/m.bin')

        def state(title, pattern=None):
            def visible(frame):
                if not caption(frame, title, 108, 104, True):
                    return False
                if pattern is None:
                    return True
                x, y, rgb = pattern
                start = 3 * ((210-y)*1024 + 240-x)
                return b''.join(frame[i:i+96] for i in
                                range(start, start+32*3072, 3072)) == rgb
            try:
                ui.wait(title, visible)
            except Exception:
                try:
                    data = fat['Fat32'](disk.read_bytes(), long_names=True).read('/FAIL.DAT')
                except fat['Fat32Error']:
                    data = None
                if data and len(data)==12:
                    step = int.from_bytes(data[4:8], 'little')
                    value = int.from_bytes(data[8:], 'little')
                    raise AssertionError(f'wheel step {step}, read {value:#010x}')
                if data:
                    raise AssertionError(f"ktcc-mouse.c failed on line {int.from_bytes(data, 'little')}")
                raise

        # Wait until the launcher's final USB motion has completed.
        state('Ready')
        ui.key('p')
        state('File', expected)
        ui.key('m')
        state('Memory', expected)
        ui.key('r')
        state('Raw', (5, 9, bytes.fromhex('12c4a7') * 1024))
        ui.key('d')
        state('Arrow', cursor['arrow']())
        print('PASS KTCC mouse settings, CUR file, memory, raw hotspots and stale handles')
        # QEMU HMP's Z axis is positive up. The guest ABI is positive down.
        for delta, title in ((-1, 'WheelDown'), (1, 'WheelUp')):
            setup['RUNTIME']['monitor'](art, f'mouse_move 0 0 {delta}')
            state(title)
        print('PASS pointer centering, both vertical wheel directions and consume-on-read')
        setup['RUNTIME']['monitor'](art, 'mouse_button 1')
        state('USB')
        setup['RUNTIME']['monitor'](art, 'mouse_button 0')
        state('Cancel')
        ui.key('esc')
        state('Passed')
        print('PASS KTCC synthetic button isolation, USB merge and Escape release')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktmouse.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
