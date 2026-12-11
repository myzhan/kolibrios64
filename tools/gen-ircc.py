#!/usr/bin/env python3
"""Generate the native IRC client assembly from freestanding C."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source

APP = Path(__file__).resolve().parents[1] / 'user/ircc'

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
with tempfile.TemporaryDirectory() as directory:
    scratch = Path(directory)
    for name in ('ircc.c', 'protocol.c', 'encoding.c'):
        shutil.copyfile(APP / name, scratch / name)
    with (scratch / 'codepage-tables.h').open('w') as tables:
        for encoding in ('cp866', 'cp1251'):
            scalars = [str(ord(bytes([value]).decode(encoding, errors='replace')))
                       for value in range(128, 256)]
            print(f'static const unsigned short irc_{encoding}[128] = {{', file=tables)
            for i in range(0, 128, 16):
                print('    ' + ', '.join(scalars[i:i + 16]) + ',', file=tables)
            print('};', file=tables)
    assembly = compile_c(scratch / 'ircc.c', args.clang)
    (APP / 'core.inc').write_text(fasm_source(assembly, 'irc', 'irc_bss', read_only_tables=True))
