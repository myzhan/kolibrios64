#!/usr/bin/env python3
"""Compile Serial and Leency's Rocket Forces 0.2 for native AMD64."""
import argparse
from pathlib import Path
import re
import tempfile
from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
app = root/'user/rforces'
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source', type=Path, default=root.parent/'kolibrios/programs/games/rforces')
parser.add_argument('--clang', default='clang')
args = parser.parse_args()


def source(name):
    return (args.source/name).read_text('cp866')


def between(body, begin, end):
    i = body.index(begin)
    return body[i:body.index(end, i)]


# Startup allocates the original pools just once. Reinitializing each
# element on F2 avoids leaking an entire new set of projectiles per round.
properties = re.sub('^int ', 'constexpr int ', source('properties.h'), flags=re.M)
game = source('rforces.cpp')
pools = '''
static cGun cannon;
static cGun *gun = &cannon;
static cBuilding buildings;
static cBuilding *house = &buildings;
static cCross crosses[R_COUNT];
static cRocket rockets[R_COUNT];
static cBomb bombs[B_COUNT];
static cExplode explodes[R_COUNT+B_COUNT];
'''
# Window, event queue and cursor management belong to the native adapter.
body = (pools + between(game, 'int score, health;', 'void kos_Main()') +
        'void DrawWindow() {\n    clear_window();\n' +
        between(game[game.index('void DrawWindow()'):], 'DrawStats();', 'void OnMouseMove()') +
        between(game, 'void DrawStats()', 'void SetGameCursor()') +
        between(game, 'void Menu()', 'void OnStart()') +
        'void OnStart() {\n    SetGameCursor();\n' + game[game.index('gun->Enable('):])
body = re.sub(r'((?:crosses|rockets|bombs|explodes)\[.*?\])->', r'\1.', body)
body = body.replace('= new c', '= c')
# Use the same launch angle as the flight update. The old expression
# divided only the mouse Y coordinate, sending rightward shots backwards.
body = body.replace('atan((double)gun->cy - ms.y / (double) gun->cx - ms.x)',
                    'atan((double)(gun->cy-ms.y)/(gun->cx-ms.x))')
body = body.replace('[Ecs]', '[Esc]')
platform = (app/'platform.cpp').read_text()
prelude, loop = platform.split('// BEGIN EVENT ADAPTER')
with tempfile.TemporaryDirectory() as work:
    path = Path(work)/'rforces.cpp'
    path.write_text('\n'.join([properties, prelude, source('objects.h'),
                               source('rforces.h'), body, loop]))
    assembly = compile_c(path, args.clang, extra_flags=('-O2','-fno-vectorize','-fno-slp-vectorize',
                                                        '-fwrapv'))
    (app/'core.inc').write_text(fasm_source(assembly,'rf','0x100600000',initialized_data=True))
