#!/usr/bin/env python3
"""Compile the original FoxHunt translation unit with its native all.h bindings."""

import argparse
import os
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source

APP = Path(__file__).resolve().parents[1]/'user/foxhunt'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang',default=os.getenv('CLANG','clang'))
    parser.add_argument('--original',type=Path,help='verify the upstream game and globals byte for byte')
    parser.add_argument('--check',action='store_true',help='check the generated include without rewriting it')
    args = parser.parse_args()
    if args.original:
        for name in ('foxhunt.c','globals.h'):
            if (args.original/name).read_bytes() != (APP/name).read_bytes():
                parser.error(f'{name} differs from {args.original}')
    with tempfile.TemporaryDirectory() as directory:
        src = Path(shutil.copy(APP/'foxhunt.c', directory))
        assembly = compile_c(src,args.clang,extra_flags=('-I'+str(APP),'-fno-strict-aliasing',
                                                         '-Wno-pointer-sign','-mno-sse','-mno-sse2'))
    text = fasm_source(assembly,'foxhunt','0x100600000')
    output = APP/'core.inc'
    if args.check:
        if output.read_text() != text:
            parser.error('regenerate user/foxhunt/core.inc')
    else:
        output.write_text(text)


if __name__=='__main__':
    main()
