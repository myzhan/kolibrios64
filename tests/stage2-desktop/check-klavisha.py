#!/usr/bin/env python3
"""Exercise Klavisha's lesson selection and real Russian keyboard events."""
import argparse
from pathlib import Path
import runpy
import subprocess

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']
ROOT = helpers['ROOT']
FONT = (ROOT/'user/charsets/fonts/cp866-6x9.raw').read_bytes()
BIG = (ROOT/'user/klavisha/big.raw').read_bytes()
RED, GREEN, GRAY, BLACK, BG = (bytes.fromhex(c) for c in
                               ('aa0000', '00aa00', '777777', '000000', 'cccccc'))
X, Y = 122, 118


def matches(frame, x, y, rows):
    start = ((Y+y)*1024+X+x)*3
    return all(frame.startswith(row, start+j*3072) for j, row in enumerate(rows))


def count(frame, x, value, ink=GREEN):
    digits = f'{value:04d}'.encode('ascii')
    return matches(frame, x, 15, (b''.join(ink if FONT[c*9+j] & (1<<i) else BG
                                            for c in digits for i in range(6))
                                  for j in range(9)))


def letter(frame, col, char, ink):
    offset = char.encode('cp866')[0]*64
    return matches(frame, 18+18*col, 40,
                   (b''.join(ink if BIG[offset+2*j+i//8] & (128>>(i%8)) else BG
                             for i in range(16)) for j in range(32)))


def check(art):
    exe = art/'klavisha-lesson'
    subprocess.run(['cc', '-std=c11', '-O2', HERE/'klavisha-lesson.c', '-o', exe], check=True)
    subprocess.run([exe], check=True, timeout=20)
    ui = helpers['Desktop'](art)

    def close():
        ui.key('esc')
        ui.wait('Klavisha closes', lambda f: not count(f, 195, 1))

    def demo(f):
        return letter(f, 0, '\x07', RED) and letter(f, 2, 'К', BLACK)

    run_command(ui, 'klavisha')
    ui.move(935, 715)
    ui.wait('built-in demo', demo)
    ui.click(X+360, Y+17)
    ui.wait('next demo lesson', lambda f: letter(f, 3, 'K', BLACK)
            and letter(f, 4, 'L', BLACK))
    ui.click(X+675, Y+17)
    ui.wait('restart course', demo)
    close()

    run_command(ui, 'klavisha basekurs.kla')
    ui.move(935, 715)

    def first(f):
        return (count(f, 252, 35) and count(f, 195, 1) and count(f, 105, 0, RED)
                and letter(f, 0, 'ф', RED) and letter(f, 2, 'ф', BLACK))

    ui.wait('packed base course', first)
    ui.key('alt-2')  # LANG.INI selects Russian for Alt+2.
    ui.key('s')  # ы
    ui.wait('wrong letter leaves cursor in place', lambda f:
            count(f, 105, 1, RED) and letter(f, 0, 'ф', RED))
    ui.key('a')  # ф
    ui.key('spc')
    ui.wait('Russian letter and space advance', lambda f:
            count(f, 105, 1, RED) and letter(f, 0, 'ф', GRAY) and letter(f, 2, 'ф', RED))
    ui.click(X+505, Y+17)
    ui.wait('retry clears errors and progress', first)
    ui.key('alt-1')
    close()

    run_command(ui, 'klavisha sample.kla')
    ui.move(935, 715)
    ui.wait('unpacked sample', lambda f: count(f, 252, 9) and letter(f, 0, 'ф', RED)
            and letter(f, 1, 'ы', BLACK))
    ui.key('alt-2')
    for key in 'asdf':
        ui.key(key)
    ui.wait('sample advances four letters', lambda f: count(f, 105, 0, RED)
            and all(letter(f, i, c, GRAY) for i, c in enumerate('фыва')))
    ui.key('alt-1')
    close()
    ui.click(32, 754)
    ui.click(100, 596)
    ui.key('home')
    for _ in range(32):
        ui.key('right')
    ui.key('ret')
    ui.wait('Klavisha from Game Center', demo)
    close()
    print('PASS Klavisha demo, restart, packed and plain lessons, Russian input, errors and retry')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art.resolve())
