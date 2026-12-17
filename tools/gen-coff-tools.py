#!/usr/bin/env python3
"""Regenerate the native Obj2Def and Clink assembly."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    for tool in ('obj2def','clink'):
        generate(tool,args.clang)


def generate(tool,clang):
    directory = Path(__file__).resolve().parents[1] / 'user' / tool
    with tempfile.TemporaryDirectory() as work:
        shutil.copyfile(directory.parent/'common/coff-tools.h', Path(work)/'coff-tools.h')
        source = Path(shutil.copyfile(directory / (tool+'.c'), Path(work) / (tool+'.c')))
        assembly = compile_c(source, clang)
    (directory / 'core.inc').write_text(fasm_source(assembly, tool, 'tool_bss', read_only_tables=True))


if __name__ == '__main__':
    main()
