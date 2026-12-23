#!/usr/bin/env python3
"""Rocket Forces gameplay from the original HUD and object coordinates."""
import argparse
from pathlib import Path
import runpy

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']
FONT = (HERE.parents[1]/'user/charsets/fonts/cp866-6x9.raw').read_bytes()
X, Y = 10, 64
BLACK = bytes(3)
WHITE = b'\xff'*3
RED = bytes.fromhex('ff0000')
GREEN = bytes.fromhex('00ff00')
YELLOW = bytes.fromhex('ffff00')
GRAY = b'\xc0'*3


def area(f, x, y, w, h):
    i = ((Y+y)*1024+X+x)*3
    return b''.join(f[j:j+w*3] for j in range(i, i+3072*h, 3072))


def label(f, x, y, value):
    expected = b''.join(WHITE if FONT[9*ord(c)+row] & (1 << bit) else BLACK
                        for row in range(9) for c in value for bit in range(6))
    return area(f, x, y, 6*len(value), 9) == expected


def initial(f):
    # The ten homes have a gap around the fixed cannon base.
    homes = [*range(20, 250, 50), *range(400, 650, 50)]
    return (label(f, 8, 10, 'Population:') and label(f, 79, 10, '100')
            and label(f, 8, 22, 'Score:') and label(f, 49, 22, '0000')
            and all(area(f, x, 478, 21, 1) == GRAY*21 for x in homes)
            and area(f, 301, 478, 29, 1) == WHITE*29)


def marked(f, x, y):
    return area(f, x-2, y, 5, 1) == RED*2 + BLACK + RED*2


def check(art):
    ui = helpers['Desktop'](art)
    ui.move(920, 610)
    desktop = ui.wait('desktop', lambda f: area(f, 0, 440, 640, 40))
    run_command(ui, 'rforces')
    ui.wait('population, score, houses and cannon', initial)
    ui.click(X+315, Y+75)
    ui.move(X+420, Y+145)
    ui.wait('cross and ascending rocket', lambda f: marked(f, 315, 75)
            and GREEN*2 in area(f, 310, 80, 11, 378), interval=.04)
    ui.click(X+420, Y+145)
    ui.move(740, 512)
    ui.wait('independent second target', lambda f: marked(f, 420, 145))
    ui.wait('detonation on target', lambda f: any(
        area(f, x-12, y-12, 25, 25).count(YELLOW) >= 6
        for x,y in ((315,75), (420,145))), interval=.04)
    ui.wait('explosions dissipate', lambda f: all(
        YELLOW not in area(f,x-12,y-12,25,25) and not marked(f,x,y)
        for x,y in ((315,75),(420,145))))
    ui.click(X+200, Y+100)
    ui.move(X+244, Y+140)
    ui.wait('new target before reset', lambda f: marked(f,200,100))
    ui.key('f2')
    ui.wait('F2 restores the city and clears the target',
            lambda f: initial(f) and area(f,198,100,5,1) == BLACK*5)
    ui.move(920,610)
    ui.key('esc')
    ui.wait('Esc closes Rocket Forces', lambda f: area(f,0,440,640,40) == desktop)
    print('PASS Rocket Forces HUD, buildings, launch, multiple targets, detonation, F2 and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art.resolve())
