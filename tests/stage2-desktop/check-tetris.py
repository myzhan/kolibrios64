#!/usr/bin/env python3
"""Play stock Tetris through QEMU and compare the resulting stacks and score."""
import argparse
from pathlib import Path
import runpy
import time

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
COLS, ROWS = 17, 27
COLORS = {bytes.fromhex(c) for c in ('cccccc','cc0000','00cc00','0000cc','cccc00','00cccc','cc00cc')}
# The 32-bit block table's actual pivots, including both skew pieces.
FAMILIES = ((0x270,0x262,0x072,0x232),(0x2222,0x0f0),(0x066,),
            (0x360,0x231),(0x170,0x622,0x074,0x223),(0x322,0x470,0x226,0x071),(0x630,0x132))


def offsets(mask):
    return {(i%4,i//4) for i in range(16) if mask & (1<<i)}


def normalize(cells):
    left = min(x for x,y in cells)
    top = min(y for x,y in cells)
    return {(x-left,y-top) for x,y in cells}


def plan(board, active):
    for family in FAMILIES:
        indices = [i for i,mask in enumerate(family) if normalize(offsets(mask)) == normalize(active)]
        if indices:
            break
    else:
        raise ValueError(f'unknown tetromino {active}')
    index = indices[0]
    best = None
    for turns in range(len(family)):
        shape = offsets(family[(index+turns)%len(family)])
        for anchor in range(-min(x for x,y in shape),COLS-max(x for x,y in shape)):
            y = 0
            while all((anchor+x,y+dy+1) not in board and y+dy+1 < ROWS for x,dy in shape):
                y += 1
            placed = board | {(anchor+x,y+dy) for x,dy in shape}
            full = [row for row in range(ROWS) if all((x,row) in placed for x in range(COLS))]
            final = {(x,row+sum(r>row for r in full)) for x,row in placed if row not in full}
            heights = [ROWS-min((y for xx,y in final if xx==x),default=ROWS) for x in range(COLS)]
            holes = sum(heights)-len(final)
            value = (9*len(full)-.6*sum(heights)-5*holes
                     -.35*sum(abs(a-b) for a,b in zip(heights,heights[1:])))
            if best is None or value > best[0]:
                best = (value,turns,anchor,final,len(full))
    return best[1:]


def check(art):
    d = h['Desktop'](art)
    def grid(frame):
        return {(x,y) for y in range(ROWS) for x in range(COLS)
                if frame[(i:=3*(1024*(75+y*12+5)+350+x*12+5)):i+3] in COLORS}
    def score_is(frame, value):
        expected = h['runtime']['glyph_line'](f'{value:09d}',b'\0\0\0',bytes.fromhex('ddd7cf'))
        i = 3*(1024*57+410)
        w = 9*8*3
        return all(frame[i+row*3072:i+row*3072+w]==expected[row*w:(row+1)*w] for row in range(16))
    def opened(frame):
        cells = grid(frame)
        return cells if len(cells)==4 and score_is(frame,0) else None

    d.click(987,627)
    d.click(987,627)
    d.wait('17 by 27 board and nine-digit score',opened)
    d.click(490,412)
    paused = d.wait('pause on the current piece',opened)
    d.key('down')
    d.key('left')
    time.sleep(.4)
    d.wait('paused board stays fixed',lambda f:grid(f)==paused,timeout=2)
    d.click(391,412)                  # NEW GAME also resumes
    board,score = set(),0
    for _ in range(45):
        def spawned(frame):
            cells = grid(frame)
            active = cells-board
            if board <= cells and len(active)==4 and max(y for x,y in active)<12 and score_is(frame,score):
                return active
        active = d.wait('next tetromino and exact settled board',spawned,timeout=8)
        turns,anchor,board,lines = plan(board,active)
        for key in ['up']*turns+['left' if anchor<6 else 'right']*abs(anchor-6):
            d.key(key)
        # The original prevents a fast drop until the first gravity step.
        time.sleep(.25)
        d.key('down')
        score += 1+50*lines
        if lines:
            d.wait('completed line removed, shifted stack and updated score',lambda f:
                   score_is(f,score) and board <= grid(f) and len(grid(f)-board)==4,timeout=6)
            break
    else:
        raise ValueError('no complete line after 45 tetrominoes')
    d.click(389,412)
    d.wait('new game clears the playfield and score',opened)
    print('PASS: stock Tetris shortcut, pause, rotation, side collisions, accelerated descent, line clear, scoring and new game')


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art',type=Path)
    check(ap.parse_args().art)
