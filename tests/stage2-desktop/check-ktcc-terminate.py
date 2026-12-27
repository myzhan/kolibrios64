#!/usr/bin/env python3
"""Build and run native KTCC process and thread termination in a disposable VM."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']


def check(work, bin_dir):
    files = {
        '/KILLTEST.C': HERE/'ktcc-terminate.c',
    }
    commands = ['-Werror -c /killtest.c -o /killtest.o',
                '/killtest.o -o /killtest.bin', '!/killtest.bin']
    results = suite['run_batch'](work, bin_dir, files, commands)
    for command, (status, output) in zip(commands, results, strict=True):
        assert status == 0, (command, status, output[:1024])
    assert b'KTCC terminate OK' in results[-1][1], results[-1]
    print('PASS KTCC protected main, worker termination, self-exit and stale IDs after slot reuse')
    print('PASS child processes and their workers terminated by PID, TID and global slot')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-stop.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
