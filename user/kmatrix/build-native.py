#!/usr/bin/env python3
"""Regenerate KMatrix's native fasm2 include with Clang."""
import sys
from pathlib import Path

directory = Path(__file__).resolve().parent
sys.path.insert(0, str(directory.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

try:
    assembly = compile_c(directory / 'kmatrix.c', 'clang')
    source = fasm_source(assembly, 'kmatrix', '0x100600000', read_only_tables=True)
    (directory / 'native.inc').write_text(source)
finally:
    (directory / 'native.s').unlink(missing_ok=True)
