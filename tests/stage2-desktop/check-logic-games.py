#!/usr/bin/env python3
"""Play the stock Lights and Memory entries via the Game Center and verify their boards."""
import argparse
from collections import Counter
from pathlib import Path
import runpy
from PIL import Image

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))


def open_game(d, left):
    d.click(32, 754)
    d.click(100, 596)
    d.key('end')
    for _ in range(left):
        d.key('left')
    d.key('ret')
    d.move(680, 495)


def lights(d):
    open_game(d, 4)
    points = [(165+35*x, 190+35*y) for y in range(5) for x in range(5)]
    off, on = (0, 0, 248), (255, 255, 0)
    state = set()

    def push(i):
        x, y = i % 5, i // 5
        d.click(*points[i])
        d.move(410, 430)
        state.symmetric_difference_update({b*5+a for a,b in
            ((x,y),(x-1,y),(x+1,y),(x,y-1),(x,y+1)) if 0 <= a < 5 and 0 <= b < 5})
        d.wait('orthogonal lamp toggles', lambda f: h['pixels'](f, points) ==
               tuple(on if j in state else off for j in range(25)))

    d.wait('twenty-five unlit lamps', lambda f: h['pixels'](f, points) == (off,)*25)
    push(0)
    push(0)
    # Enumerate first-row moves and chase every unlit cell from above.
    for first in range(32):
        rows, moves = [0]*5, []
        for y in range(5):
            mask = first if y == 0 else rows[y-1] ^ 31
            rows[y] ^= mask ^ ((mask << 1) & 31) ^ (mask >> 1)
            if y:
                rows[y-1] ^= mask
            if y < 4:
                rows[y+1] ^= mask
            moves.extend(5*y+x for x in range(5) if mask & (1 << x))
        if rows == [31]*5:
            break
    else:
        raise AssertionError('no solution')
    for i in moves:
        push(i)
    d.wait('congratulations text', lambda f: (255,34,255) in h['pixels'](
        f, [(x,y) for x in range(180,322) for y in range(374,390)]))
    print('PASS: Lights original colors, corner toggles and complete solution')


def memory(d):
    open_game(d, 2)
    raw = (h['ROOT']/'user/mblocks/mblocksi.raw').read_bytes()
    palette = (h['ROOT']/'user/mblocks/mblocksp.raw').read_bytes()
    cards = {}
    for i in range(30):
        card = b''.join(palette[4*c:4*c+3][::-1] for c in raw[1024*i:1024*(i+1)])
        cards[card] = i
    if len(cards) != 30:
        raise AssertionError('original cards must be distinct')
    def pos(i):
        return 109+42*(i//6), 128+42*(i%6)
    def face(f, i):
        x,y=pos(i)
        return cards.get(Image.frombytes('RGB', (1024,768), f)
                         .crop((x+3,y+3,x+35,y+35)).tobytes())
    def hidden(f, i):
        x,y=pos(i)
        return h['pixels'](f, [(x+7,y+7)]) == ((189,199,214),)
    def turn(i):
        x,y=pos(i)
        d.click(x+10,y+10)
        d.move(x+40,y+40)
        return d.wait('original card sprite', lambda f: (face(f,i),) if face(f,i) is not None else None)[0]
    d.wait('60 hidden cards', lambda f: all(hidden(f,i) for i in range(60)))
    seen = {}
    for i in range(60):
        seen[i] = turn(i)
        if i >= 2 and i % 2 == 0:
            a,b=i-2,i-1
            d.wait('previous pair settled', lambda f: (hidden(f,a) and hidden(f,b))
                   if seen[a]!=seen[b] else (face(f,a)==seen[a] and face(f,b)==seen[b]))
    if Counter(seen.values()) != Counter({i:2 for i in range(30)}):
        raise AssertionError('not exactly two of every picture')
    # Match known unpaired pictures, with a further pick to settle the final discovery pair.
    pairs = [[idx for idx, val in seen.items() if val == kind] for kind in range(30)]
    pairs.sort(key=lambda pair: max(pair) >= 58)
    for a,b in pairs:
        if b == a+1 and a%2 == 0:
            continue
        turn(a)
        turn(b)
    d.move(680,495)
    d.wait('all pictures uncovered', lambda f: all(face(f,i)==v for i,v in seen.items()))
    d.key('f2')
    d.wait('F2 closes the full board', lambda f: all(hidden(f,i) for i in range(60)))
    print('PASS: Memory complete 60-card game, stock palette, matches, misses and F2')


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art', type=Path)
    ap.add_argument('game', choices=['lights', 'mblocks'])
    args = ap.parse_args()
    (lights if args.game == 'lights' else memory)(h['Desktop'](args.art))
