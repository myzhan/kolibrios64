#!/usr/bin/env python3
"""Check Invaders menu artwork, screens, formation, ship, shot and pause."""
import argparse
from pathlib import Path
import runpy
import subprocess

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE / 'demo-session.py'))
run_command = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
X, Y = 100, 124

# Opaque horizontal RGB runs from the original GIFs. Compare directly with
# the guest, independently of the native sprite generator and moving stars.
MENU = (
    (30+130, 200+11, '003400043e04044e04044e04044e04044e04046e04046e04047e04048e04'),
    (80+25, 250+4, '349604349a042c960454ba0464ce0464ce0464ce0464ce0464ce043c7204'),
    (120+68, 300+11, '043e04044a04044a04044e04045204046a04046e04147a04248604248a04'),
    (150+86, 350+6, '248e042c92042c9204349a043ca60454b60454ba045cbe0454ba0454be04'),
)
LOGO = bytes.fromhex('64ca0464ce044cb6044cb2043ca604349a04248e04147e04147a04046604')
H = bytes.fromhex('2cbe0434ce040c3204040204040204040204144e042cbe042cb2040c2604')
ZERO = bytes.fromhex('0c0e04ecbe04fcce04ecbe04bc9a04cca604fcce04fcce04bc9a040c0e04')
FIVE = bytes.fromhex('fcce04fcce04fcce04fcce04fcce04fcce04fcce04dcb2042c2604')
SCORES = bytes.fromhex('fcd204fcce04ecbe049c7e041c1a042c2e049c9a04ece204fcf604fcf204')
SHIP = bytes.fromhex('7f7fba7d7da76071b2a249a28452ab3434847b719f7d86a777779e7d859e')
ENEMY4 = bytes.fromhex('5462542c362444463c4c42545c566c303a44141214201e1c3c363c0c0a0c')
BULLET = bytes.fromhex('0402844402fc84fefcfcfefcfcfefc84fefc4402fc040284')
PAUSE = bytes.fromhex('cc0204bc0204ac02049c02049402048c02045c02044c02042c0204240204')


def strip(frame, x, y, width):
    start = 3 * ((Y+y)*1024 + X+x)
    return frame[start:start+3*width]


def menu(selected):
    samples = []
    for index, (x, y, data) in enumerate(MENU):
        rgb = bytes.fromhex(data)
        if index == selected:
            # The original aimgtoimg2 rotates RGB to BRG on the focused item.
            rgb = bytes(channel for pixel in zip(rgb[2::3], rgb[::3], rgb[1::3])
                        for channel in pixel)
        samples.append((x, y, rgb))
    return lambda f: strip(f, 50+390, 80+6, 10) == LOGO and all(
        strip(f, x, y, 10) == rgb for x, y, rgb in samples)


def ship(f, x):
    return strip(f, x+20, 421+24, 10) == SHIP


def paused(f):
    return strip(f, 150+93, 180+25, 10) == PAUSE


def check(art):
    exe = art/'invaders-logic'
    subprocess.run(['cc', '-std=c11', '-O2', HERE/'invaders-logic.c', '-o', exe], check=True)
    subprocess.run([exe], check=True, timeout=10)
    ui = helpers['Desktop'](art)
    ui.move(940, 700)
    desktop = ui.wait('desktop', lambda f: strip(f, 110, 230, 300))
    run_command(ui, 'invaders')
    ui.move(940, 700)
    ui.wait('logo and Start', menu(0))
    ui.key('up')
    ui.wait('wrap to Exit', menu(3))
    ui.key('down')
    ui.wait('wrap to Start', menu(0))
    ui.key('down')
    ui.wait('About selected', menu(1))
    ui.key('ret')
    ui.wait('Hidnplayrs invaders', lambda f: strip(f, 50+18, 100+12, 10) == H)
    ui.key('esc')
    ui.wait('back from About', menu(1))
    ui.key('down')
    ui.wait('Highscores selected', menu(2))
    ui.key('ret')
    # The supplied invaders.dat starts with Hidnplayr and 10 units of 5 points.
    ui.wait('Highscores with decoded first name and 000050', lambda f:
            strip(f, 60+321, 40+11, 10) == SCORES and strip(f, 100+18, 120+12, 10) == H
            and all(strip(f, 420+20*i+2, 120+17, 10) == ZERO for i in (0, 1, 2, 3, 5))
            and strip(f, 420+20*4+2, 120+17, 9) == FIVE)
    ui.key('esc')
    ui.wait('back from Highscores', menu(2))
    ui.key('up')
    ui.key('up')
    ui.wait('Start selected', menu(0))
    ui.key('ret')
    ui.wait('level 1 and centered ship', lambda f:
            ship(f, 304) and strip(f, 0, 50+17, 640).count(ENEMY4) == 5)
    ui.key('right')
    ui.wait('ship steps seven pixels right', lambda f: ship(f, 311))
    ui.key('left')
    ui.wait('ship steps back', lambda f: ship(f, 304))

    # Read immediately after the make code. At 12 pixels per tick the
    # bullet can reach the bottom row of enemies in under a quarter second.
    helpers['runtime']['monitor'](art, 'sendkey up 35')
    ui.wait('bullet on the centered trajectory', lambda f: any(
        strip(f, 304+11+1, y+7, 8) == BULLET for y in range(421-12, 0, -12)),
        interval=.01, timeout=4)
    ui.key('p')
    ui.wait('pause overlay', paused)
    ui.key('left')
    ui.wait('movement ignored while paused', lambda f: paused(f) and ship(f, 304))
    ui.key('p')
    ui.wait('resumed', lambda f: not paused(f) and ship(f, 304))
    ui.key('esc')
    ui.wait('return to menu', menu(0))
    ui.key('esc')
    ui.wait('desktop restored', lambda f: strip(f, 110, 230, 300) == desktop)
    print('PASS Invaders artwork, menu, about, highscores, flight, firing, pause and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art.resolve())
