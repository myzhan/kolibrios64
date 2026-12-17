"""Generate the native console converter assembly from png2raw.c."""
from pathlib import Path
import os
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    src = Path(shutil.copy(here / 'png2raw.c', tmp))
    asm = compile_c(src, os.getenv('CLANG', 'clang'),
                    extra_flags=('-I', str(here.parent / 'common')))
    (here / 'png2raw.inc').write_text(fasm_source(asm, 'raw', 'tool_bss'))
