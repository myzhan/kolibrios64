#!/usr/bin/env python3
"""Launch stock Dino and exercise jumping, ducking, collision and high score."""
import argparse
from pathlib import Path
import runpy

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ATLAS = (h['ROOT'] / 'user/dino/sprites.bin').read_bytes()
X, Y = 212, 308 + 25


def samples(sx, sy, w, height):
    # Dark pixels belong to the selected sprite even over clouds or horizon.
    points = [(x, y) for y in range(height) for x in range(w)
              if ATLAS[(sy + y) * 1233 + sx + x] == 1]
    assert len(points) > 10
    return points[::max(1, len(points) // 40)]


def matches(frame, x, y, points):
    for dx, dy in points:
        i = 3 * ((Y + y + dy) * 1024 + X + x + dx)
        if frame[i:i+3] != b'SSS':
            return False
    return True


def check(art):
    desktop = h['Desktop'](art)
    desktop.click(854, 558)
    desktop.click(854, 558)
    idle = samples(848, 2, 44, 47)
    duck = [samples(848 + shift, 2, 59, 47) for shift in (264, 323)]
    game_over = samples(655, 15, 191, 11)
    high = samples(655 + 10 * 10, 2, 10, 13)
    desktop.wait('standing dinosaur and starting score', lambda f: matches(f, 0, 93, idle)
                 and matches(f, 534, 10, samples(655, 2, 10, 13)))
    desktop.key('spc')
    desktop.wait('first jump', lambda f: any(matches(f, 0, y, idle) for y in range(10, 80)),
                 interval=.02)
    # The first landing starts the intro, moving the runner to x=25.
    running = [samples(848 + shift, 2, 44, 47) for shift in (88, 132)]
    desktop.wait('first landing and completed intro',
                 lambda f: any(matches(f, 25, 93, pose) for pose in running))
    h['runtime']['monitor'](art, 'sendkey down 650')
    desktop.wait('ducking pose', lambda f: any(matches(f, 25, 93, pose) for pose in duck), interval=.03)
    desktop.wait('release down to run', lambda f: any(matches(f, 25, 93, pose) for pose in running))
    desktop.wait('obstacle collision', lambda f: matches(f, 205, 41, game_over))
    desktop.key('ret')
    desktop.wait('restart with previous high score', lambda f: not matches(f, 205, 41, game_over)
                 and matches(f, 434, 10, high))
    print('PASS: original Dino sprites, first jump, intro, crouch/release, obstacle collision, restart and high score')


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art', type=Path)
    check(ap.parse_args().art)
