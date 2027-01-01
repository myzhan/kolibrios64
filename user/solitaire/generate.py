#!/usr/bin/env python3
"""Compile the upstream linked-list Solitaire game and its K64 window."""
import argparse
from pathlib import Path
import subprocess
import sys
import tempfile

HERE=Path(__file__).resolve().parent
ORIGINAL=HERE/'upstream'
sys.path.insert(0,str(HERE.parents[1]/'tools'))
from native_fasm import compile_c,fasm_source


def rules():
    source=(ORIGINAL/'solitaire.cpp').read_text()
    # The console main, prompts and display require libstdc++ and a terminal.
    # Keep the actual deal, card placement and four move implementations.
    def section(begin,end):
        start=source.index(begin)
        return source[start:source.index(end,start)]
    return ''.join((
        section('struct Card_Node{','using namespace std;'),
        section('void List::create(){','void List::printkart('),
        section('bool List::addcardtolist(','void List::goster_TopToFoundation('),
        section('void List::TopToFoundation(','void List::goster_TopToBoard('),
        section('void List::TopToBoard(','void List::goster_BoardToBoard('),
        section('void List::BoardToBoard(','void List::goster_BoardToFoundation('),
        section('void List::BoardToFoundation(','void List::clear_screen('),
    ))


def generate(clang):
    with tempfile.TemporaryDirectory() as tmp:
        work=Path(tmp)
        (work/'rules.h').write_text(rules())
        subprocess.run(['patch','-p0','-s','-f','-F','0'],input=(HERE/'k64.patch').read_bytes(),
                       cwd=work,check=True)
        original=(ORIGINAL/'solitaire.cpp').read_text()
        placement=original[original.index('bool List::addcardtolist('):
                           original.index('void List::goster_TopToFoundation(')]
        if placement not in (work/'rules.h').read_text():
            raise ValueError('The original card placement method must remain intact')
        source=work/'solitaire.cpp'
        source.write_text((HERE/'window.cpp').read_text())
        asm=compile_c(source,clang,extra_flags=('-Wall','-Werror'))
        code=fasm_source(asm,'sol','sol_bss',read_only_tables=True)
        return code.replace('end virtual','assert $ <= 0x1007ef000\nend virtual')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang',default='clang-18')
    parser.add_argument('--source',type=Path)
    parser.add_argument('--check',action='store_true')
    args=parser.parse_args()
    if args.source:
        for file in ORIGINAL.iterdir():
            if file.read_bytes()!=(args.source/'programs/games/solitaire'/file.name).read_bytes():
                sys.exit(f'Solitaire upstream mismatch: {file.name}')
    target=HERE/'core.inc'
    result=generate(args.clang).encode()
    if args.check:
        if target.read_bytes()!=result:
            sys.exit('Solitaire core.inc needs regeneration')
    else:
        target.write_bytes(result)
