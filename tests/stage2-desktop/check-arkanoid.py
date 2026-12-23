#!/usr/bin/env python3
"""Drive Arkanoid Infinite through a four-ball game and reload its FAT32 scores."""
import argparse
from pathlib import Path
import runpy
import struct

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE / 'demo-session.py'))
run_command = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
Fat32 = runpy.run_path(str(HERE.parent / 'stage2-fs/fat32_model.py'))['Fat32']
X, Y = 237, 119
GX, GY = X + 13, Y + 13
BLACK, SILVER = (0, 0, 0), (192, 192, 192)
ROWS = ((255, 0, 0), (255, 140, 0), (255, 255, 0), (0, 255, 0))
BRICKS = [(GX+50+40*c, GY+86+15*r) for r in range(4) for c in range(8)]


def area(frame, x, y, w, h=16):
    start = ((Y+y)*1024 + X+x)*3
    return b''.join(frame[i:i+3*w] for i in range(start, start+3072*h, 3072))


def board(frame):
    cells = helpers['pixels'](frame, BRICKS)
    if all(c in (BLACK, SILVER, ROWS[i//8]) for i, c in enumerate(cells)):
        return cells


def ready(frame, center):
    # Rounded 8x8 ball and a paddle widening from 40 to 76 pixels.
    for row, width, color in ((456, 6, b'\xff'*3), (460, 8, b'\xff'*3),
                              (465, 40, b'\0\xff\0'), (474, 76, b'\0\xff\0')):
        if area(frame, 13+center-width//2-1, 13+row, width+2, 1) != b'\0'*3+color*width+b'\0'*3:
            return False
    return True


def aim(cells):
    # The initial velocity is (+2,-4). Aim at a low brick on the right,
    # reflecting off the right wall for the last column. Keeping the paddle
    # there deliberately misses the return, even if the entire lane is empty.
    for i in reversed(range(32)):
        if i%8 >= 4 and cells[i] != BLACK:
            travel = 2*((456-(95+15*(i//8))+3)//4)
            target = 50 + 40*(i%8)
            return max(40, (752-target if i%8 == 7 else target)-travel)
    return 40


def check(art, disk):
    ui = helpers['Desktop'](art)

    def launch():
        run_command(ui, 'arkanoid')
        ui.move(GX+390, GY+290)
        return ui.wait('right clamp and random bricks',
                       lambda f: f if ready(f, 340) and board(f) and any(c != BLACK for c in board(f)) else None)

    for _ in range(3):
        frame = launch()
        if any(c != BLACK and i%8 >= 4 for i, c in enumerate(board(frame))):
            break
        # There is no direct opening shot into the leftmost columns.
        ui.key('esc')
        ui.wait('close left-only layout', lambda f: board(f) is None)
    else:
        raise AssertionError('no reachable bricks in three random games')
    ui.move(GX-6, GY+290)
    ui.wait('left clamp', lambda f: ready(f, 40))
    initial_score = area(frame, 420, 55, 70)
    initial_lives = area(frame, 420, 110, 72)
    original_table = area(frame, 420, 340, 112)
    hits = 0
    for n in range(4):
        cells = board(frame)
        center = aim(cells)
        ui.move(GX+center, GY+290)
        ui.wait('ball follows paddle', lambda f: ready(f, center))
        previous = area(frame, 420, 110, 72)
        score = area(frame, 420, 55, 70)
        ui.click(GX+center, GY+290)
        frame = ui.wait(f'life {n+1} lost', lambda f: f if area(f, 420, 110, 72) != previous
                        and (n == 3 or ready(f, center)) else None)
        after = board(frame)
        assert after is not None, 'bad brick colors'
        changed = [i for i in range(32) if after[i] != cells[i]]
        if changed:
            i, = changed
            assert after[i] == (ROWS[i//8] if cells[i] == SILVER else BLACK)
            hits += 1
        assert (area(frame, 420, 55, 70) != score) == bool(changed)
    assert hits and b'\xff\0\0' in area(frame, 420, 110, 72)
    for key in ('a', 'x', 'backspace', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'ret'):
        ui.key(key)
    saved = ui.wait('name appears in first place', lambda f:
                    area(f, 420, 340, 112) if area(f, 420, 340, 112) != original_table
                    and area(f, 420, 365, 112) == original_table else None)
    table = Fat32(disk.read_bytes()).read('/SYS/GAMES/ARKANOID.HS')
    assert table == struct.pack('<8sI', b'abcdefgh', 10*hits) + 4*struct.pack('<8sI', b'PLAYER__', 0)
    ui.key('y')
    ui.wait('reset lives and score', lambda f: area(f, 420, 55, 70) == initial_score
            and area(f, 420, 110, 72) == initial_lives and ready(f, center))
    ui.key('esc')
    ui.wait('closed', lambda f: board(f) is None)
    assert area(launch(), 420, 340, 112) == saved, 'high score missing on reopen'
    ui.key('esc')
    ui.wait('exit after reload', lambda f: board(f) is None)
    print('PASS Arkanoid paddle, brick hits, four lives, score entry, restart and FAT32 reload')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('disk', type=Path)
    args = parser.parse_args()
    check(args.art.resolve(), args.disk.resolve())
