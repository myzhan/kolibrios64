#!/usr/bin/env python3
"""Compile the TmpDisk example and exercise its native driver in a second client."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    files = {p.upper(): f for p, f in files.items()}
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p
                or p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN')}
    manifest['/SYS/DRIVERS/tmpdisk.sys'] = files['/SYS/DRIVERS/TMPDISK.SYS']
    manifest['/D.C'] = files['/KOLIBRIOS/DEVELOP/TCC/SAMPLES/TMPDISK_WORK.C']
    manifest['/T.C'] = HERE / 'ktcc-tmpdisk.c'
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        for stem, expected in [('d', 'TmpDisk operation completed successfully'),
                               ('t', 'TmpDisk IOCTL OK')]:
            run(f'tcc -o /{stem}.bin /{stem}.c')
            line(f'TCC: /{stem}.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            run(f'term --exec /{stem}.bin')
            line(expected)
            line('[Program exited] Status 0')
            ui.key('esc')
            print('PASS', expected)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktdisk.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
