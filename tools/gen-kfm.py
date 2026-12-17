#!/usr/bin/env python3
"""Compile the native Classic KFM implementation for fasm2."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source

APP = Path(__file__).resolve().parents[1] / 'user/kfm'

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
with tempfile.TemporaryDirectory() as directory:
    source = Path(directory) / 'kfm.c'
    shutil.copyfile(APP / source.name, source)
    output = fasm_source(compile_c(source, args.clang, extra_flags=('-I'+str(APP),)), 'kfm', 'kfm_bss', read_only_tables=True)
    (APP / 'core.inc').write_text(output.replace('end virtual\n', 'assert $ <= 0x1007ef000\nend virtual\n'))
