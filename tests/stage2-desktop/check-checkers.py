#!/usr/bin/env python3
"""Play the first move against the original Checkers engine and inspect history."""
import argparse
from pathlib import Path
import runpy
import subprocess

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']
X, Y, STRIDE = 112, 100, 1024*3
RED, BLUE, GREEN = (bytes.fromhex(c) for c in ('ff0000', '0000ff', '00bf00'))
CELLS = [(x, y) for y in range(8) for x in range(8)]
START = {(x, y): BLUE if y < 3 else RED for x, y in CELLS
         if (x+y) % 2 and y not in (3, 4)}


def center(x, y):
    # TChBoard::Resize at 450x528 leaves 64 pixels for buttons and 14
    # for text. The 410-pixel square has a 0.3-cell margin on each side.
    return X+20+round((x+.8)*410/8.6), Y+20+round((y+.8)*410/8.6)


def piece(frame, cell):
    x, y = center(*cell)
    start = (y-20)*STRIDE + (x-20)*3
    # Outlined discs have white centers. Count RGB-aligned pixels only.
    area = b''.join(frame[i:i+120] for i in range(start, start+40*STRIDE, STRIDE))
    for color in (GREEN, RED, BLUE):
        if area.count(color) >= 40 and sum(area.startswith(color, i)
                                            for i in range(0, len(area), 3)) >= 40:
            return color
    return None


def position(frame):
    return {c: p for c in CELLS if (p := piece(frame, c))}


def check(art):
    exe = art/'checkers-engine'
    subprocess.run(['c++', '-std=c++17', '-O2', '-D_KOLIBRI', '-DNO_FILES', '-DLANG_ENG',
                    '-DAUTOBUILD', '-fno-strict-aliasing', Path(__file__).with_name('checkers-engine.cpp'),
                    '-o', exe], check=True)
    subprocess.run([exe], check=True, timeout=20)
    ui = helpers['Desktop'](art)
    run_command(ui, 'checkers')
    ui.move(910, 710)
    ui.wait('12 red and 12 blue men in initial position', lambda f: position(f) == START)

    src, dst = (2, 5), (3, 4)
    ui.click(*center(*src))
    ui.move(610, 450)
    ui.wait('selected red man', lambda f: piece(f, src) == GREEN)
    ui.click(*center(*dst))
    ui.move(610, 450)
    first = START.copy()
    first[dst] = first.pop(src)

    # Blue can choose any of the seven legal diagonal replies.
    replies = []
    for x in range(1, 8, 2):
        for dx in (-1, 1):
            if x+dx < 8:
                reply = first.copy()
                reply[x+dx, 3] = reply.pop((x, 2))
                replies.append(reply)
    result = ui.wait('computer answers red move', lambda f:
                     (p := position(f)) in replies and p, timeout=60)
    ui.key('comma')
    ui.wait('history before computer reply', lambda f: position(f) == first)
    ui.key('dot')
    ui.wait('history forward', lambda f: position(f) == result)
    ui.key('t')
    rotated = {(7-x, 7-y): color for (x, y), color in result.items()}
    ui.wait('rotated position', lambda f: position(f) == rotated)
    ui.key('t')
    ui.wait('original orientation', lambda f: position(f) == result)
    ui.key('n')
    ui.wait('new game', lambda f: position(f) == START)
    # Disable the blue computer. The same opening now waits for a human reply.
    ui.key('b')
    ui.click(*center(*src))
    ui.click(*center(*dst))
    ui.move(910, 710)
    ui.wait('two-player red move', lambda f: position(f) == first)
    ui.click(*center(1, 2))
    ui.click(*center(0, 3))
    ui.move(910, 710)
    ui.wait('two-player blue move', lambda f: position(f) == replies[0])
    ui.key('esc')
    ui.wait('Checkers closed', lambda f: not position(f))
    # -ssf uses the original 550-wide projective board with a sinusoidal warp.
    def wide(frame):
        # The rightmost blue checker rises above the grid. The red side
        # dips at the center. Both patches lie outside the regular discs.
        def count(x, y, color):
            return sum(frame.startswith(color, row+3*i)
                       for j in range(y, y+42)
                       for row in [(Y+j)*STRIDE+(X+x)*3]
                       for i in range(52))
        return count(400, 12, BLUE)>100 and count(236, 357, RED)>100

    run_command(ui, 'checkers -ssf')
    ui.move(910, 710)
    ui.wait('wide perspective board', wide)
    ui.key('esc')
    ui.wait('wide board closed', lambda f: not wide(f))
    print('PASS Checkers AI, history, rotation, restart, two players, perspective and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art.resolve())
