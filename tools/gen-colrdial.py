#!/usr/bin/env python3
"""Regenerate the native Color Dialog assembly."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
app = root / 'user/colrdial'

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        source = Path(shutil.copy(app / 'colrdial.c', temp))
        assembly = compile_c(source, args.clang, extra_flags=('-I' + str(root / 'user/common'),))
    (app / 'core.inc').write_text(fasm_source(assembly, 'colrdial', 'color_dialog_bss', read_only_tables=True))
