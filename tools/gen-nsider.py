#!/usr/bin/env python3
"""Compile N-Sider's stock menu, levels, editor, vector art and collision code to native fasm2."""
import argparse
import re
import tempfile
from pathlib import Path
from native_fasm import compile_c, fasm_source

root=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--source',type=Path,default=root.parent/'kolibrios/programs/games/nsider')
p.add_argument('--clang',default='clang')
args=p.parse_args()
app=root/'user/nsider'
def source(name):
    return (args.source/name).read_bytes().decode('latin-1').replace('\r','')
def section(s,start,end):
    return s[s.index(start):s.index(end)]
game=source('game.c')
globals_=game[:game.index('//Libraries')]
globals_=re.sub(r'^(?:char BufferCarry |int BufferCarry2 |int Analyx ).*\n','',globals_,flags=re.M)
draw=source('include/Draw2D.h')
draw=section(draw,'void DrawLine','void DrawScreen')+draw[draw.index('void DrawTitle'):]
draw=draw.replace('if (y<0) continue;', 'if ((unsigned)y>=Height) continue;')
draw=draw.replace('if (x<0) continue;', 'if ((unsigned)x>=Width) continue;')
levels=source('include/Levels.h')
# At 40 pixels per column the visible field can contain up to 17 columns,
# with a column marker plus nine editor tiles in each.
levels=levels.replace('DataBase[100][3]','DataBase[180][3]')
physics=source('include/GameFunctions.h')
physics='void Update(void) { upload_board();\n'+physics[physics.index('//Drawing Level'):]
logic=section(game,'void MainMenu','void SaveArray')+section(game,'void LevelEditor','int main(')
logic=logic.replace('DeltaH[HeroSides]', 'DeltaH[HeroSides-3]')
logic=logic.replace('usbhd0/1/', 'volume 1/')
math=source('include/Shimath.h')
unit='\n'.join([globals_,source('include/GameAlphabet.h'), math,draw,'static void _ksys_delay(int ticks);',levels,
                (app/'platform.c').read_text(),physics,logic,(app/'entry.c').read_text()])
with tempfile.TemporaryDirectory() as tmp:
    c=Path(tmp)/'nsider.c'
    c.write_text(unit)
    assembly=compile_c(c,args.clang)
    (app/'core.inc').write_text(fasm_source(assembly,'nsider','nsider_bss',initialized_data=True))
