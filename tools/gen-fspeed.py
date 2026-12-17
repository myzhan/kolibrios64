#!/usr/bin/env python3
"""Regenerate the native File Speed benchmark assembly."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    app = Path(__file__).resolve().parents[1] / 'user/fspeed'
    with tempfile.TemporaryDirectory() as temp:
        source = Path(shutil.copy(app / 'fspeed.c', temp))
        assembly = compile_c(source, args.clang)
    (app / 'core.inc').write_text(fasm_source(assembly, 'fspeed', 'fspeed_bss', read_only_tables=True))
