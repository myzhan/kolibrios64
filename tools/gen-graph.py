#!/usr/bin/env python3
"""Compile the stock KolibriOS TCC Graph with the freestanding K64 adapter."""
import argparse
import os
from pathlib import Path
import tempfile

from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT/'user/graph'
# kolibrios 8d5545ae78b17a01ba5580f8ea35e7a8e899e357, unchanged CP1251/CRLF.
STOCK = Path('programs/other/graph/branches/tcc_current')


def generate(clang):
    with tempfile.TemporaryDirectory() as folder:
        source = Path(folder)/'graph.c'
        source.write_text('#include "compat.c"\n')
        assembly = compile_c(source, clang, extra_flags=(
            '-std=c11', '-nostdinc', '-I'+str(APP), '-I'+str(APP/'compat'),
            '-I'+str(ROOT/'user/ktcc/include'), '-Wno-invalid-source-encoding',
            '-Wno-deprecated-non-prototype', '-fvisibility=hidden'))
    return fasm_source(assembly, 'graph', 'graph_bss', initialized_data=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default=os.getenv('CLANG','clang'))
    parser.add_argument('--upstream', type=Path, help='compare vendored C and headers to this KolibriOS tree')
    parser.add_argument('--check', action='store_true', help='fail if the generated include is stale')
    args = parser.parse_args()
    if args.upstream:
        for name in ('main.c','func.c','func.h','parser.c','parser.h'):
            if (args.upstream/STOCK/name).read_bytes() != (APP/'tcc_current'/name).read_bytes():
                raise SystemExit('Graph source mismatch: '+name)
    target = APP/'tcc.inc'
    code = generate(args.clang)
    if args.check:
        if target.read_text()!=code:
            raise SystemExit('Graph include needs regeneration')
    else:
        target.write_text(code)
