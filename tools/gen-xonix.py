#!/usr/bin/env python3
"""Regenerate Xonix from Rabid Rabbit's original C++ source and sprites."""
from pathlib import Path
import argparse
import re
import tempfile
from native_fasm import compile_c, fasm_source

ROOT=Path(__file__).resolve().parents[1]
APP=ROOT/'user/xonix'
COMMON=ROOT/'user/common'


def port(src):
    # Keep the original inlined file scrambling algorithm and RNG word layout.
    source=(src/'main.cpp').read_bytes().decode('latin1').replace('\r','')
    source=re.sub(r'^#include .*$', '', source, flags=re.M)
    instructions=[
        'Dword v; memcpy(&v,bPtr,4); v=__builtin_rotateright32(__builtin_bswap32(v),k); memcpy(bPtr,&v,4);',
        'Dword v; memcpy(&v,bPtr,4); v=__builtin_bswap32(__builtin_rotateleft32(v,k)); memcpy(bPtr,&v,4);',
        'native_note();', 'memset(worldMap,gmEmpty,allocSize);',
    ]
    blocks=re.findall(r'__asm\s*\{[^}]+\}',source)
    if len(blocks)!=4:
        raise ValueError('unexpected upstream assembly block count')
    for block,replacement in zip(blocks,instructions):
        source=source.replace(block,replacement,1)
    # The disk scrambler creates the permutation from the same seed the reader
    # restores. Upstream reads the subsequent LFSR state on its first draw.
    source=re.sub(r'(0x74, 0,\s*0, 0,\s*)MainWindowTitle', r'\1nullptr', source)
    source=source.replace('static char prev_title[64]', 'static char prev_title[128]')
    source=source.replace('delete rndList;', 'delete[] rndList;').replace('delete flipMapPtr;', 'delete[] flipMapPtr;')
    source=source.replace('delete worldMap;', 'delete[] worldMap;')
    source=source.replace('virtual bool Move(void) = 0;', 'virtual ~CGenericEnemy() = default; virtual bool Move(void) = 0;')
    # The native window manager can close a process without running its C++
    # exit handlers. Persist a completed name before returning to the game.
    start=source.index('case appStateTop10:')
    end=source.index('case 3:',start)
    accepted='enterName = -1;'
    names=source[start:end]
    if names.count(accepted)!=2:
        raise ValueError('unexpected high-score name completion paths')
    save='memcpy(top10Heroes->block, heroTbl, sizeof(heroTbl)); top10Heroes->SaveToDisk();'
    source=source[:start]+names.replace(accepted,accepted+' '+save)+source[end:]
    template=(src/'mcarray.h').read_bytes().decode('latin1').replace('delete this->_dataPtr;', 'delete[] this->_dataPtr;')
    template=template.replace('memcpy( this->_dataPtr + Ndx,','memmove( this->_dataPtr + Ndx,')
    return ('#define GAME_MAX_W 768\n#define GAME_MAX_H 448\n'+(COMMON/'game-platform.hpp').read_text()+
            '\nstatic char kosExePath[]="/PROGRAMS/XONIX.BIN";\n'+'\n'+template+'\n#define LANG 2\n#define RUS 1\n'+source+'\n'+(COMMON/'game-platform.cpp').read_text()+
            '\n'+(APP/'platform.cpp').read_text())


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,default=ROOT.parent/'kolibrios/programs/games/xonix')
    parser.add_argument('--clang',default='clang++')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        source=Path(tmp)/'game.cpp'
        source.write_text(port(args.source))
        (APP/'core.inc').write_text(fasm_source(compile_c(source,args.clang),'xonix','xonix_bss',initialized_data=True))
