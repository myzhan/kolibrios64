#!/usr/bin/env python3
"""Build Roman Shuvalov's Marble Match 3 game core for native x86-64."""
import argparse
import shutil
import tempfile
from pathlib import Path
from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source', type=Path, default=root.parent/'kolibrios/programs/games/marblematch3')
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
app = root/'user/marble'
with tempfile.TemporaryDirectory() as temp:
    game = Path(temp)/'game'
    shutil.copytree(args.source/'game', game)
    header = game/'rs/rsplatform.h'
    header.write_text(header.read_text().replace('#include "../../system/sound.h"', '')
                      .replace('#include "../../system/kolibri.h"', ''))
    tex = game/'rsgentex.c'
    body = tex.read_text()
    begin = body.index('    int ind_index = 0;', body.index('void rs_gen_func_cell'))
    end = body.index('\n}', begin)
    tex.write_text(body[:begin] + (app/'cell.inc.c').read_text() + body[end:])
    libc = (game/'rs/rsmicrolibc.c').read_text()
    units = ['rs/rsmx', 'rsnoise', 'rssoundgen', 'rsgentex', 'rsgametext',
             'rsgamemenu', 'rsgamedraw', 'rsgame']
    src = game/'native.c'
    src.write_text('#include "rs/rsplatform.h"\n' +
                   libc[libc.index('float expf'):libc.index('double log(')] +
                   libc[libc.index('float logf'):libc.index('void* malloc')] +
                   libc[libc.index('char*  strchr'):] +
                   ''.join(f'\n#include "{name}.c"\n' for name in units) +
                   (app/'platform.c').read_text())
    assembly = compile_c(src, args.clang, extra_flags=(
        '-O2', '-fno-vectorize', '-fno-slp-vectorize', '-DRS_KOS', '-DLANG_EN',
        '-Dfabs=marble_fabs', '-Dabs=marble_abs', '-Dlog=marble_log', '-fwrapv'))
    (app/'core.inc').write_text(fasm_source(assembly, 'marble', '0x100600000', initialized_data=True))
