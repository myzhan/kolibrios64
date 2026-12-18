#!/usr/bin/env python3
"""Regenerate the native Tracert fasm2 include."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    app = Path(__file__).resolve().parents[1] / 'user/tracert'
    with tempfile.TemporaryDirectory() as temp:
        source = Path(shutil.copy(app / 'tracert.c', temp))
        code = fasm_source(compile_c(source, args.clang, extra_flags=['-I', str(app.parent/'common')]), 'tracert', 'trace_bss')
    (app / 'core.inc').write_text(code)
