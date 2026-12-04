#!/usr/bin/env python3
"""Compare Donkey's font and car to the stock artwork, then exercise the keyboard."""
import argparse
import configparser
from pathlib import Path
import runpy

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
root=h['ROOT']
game=root/'user/donkey'


def check(art):
    desktop=h['Desktop'](art)
    def pixel(frame,x,y):
        start=3*((224+y)*1024+280+x)
        return frame[start:start+3]
    font=(game/'az.bgr').read_bytes()
    def label(frame,text,x,y,background):
        for i,char in enumerate(text):
            for row in range(16):
                for col in range(11):
                    raw=b'\0\0\0'
                    if char!=' ':
                        off=3*(row*1012+(ord(char)-33)*11+col)
                        raw=font[off:off+3]
                    expected=raw[::-1] if any(raw) else (bytes.fromhex("888888") if y==48 and x+i*11+col<6 else background)
                    if pixel(frame,x+i*11+col,y+row)!=expected: return False
        return True
    car=(game/'car_01.bgr').read_bytes()
    def lane(frame,x):
        for y in range(130,39,-10):
            if all(pixel(frame,x+i%13,y+i//13)==car[i*3:i*3+3][::-1]
                   for i in range(13*34) if car[i*3:i*3+3]!=b'\x88'*3): return True
        return False
    config=configparser.ConfigParser();config.read(root/'user/settings/games.ini')
    names=[key for section in config.sections() if section!='Config' for key in config[section]]
    desktop.click(32,754);desktop.click(100,596)
    desktop.key('home')
    for _ in range(names.index('donkey')): desktop.key('right')
    desktop.key('ret');desktop.move(740,530)
    title=lambda f:label(f,'D O N K E Y  0.8',5,30,bytes.fromhex('000055'))
    desktop.wait('stock Donkey splash',title)
    desktop.key('spc')
    desktop.wait('right-hand car',lambda f:lane(f,147))
    desktop.key('spc')
    desktop.wait('left-hand car',lambda f:lane(f,107))
    desktop.key('ret')
    desktop.wait('pause overlay',lambda f:label(f,'P A U S E',5,30,bytes.fromhex('ee0000')))
    desktop.key('ret')
    desktop.wait('resume',lambda f:lane(f,107))
    # With the car stationary the stock game eventually counts a collision.
    # The independent glyph sample distinguishes the score from the BOOM animation.
    desktop.wait('donkey score after collision',
                 lambda f:any(label(f,str(n),5,48,bytes.fromhex('488888')) for n in range(1,10)),timeout=70)
    desktop.key('esc')
    desktop.wait('return to title',title)
    desktop.click(587,211)
    print('PASS: Donkey Game Center, original font, car in both lanes, pause, resume and Escape')


def audio(path):
    pitches=runpy.run_path(str(Path(__file__).with_name('check-piano.py')))['measure_tones'](path,.045)
    for divisor in (0xf89,0xfa9,0xf99,0xf59):
        frequency=1193182/divisor
        if not any(abs(p/frequency-1)<.0025 for p in pitches):
            raise ValueError(f'missing Donkey tone {frequency:.2f} Hz')
    print('PASS: recorded lane-change tone and all three PIT divisors of the collision sequence')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('art',type=Path)
    p.add_argument('--audio',action='store_true')
    args=p.parse_args()
    (audio if args.audio else check)(args.art)
