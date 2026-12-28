#!/usr/bin/env python3
"""Exercise LibImg scaling via the guest header, static library and shared module."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT / 'user/desktop-manifest.json')
    extra = {p: files[p] for p in (SDK + 'LIB/LIBIMG.A', SDK + 'LIB/LIBIMG.DEF', '/LIB/LIBIMG.K64')}
    extra['/S.C'] = HERE / 'ktcc-img-scale.c'
    commands = []
    for name, options in [('i', ''), ('a', '-DK64_LIBIMG_EXTERNAL -limg'),
                          ('d', '-DK64_LIBIMG_EXTERNAL -DSHARED -llibimg')]:
        commands.extend([f'-Werror -o /{name}.bin /s.c {options}'.rstrip(), f'!/{name}.bin'])
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for cmd, (status, output) in zip(commands, results):
        if status or (cmd.startswith('!') and b'PASS img_scale' not in output):
            raise AssertionError((cmd, status, output[:512]))
    print('PASS KTCC LibImg inline/static/shared crop, tile, integer, aspect fits, gray, animation and errors')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='ktcc-img-scale-') as folder:
        check(Path(folder), args.bin_dir.resolve())
