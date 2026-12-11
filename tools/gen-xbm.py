#!/usr/bin/env python3
"""Regenerate KIV's freestanding native XBM decoder."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source

APP = Path(__file__).resolve().parents[1] / 'user/kiv'

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
with tempfile.TemporaryDirectory() as folder:
    source = Path(folder) / 'xbm.c'
    shutil.copyfile(APP / source.name, source)
    assembly = compile_c(source, args.clang, extra_flags=('-I' + str(APP.parent / 'common'),))
    code, storage = fasm_source(assembly, 'xbm', '0').rsplit('virtual at 0\n', 1)
    if storage.strip() != 'end virtual':
        raise ValueError('XBM decoder emitted writable globals')
    (APP / 'xbm.inc').write_text(code)
