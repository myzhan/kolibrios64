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
    parser.add_argument('--check', action='store_true', help='verify generated assembly without rewriting it')
    parser.add_argument('--tool', choices=('obj2def', 'clink'), help='build just this tool')
    args = parser.parse_args()
    for tool in ([args.tool] if args.tool else ('obj2def', 'clink')):
        generate(tool, args.clang, args.check)


def generate(tool, clang, check=False):
    directory = Path(__file__).resolve().parents[1] / 'user' / tool
    with tempfile.TemporaryDirectory() as work:
        shutil.copyfile(directory.parent/'common/coff-tools.h', Path(work)/'coff-tools.h')
        source = Path(shutil.copyfile(directory / (tool+'.c'), Path(work) / (tool+'.c')))
        assembly = compile_c(source, clang)
    text = fasm_source(assembly, tool, 'tool_bss', read_only_tables=True)
    target = directory / 'core.inc'
    if check:
        if target.read_text() != text:
            raise SystemExit(f'stale generated {tool} source')
    else:
        target.write_text(text)


if __name__ == '__main__':
    main()
