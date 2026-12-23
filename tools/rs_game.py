"""Build native RS games from the original freestanding C sources."""
import argparse
import shutil
import tempfile
from pathlib import Path
from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]


def generate(source_name, app_name, prefix, extra_units=()):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, default=root.parent/'kolibrios/programs/games'/source_name)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    app = root/'user'/app_name
    with tempfile.TemporaryDirectory() as temp:
        game = Path(temp)/'game'
        shutil.copytree(args.source/'game', game)
        if app_name == 'heliothryx':
            # The native blitter reads four bytes per pixel at every scale.
            main = game/'rsgame.c'
            code = main.read_text()
            allocation = 'game.window_scale * 3);'
            if code.count(allocation) != 2:
                raise ValueError('Unexpected Heliothryx framebuffer allocations')
            main.write_text(code.replace(allocation, 'game.window_scale * 4);'))
        shutil.copyfile(app.parent/'common/rs-heap.inc.c', game/'rs-heap.inc.c')
        header = game/'rs/rsplatform.h'
        header.write_text(header.read_text().replace('#include "../../system/sound.h"', '')
                          .replace('#include "../../system/kolibri.h"', ''))
        tex = game/'rsgentex.c'
        body = tex.read_text()
        begin = body.index('    int ind_index = 0;', body.index('void rs_gen_func_cell'))
        end = body.index('\n}', begin)
        tex.write_text(body[:begin] + (app.parent/'common/rs-cell.inc.c').read_text() + body[end:])
        libc = (game/'rs/rsmicrolibc.c').read_text()
        units = ['rs/rsmx', 'rsnoise', 'rssoundgen', 'rsgentex', 'rsgametext',
                 'rsgamemenu', 'rsgamedraw', *extra_units, 'rsgame']
        src = game/'native.c'
        src.write_text('#include "rs/rsplatform.h"\n' +
                       libc[libc.index('float expf'):libc.index('double log(')] +
                       libc[libc.index('float logf'):libc.index('void* malloc')] +
                       libc[libc.index('char*  strchr'):] +
                       ''.join(f'\n#include "{name}.c"\n' for name in units) +
                       (app/'platform.c').read_text())
        assembly = compile_c(src, args.clang, extra_flags=(
            '-O2', '-fno-vectorize', '-fno-slp-vectorize', '-DRS_KOS', '-DLANG_EN',
            f'-Dfabs={prefix}_fabs', f'-Dabs={prefix}_abs', f'-Dlog={prefix}_log', '-fwrapv'))
        (app/'core.inc').write_text(fasm_source(assembly, prefix, '0x100600000', initialized_data=True))
