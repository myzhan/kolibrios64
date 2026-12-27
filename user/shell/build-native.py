#!/usr/bin/env python3
"""Compile the native C interpreter shared by Shell and CMD for fasm2."""
import argparse
from pathlib import Path
import shutil
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source


def generate(clang):
    with tempfile.TemporaryDirectory(prefix='k64-shell.') as directory:
        work = Path(directory)
        for name in ('shell.c', 'path.c', 'echo.c', 'script.c', 'process.c', 'list.c', 'program.c', 'files.c', 'system.c'):
            (work/name).write_bytes((HERE/name).read_bytes())
        asm = compile_c(work/'shell.c', clang, extra_flags=('-Wall', '-Wextra', '-Werror'))
    # The CMD child flag occupies the first byte after the common workspace.
    source = fasm_source(asm, 'shell', '(shell_common_end + 16) and -16')
    return source.removesuffix('end virtual\n') + 'assert $ <= 0x1007fc000\nend virtual\n'


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    default = shutil.which('clang-18') or shutil.which('clang-18', path='/opt/homebrew/opt/llvm@18/bin')
    parser.add_argument('--clang', default=default or 'clang')
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    output = HERE/'native.inc'
    code = generate(args.clang)
    if args.check:
        if not output.is_file() or output.read_text() != code:
            raise SystemExit('Regenerate user/shell/native.inc using build-native.py')
    else:
        output.write_text(code)
