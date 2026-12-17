"""Compile the native Libs v2 modules and command-line clients."""
import os
from pathlib import Path
import shutil
import re
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    for name, bss in (('array','image_end'), ('library','image_end'), ('uniq','tool_bss'),
                      ('fs','image_end'), ('du','tool_bss')):
        source=Path(shutil.copy(here / (name + '.c'),tmp))
        asm=compile_c(source,os.getenv('CLANG','clang'),
                      extra_flags=('-I',str(here),'-I',str(here.parent/'common')))
        if bss=='image_end' and re.search(r'\.quad\s+(?!0\b)',asm):
            raise ValueError('Library needs position-independent code')
        code=fasm_source(asm,'v2',bss)
        if bss=='image_end':
            limit=4096 if name in ('library','fs') else 0
            code=code.replace('end virtual',f'assert $ - image_end <= {limit}\nend virtual')
        (here / (name+'.inc')).write_text(code)
