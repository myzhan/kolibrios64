#!/usr/bin/env python3
"""Boot three original emulator paths and DGEN_OPEN without short aliases."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
machine = runpy.run_path(str(HERE / 'check-setup.py'))['machine']
dgen = runpy.run_path(str(HERE / 'check-dgen.py'))
e80 = runpy.run_path(str(HERE / 'check-e80.py'))


def check_chip8(ui):
    # The first draw sets cell 0. After a key, XOR clears it and sets cell 1.
    dgen['run_command'](ui, '/kolibrios/emul/chip8/chip8 /input.ch8')

    def cells(first, second):
        def matches(rgb):
            for left, top in ((192, 224), (320, 344)):
                start = 3 * ((top + 4) * 1024 + left)
                if rgb[start:start+60] == first*10 + second*10:
                    return True
            return False
        return matches

    on, off = bytes.fromhex('ade8f4'), bytes(3)
    ui.wait('CHIP-8 draws before FX0A', cells(on, off))
    ui.key('1')
    ui.wait('CHIP-8 resumes after key and XORs sprite', cells(off, on))
    print('PASS CHIP-8 input, XOR and cell expansion')


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    for name in ('DGEN', 'DGEN_OPEN', 'WRAP_OPEN', 'CHIP8'):
        manifest.pop(f'/PROGRAMS/{name}.BIN', None)
    program = work / 'input.ch8'
    program.write_bytes(bytes.fromhex('6000 6100 a212 d011 f20a d011 7001 d011 1210 80'))
    manifest['/INPUT.CH8'] = program
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with machine(work / 'chip8', bin_dir, disk, memory=256) as ui:
        check_chip8(ui)
    with machine(work / 'dgen', bin_dir, disk, memory=256):
        dgen['check'](work / 'dgen', disk, original=True)
    disk = e80['prepare'](work, original=True)
    with machine(work / 'e80', bin_dir, disk, memory=256):
        e80['check'](work / 'e80', original=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-emulators.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
