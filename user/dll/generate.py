"""Build the native DLLINFO client."""
from pathlib import Path
import os
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source
with tempfile.TemporaryDirectory() as tmp:
    source = Path(shutil.copy(here / 'dllinfo.c', tmp))
    assembly = compile_c(source, os.getenv('CLANG', 'clang'),
                         extra_flags=('-I', str(here), '-I', str(here.parent / 'common')))
    (here / 'dllinfo.inc').write_text(fasm_source(assembly, 'dllinfo', 'tool_bss'))
