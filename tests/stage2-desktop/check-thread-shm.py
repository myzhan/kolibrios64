#!/usr/bin/env python3
"""Run KTCC-style named memory tests including foreign worker exit."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
runner = runpy.run_path(str(HERE / 'check-mutex.py'))


def check(work, bin_dir, cpus):
    runner['check'](work, bin_dir, cpus, 'thread-shm')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=runner['ROOT'] / 'build/fasm2')
    parser.add_argument('--cpus', type=int, default=4)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-thread-shm.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.cpus)
