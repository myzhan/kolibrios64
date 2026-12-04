#!/usr/bin/env python3
"""Read all 52 dealt cards and exercise FreeCell's drag-and-drop in QEMU."""
import argparse
from pathlib import Path
import runpy
import subprocess
import time

here = Path(__file__).resolve().parent
h = runpy.run_path(str(here / 'demo-session.py'))
ox,oy = 152,126
suit_rows = ((8,28,62,127,54,8,28),(8,28,62,127,62,28,8),
             (28,28,107,127,54,8,28),(54,127,127,127,62,28,8))
ranks = ('A','2','3','4','5','6','7','8','9','10','J','Q','K')
font = (h['ROOT'] / 'user/charsets/fonts/cp866-6x9.raw').read_bytes()


def card_at(frame,x,y):
    def ink(px,py):
        k = 3*((oy+y+py)*1024+ox+x+px)
        return frame[k+1] == 0  # red or black on the white face
    suit = tuple(sum(1<<(6-i) for i in range(7) if ink(52+2*i,6+2*j)) for j in range(7))
    if suit not in suit_rows:
        return None
    rows = tuple(sum(1<<i for i in range(12) if ink(6+2*i,6+2*j)) for j in range(9))
    for rank in ranks:
        a,b = rank.ljust(2)
        expected = tuple((font[9*ord(a)+j]&63) | (font[9*ord(b)+j]&63)<<6 for j in range(9))
        if rows==expected:
            return suit_rows.index(suit),rank
    return None


def opening(frame):
    cards = tuple(card_at(frame,16+88*p,128+25*i) for p in range(8) for i in range(6+(p<4)))
    return cards if None not in cards and len(set(cards))==52 else False


def check(art):
    rules = art / 'freecell-rules'
    subprocess.run(['cc','-std=c99','-o',rules,here/'freecell-rules.c'],check=True)
    subprocess.run([rules],check=True)
    d = h['Desktop'](art)
    d.click(32,754)
    d.click(100,596)
    d.key('home')
    for _ in range(8): d.key('right')
    d.key('ret')
    d.move(920,710)
    start = d.wait('52 distinct card faces in 8 columns',opening)
    # Grab the bottom card of the first column, then release over a free cell.
    def drag(src,dest):
        d.move(ox+src[0]+36,oy+src[1]+48)
        h['runtime']['monitor'](art,'mouse_button 1')
        time.sleep(.12)
        d.move(ox+dest[0]+36,oy+dest[1]+48)
        time.sleep(.16)
        h['runtime']['monitor'](art,'mouse_button 0')
        time.sleep(.12)
        d.move(920,710)
    bottom=(16,278)
    slot=(16,16)
    drag(bottom,slot)
    d.wait('card in free cell',lambda f: card_at(f,*slot)==start[6] and card_at(f,16,253)==start[5])
    # A foundation of another suit must reject the card and restore its position.
    wrong_suit=(start[6][0]+1)%4
    drag(slot,(16+88*(4+wrong_suit),16))
    d.wait('illegal foundation rejected',lambda f: card_at(f,*slot)==start[6])
    drag(slot,(104,16))
    d.wait('transfer between free cells',lambda f: card_at(f,104,16)==start[6] and card_at(f,*slot) is None)
    d.key('r')
    d.wait('R reshuffles all cards',lambda f: (b:=opening(f)) and b!=start)
    d.key('esc')
    d.wait('closed',lambda f: card_at(f,16,128) is None)
    print('PASS FreeCell stock deal and card faces, drag, free cells, illegal drop, R and exit')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path)
    check(p.parse_args().art)
