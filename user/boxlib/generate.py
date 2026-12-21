"""Regenerate the native BoxLib code with Clang and fasm2 syntax."""
import os
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    source = Path(shutil.copy(here / 'library.c', tmp))
    assembly = compile_c(source, os.getenv('CLANG', 'clang'),
                         extra_flags=('-I', str(here), '-mno-sse', '-mno-sse2'))
    if '.quad' in assembly or '.bss' in assembly:
        raise ValueError('Expected read-only position-independent code')
    code = fasm_source(assembly, 'boxlib', '0').split('virtual at 0')[0]
    (here / 'library.inc').write_text(code)
