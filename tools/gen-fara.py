#!/usr/bin/env python3
"""Port Rabid Rabbit's Pharaoh's Crypt C++ sources and stock graphics to x86-64."""
import argparse
from pathlib import Path
import re
import shutil
import tempfile
from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
app = root/'user/fara'
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source', type=Path, default=root.parent/'kolibrios')
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
original = args.source/'programs/games/fara'
shutil.copyfile(args.source/'data/common/games/fara.gfx', app/'fara.gfx')


def read(name):
    src = (original/name).read_text('cp866')
    return re.sub(r'^#include .*$', '', src, flags=re.M).replace('virtual ', '')


def section(name, start, stop=None):
    src = read(name)
    pos = src.index(start)
    return src[pos:src.index(stop, pos) if stop else None]


types = section('kosSyst.h', '#define NULL', '#pragma pack')
gfx = read('gfxdef.h').replace('CKosFile *fromFile', 'Byte *fromFile')
gfx += section('gfxdef.cpp', 'CKosBitmap::CKosBitmap()', 'bool CKosBitmap::LoadFromArch')
gfx += section('gfxdef.cpp', 'void CKosBitmap::Draw(')
gfx = gfx.replace('delete tmpBuf;', 'delete[] tmpBuf;').replace('delete this->buffer;', 'delete[] this->buffer;')
# Keep all four animation scales. At the final output column or row, the
# interpolation weight of an out-of-bounds neighbour is always zero.
gfx = gfx.replace('new RGB[blockSize*size]', 'new RGB[(blockSize+1)*size]')
game = read('gameWnd.cpp')
game = re.sub(r'__asm\{[^}]+\}', '', game)  # the two 32-bit redraw calls
game = game[:game.index('bool mouseLButtonDown()')] + '''
bool mouseLButtonDown() {
    return !mouseButtonDisabled && take_press(mX, mY);
}
''' + game[game.index('void flipTwoBlocks('):]
game = game.replace('char strNum[8]', 'char strNum[11]').replace('( gameLevel / 10 )', '( gameLevel / 10 % 10 )')
game = game.replace('if ( selectedBlock > 0 )', 'if ( selectedBlock >= 0 )')
# The old assembly explicitly loaded unaligned little-endian words. Preserve
# the file format on AMD64 without ever casting a pointer to a Dword.
top = read('top10wnd.cpp')
top = re.sub(r'__asm\{[^}]+\}', lambda m: 'score_word(bPtr,k,' +
             ('true' if 'rol eax' in m[0] else 'false') + ');', top)
top = top.replace('delete rndList;', 'delete[] rndList;').replace('atexit( ReleaseTop10 );','')
top = top.replace('kos_SetKeyboardDataMode( KM_CHARS );','')
# In particular, don't read an empty scan-code release as the preceding key.
top = re.sub(r'(case 2:\s*(?://[^\n]*\s*)?)kos_GetKey\( keyCode \);', r'\1if (!kos_GetKey(keyCode)) break;', top)
entry = section('main.cpp', 'for ( i = 0; i < 4; i++ )', 'delete fishki[i];')
entry = entry[:entry.rindex('for ( i = 0; i < blocksNum; i++ )')]
entry = entry.replace('delete hdrList;', '').replace('kos_SetMaskForEvents( 0x27 );','')
entry = 'extern "C" void fara_main() { int i; init_game();\n' + entry + 'kos_ExitApp();\n}\n'
units = ['using Byte=unsigned char; using Word=unsigned short; using Dword=unsigned;',
         types, read('lang.h'), (app/'platform.cpp').read_text(), read('mcarray.h'), gfx,
         read('mainWnd.h'), read('gameWnd.h'), read('top10wnd.h'), game,
         read('mainWnd.cpp'), top, (app/'assets.cpp').read_text(), entry]
with tempfile.TemporaryDirectory() as work:
    path = Path(work)/'fara.cpp'
    path.write_text('\n'.join(units))
    asm = compile_c(path, args.clang, extra_flags=('-I', str(app), '-DLANG=ENG', '-O2',
                    '-fno-sized-deallocation', '-Wno-c++11-narrowing', '-Wno-parentheses', '-fno-vectorize', '-fno-slp-vectorize', '-fno-strict-aliasing'))
    (app/'core.inc').write_text(fasm_source(asm,'fara','0x100600000', initialized_data=True))
