"""Regenerate SynergyC x86-64 application."""
import os
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    source = Path(shutil.copy(here / 'synergyc.c', tmp))
    assembly = compile_c(source, os.getenv('CLANG','clang'))
    (here / 'core.inc').write_text(fasm_source(assembly,'syn','synergy_bss'))
