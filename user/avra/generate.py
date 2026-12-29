#!/usr/bin/env python3
"""Generate the freestanding AVR assembler's fasm2 include."""
import argparse
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang-18')
parser.add_argument('--check', action='store_true')
args = parser.parse_args()
with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    shutil.copytree(here/'src', work/'src')
    for file in (here/'avra.c', here/'runtime.h', here.parent/'common/coff-tools.h'):
        shutil.copy(file, work)
    asm = compile_c(work/'avra.c', args.clang, extra_flags=['-fwrapv'])
text = fasm_source(asm, 'avra', 'tool_bss', read_only_tables=True, literal_chunk=64)
dest = here/'core.inc'
if args.check:
    if dest.read_text() != text:
        parser.error('stale user/avra/core.inc')
else:
    dest.write_text(text)
