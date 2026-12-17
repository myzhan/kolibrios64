#!/usr/bin/env python3
"""Run 70.12/80.12 against read-only EXT2 and EXT4 volumes."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
paths = runpy.run_path(str(HERE / 'check-path-encoding.py'))
ext = runpy.run_path(str(HERE / 'check-ext.py'))


def check(work, bin_dir):
    volumes = [work / 'ext2.img', work / 'ext4.img']
    for large, image in enumerate(volumes):
        image.write_bytes(ext['make_ext'](bool(large))[0])
    paths['run_probe'](work, bin_dir, 'readlink-probe.asm', readonly_media=volumes)
    print('PASS 70.12/80.12 read-only EXT2/4 inline and block symlinks, truncation, errors')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=paths['ROOT'] / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-readlink.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
