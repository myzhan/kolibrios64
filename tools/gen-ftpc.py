#!/usr/bin/env python3
"""Regenerate the native FTP client's fasm2 include after editing its C source."""
from pathlib import Path
import argparse
import shutil
import tempfile
from native_fasm import compile_c, fasm_source

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang',default='clang')
    args = parser.parse_args()
    app = Path(__file__).resolve().parents[1] / 'user/ftpc'
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(shutil.copy(app/'ftpc.c',tmp))
        code = fasm_source(compile_c(source,args.clang),'ftp','ftp_bss')
    (app/'core.inc').write_text(code)
