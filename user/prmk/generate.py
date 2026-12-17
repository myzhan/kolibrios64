"""Translate the native PrMK into the checked-in fasm2 include."""
import os
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    source = Path(shutil.copy(here/'prmk.c',tmp))
    source.write_text(''.join(c if ord(c)<128 else '\\x%02x' % c.encode('cp866')[0] for c in source.read_text()))
    assembly = compile_c(source,os.getenv('CLANG','clang'),extra_flags=('-I',str(here.parent/'common')))
    (here/'core.inc').write_text(fasm_source(assembly,'prmk','prmk_bss',read_only_tables=True))
