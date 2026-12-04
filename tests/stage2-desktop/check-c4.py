#!/usr/bin/env python3
"""Exercise C4 through the installed Game Center entry and both input devices."""
import argparse
from pathlib import Path
import runpy
from PIL import Image

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
src=h['ROOT'].parent/'kolibrios/programs/games/c4'
font=(h['ROOT']/'user/charsets/fonts/cp866-6x9.raw').read_bytes()
origin=(382,258)


def check(art):
    d=h['Desktop'](art)
    d.click(32,754); d.click(100,596); d.key('end')
    for _ in range(5): d.key('left')
    d.key('ret')
    def local(x,y): return origin[0]+x,origin[1]+y
    def label(frame,msg,x=14,y=255):
        for row in range(9):
            sx,sy=local(x,y+row)
            start=3*(sy*1024+sx)
            expected=b''.join(bytes([255 if font[ord(c)*9+row]&(1<<b) else 0])*3 for c in msg for b in range(6))
            if frame[start:start+len(expected)]!=expected: return False
        return True
    points=[local(31+33*c,63+33*r) for r in range(6) for c in range(7)]
    colors={(0,0,0):0}
    tiles=[]
    for p,name in enumerate(('red','blue'),start=1):
        with Image.open(src/(name+'.pcx')) as im:
            stone=im.convert('RGB'); colors[stone.getpixel((16,16))]=p
            tiles.append(stone.tobytes())
    def board(frame): return [colors.get(v,-1) for v in h['pixels'](frame,points)]
    def click(x,y): d.click(*local(x,y))
    d.wait('C4 original status and level',lambda f:label(f,'Make your move, player 1') and label(f,'CPU level 4',150,29))
    d.key('4')
    def reply(f):
        b=board(f)
        if b[38]==1 and b.count(1)==b.count(2)==1: return b
    opening=d.wait('legal level four reply',reply)
    d.move(812,540)
    def artwork(f):
        for p in (1,2):
            i=opening.index(p)
            x,y=local(15+33*(i%7),47+33*(i//7))
            bitmap=b''.join(f[3*((y+j)*1024+x):3*((y+j)*1024+x+32)] for j in range(32))
            if bitmap!=tiles[p-1]: return False
        return True
    d.wait('original PCX stones',artwork)
    for _ in range(4): click(232,32)
    def game(sequence,message):
        click(36,19)
        placed=[0]*42
        for i,c in enumerate(sequence):
            row=next((r for r in range(5,-1,-1) if not placed[r*7+c]),None)
            if row is not None: placed[row*7+c]=1+i%2
            if i==0: click(30+33*c,160)
            else: d.key(str(c+1))
        d.move(812,540)
        d.wait(message,lambda f:board(f)==placed and label(f,message))
        d.key('7')
        d.wait('finished board ignores moves',lambda f:board(f)==placed)
    game([0,1,0,1,0,1,0],'Player 1 wins')
    game([6,0,6,1,5,2,5,3],'Player 2 wins')
    game([0,1,1,2,6,2,2,3,6,3,5,3,3],'Player 1 wins')
    click(36,19)
    for _ in range(6): d.key('7')
    d.key('7'); d.key('1')
    d.wait('full column does not consume turn',lambda f:board(f)[35]==1 and board(f).count(0)==35)
    print('PASS: C4 Game Center launch, level-four reply, stock PCX stones, two-player mouse/keyboard, '
          'vertical, horizontal and diagonal wins, finished board, full column and New game')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art',type=Path)
    check(parser.parse_args().art)
