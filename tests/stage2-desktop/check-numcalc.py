#!/usr/bin/env python3
"""Test the resident NumLock calculator launcher on a running desktop."""
import argparse
import json
import socket
import time
from pathlib import Path
import runpy

here = Path(__file__).resolve().parent
ui = runpy.run_path(str(here / 'demo-session.py'))
lock_state = runpy.run_path(str(here / 'check-keybi.py'))['lock_state']
heading = ui['runtime']['glyph_line']('Calculator', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))


def calculator(rgb):
    # Spawned windows can occupy any slot. Match the full 80x16 heading.
    width = 80 * 3
    index = 0
    while True:
        index = rgb.find(heading[6*width:7*width], index)
        if index < 0:
            return False
        start = index - 6 * 3072
        if all(rgb[start+i*3072:start+i*3072+width] == heading[i*width:(i+1)*width] for i in range(16)):
            return True
        index += 1


def double_numlock(work):
    # Inject both taps before the resident task can poll the final state.
    # Keep the standalone HMP-only desktop launcher usable as well.
    if not (work / 'qmp.sock').exists():
        for _ in range(2):
            ui['runtime']['monitor'](work, 'sendkey num_lock 5')
            time.sleep(.02)
        return
    qmp = runpy.run_path(str(here / 'check-hot-angles.py'))['qmp']
    with socket.socket(socket.AF_UNIX) as conn:
        conn.settimeout(10)
        conn.connect(str(work / 'qmp.sock'))
        with conn.makefile('rwb') as stream:
            if 'QMP' not in json.loads(stream.readline()):
                raise ValueError('missing QMP greeting')
            qmp(stream, 'qmp_capabilities')
            qmp(stream, 'input-send-event', events=[
                {'type': 'key', 'data': {'down': down, 'key': {'type': 'qcode', 'data': 'num_lock'}}}
                for down in (True, False, True, False)])


def check(work):
    desktop = ui['Desktop'](work)

    def launch(program):
        desktop.click(32, 754)
        desktop.click(100, 699)
        for key in program:
            desktop.key(key)
        desktop.key('ret')

    launch('keybi')
    initial = list(desktop.wait('lock indicators', lock_state))
    launch('numcalc')
    launch('numcalc')  # another registration must not spawn a second calculator
    for index, key in ((1, 'caps_lock'), (2, 'scroll_lock'), (1, 'caps_lock'), (2, 'scroll_lock')):
        desktop.key(key)
        initial[index] = not initial[index]
        desktop.wait('only lock indicators change on ' + key,
                     lambda rgb: lock_state(rgb) == tuple(initial) and not calculator(rgb), timeout=6)

    for modifier in ('shift', 'ctrl_r'):
        desktop.key(modifier + '-num_lock')
        initial[0] = not initial[0]
        desktop.wait('ignore modified NumLock under ' + modifier,
                     lambda rgb: lock_state(rgb) == tuple(initial) and not calculator(rgb), timeout=6)

    for _ in range(2):
        desktop.key('num_lock')
        initial[0] = not initial[0]
        desktop.wait('Calculator from unfocused NumCalc', calculator, timeout=6)
        desktop.key('esc')
        desktop.wait('single Calculator closed and NumLock changed',
                     lambda rgb: lock_state(rgb) == tuple(initial) and not calculator(rgb), timeout=6)
    double_numlock(work)
    desktop.wait('calculator after double NumLock', calculator, timeout=6)
    desktop.key('esc')
    desktop.wait('second queued calculator', calculator, timeout=6)
    desktop.key('esc')
    desktop.wait('exactly two launches, final lock state unchanged',
                 lambda rgb: lock_state(rgb) == tuple(initial) and not calculator(rgb), timeout=6)
    print('PASS NumCalc singleton, lock and modifier filtering, both edges and rapid double NumLock')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('guest', type=Path)
    check(parser.parse_args().guest)
