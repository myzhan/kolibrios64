#!/usr/bin/env python3
"""Drive Heliothryx through launch, shooting, pause, resume and menu exit."""
import argparse
from pathlib import Path
import runpy

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE / 'demo-session.py'))
run_command = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']


def audio(path):
    read_audio = runpy.run_path(str(HERE / 'check-playnote.py'))['read_audio']
    rate, pcm = read_audio(path)
    # The 16 kHz synthesizer supplies three frames per sample at 48 kHz.
    active = sum(abs(v) > 200 for v in pcm)
    repeats = sum(a == b and abs(a) > 200 for a, b in zip(pcm, pcm[1:]))
    if rate != 48000 or active < 5000 or repeats < active // 2:
        raise ValueError(f'bad Heliothryx PCM: {rate} Hz, {active} active, {repeats} repeated')
    print('PASS Heliothryx synthesized audio via AC97')


def check(art):
    ui = helpers['Desktop'](art)
    ui.move(950, 700)
    sample = [(x, 390) for x in range(270, 760, 40)]
    desktop = ui.wait('desktop', lambda f: helpers['pixels'](f, sample))
    run_command(ui, 'heliothryx')
    ui.move(950, 700)

    # The original 320x180 game draws a 13-row 0x668899AA selection bar
    # over a black star field. Sample its left margin at the original 2x scale.
    left, top = 100, 124
    bar = bytes.fromhex('363d44')

    def stripe(f, y):
        i = 3 * (1024*y + left + 4)
        return f[i:i+84].count(bar) >= 22

    def selected(row, scale=2):
        return lambda f: stripe(f, top+scale*(row+3)) and stripe(f, top+scale*(row+10))

    def meters(f):
        # rsgamedraw.c spaces the eight health bars four pixels apart
        # and the 24 blue ammunition bars two pixels apart.
        y = top + 2*23
        health = helpers['pixels'](f, [(left+2*(8+4*i), y) for i in range(8)])
        if health.count((51, 153, 51)) < 5:
            return 0
        ammo = helpers['pixels'](f, [(left+2*(260+2*i), y) for i in range(24)])
        return ammo.count((51, 102, 255))

    ui.wait('Start selected', selected(80), timeout=75, interval=.35)
    ui.key('down')
    ui.wait('Settings selected', selected(95))
    ui.key('ret')
    # The first selectable settings item is the scale control on row 65.
    ui.key('left')
    ui.wait('native scale', selected(65, 1))
    ui.key('right')
    ui.wait('double scale restored', selected(65))
    ui.key('esc')
    ui.wait('Start selected again', selected(80))
    ui.key('ret')
    ui.wait('full ammunition and health', lambda f: meters(f) == 24)
    helpers['runtime']['monitor'](art, 'sendkey a 600')
    ui.wait('fire consumes ammunition', lambda f: 0 < meters(f) < 24, interval=.04)
    ui.key('esc')
    ui.wait('pause with Resume selected', selected(80))
    ui.key('ret')
    ui.wait('game resumes and ammunition refills', lambda f: meters(f) == 24)
    ui.key('esc')
    ui.wait('pause again', selected(80))
    ui.key('down')
    ui.wait('Exit to main menu selected', selected(95))
    ui.key('ret')
    ui.wait('Start selected on return', selected(80))
    for row in (95, 110, 125):
        ui.key('down')
        ui.wait(f'main menu selection at row {row}', selected(row))
    ui.key('ret')
    ui.wait('Quit restores desktop', lambda f: helpers['pixels'](f, sample) == desktop)
    print('PASS Heliothryx main menu, health, shooting, reload, pause, resume and quit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--audio', action='store_true')
    parser.add_argument('path', type=Path)
    args = parser.parse_args()
    (audio if args.audio else check)(args.path.resolve())
