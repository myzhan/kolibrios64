"""Regenerate the K64LIB03 streaming decoder from freestanding C."""
import os
from pathlib import Path
import re
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    src = Path(tmp)/'library.c'
    src.write_bytes((here/'library.c').read_bytes())
    asm = compile_c(src, os.getenv('CLANG', 'clang'), extra_flags=(
        '-D__K64__', '-I', str(here), '-I', str(here.parent/'ac97snd/freestanding')))
    if re.search(r'\.quad\s+[.a-zA-Z_]', asm):
        raise ValueError('unexpected relocation')
    code = fasm_source(asm, 'mpg', 'image_end')
    (here/'library.inc').write_text(code.replace('end virtual', 'memory_end:\nend virtual'))
