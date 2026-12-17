#!/usr/bin/env python3
"""Exercise MENU.DAT parsing and run the native launcher with simulated events."""
import argparse
import os
from pathlib import Path
import platform
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
MENU = ROOT / 'user/menu'


def check(assembler):
    compiler = os.environ.get('CLANG', 'clang')
    with tempfile.TemporaryDirectory(prefix='k64-menu.') as folder:
        tmp = Path(folder)
        def run(*argv):
            subprocess.run(argv, check=True, cwd=MENU)

        run(compiler, '-O2', '-fsanitize=address,undefined', '-fno-sanitize-recover=all',
            'check.c', '-o', tmp / 'parser')
        run(tmp / 'parser')
        run(assembler, "-iInclude 'fasm2.inc'", 'check-events.asm', tmp / 'launcher.bin')
        arch = ['-arch', 'x86_64'] if platform.system() == 'Darwin' else []
        run(compiler, *arch, '-O2', 'check-events.c', '-o', tmp / 'events')
        run(tmp / 'events', tmp / 'launcher.bin')
    print('PASS MENU.DAT navigation, clipping, shape hit testing, Escape and focus loss')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler', type=Path)
    check(parser.parse_args().assembler.resolve())
