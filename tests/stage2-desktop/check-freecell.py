#!/usr/bin/env python3
"""Read all 52 cards in both FreeCell variants and exercise drag and click moves."""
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


def classic_faces():
    # Use the shipped top-down BGR artwork and font as independent references.
    artwork = (h['ROOT'] / 'user/freecell/classic-pips.bgr').read_bytes()
    faces = {}
    for suit in range(4):
        ink = bytes.fromhex('ff0000' if suit < 2 else '000000')
        end = (suit+1)*(16*16*2+8*8)*3
        # Ignore the first pip row where the final font row may overlap.
        pip = b''.join(artwork[i:i+3][::-1] for i in range(end-7*8*3, end, 3))
        for rank in ranks:
            label = b''.join(ink if font[9*ord(c)+y] & (1<<x) else b'\xff'*3
                             for y in range(8) for c in rank.ljust(2) for x in range(6))
            faces[label+pip] = (suit,rank)
    assert len(faces) == 52
    return faces


def check_classic(d):
    faces = classic_faces()
    slot = (100,146)
    positions = [(100+85*col,271+30*row) for col in range(8) for row in range(6+(col<4))]
    probes = [(x+6,y+7) for x,y in positions] + [(106+85*col,153) for col in range(8)]
    background = d.wait('desktop before MeOS Freecell', lambda f:h['pixels'](f,probes))
    run = runpy.run_path(str(here/'check-ac97snd.py'))['run_command']
    run(d,'/kolibrios/games/freecell')
    d.move(920,710)
    d.wait('empty MeOS Freecell table', lambda f:set(h['pixels'](f,probes)) == {(0,128,0)})

    def index(frame,x,y):
        def rows(start,end,width):
            offset = 3*(y*1024+x+4)
            return b''.join(frame[i:i+width*3] for i in range(offset+3072*start,offset+3072*end,3072))
        return rows(4,12,12) + rows(13,20,8)

    def deal(frame):
        cards = tuple(faces.get(index(frame,*p)) for p in positions)
        return cards if None not in cards and len(set(cards)) == 52 else False

    d.click(140,133)
    first = d.wait('New game deals all ranks and suits into 7/6 rows', deal)
    x,y = positions[6]
    d.click(x+38,y+50)
    invert = bytes(range(255,-1,-1))
    d.wait('click inverts selected face', lambda f:faces.get(index(f,x,y).translate(invert)) == first[6])
    d.click(slot[0]+38,slot[1]+50)
    d.wait('selected card moves into temporary cell', lambda f:
           faces.get(index(f,*slot)) == first[6] and faces.get(index(f,*positions[5])) == first[5]
           and h['pixels'](f,[(x+38,y+110)]) == ((0,128,0),))
    d.click(140,133)
    d.wait('New game clears temporary cells and reshuffles', lambda f:
           (cards:=deal(f)) and cards != first and h['pixels'](f,[(106,153)]) == ((0,128,0),))
    d.click(225,133)
    d.move(920,710)
    d.wait('Exit closes MeOS Freecell', lambda f:h['pixels'](f,probes) == background)
    print('PASS MeOS Freecell empty table, 52 faces, selection, transfer, reshuffle and exit')


def check(art):
    for name in ('freecell-rules', 'classic-freecell-rules'):
        rules = art / name
        subprocess.run(['cc','-std=c99','-o',rules,here/(name+'.c')],check=True)
        subprocess.run([rules],check=True,timeout=15)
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
    check_classic(d)


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path)
    check(p.parse_args().art)
