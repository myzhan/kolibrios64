#!/usr/bin/env python3
"""Run MTDBG's offline commands with the real x86-64 expression parser."""
import argparse
import os
from pathlib import Path
import platform
import subprocess
import tempfile

APP = Path(__file__).resolve().parents[2] / 'user/mtdbg'


def check(assembler):
    with tempfile.TemporaryDirectory(prefix='k64-mtdbg.') as tmp:
        code = Path(tmp) / 'parser.bin'
        test = Path(tmp) / 'check'
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", 'check-parser.asm', code],
                       cwd=APP, check=True)
        arch = ['-arch', 'x86_64'] if platform.system() == 'Darwin' else []
        subprocess.run([os.environ.get('CLANG', 'clang'), *arch, '-O2',
                        '-fsanitize=address,undefined', '-fno-sanitize-recover=all',
                        'check.c', '-o', test], cwd=APP, check=True)
        subprocess.run([test, code], cwd=APP, check=True)
    print('PASS MTDBG image validation, symbols, 64-bit expressions, paging and command history')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler', type=Path)
    check(parser.parse_args().assembler.resolve())
