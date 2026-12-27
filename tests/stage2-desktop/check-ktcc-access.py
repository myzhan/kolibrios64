#!/usr/bin/env python3
"""Exercise KTCC system access flags and PCI enumeration on a QEMU host bridge."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']


def check(work, bin_dir):
    extra = {
        '/ACC.C': HERE/'ktcc-access.c',
    }
    commands = ['-Werror -o /acc.bin /acc.c', '!/acc.bin']
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for command, (status, output) in zip(commands, results, strict=True):
        assert status == 0, (command, status, output)
    assert b'Access restored' in results[-1][1], results[-1]
    print('PASS KTCC LBA flag, PCI enumeration and configuration read gate, settings restoration')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-access.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
