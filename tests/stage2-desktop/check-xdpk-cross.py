#!/usr/bin/env python3
"""Build the upstream 32-bit XD Pascal cross-compiler as a native 64-bit app."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
XP = '/KOLIBRIOS/DEVELOP/XDPASCAL/'
EXAMPLES = XP+'PROJECTS2025/'


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/XDPKC.BIN',
             XP+'UNITS/SYSUTILS.PAS', XP+'UNITS/SYSTEM.PAS', EXAMPLES+'HELLO.PAS')
    manifest = {p: files[p] for p in paths}
    for unit in ('XDPK', 'SCANNER', 'PARSER', 'COMMON', 'CODEGEN', 'LINKER'):
        path = EXAMPLES+'COMPILER/'+unit+'.PAS'
        manifest[path] = files[path]
    cross = XP+'CROSS.KEX'
    hello = EXAMPLES+'HELLO.PAS'
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)

        def finish(code):
            line(f'[Program exited] Status {code}')
            ui.key('esc')

        def read(path):
            return ktcc['Fat32'](disk.read_bytes(), long_names=True).read(path)

        run(f'xdpkc {EXAMPLES}compiler/xdpk.pas -o {cross}'.lower())
        line('XDPK: '+cross.lower())
        finish(0)
        assert read(cross)[:8] == b'K64APP01'
        print('PASS native x86-64 build of the six Pascal compiler sources')
        run('term --exec '+cross.lower())
        line('XD Pascal for KolibriOS 0.12')
        line('Usage: xdpk <file.pas>')
        finish(1)
        print('PASS cross-compiler startup and usage')
        run(f'term --exec {cross} {hello}'.lower())
        line('Complete. Code size:')
        finish(0)
        image = read(EXAMPLES+'HELLO.KEX')
        magic, version, entry, end, memory, stack, cmd, path = struct.unpack_from('<8s7I', image)
        assert magic == b'MENUET01' and version == 1
        assert 36 <= entry < end == len(image) <= path < cmd < stack == memory
        assert b'Hello, World!' in image
        print('PASS upstream compiler emitted a 32-bit MENUET01 image for hello.pas')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xdpk-cross.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
