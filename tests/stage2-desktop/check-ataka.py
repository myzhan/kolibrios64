#!/usr/bin/env python3
"""Check ATAKA's menu, stock graphics, shield input, timing and PC speaker."""
import argparse
import configparser
from pathlib import Path
import runpy

here = Path(__file__).resolve().parent
h = runpy.run_path(str(here / 'demo-session.py'))
app = h['ROOT'] / 'user/ataka'


def check(art):
    d = h['Desktop'](art)
    data = (app / 'art.bin').read_bytes()
    font = (h['ROOT'] / 'user/charsets/fonts/cp866-8x16.raw').read_bytes()
    def title(frame):
        # Original ATAKA title overdraws its 8x16 glyphs at four offsets.
        ink = set()
        for n,c in enumerate(b'ATAKA'):
            for y,row in enumerate(font[c*16:c*16+16]):
                for x in range(8):
                    if row & (128>>x):
                        for dx,dy in ((0,0),(0,1),(1,1),(1,0)):
                            ink.add((x+8*n+dx,y+dy))
        points = [(240+x,184+y) for y in range(17) for x in range(41)]
        return h['pixels'](frame,points) == tuple(((187,)*3 if (x,y) in ink else (0,)*3)
                                                   for y in range(17) for x in range(41))
    def shield_matches(frame,side):
        x = 90 if side<2 else 200
        y = 105 if side%2 else 70
        # Use the central area. The bullets overlay pixels near the corners.
        points = [(100+x+i,124+y+j) for j in range(5,14) for i in range(7,11)]
        offset = 1024+60000+side*1200
        wanted = [offset+3*(20*j+i) for j in range(5,14) for i in range(7,11)]
        return h['pixels'](frame,points) == tuple(tuple(data[p:p+3][::-1]) for p in wanted)
    def health(frame):
        points = [(100+x,124) for x in range(300)]
        row = h['pixels'](frame,points)
        value = row.count((0,0,255))
        return value if row == ((0,0,255),)*value+((255,0,0),)*(300-value) else -1

    catalogue = configparser.ConfigParser()
    catalogue.read(h['ROOT'] / 'user/settings/games.ini')
    names = [key for group in catalogue.sections() if group!='Config' for key in catalogue[group]]
    d.click(32,754)
    d.click(100,596)
    d.key('home')
    for _ in range(names.index('ataka')):
        d.key('right')
    d.key('ret')
    d.move(800,550)
    d.wait('ATAKA title',title)
    d.key('1')
    d.wait('initial shield and health',lambda f: shield_matches(f,3) and health(f)==24)
    d.wait('first successful block',lambda f: health(f)==27)
    d.key('p')
    d.wait('pause menu',title)
    d.key('2')
    d.wait('resume retained health',lambda f: health(f)==27)
    for key,side in [('left',0),('end',1),('right',2),('pgdn',3)]:
        d.key(key)
        d.wait('shield position '+key,lambda f: shield_matches(f,side))
    d.key('p')
    d.wait('pause before restart',title)
    d.key('1')
    d.key('4')
    d.wait('fresh health and northwest shield',lambda f: health(f)==24 and shield_matches(f,0))
    d.wait('first hit',lambda f: health(f)==12)
    d.wait('defeat returns to menu',title,timeout=35)
    d.key('esc')
    d.wait('closed',lambda f: not title(f))
    print('PASS ATAKA original launcher and graphics, health, four shields, pause, resume, restart and defeat')


def audio(path):
    pitches = runpy.run_path(str(here / 'check-piano.py'))['measure_tones'](path,.060)
    for divisor in (0x3f7c >> 6, 0x4742 >> 3):
        frequency = 1193182/divisor
        assert any(abs(p/frequency-1)<.02 for p in pitches), f'missing {frequency:.1f} Hz'
    print('PASS ATAKA block and damage speaker pitches')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path)
    p.add_argument('--audio',action='store_true')
    args = p.parse_args()
    (audio if args.audio else check)(args.art)
