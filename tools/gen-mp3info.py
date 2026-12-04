#!/usr/bin/env python3
"""Regenerate the native MP3 Info assembly include from its C source."""

import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    app = Path(__file__).resolve().parents[1] / 'user/mp3info'
    with tempfile.TemporaryDirectory() as temporary:
        source = Path(shutil.copy(app / 'mp3info.c', temporary))
        core = fasm_source(compile_c(source, args.clang), 'mp3info', 'mp3info_bss')
    (app / 'core.inc').write_text(core)


if __name__ == '__main__':
    main()
