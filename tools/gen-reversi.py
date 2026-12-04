#!/usr/bin/env python3
"""Regenerate the native Reversi board and computer player from the stock C source."""
from pathlib import Path
import argparse
import tempfile

from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT / 'user/reversi'


def function(source, name):
    start = source.index('int '+name+'(') if name != 'BestMove' and name != 'RankMoves' else source.index('void '+name)
    trailer = source.index('// End of '+name, start)
    return source[start:trailer]


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,default=ROOT.parent/'kolibrios/programs/games/reversi/reversi.c')
    parser.add_argument('--clang',default='clang')
    args = parser.parse_args()
    stock = args.source.read_text(encoding='latin1')
    modules = ('FlipRow','IsLegalMove','IsBoardComplete','ThereAreMoves','MakeMove',
               'RankMove','CalcOpponentScore','RankMoves','BestMove')
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(tmp)/'game.c'
        body = (APP/'reversi.c').read_text().replace('/* STOCK_RULES */','\n'.join(function(stock,n) for n in modules))
        source.write_text(body)
        (APP/'core.inc').write_text(fasm_source(compile_c(source,args.clang),'reversi','reversi_bss'))
