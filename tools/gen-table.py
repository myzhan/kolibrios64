#!/usr/bin/env python3
"""Generate the freestanding native KolibriTable core for FASM2."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source

APP = Path(__file__).resolve().parents[1] / 'user/table'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as directory:
        stage = Path(directory)
        shutil.copyfile(APP / 'table.h', stage / 'table.h')
        source = stage / 'table.c'
        source.write_text('\n'.join((APP / name).read_text()
                                    for name in ('formula.c', 'sheet-io.c', 'table.c')))
        asm = compile_c(source, args.clang)
    (APP / 'core.inc').write_text(fasm_source(asm, 'kol_table', 'table_bss',
                                             read_only_tables=True))


if __name__ == '__main__':
    main()
