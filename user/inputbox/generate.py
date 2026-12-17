"""Regenerate the native InputBox library and client."""
import os
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    for name, dest in (('library', 'library'), ('client', 'client')):
        source = Path(shutil.copy(here / (name + '.c'), tmp))
        assembly = compile_c(source, os.getenv('CLANG', 'clang'),
                             extra_flags=('-I', str(here), '-I', str(here.parent / 'common')))
        if '.quad' in assembly:
            raise ValueError('Expected position-independent code')
        base = 'image_end' if name=='library' else '0x100600000'
        code = fasm_source(assembly, 'ib', base)
        code = code.replace('end virtual', 'assert $ - ' + base + ' <= 4096\nend virtual')
        (here / (dest + '.inc')).write_text(code)
