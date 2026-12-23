#!/usr/bin/env python3
"""Generate native x86-64 code from the original Fridge C puzzle and UI."""
import argparse
from pathlib import Path
import re
import tempfile

from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT/'user/fridge'


def generate(source, clang):
    game = source.read_text()
    # Keep the stock initial position, row/column toggles, restart and win check.
    field = game[game.index('#define button_color'):game.index('char* title')]
    setup = game[game.index('void SetUp()'):game.index('void draw_victory_window()')]
    move = game[game.index('int x = (id/10)'):game.index('RedrawButtons();', game.index('int x = (id/10)'))]
    won = game[game.index('int FridgeOpened()'):game.index('int main()')]
    # The original used UTF-8 text on a doubled font. Map it to the CP866 atlas.
    labels = []
    for text,x,y in re.findall(r'draw_text_sysNEW\("([^"]+)", (\d+), (\d+),', game):
        literal = ''.join(f'\\{b:03o}' for b in text.encode('cp866'))
        labels.append(f'    text({x},{y},"{literal}");')
    if len(labels)!=4:
        raise ValueError('expected three victory lines and one restart label')
    unit = (APP/'fridge.c').read_text().replace('#include "rules.h"', '\n'.join([
        field,setup,'static void rotate(int id) {',move,'}',won]))
    unit = unit.replace('#include "labels.h"', '\n'.join(labels))
    with tempfile.TemporaryDirectory() as work:
        path = Path(work)/'fridge.c'
        path.write_text(unit)
        (APP/'core.inc').write_text(fasm_source(compile_c(path,clang),'fridge','fridge_bss',
                                               initialized_data=True))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,default=ROOT.parent/'kolibrios/programs/games/fridge/fridge.c')
    parser.add_argument('--clang',default='clang')
    args = parser.parse_args()
    generate(args.source,args.clang)
