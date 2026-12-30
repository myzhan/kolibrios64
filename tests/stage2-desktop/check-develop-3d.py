#!/usr/bin/env python3
"""Exercise the six development 3D paths with no short launch aliases."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SETUP = runpy.run_path(str(HERE / 'check-setup.py'))
BUILDER = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
PROGRAMS = ('GLU1', 'GLU2', 'TEXTURES1', 'GEARS', 'INFO3DS', 'INFO3DS_U')


def check(bin_dir):
    files = fixture_manifest(BUILDER, ROOT / 'user/desktop-manifest.json')
    for name in PROGRAMS:
        del files[f'/PROGRAMS/{name}.BIN']
    payload = BUILDER['build_image'](manifest=files, include_roms=False)[0]
    for name in ('glu', 'gears', 'textures1', 'info3ds', 'info3ds-user'):
        with tempfile.TemporaryDirectory(prefix='k64-dev3d.', dir='/tmp') as tmp:
            disk = Path(tmp) / 'disk.img'
            disk.write_bytes(payload)
            art = Path(tmp) / 'desktop'
            test = runpy.run_path(str(HERE / f'check-{name.split("-")[0]}.py'))['check']
            with SETUP['machine'](art, bin_dir, disk, pcie=True, memory=256) as ui:
                base = (ROOT / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
                i = 4 * (213 * 1024 + 113)
                bg = tuple(base[i:i+3][::-1])
                ui.wait('desktop ready', lambda f: SETUP['DESKTOP']['pixels'](f, [(113,213)]) == (bg,))
                if name.startswith('info3ds'):
                    test(art, name == 'info3ds-user', disk, original=True)
                else:
                    test(art, original=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    check(parser.parse_args().bin_dir.resolve())
