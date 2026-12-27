#!/usr/bin/env python3
"""Run the five original TinyCC examples and exercise tcclib.h in the guest."""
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
SDK = '/KOLIBRIOS/DEVELOP/TCC/'


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
            '/LIB/UNICODE.K64', SDK+'LIB/LIBC.A')
    manifest = {p: f for p, f in files.items() if p in apps or
                p.startswith((SDK+'INCLUDE/', SDK+'EXAMPLES/'))}
    manifest['/API.C'] = HERE / 'ktcc-tcclib.c'
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk, timeout=50)

        def command(cmd, *markers, status=0):
            print(cmd, flush=True)
            run(cmd)
            for text in markers:
                line(text)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        checks = ('descriptor 2', 'tcclib streams OK', 'tcclib modules OK')
        command('tcc -Werror -run /api.c', *checks)
        command('tcc -Werror -MD -o /api.bin /api.c -lc', 'TCC: /api.bin')
        volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        assert (SDK+'LIB/LIBC.A').encode() in volume.read('/API.D').upper().split()
        command('term --exec /api.bin', *checks)
        print('PASS tcclib.h dynamic modules, va_list, anonymous pipes and full-duplex endpoints')
        run_example = 'tcc -run '+SDK.lower()+'examples/'
        command(run_example+'ex1.c', 'Hello World')
        command(run_example+'ex2.c 42 6 7', 'result=42', '6 * 7 = 42')
        command(run_example+'ex2.c 99 1 2', 'Impossible', status=1)
        command(run_example+'ex3.c 12', 'fib(12) = 144')
        command(run_example+'ex4.c', 'width = 1024', 'height = 768', 'depth = 32')
        command(run_example+'ex5.c', 'Hello World')
        print('PASS all five TinyCC C examples')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tcclib.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
