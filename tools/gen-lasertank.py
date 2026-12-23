#!/usr/bin/env python3
"""Build Laser Tank from its original C++ game, image and rendering sources."""
import argparse
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
app = root/'user/lasertank'
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source', type=Path, default=root.parent/'kolibrios')
parser.add_argument('--clang', default='clang')
parser.add_argument('--check', action='store_true', help='exercise all boards on the host')
args = parser.parse_args()
original = args.source/'programs/games/LaserTank'


def source(name):
    data = (original/name).read_text('cp1251', errors='replace')
    return re.sub('^#include .*$', '', data, flags=re.M)


for name in ('data01.pak', 'data02.pak', 'data.lvl'):
    shutil.copyfile(args.source/'data/common/games/LaserTank'/name, app/name)
types = source('smalllibc/kosSyst.h')
types = types[types.index('struct Point'):types.index('#pragma pack', types.index('struct Player'))]
types = types.replace('Point &a', 'const Point &a')
game = source('LaserTank.cpp')
game = game[game.index('#define MODE_MENU'):]
game = game.replace('char* caption', 'const char* caption').replace('char* header', 'const char* header')
# Replace the 32-bit event/loader boundaries, keeping the original texture
# order, level setup, gameplay and drawing routines together.
def replace_block(start, end, text):
    global game
    i = game.index(start)
    game = game[:i] + text + game[game.index(end, i):]


replace_block('void pause(', 'Level *levels', '')
replace_block('sProcessInfo sPI;', 'switch (gameMode)', '')
replace_block('if (w_redraw)', 'Point level_pos', '')
replace_block('void LevelsLoad()', 'void openLevel(int index)\n{', '''
void LevelsLoad() {
    // data.lvl has complete 256-byte boards followed by a four-byte trailer.
    unsigned bytes = read_asset("DATA.LVL");
    levelCount = bytes / sizeof(Level);
    unsigned tail = bytes % sizeof(Level);
    if (tail && tail != 4) kos_ExitApp();
    if (tail == 4) {
        unsigned count;
        memcpy(&count, scratch + bytes - 4, 4);
        if (count != (unsigned)levelCount) kos_ExitApp();
    }
    if (!levelCount || levelCount > 999) kos_ExitApp();
    levels = new Level[levelCount];
    memcpy(levels, scratch, levelCount * sizeof(Level));
}

''')
replace_block('void kos_Main()', 'file->LoadTex', '''
extern "C" void laser_main() {
    init_heap();
    Pack pack;
    Pack *file = &pack;
    file->open("DATA01.PAK");
    ''')
replace_block('delete file;', 'file->LoadTex((Byte*)img_levels', 'file->open("DATA02.PAK");\n    ')
game = game.replace('delete file;', '')
game = game.replace('kos_WindowRedrawStatus(1);', '').replace('kos_WindowRedrawStatus(2);', '')
game = game.replace('levelCount / 30', '(levelCount - 1) / 30')
game = game.replace('levelIndex = index;', 'if (index < 0 || index >= levelCount) return;\n    levelIndex = index;')
game = game[:game.index('kos_SetMaskForEvents')] + '''
    for (;;) {
        flush();
        int event = wait_event();
        if (event & 1) {
            int key = read_key();
            if (key) key_press(key);
        }
        if (event & 2) {
            int p = click_event();
            if (p >= 0) MousePress(MOUSE_LEFT, Point(p & 65535, p >> 16));
        }
    }
}
'''
with tempfile.TemporaryDirectory() as work:
    path = Path(work)/'laser.cpp'
    path.write_text('using Byte = unsigned char; using Dword = unsigned;\n' + types +
                    (app/'platform.cpp').read_text() +
                    '\n'.join(source(f) for f in ('render.h','image.h','render.cpp','image.cpp')) + game)
    asm = compile_c(path, args.clang, extra_flags=('-O2','-Ddi=laser_round','-fno-vectorize','-fno-slp-vectorize'))
    (app/'core.inc').write_text(fasm_source(asm,'laser','0x100600000', initialized_data=True))

    if args.check:
        path.write_text(path.read_text() + (root/'tests/stage2-desktop/lasertank-logic.cpp').read_text())
        exe = path.with_suffix('')
        subprocess.run([args.clang, '-std=c++17', '-O1', '-fno-exceptions', '-fno-rtti',
                        '-fsanitize=undefined', '-fno-sanitize-recover=all', str(path),
                        '-lm', '-o', str(exe)], check=True)
        subprocess.run([exe], cwd=app, check=True, timeout=60)
