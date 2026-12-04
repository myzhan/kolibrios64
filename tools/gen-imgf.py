#!/usr/bin/env python3
"""Generate the native Image Filtering implementation from freestanding C."""

import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


ROOT = Path(__file__).resolve().parents[1]
APP = ROOT / 'user/imgf'

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
with tempfile.TemporaryDirectory() as directory:
    scratch = Path(directory)
    for name in ('imgf.c', 'filters.c'):
        shutil.copyfile(APP / name, scratch / name)
    assembly = compile_c(scratch / 'imgf.c', args.clang,
                         extra_flags=('-I' + str(ROOT / 'user/common'),))
    (APP / 'core.inc').write_text(fasm_source(assembly, 'imgf', 'imgf_bss', read_only_tables=True))
