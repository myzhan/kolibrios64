#!/usr/bin/env python3
"""Fly through an actual gap using the displayed stock bird and pipe artwork."""
import argparse
from pathlib import Path
import runpy
import time

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
# Original source centers against the inclusive maximum screen coordinates.
X,Y=(1023-400)//2,(767-376)//2+24
SKY=b'\x00\xff\xff'
assets=(h['ROOT']/'user/flpybird/sprites.bin').read_bytes()
palette=[int.from_bytes(assets[i:i+4],'little').to_bytes(3,'big') for i in range(0,244,4)]
bird=assets[244:624]
head=assets[624:1524]
body=assets[1524:]


def pixel(frame,x,y):
    i=3*(1024*(Y+y)+X+x)
    return frame[i:i+3]


def menu(frame):
    # Both horizontal pipes are rotated caps plus one repeated colour row.
    return all(pixel(frame,x,y+dy)==palette[head[(49-x)*50+y-156] if x<50 else body[y-156]]
               for x in (32,35,43,49,50,75,302,389) for y in range(156,206) for dy in (0,82))


def bird_at(frame):
    for y in range(352):
        if pixel(frame,109,y)==palette[9] and all(pixel(frame,100+x,y+dy)==palette[bird[19*dy+x]]
                                                  for x,dy in ((10,0),(1,1),(4,7),(13,6),(8,12),(8,17))):
            return y
    return None


def check(art):
    d=h['Desktop'](art)
    d.click(925,557)
    d.click(925,557)
    d.move(740,630)
    play(art,d)


def play(art,d):
    d.wait('original Floppy Bird two-pipe menu',menu)
    d.key('2')
    def capture():
        f=h['runtime']['logical_capture'](art,'demo.ppm')
        return h['runtime']['parse_ppm'](f)[2]
    def score_mark(frame,value,x,y):
        font=(h['ROOT']/'kernel/desktop/assets/classic-font.raw').read_bytes()
        # Directly check every foreground pixel of the final score digit.
        return all(pixel(frame,x+2*dx,y+2*dy)==b'\xff\xff\xff'
                   for dy,row in enumerate(font[ord(value)*9:ord(value)*9+9])
                   for dx in range(6) if row&(1<<dx))
    d.wait('three-digit live score and original bird',lambda f:score_mark(f,'0',118,10) and bird_at(f) is not None)
    before=d.wait('bird descends',lambda f:(cy if (cy:=bird_at(f)) is not None and cy>216 else None))
    d.key('spc')
    d.wait('space changes vertical velocity',lambda f:(cy:=bird_at(f)) is not None and cy<before-5)
    # Track the first pipe. Its body columns are visible to the right of the
    # bird before collision. Use its actual mouth to choose a flight target.
    target=205
    last_jump=0.0
    until=time.monotonic()+22
    while time.monotonic()<until:
        f=capture()
        cy=bird_at(f)
        if cy is None:
            continue
        if score_mark(f,'1',118,10) and not score_mark(f,'0',118,10):
            break
        for x in range(112,390,3):
            if pixel(f,x,4) not in (SKY,palette[0]):
                for gap in range(40,232):
                    if pixel(f,x,gap)==SKY and pixel(f,x,gap+2)==SKY and pixel(f,x,gap+70)==SKY:
                        target=gap+65
                        break
                break
        if cy>=target and time.monotonic()-last_jump>.22:
            h['runtime']['monitor'](art,'sendkey spc 25')
            last_jump=time.monotonic()
    else:
        raise ValueError('failed to navigate the first pipe and score')
    def over(f):
        return pixel(f,0,0)==SKY and bird_at(f) is None and score_mark(f,'1',244,157)
    d.wait('collision and score on game over',over,timeout=8)
    d.key('spc')
    d.wait('restart with a fresh score',lambda f:bird_at(f) is not None and score_mark(f,'0',118,10))
    d.wait('ground collision',lambda f:bird_at(f) is None and score_mark(f,'0',244,157),timeout=8)
    d.key('esc')
    d.wait('return to menu',menu)
    d.key('1')
    d.wait('fast game starts',lambda f:bird_at(f) is not None)
    print('PASS: original Floppy Bird artwork, both speeds, jump, passing a pipe, score, collision, restart and menu')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path)
    check(p.parse_args().art)
