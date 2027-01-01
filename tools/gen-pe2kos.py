#!/usr/bin/env python3
"""Compile both original pe2kos C++ variants and the K64 PE32+ adapter."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
parser.add_argument('--check', action='store_true')
args = parser.parse_args()
root = Path(__file__).resolve().parents[1]
app = root / 'user/pe2kos'
with tempfile.TemporaryDirectory() as tmp:
    src = Path(tmp) / 'pe2kos'
    src.mkdir()
    shutil.copyfile(app/'port.cpp', src/'port.cpp')
    for directory in ('k64', 'upstream'):
        shutil.copytree(app/directory, src/directory)
    common = src.parent / 'common'
    common.mkdir()
    for name in ('coff-tools.h', 'file-ops.h'):
        shutil.copyfile(root/'user/common'/name, common/name)
    code = compile_c(src/'port.cpp', args.clang, extra_flags=(
        '-Ik64', '-fms-extensions', '-fno-strict-aliasing', '-Werror', '-Wno-pragma-pack'))
generated = fasm_source(code, 'pe2kos', 'tool_bss')
target = app/'core.inc'
if args.check:
    if target.read_text() != generated:
        raise SystemExit('Regenerate user/pe2kos/core.inc with tools/gen-pe2kos.py')
else:
    target.write_text(generated)
