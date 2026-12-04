#!/usr/bin/env python3
"""Play native Reversi to completion from the original Logical group."""
import argparse
from pathlib import Path
import runpy

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
points=[(120+40*x,176+40*y) for y in range(8) for x in range(8)]
palette={(119,119,119):0,(0,0,0):1,(255,255,255):2}
dirs=[(x,y) for x in (-1,0,1) for y in (-1,0,1) if x or y]


def moves(board,who):
    result={}
    for i,v in enumerate(board):
        if v: continue
        flips=[]
        for dx,dy in dirs:
            x,y=i%8+dx,i//8+dy
            between=[]
            while 0<=x<8 and 0<=y<8 and board[y*8+x]==3-who:
                between.append(y*8+x)
                x+=dx; y+=dy
            if 0<=x<8 and 0<=y<8 and board[y*8+x]==who: flips.extend(between)
        if flips: result[i]=flips
    return result


def apply(board,who,place,flips):
    after=list(board)
    for i in [place,*flips]: after[i]=who
    return tuple(after)


def successors(board):
    # A forced black pass can give the computer consecutive legal moves.
    candidates=[]
    for p,flips in moves(board,2).items():
        next_board=apply(board,2,p,flips)
        if moves(next_board,1) or not moves(next_board,2):
            candidates.append(next_board)
        else: candidates.extend(successors(next_board))
    return candidates or [board]


def check(art):
    d=h['Desktop'](art)
    initial=tuple(1 if i in (27,36) else 2 if i in (28,35) else 0 for i in range(64))
    d.click(32,754); d.click(100,596)
    d.key('end')
    for _ in range(6): d.key('left')
    d.key('ret')
    def sample(frame):
        return tuple(palette.get(rgb,-1) for rgb in h['pixels'](frame,points))
    d.wait('Game Center Reversi board',lambda f:sample(f)==initial)
    d.click(110,169); d.move(470,550)
    d.wait('illegal move left board intact',lambda f:sample(f)==initial)
    board=initial
    turns=0
    while possible:=moves(board,1):
        # Cover edges and corners as the board fills.
        place=max(possible,key=lambda p:(p in (0,7,56,63),len(possible[p]),-p))
        expected=set(successors(apply(board,1,place,possible[place])))
        x,y=points[place]
        d.click(x-7,y-5)
        # Only the pointer tip was inside the piece on X/Y. Move off-board.
        d.move(439,480)
        board=d.wait('legal flips and white reply',lambda f:(b if (b:=sample(f)) in expected else False))
        turns+=1
        assert turns<=60
    assert not moves(board,2) and turns>=10
    d.click(119,138); d.move(470,550)
    d.wait('New restores original opening',lambda f:sample(f)==initial)
    print(f'PASS: original Game Center entry, opening colours, illegal click, {turns} black turns, '
          'legal captures and computer replies through endgame, New')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path)
    check(p.parse_args().art)
