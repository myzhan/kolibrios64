#!/usr/bin/env python3
"""Translate the freestanding C Gears client to an include for fasm2."""
import argparse
from pathlib import Path
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source


def generate(clang):
    with tempfile.TemporaryDirectory(prefix='gears-c.') as temp:
        work = Path(temp)
        for filename in ('gcc.c', 'gcc-fps.c'):
            (work/filename).write_bytes((HERE/filename).read_bytes())
        assembly = compile_c(work/'gcc.c', clang, extra_flags=('-Wall', '-Wextra', '-Werror'))
    source = fasm_source(assembly, 'gcc_gears', 'gear_data_end')
    return source.removesuffix('end virtual\n') + 'assert $ <= 0x1007fc000\nend virtual\n'


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    path = HERE/'gcc.inc'
    code = generate(args.clang)
    if args.check:
        if not path.is_file() or path.read_text() != code:
            raise SystemExit('Regenerate user/gears/gcc.inc using build-gcc.py')
    else:
        path.write_text(code)
