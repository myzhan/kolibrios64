"""Translate the native ImageView into the checked-in fasm2 include."""
import os
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    shutil.copy(here/'gfx.h',tmp)
    source = Path(shutil.copy(here/'imgview.c',tmp))
    assembly = compile_c(source,os.getenv('CLANG','clang'),extra_flags=('-I',str(here.parent/'common')))
    (here/'core.inc').write_text(fasm_source(assembly,'imgview','imgview_bss',read_only_tables=True))
