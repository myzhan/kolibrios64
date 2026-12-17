#!/usr/bin/env python3
"""Regenerate the Stripped PE inspector's native fasm2 include."""

import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    app = Path(__file__).resolve().parents[1] / 'user/spedump'
    with tempfile.TemporaryDirectory() as work:
        source = Path(shutil.copy(app / 'spedump.c', work))
        assembly = compile_c(source, args.clang)
    (app / 'core.inc').write_text(fasm_source(assembly, 'spe', 'spe_bss', read_only_tables=True))


if __name__ == '__main__':
    main()
