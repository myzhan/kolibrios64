#!/usr/bin/env python3
"""Read the native boards from the desktop using the original 6x9 font."""
import argparse
from pathlib import Path
import runpy
import time

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
font = (h['ROOT'] / 'user/charsets/fonts/cp866-6x9.raw').read_bytes()


def glyphs(frame, x, y, text, ink):
    for n, char in enumerate(text.encode('cp866')):
        for row in range(9):
            bits = font[9*char+row]
            start = 3*((y+row)*1024+x+6*n)
            for bit in range(6):
                pos = start+bit*3
                if (frame[pos:pos+3] == ink) != bool(bits & (1 << bit)):
                    return False
    return True


def numbers(d, russian=False):
    black = bytes(3)

    left = 370 if russian else 416
    title = 'Соберите все числа от 10 до 90 по порядку...' if russian else 'Collect all numbers from 10 to 90 in order...'
    victory = 'Вы нашли все числа! :)' if russian else 'You have found all numbers! :)'
    d.wait('localized instructions', lambda f: glyphs(f, 304 if russian else 302, 204, title, black))

    def tile(i):
        return 300+30*(i%9), 214+30*(i//9)

    def board(frame):
        by_value = {}
        for i in range(81):
            x, y = tile(i)
            value = 0
            for offset in (11, 17):
                digit = next((j for j in range(10) if glyphs(frame, x+offset, y+11, str(j), black)), None)
                if digit is None:
                    return None
                value = value*10+digit
            by_value[value] = (x, y)
        return by_value if set(by_value) == set(range(10, 91)) else None

    def counters(frame, value):
        return (glyphs(frame, left, 489, str(value), black) and
                glyphs(frame, 552, 489, f'{91-value:02}', black))

    old = d.wait('10 through 90 exactly once', board)
    d.key('f2')
    tiles = d.wait('F2 reshuffles', lambda f: (b := board(f)) and b != old and b)
    x, y = tiles[90]
    d.click(x+4, y+4)
    d.move(600, 540)
    d.wait('ignore wrong number', lambda f: board(f) == tiles and counters(f, 10))
    for value in range(10, 91):
        x, y = tiles[value]
        d.click(x+7, y+7)
        if value in (10, 50, 89):
            d.move(600, 540)
            d.wait('clear tile and update counters', lambda f: counters(f, value+1) and
                   h['pixels'](f, [(x+4, y+4)]) == ((220, 255, 220),))
    d.move(600, 540)
    d.wait('all numbers collected', lambda f: glyphs(f, 370, 300, victory, black))
    d.click(425, 320)
    d.wait('restart from victory', board)
    print('PASS: FindNumbers permutation, ordering, counters, victory and restart')


def foxhunt(d):
    blue, green, red = map(bytes.fromhex, ('2222ff', '227722', 'ff2222'))

    def cell(i):
        return 111+20*(i%8), 160+20*(i//8)

    def press(i, right=False):
        d.move(*cell(i))
        h['runtime']['monitor'](d.art, 'mouse_button 2' if right else 'mouse_button 1')
        time.sleep(.12)
        h['runtime']['monitor'](d.art, 'mouse_button 0')
        time.sleep(.1)

    def fresh(f):
        return glyphs(f, 160, 134, 'F:4/4', blue) and glyphs(f, 215, 134, 'M:0', blue)

    def marked(f, i):
        return glyphs(f, *cell(i), 'F', green)

    def snapshot(command):
        reply = str(h['runtime']['monitor'](d.art, command+' foxes', timeout=30))
        if 'Error' in reply or 'does not support' in reply:
            raise ValueError(reply)
        if command == 'loadvm':
            d.cursor = saved[:]

    d.wait('four hidden foxes', fresh)
    saved = d.cursor[:]
    snapshot('savevm')
    # Two disjoint guesses cannot both win. A loss reveals the true board.
    for start in (0, 4):
        for i in range(start, start+4):
            press(i, True)
        d.move(340, 340)

        def ending(f):
            foxes = {i for i in range(64) for x, y in [cell(i)] if glyphs(f, x+2, y+2, 'F', red)}
            if len(foxes) == 4:
                return foxes
            if (34, 119, 34) in h['pixels'](f, [(x, y) for x in range(136, 230) for y in range(324, 333)]):
                return 'won'
        found = d.wait('four red foxes or victory', ending)
        snapshot('loadvm')
        d.wait('restore starting position', fresh)
        if found != 'won':
            break
    else:
        raise AssertionError('both guesses won')
    for i in (0, 7, 27, 56, 63, min(found)):
        count = sum(i%8 == j%8 or i//8 == j//8 or abs(i%8-j%8) == abs(i//8-j//8) for j in found)
        press(i)
        press(i, True)
        d.move(310, 330)
        d.wait('row, column and diagonal clue', lambda f: glyphs(f, *cell(i), str(count), blue))
        press(i)
    press(0, True)
    press(0)
    d.move(310, 330)
    d.wait('marked cell refuses clue', lambda f: marked(f, 0))
    press(0, True)
    for i in sorted(found):
        press(i, True)
    d.move(310, 330)

    def victory(f):
        return all(marked(f, j) for j in found) and (34, 119, 34) in h['pixels'](
            f, [(x, y) for x in range(136, 230) for y in range(324, 333)])

    d.wait('victory after marking exactly four foxes', victory)
    press(min(found), True)
    d.move(310, 330)
    d.wait('finished board locked', victory)
    d.click(116, 135)
    d.move(310, 330)
    d.wait('New clears board and counters', fresh)
    print('PASS: FoxHunt visibility, marking, both outcomes and reset')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('game', choices=['numbers', 'numbers-ru', 'foxhunt'])
    args = parser.parse_args()
    desktop = h['Desktop'](args.art)
    desktop.move(680, 510)
    desktop.key('meta_l-r')
    time.sleep(.5)
    for key in args.game.removesuffix('-ru'):
        desktop.key(key)
    desktop.key('ret')
    if args.game == 'foxhunt':
        foxhunt(desktop)
    else:
        numbers(desktop, args.game == 'numbers-ru')
