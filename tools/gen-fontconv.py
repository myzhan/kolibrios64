#!/usr/bin/env python3
"""Compile the installed K64 converter using the SDK's original convert.c."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
parser.add_argument('--check', action='store_true')
args = parser.parse_args()
user = Path(__file__).resolve().parents[1]/'user'
with tempfile.TemporaryDirectory() as directory:
    work = Path(directory)
    for name in ('fontconv/fontconv.c', 'common/coff-tools.h', 'font_conv/upstream/convert.c'):
        (work/name).parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(user/name, work/name)
    shutil.copytree(user/'fontconv/k64', work/'fontconv/k64')
    code = compile_c(work/'fontconv/fontconv.c', args.clang, extra_flags=('-Ik64', '-Werror'))
generated = fasm_source(code, 'fontconv', '0x100600000', initialized_data=True)
target = user/'fontconv/core.inc'
if args.check:
    if target.read_text() != generated:
        raise SystemExit('Regenerate user/fontconv/core.inc with tools/gen-fontconv.py')
else:
    target.write_text(generated)
