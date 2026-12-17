"""Generate the VECTORS.K64 native implementation."""
from pathlib import Path
import tempfile
import os
import shutil
import sys

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    source = Path(shutil.copy(here / 'library.c', tmp))
    assembly = compile_c(source, os.getenv('CLANG','clang'), extra_flags=('-I',str(here)))
    code = fasm_source(assembly, 'vect', 'image_end')
    code = code.replace('end virtual', 'assert $ - image_end <= 4096\nend virtual')
    (here / 'library.inc').write_text(code)
