#!/usr/bin/env python3
"""Regenerate the native Appearance assembly."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    directory = Path(__file__).resolve().parents[1] / 'user/appearance'
    with tempfile.TemporaryDirectory() as work:
        source = Path(shutil.copyfile(directory / 'appearance.c', Path(work) / 'appearance.c'))
        assembly = compile_c(source, args.clang)
    (directory / 'core.inc').write_text(fasm_source(assembly, 'appearance', 'appearance_bss', read_only_tables=True))


if __name__ == '__main__':
    main()
