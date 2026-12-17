"""Generate the native zSea BMP plugin adapter."""
from pathlib import Path
import os
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    src = Path(shutil.copy(here / 'bmp.c', tmp))
    asm = compile_c(src, os.getenv('CLANG', 'clang'),
                    extra_flags=('-I', str(here.parent / 'common')))
    code = fasm_source(asm, 'zsea_bmp', '0')
    code = code.removesuffix('virtual at 0\n\nend virtual\n')
    if 'virtual at' in code:
        raise ValueError('BMP adapter must not introduce writable globals')
    (here / 'bmp.inc').write_text(code)
