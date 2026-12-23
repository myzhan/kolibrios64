#!/usr/bin/env python3
"""Build Maxim Grishin's original 21 days logic and console layout for fasm2."""
import argparse
from pathlib import Path
import re
import shutil
import tempfile

from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT/'user/21days'


def port(src):
    def read(name):
        # Escape non-ASCII bytes so the host compiler cannot reinterpret CP866.
        raw = (src/name).read_bytes().replace(b'\r', b'')
        text = ''.join(chr(c) if c < 128 else f'\\{c:03o}' for c in raw)
        text = re.sub(r'^\s*#include[^\n]*', '', text, flags=re.M)
        return re.sub(r'\benter\b', 'days_enter', text.replace('_KOS32', 'DAYS_KOLIBRI'))

    vector = read('kos_vector.h').replace('__attribute__((cdecl))', '')
    pq = read('pq.h').replace('i < v->size()-1', 'i+1 < v->size()')
    interface = read('interface.cpp')
    # One translation unit. Keep default arguments on declarations only.
    interface = interface.replace('char a = ENTER_KEY, char b = ENTER_KEY', 'char a, char b')
    interface = interface.replace('bool usePagesForLongText = false', 'bool usePagesForLongText')
    game = read('game.cpp')
    # The original platform block declares 32-bit libc stubs and compiler hooks.
    game = game[:game.index('#ifdef DAYS_KOLIBRI')] + game[game.index('using std::string;'):]
    game = re.sub(r'\bdt\b', 'day_step', game)  # dt is a fasm2 directive.
    start = game.index('double showChangeSpeedDialog(')
    end = game.index('bool keyPressed(', start)
    game = game[:start] + '#include "speed.h"\n' + game[end:]
    # An empty if in the original would enqueue the mobile course twice.
    game = game.replace('if (!coursesFinished[3] && !pq.hasCourse(3));',
                        'if (!coursesFinished[3] && !pq.hasCourse(3))')
    game = game.replace('__menuet__delay100(', 'delay100(')
    return '\n'.join(['#define DAYS_KOLIBRI 1', '#include "platform.h"', vector, pq,
                      read('strings.h'), read('interface.h'), interface, game,
                      '''extern "C" void days_main() {
    initConsole();
    hideCursor();
    rng=(unsigned)clock_ticks()^(unsigned)native_call(13,3,0,0,0);
    showMainMenu();
    showCursor();
    while(hook_count) exit_hooks[--hook_count]();
}'''])


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, default=ROOT.parent/'kolibrios/programs/games/21days')
    parser.add_argument('--clang', default='clang++')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(tmp)/'days.cpp'
        source.write_text(port(args.source))
        for path in [*APP.glob('*.h'), ROOT/'user/common/game-platform.cpp']:
            shutil.copyfile(path, source.with_name(path.name))
        asm = compile_c(source, args.clang, extra_flags=('-Wno-writable-strings',))
        (APP/'core.inc').write_text(fasm_source(asm, 'days', 'days_bss', initialized_data=True))
