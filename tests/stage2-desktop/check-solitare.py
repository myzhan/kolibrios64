#!/usr/bin/env python3
"""Exercise the native Solitare V1.6 stock, tableau and drag handling."""
import argparse
from pathlib import Path
import runpy
import subprocess
import time

HERE = Path(__file__).resolve().parent
h = runpy.run_path(str(HERE / 'demo-session.py'))
run_command = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
X, Y = 100, 84
BACK, SLOT = (0, 0, 170), (24, 80, 24)
TABLEAU = [(40+105*i, 140+25*i) for i in range(7)]
STOCK, WASTE = (20, 20), (100, 20)

# Upper five bits of each row in Solitare's original font_5x7.
RANKS = ((14,17,17,31,17,17,17), (30,1,2,4,8,16,31), (30,1,1,14,1,1,31),
         (17,17,17,31,1,1,1), (31,16,16,30,1,1,31), (14,16,16,30,17,17,14),
         (31,1,2,4,8,8,8), (14,17,17,14,17,17,14), (14,17,17,15,1,1,14),
         (23,21,21,21,21,21,23), (3,1,1,1,1,17,14), (14,17,17,17,21,18,13),
         (17,18,20,24,20,18,17))
SUITS = ((10,31,31,14,4,0,0), (4,14,31,31,14,4,0),
         (4,4,31,31,4,4,14), (4,14,31,31,14,4,14))


def faces():
    for s, suit in enumerate(SUITS):
        ink = bytes.fromhex('cc0000' if s < 2 else '000000')
        for r, rank in enumerate(RANKS, 1):
            corner = b''.join(ink if bits & (16 >> i) else b'\xff'*3
                              for row in zip(rank, suit) for bits in row for i in range(5))
            yield corner, (s, r)


FACES = dict(faces())


def card(frame, x, y):
    start = 3*((Y+y+5)*1024+X+x+5)
    return FACES.get(b''.join(frame[i:i+15] for j in range(7)
                              for i in (start+3072*j, start+3072*j+18)))


def colors(frame, slots):
    return h['pixels'](frame, [(X+x+12, Y+y+12) for x, y in slots])


def opening(frame):
    hidden = [(40+105*i, 140+25*j) for i in range(7) for j in range(i)]
    slots = [WASTE] + [(420+80*i, 20) for i in range(4)]
    if colors(frame, hidden+[STOCK]+slots) != (BACK,)*22 + (SLOT,)*5:
        return False
    cards = tuple(card(frame, *p) for p in TABLEAU)
    return cards if None not in cards and len(set(cards)) == 7 else False


def check(art):
    exe = art/'solitare-rules'
    subprocess.run(['cc', '-std=c11', '-O2', HERE/'solitare-rules.c', '-o', exe], check=True)
    subprocess.run([exe], check=True, timeout=20)
    ui = h['Desktop'](art)
    run_command(ui, 'solitare')
    ui.move(920, 710)
    first = ui.wait('seven tableau faces, 21 backs and stock', opening)

    # Drag onto the gap between waste and foundations, then verify rollback.
    ui.move(X+75, Y+190)
    h['runtime']['monitor'](art, 'mouse_button 1')
    try:
        time.sleep(.15)
        ui.move(X+265, Y+70)
        ui.wait('card follows mouse', lambda f: card(f, 230, 20) == first[0]
                and colors(f, TABLEAU[:1]) == (SLOT,))
    finally:
        h['runtime']['monitor'](art, 'mouse_button 0')
    ui.wait('illegal drop restored', lambda f: opening(f) == first)

    seen = set(first)
    for n in range(24):
        ui.click(X+55, Y+70)
        face = ui.wait(f'waste card {n+1}', lambda f:
                       (c := card(f, *WASTE)) and c not in seen and c)
        seen.add(face)
    ui.wait('empty stock', lambda f: colors(f, [STOCK]) == (SLOT,))
    ui.click(X+55, Y+70)
    ui.move(920, 710)
    ui.wait('stock recycled, waste empty, tableau unchanged', lambda f: opening(f) == first)
    ui.key('esc')
    ui.wait('closed', lambda f: card(f, *TABLEAU[0]) is None)
    print('PASS Solitare deal, drag, invalid drop, 24 distinct waste cards, recycle and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art.resolve())
