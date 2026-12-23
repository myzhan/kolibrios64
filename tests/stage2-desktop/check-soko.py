#!/usr/bin/env python3
"""Read the original Soko skin, navigate the level list and solve Microban 1."""
import argparse
from pathlib import Path
import runpy
import subprocess

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']
ROOT = helpers['ROOT']
FONT = (ROOT/'user/charsets/fonts/cp866-6x9.raw').read_bytes()
SKIN = (ROOT/'user/soko/data/skin.raw').read_bytes()
BACK = bytes.fromhex('aabbcc')
INK = bytes.fromhex('4e00e7')
X, Y = 150, 74


def bitmap(frame, x, y, width, expected):
    row = width*3
    start = ((Y+y)*1024 + X+x)*3
    return all(frame[start+3072*i:start+3072*i+row] == expected[i*row:(i+1)*row]
               for i in range(len(expected)//row))


def label(frame, x, y, s, ink=INK):
    expected = b''.join(ink if FONT[9*ord(c)+j] & (1<<i) else BACK
                        for j in range(9) for c in s for i in range(6))
    return bitmap(frame, x, y, 6*len(s), expected)


def tile(frame, x, y, index):
    expected = BACK*256 if index is None else b''.join(
        SKIN[i:i+3][::-1] for i in range(index*768, (index+1)*768, 3))
    return bitmap(frame, 43+16*x, 40+16*y, 16, expected)


def check(art):
    for name in ('soko-rules', 'soko-levels'):
        exe = art/name
        subprocess.run(['cc', '-std=c11', '-O2', HERE/(name+'.c'), '-o', exe], check=True)
        args = sorted((ROOT/'user/soko/data').rglob('*.lev')) if name == 'soko-levels' else []
        subprocess.run([exe, *args], check=True, timeout=20)
    ui = helpers['Desktop'](art)
    run_command(ui, '/kolibrios/games/soko/soko')
    ui.move(830, 660)

    def page(number, name):
        ui.wait('Soko '+name, lambda f: label(f,40,45,f'{number:03d}.') and
                label(f,65,45,name) and label(f,40,148,'Choose a level'))

    def board(f):
        return (tile(f,2,7,0) and tile(f,2,3,5) and tile(f,7,3,9)
                          and tile(f,3,0,1) and tile(f,2,2,None))

    page(0,'My First Soko')
    ui.key('pgdn')
    page(10,'Think First!')
    ui.key('pgup')
    page(0,'My First Soko')
    ui.key('0')
    ui.wait('original skin and initial positions',board)
    for _ in range(4):
        ui.key('up')
    ui.wait('walk and push a box',lambda f: tile(f,2,3,0) and tile(f,2,2,5)
            and tile(f,2,7,None))
    ui.key('esc')
    ui.wait('restart from compressed level',board)
    ui.key('home')
    page(0,'My First Soko')

    ui.key('spc')
    for c in 'lev/microban.lev':
        ui.key({'/':'slash','.':'dot'}.get(c,c))
    ui.key('x')
    ui.key('backspace')
    ui.key('ret')
    page(0,'1')
    ui.key('0')
    ui.wait('Microban 1',lambda f: tile(f,2,3,0) and tile(f,1,3,6)
            and tile(f,2,1,9) and tile(f,3,4,5))
    # Free the player from the left corridor, temporarily move the
    # box on its goal, then restore it and push the second box up.
    ui.key('left')
    directions = dict(l='left', r='right', u='up', d='down')
    for step in 'dlurrrdlullddruluruuldrddrruldluu':
        ui.key(directions[step])
    ui.wait('Microban solved',lambda f: tile(f,2,1,6) and tile(f,1,3,6)
            and tile(f,2,2,0) and label(f,5,25,"You've completed",bytes.fromhex('ac0000')))
    ui.key('ret')
    page(0,'1')
    ui.key('esc')
    ui.wait('Soko closes',lambda f:not label(f,40,148,'Choose a level'))
    print('PASS Soko paging, original tiles, push, restart, Home, file input and Microban victory')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art.resolve())
