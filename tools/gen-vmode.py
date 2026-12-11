#!/usr/bin/env python3
"""Regenerate the native Video Mode panel assembly."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    directory = Path(__file__).resolve().parents[1] / 'user/vmode'
    with tempfile.TemporaryDirectory() as work:
        source = Path(shutil.copyfile(directory / 'vmode.c', Path(work) / 'vmode.c'))
        assembly = compile_c(source, args.clang)
    (directory / 'core.inc').write_text(fasm_source(assembly, 'vmode', 'vmode_bss', read_only_tables=True))


if __name__ == '__main__':
    main()
