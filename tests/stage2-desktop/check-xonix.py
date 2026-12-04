#!/usr/bin/env python3
"""Verify the Xonix desktop route, stock sprites, movement and score file."""
import argparse
from pathlib import Path
import re
import runpy
import time

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
source=h['ROOT'].parent/'kolibrios/programs/games/xonix/main.cpp'
font=(h['ROOT']/'user/charsets/fonts/cp866-8x16.raw').read_bytes()


def tile(name):
    stock=source.read_text(encoding='latin1')
    raw=re.search(r'RGB bm'+name+r'\[\] = \{([^}]+)',stock).group(1)
    colors=[int(s,16).to_bytes(3,'big') for s in re.findall(r'0x[0-9a-fA-F]+',raw)]
    assert len(colors)==64
    return [b''.join(colors[y*8:y*8+8]) for y in range(8)]


def match(f,x,y,rows):
    return all(f[3*((124+y+j)*1024+100+x):3*((124+y+j)*1024+100+x)+len(row)]==row
               for j,row in enumerate(rows))


def label(text,color):
    ink=color.to_bytes(3,'big')
    return [b''.join(ink if font[ord(c)*16+y] & (128>>i) else bytes(3)
                     for c in text for i in range(8)) for y in range(16)]


def scores(block):
    assert len(block)==512
    block=bytearray(block)
    seed=int.from_bytes(block[-4:],'little')
    def rand():
        nonlocal seed
        for _ in range(32):
            seed=((seed<<1)&0xffffffff)|((seed&0x80000776).bit_count()&1)
        return seed
    for _ in range(160*5):
        off=rand()%505
        shift=rand()%31+1
        v=int.from_bytes(block[off:off+4],'big')
        block[off:off+4]=((v>>shift)|(v<<(32-shift))&0xffffffff).to_bytes(4,'little')
    return bytes(block[:160])


def check(art):
    d=h['Desktop'](art)
    def launch():
        d.click(100,630); d.click(100,630); d.move(825,520)
    menu=label('1. Start game',0x12ff12)
    launch()
    d.wait('Xonix start screen',lambda f:match(f,7,11,menu))
    sizes=label('Field size 66 x 32 cells.',0x12c0d0)
    d.click(456,218); d.move(825,520)
    d.wait('width plus control',lambda f:match(f,7,91,sizes))
    d.key('1')
    hero,wall,track=map(tile,('Hero','Wall','Track'))
    d.wait('original hero and walls',lambda f:match(f,33*8,0,hero) and match(f,80,0,wall))
    d.key('down')
    d.wait('hero enters the field and leaves a trail',lambda f:match(f,33*8,16,track))
    d.key('spc')
    def board(f):
        return b''.join(f[3*(1024*(124+y)+100):3*(1024*(124+y)+100+66*8)] for y in range(32*8))
    frozen=d.wait('paused field',board)
    time.sleep(.45)
    assert d.wait('same paused field',board)==frozen
    d.key('spc')
    d.wait('field resumes',lambda f:board(f)!=frozen)
    d.key('esc')
    d.wait('return to menu',lambda f:match(f,7,11,menu))
    d.key('2')
    fat=runpy.run_path(str(h['ROOT']/'tests/stage2-fs/fat32_model.py'))['Fat32']
    path=art/'disk.img'
    before=b'.'*12+b'\0'*4
    def saved():
        return scores(fat(path.read_bytes()).read('/PROGRAMS/XONIX.T10'))
    assert saved()==before*10
    launch(); d.wait('menu after reading saved high scores',lambda f:match(f,7,11,menu))
    d.key('2'); assert saved()==before*10
    print('PASS: original Xonix shortcut and menu, field-size control, sprites, trail, pause, '
          'resume and independent decoding of native FAT32 high scores across launches')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path)
    check(p.parse_args().art)
