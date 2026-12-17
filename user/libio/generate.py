"""Regenerate the native LibIO library and client."""
import os
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    for name, dest in (('library', 'library'), ('fileio', 'core')):
        source = Path(shutil.copy(here / (name + '.c'), tmp))
        assembly = compile_c(source, os.getenv('CLANG', 'clang'),
                             extra_flags=('-I', str(here), '-I', str(here.parent / 'common'), '-fno-jump-tables'))
        if name == 'library':
            if '.quad' in assembly or '.bss' in assembly:
                raise ValueError('Expected read-only, position-independent code')
            code = fasm_source(assembly, 'libio', '0').split('virtual at 0')[0]
        else:
            code = fasm_source(assembly, 'cli', 'tool_bss')
        (here / (dest + '.inc')).write_text(code)
