#!/usr/bin/env python3
"""Rebuild Donkey 0.8 from its stock C engine, gblib rasterizer and BGR artwork."""
import argparse
from pathlib import Path
import re
import tempfile
from native_fasm import compile_c, fasm_source

root=Path(__file__).resolve().parents[1]
app=root/'user/donkey'


def body(path):
    return re.sub(r'^#include[^\n]*','',path.read_bytes().decode('cp866').replace('\r',''),flags=re.M)


def build(src,clang):
    game=body(src/'c_code.c')
    game=re.sub(r'\bpause\b','game_paused',game)
    game=game.replace('screen, font,','screen,').replace('az_puts(unsigned char *s','az_puts(const char *s')
    game=game.replace('malloc(320*200*3)','pixels').replace('kol_system_time_get()','clock_ticks()')
    a=game.index('void wnd_draw()')
    b=game.index('void kol_main()',a)
    game=game[:a]+game[b:]
    # Native composition retains the surface on reveal and resize.
    game=game.replace('wnd_draw();','screen_draw();').replace('kol_screen_wait_rr();','')
    game=game.replace('kol_exit();','return;').replace('kol_btn_get()','0')
    for asset in ('car_01','car_02','donkey_01','donkey_02','az'):
        data=(src/(asset+'.h')).read_bytes().split(b'{',1)[1]
        (app/(asset+'.bgr')).write_bytes(bytes(int(v,16) for v in re.findall(rb'0x([a-fA-F0-9]{2})',data)))
    rng=body(src/'system/stdlib.c').split('void* malloc',1)[0]
    unit='\n'.join([(app/'platform.c').read_text(),body(src/'system/gblib.h').replace('__attribute__((packed))',''),
                    body(src/'system/gblib.c'),rng,'#define random(n) ((rand()*(n))/32768U)',game])
    with tempfile.TemporaryDirectory() as tmp:
        c=Path(tmp)/'donkey.c';c.write_text(unit)
        (app/'core.inc').write_text(fasm_source(compile_c(c,clang),'donkey','donkey_bss',initialized_data=True))


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--source',type=Path,default=root.parent/'kolibrios/programs/games/donkey')
    p.add_argument('--clang',default='clang')
    args=p.parse_args()
    build(args.source,args.clang)
