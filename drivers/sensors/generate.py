"""Compile the original k10temp channel code and native x86-64 service."""
import argparse
import os
from pathlib import Path
import shutil
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source


def generate(work, clang):
    original = (HERE/'upstream/k10temp.c').read_bytes()
    first = original.index(b'#define K10TEMP_NA ')
    end = original.index(b'int __stdcall service_proc(', first)
    (work/'channels.h').write_bytes(original[first:end])
    source = work/'k10temp.c'
    shutil.copyfile(HERE/source.name, source)
    asm = compile_c(source, clang, extra_flags=('-fno-strict-aliasing','-Werror'))
    return fasm_source(asm, 'thermal64', 'driver_bss')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default=os.environ.get('CLANG','clang'))
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        text = generate(Path(tmp), args.clang)
    output = HERE/'k10temp.inc'
    if args.check:
        if output.read_text() != text:
            raise SystemExit('Stale k10temp.inc')
    else:
        output.write_text(text)
