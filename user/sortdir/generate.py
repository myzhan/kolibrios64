"""Translate the native SortDir client into a checked-in fasm2 include."""
import os
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    src = Path(shutil.copy(here / 'sortdir.c', tmp))
    asm = compile_c(src, os.getenv('CLANG', 'clang'), extra_flags=('-I', str(here.parent / 'common')))
    (here / 'core.inc').write_text(fasm_source(asm, 'cli', 'tool_bss'))

# This freestanding code is shared by the position-independent library and
# by viewers running from minimal FAT32 volumes without the library.
with tempfile.TemporaryDirectory() as tmp:
    src = Path(shutil.copy(here / 'utf8.c', tmp))
    asm = compile_c(src, os.getenv('CLANG', 'clang'), extra_flags=('-I', str(here),))
    (here / 'utf8.inc').write_text(fasm_source(asm, 'sortu', '0'))
