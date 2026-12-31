#!/usr/bin/env python3
"""Compile the supplied KolibriOS 2048 C sources through their Menuet adapter."""
import argparse
import os
from pathlib import Path
import tempfile

from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT/'user/2048'
# Unmodified programs/games/2048 from KolibriOS 8d5545ae78b17a01ba5580f8ea35e7a8e899e357.
ORIGINAL = ('board.c board.h cell.c cell.h config.c config.h defines.c defines.h '
            'game.c game.h main.c paint.c paint.h rect.c rect.h').split()


def generate(clang, check):
    # A single C table shares the actual K64 font with guest KTCC builds.
    font = (ROOT/'user/charsets/fonts/cp866-6x9.raw').read_bytes()
    header = ('/* ASCII subset of cp866-6x9.raw from tools/gen-2048.py. */\n'
              'static const unsigned char game_font[95][9]={\n'+
              ''.join('    {'+','.join(map(str,font[9*i:9*i+9]))+'},\n' for i in range(32,127))+'};\n')
    def emit(name, code):
        target = APP/name
        if check:
            if target.read_text()!=code:
                raise SystemExit('Regenerate '+str(target))
        else:
            target.write_text(code)
    emit('font.h',header)
    with tempfile.TemporaryDirectory() as folder:
        source = Path(folder)/'game.c'
        source.write_text('#include "k64.c"\n')
        assembly = compile_c(source, clang, extra_flags=(
            '-std=c11', '-nostdinc', '-I'+str(APP), '-I'+str(ROOT/'user/ktcc/include'),
            '-fno-strict-aliasing', '-fvisibility=hidden'))
    emit('game.inc',fasm_source(assembly,'tiles','game_bss',initialized_data=True))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default=os.getenv('CLANG','clang'))
    parser.add_argument('--upstream',type=Path,help='check the original C and headers against this KolibriOS tree')
    parser.add_argument('--check',action='store_true',help='verify generated includes')
    args = parser.parse_args()
    if args.upstream:
        for name in ORIGINAL:
            if (args.upstream/'programs/games/2048'/name).read_bytes() != (APP/name).read_bytes():
                raise SystemExit('2048 source mismatch: '+name)
    generate(args.clang,args.check)
