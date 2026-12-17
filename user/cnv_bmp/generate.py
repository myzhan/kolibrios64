"""Generate native assembly for zSea's BMP plugin and converter."""
from pathlib import Path
import os
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    for name in ('cnv_bmp', 'bmp2raw'):
        src = Path(shutil.copy(here / (name + '.c'), tmp))
        asm = compile_c(src, os.getenv('CLANG', 'clang'),
                        extra_flags=('-I', str(here.parent / 'common')))
        code = fasm_source(asm, 'bmp', 'tool_bss')
        if name == 'cnv_bmp':
            code = code.removesuffix('virtual at tool_bss\n\nend virtual\n')
            if '.quad' in asm or 'tool_bss' in code:
                raise ValueError('BMP plugin must remain stateless and position independent')
        (here / (name + '.inc')).write_text(code)
