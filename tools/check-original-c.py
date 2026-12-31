#!/usr/bin/env python3
"""Compare the shipped SDK inputs with the reference source tree, byte for byte."""
import argparse
import json
from pathlib import Path
import runpy

ROOT = Path(__file__).resolve().parents[1]
SDK = '/KOLIBRIOS/DEVELOP/TCC/'
# Only original inputs belong here. Bindings for Menuet, direct syscalls and
# old runtime headers live beside these files and are tested by compilation.
ORIGINALS = (
    ('other/PasswordGen', '', 'passwordgen.c'),
    ('other/graph/branches/tcc_current', 'graph/', 'main.c func.c parser.c func.h parser.h'),
    ('games/2048', '2048/', 'board.c board.h cell.c cell.h config.c config.h defines.c defines.h '
                            'game.c game.h main.c paint.c paint.h rect.c rect.h'),
    ('games/foxhunt', 'foxhunt/', 'foxhunt.c globals.h'),
    ('games/flpybird', 'flpybird/', 'flpybird.c images.h'),
)


def check(upstream, ramdisk):
    manifest = json.loads((ROOT/'user/desktop-manifest.json').read_text())
    read = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))['Fat32']
    disk = read(ramdisk.read_bytes(), long_names=True)
    total = 0
    for directory, folder, names in ORIGINALS:
        for name in names.split():
            path = SDK+(folder+name).upper()
            original = (upstream/'programs'/directory/name).read_bytes()
            if (ROOT/manifest[path]).read_bytes() != original:
                raise ValueError(f'Local source differs from {directory}/{name}')
            if disk.read(path) != original:
                raise ValueError(f'Packaged source differs at {path}')
            total += 1
        print('PASS', directory, len(names.split()), 'original files')
    print('PASS', total, 'unchanged C and header files in the desktop SDK')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--upstream', type=Path, default=ROOT.parent/'kolibrios')
    p.add_argument('--ramdisk', type=Path, default=ROOT/'build/fs-v1/disk-desktop.img')
    args = p.parse_args()
    check(args.upstream, args.ramdisk)
