#!/usr/bin/env python3
"""Compare LP64 hexadecimal conversions and check guest string and stream inputs."""
import argparse
import os
from pathlib import Path
import platform
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
ROOT = suite['ROOT']


def check(work, binary):
    if platform.system() == 'Darwin' or platform.machine().lower() in ('x86_64', 'amd64'):
        arch = ['-arch', 'x86_64'] if platform.system() == 'Darwin' else []
        subprocess.run([os.environ.get('CLANG', 'clang'), *arch, '-O2', '-std=c11',
                        HERE/'ktcc-hexfloat-host.c', '-o', work/'host'], check=True)
        subprocess.run([work/'host'], check=True)
    files = {'/hex.c': HERE/'ktcc-hexfloat.c',
             suite['SDK']+'LIB/LIBC.A': ROOT/'build/user-ktcc/libc.a'}
    commands = ['/hex.c -o /test.bin', '!/test.bin', '/hex.c -lc -o /test.bin', '!/test.bin']
    results = suite['run_batch'](work, binary, files, commands)
    for cmd, (code, output) in zip(commands, results):
        assert code == 0, (cmd, code, output[:300])
        if cmd.startswith('!'):
            assert output == b'hexfloat OK\r\n', output
    print('PASS direct and archived libc, hex rounding, special values and bounded stream scans')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-hexfloat.', dir='/tmp') as tmp:
        check(Path(tmp), parser.parse_args().bin_dir.resolve())
