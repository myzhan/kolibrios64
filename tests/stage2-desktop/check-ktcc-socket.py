#!/usr/bin/env python3
"""Compile a relocatable KTCC client and exercise sockets without a NIC."""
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


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or
                p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
                      '/LIB/NETWORK.K64')}
    manifest['/S.C'] = HERE/'ktcc-socket.c'
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        for command, target in [('tcc -Werror -c /s.c', '/s.o'), ('tcc /s.o -o /s.bin', '/s.bin')]:
            run(command)
            line('TCC: '+target)
            line('[Program exited] Status 0')
            ui.key('esc')
        run('term --exec /s.bin')
        for case in ('resolver', 'pairs', 'datagrams', 'nonblocking', 'streams'):
            line(case+' OK')
            print('PASS guest KTCC', case)
        line('[Program exited] Status 0')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-socket.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
