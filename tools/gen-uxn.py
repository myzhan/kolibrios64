#!/usr/bin/env python3
"""Regenerate the freestanding x86-64 Uxn emulator."""

import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    app = Path(__file__).resolve().parents[1] / 'user/uxn'
    with tempfile.TemporaryDirectory() as directory:
        for src in app.glob('*.c'):
            shutil.copy(src, directory)
        compiled = compile_c(Path(directory) / 'uxn.c', args.clang,
                             extra_flags=('-Wall', '-Wextra', '-Werror'))
        code = fasm_source(compiled, 'uxn', 'uxn_bss', read_only_tables=True)
    (app / 'core.inc').write_text(code)


if __name__ == '__main__':
    main()
