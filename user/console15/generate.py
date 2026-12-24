"""Compile the native Console15 C port into a fasm2 include."""
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    src = Path(shutil.copy(here/'console15.c',tmp))
    asm = compile_c(src, 'clang', extra_flags=('-Wall','-Werror'))
    (here/'core.inc').write_text(fasm_source(asm,'console15','tool_bss'))
