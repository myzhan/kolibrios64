#!/usr/bin/env python3
"""Check STR_DOUBLE conversion against host float and double representations."""
import argparse
import os
from pathlib import Path
import platform
import subprocess
import tempfile

APP = Path(__file__).resolve().parents[2] / 'user/str_double'


def check(assembler):
    with tempfile.TemporaryDirectory(prefix='k64-str_double.') as tmp:
        code = Path(tmp) / 'convert.bin'
        test = Path(tmp) / 'check'
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", 'check-convert.asm', code],
                       cwd=APP, check=True)
        arch = ['-arch', 'x86_64'] if platform.system() == 'Darwin' else []
        subprocess.run([os.environ.get('CLANG', 'clang'), *arch, '-O2',
                        '-fsanitize=address,undefined', '-fno-sanitize-recover=all',
                        'check.c', '-o', test], cwd=APP, check=True)
        subprocess.run([test, code], cwd=APP, check=True)
    print('PASS STR_DOUBLE decimal conversion, bit patterns and special values')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler', type=Path)
    check(parser.parse_args().assembler.resolve())
