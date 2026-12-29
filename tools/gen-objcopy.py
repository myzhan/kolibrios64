#!/usr/bin/env python3
"""Generate the shared C core of the native objcopy and strip commands."""
import argparse
from pathlib import Path
from native_fasm import compile_c, fasm_source
import shutil
import tempfile

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
parser.add_argument('--check', action='store_true')
args = parser.parse_args()
root = Path(__file__).resolve().parents[1]
app = root / 'user/objcopy'
with tempfile.TemporaryDirectory() as directory:
    work = Path(directory)
    shutil.copyfile(root / 'user/common/coff-tools.h', work / 'coff-tools.h')
    src = Path(shutil.copyfile(app / 'objcopy.c', work / 'objcopy.c'))
    code = compile_c(src, args.clang, extra_flags=('-Werror',))
generated = fasm_source(code, 'objtool', 'object_bss', read_only_tables=True)
target = app / 'core.inc'
if args.check:
    if target.read_text() != generated:
        raise SystemExit('Regenerate user/objcopy/core.inc with tools/gen-objcopy.py')
else:
    target.write_text(generated)
