#!/usr/bin/env python3
"""Regenerate the native Launch assembly."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    directory = Path(__file__).resolve().parents[1] / 'user/launch'
    with tempfile.TemporaryDirectory() as work:
        source = Path(shutil.copyfile(directory / 'launch.c', Path(work) / 'launch.c'))
        assembly = compile_c(source, args.clang)
    (directory / 'core.inc').write_text(fasm_source(assembly, 'launch', 'launch_bss', read_only_tables=True))


if __name__ == '__main__':
    main()
