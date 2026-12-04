#!/usr/bin/env python3
"""Regenerate the native Mower/Kosilka game from the original C++ code and graphics."""
from pathlib import Path
import argparse
import re
import tempfile
from native_fasm import compile_c, fasm_source

ROOT=Path(__file__).resolve().parents[1]
COMMON=ROOT/'user/common'
APP=ROOT/'user/kosilka'


def port(src):
    source=(src/'kosilka.cpp').read_bytes().decode('latin1').replace('\r','')
    source=re.sub(r'^#include .*$', '', source, flags=re.M)
    # Native FAT32 file descriptors replace CKosFile's sector-at-a-time wrapper.
    start=source.index('char * getLevelsPathName()')
    end=source.index('void interlevelpause()',start)
    source=source[:start]+source[end:]
    start=source.index('void load_external_levels()')
    end=source.index('void app_halt()',start)
    source=source[:start]+(APP/'level-pack.cpp').read_text()+'\n'+source[end:]
    source=source.replace('delete externallevels;', 'delete[] externallevels;')
    source=source.replace('delete apppath;', '').replace('delete levpath;', '')
    source=source.replace('(Dword)windowTitle','windowTitle').replace('sPI.rawData[70]', 'sPI.processInfo.window_state')
    source=source.replace('external_levels=false;\n','external_levels=false; levelcount=7;\n')
    return ('#define GAME_MAX_W 631\n#define GAME_MAX_H 480\n#define LANG 2\n'+
            (COMMON/'game-platform.hpp').read_text()+'\n'+(src/'images.cpp').read_bytes().decode('latin1')+
            '\n'+source+'\n'+(COMMON/'game-platform.cpp').read_text()+
            '\nextern "C" void kosilka_main() { redraw=1; kos_Main(); }\n')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,default=ROOT.parent/'kolibrios/programs/games/kosilka')
    parser.add_argument('--clang',default='clang++')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        source=Path(tmp)/'game.cpp'; source.write_text(port(args.source))
        (APP/'core.inc').write_text(fasm_source(compile_c(source,args.clang),'kosilka','kosilka_bss',initialized_data=True))
