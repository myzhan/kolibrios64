#!/usr/bin/env python3
"""Regenerate the native VNC client from freestanding C."""

import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    app = Path(__file__).resolve().parents[1] / 'user/vncc'
    with tempfile.TemporaryDirectory() as directory:
        source = Path(shutil.copy(app / 'vncc.c', directory))
        compiled = compile_c(source, args.clang, extra_flags=('-Wall', '-Wextra', '-Werror'))
        generated = fasm_source(compiled, 'vncc', 'vnc_client_bss', read_only_tables=True)
    (app / 'core.inc').write_text(generated)


if __name__ == '__main__':
    main()
