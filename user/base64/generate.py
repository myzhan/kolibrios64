"""Compile the native Base64 library and its command line client."""
import os
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    clang = os.getenv('CLANG', 'clang')
    for name, dest in (('library', 'library'), ('base64', 'core')):
        source = Path(shutil.copy(here / (name + '.c'), tmp))
        asm = compile_c(source, clang, extra_flags=('-I', str(here), '-I', str(here.parent / 'common')))
        if name == 'library':
            if '.quad' in asm or '.bss' in asm:
                raise ValueError('Expected read-only, position-independent code')
            code = fasm_source(asm, 'b64', '0').split('virtual at 0')[0]
        else:
            code = fasm_source(asm, 'cli', 'tool_bss')
        (here / (dest + '.inc')).write_text(code)
