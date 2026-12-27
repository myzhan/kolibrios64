#!/usr/bin/env python3
"""Check the KTCC BGR24 map and background services in both link modes."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
caption = setup['RUNTIME']['caption_at']
pixels = setup['DESKTOP']['pixels']
LIB = '/KOLIBRIOS/DEVELOP/TCC/LIB/'


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', LIB+'LIBC.A')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in paths}
    manifest['/CRT.O'] = files[LIB+'CRT0.O']
    manifest['/B.C'] = HERE/'ktcc-background.c'
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        # Pick points in four quadrants whose parities invert both axes
        # of the 2x2 tile, away from the panel, cursor and app window.
        points = [(301, 219), (700, 219), (301, 566), (700, 566)]
        colors = ((220, 49, 69), (35, 118, 201), (102, 85, 184), (234, 183, 22))

        def state(title, expected):
            def visible(frame):
                if caption(frame, 'FAIL ', 418, 308):
                    for i in range(1, 200):
                        if caption(frame, f'FAIL {i} ', 418, 308):
                            raise AssertionError(f'ktcc-background.c:{i}')
                    raise AssertionError('guest background assertion failed')
                return caption(frame, title, 418, 308) and pixels(frame, points) == expected
            ui.wait(title, visible)

        for name, flags in [('embedded', '/b.c'), ('libc.a', '-nostdlib /crt.o /b.c -lc')]:
            run(f'tcc -Werror {flags} -o /b.bin')
            line('TCC: /b.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            run('/b.bin')
            state('Pave', colors[::-1])
            ui.key('s')
            state('Stretch', colors)
            ui.key('p')
            state('Pave', colors[::-1])
            ui.key('q')
            ui.wait('closed', lambda f: not caption(f, 'Pave', 418, 308))
            print('PASS', name, 'KTCC BGR24 mapping, owner, writeback, strip, damage, tile and stretch')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktbackground.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
