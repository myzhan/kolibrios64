#!/usr/bin/env python3
"""Regenerate the native e80 core from the vendored Z80 interpreter and frontend."""

import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    app = Path(__file__).resolve().parents[1] / 'user/e80'
    with tempfile.TemporaryDirectory() as directory:
        work = Path(directory)
        shutil.copytree(app / 'z80', work / 'z80')
        source = Path(shutil.copy(app / 'e80.c', work))
        compiled = compile_c(source, args.clang)
        generated = fasm_source(compiled, 'e80', 'e80_bss', read_only_tables=True)
    (app / 'core.inc').write_text(generated)


if __name__ == '__main__':
    main()
