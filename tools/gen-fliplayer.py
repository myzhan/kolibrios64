#!/usr/bin/env python3
"""Regenerate FLI Player's fasm2 include from the native C source."""

import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    app = Path(__file__).resolve().parents[1] / 'user/fliplayer'
    with tempfile.TemporaryDirectory() as temporary:
        source = Path(shutil.copy(app / 'fliplayer.c', temporary))
        compiled = compile_c(source, args.clang)
    (app / 'core.inc').write_text(fasm_source(compiled, 'fliplayer', 'fliplayer_bss'))


if __name__ == '__main__':
    main()
