#!/usr/bin/env python3
"""Check thread and process directory inheritance and encoded relative I/O."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
paths = runpy.run_path(str(HERE / 'check-path-encoding.py'))
ROOT = paths['ROOT']


def check(work, bin_dir):
    volume = paths['run_probe'](work, bin_dir, 'current-dir-probe.asm',
                                ('/Ё/文😀/CHILD.BIN',))
    assert volume.read('/Ё/文😀/MAIN.TXT') == b'DATA'
    assert volume.read('/Ё/WORKER.TXT') == b'DATA'
    assert volume.read('/CHILD.TXT') == b'DATA'
    print('PASS 30.1/2/4/5 current directory encodings, bounded reads, relative I/O, worker and child inheritance')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cwd.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
