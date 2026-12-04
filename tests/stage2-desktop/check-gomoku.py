#!/usr/bin/env python3
"""Play the 19x19 board and independently rank the computer's legal replies."""
import argparse
from pathlib import Path
import runpy

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
X=(75,160,16)
O=(0,69,154)
RED=(255,0,0)
WHITE=(255,255,255)
N=19
LINES=[tuple((x+j*dx,y+j*dy) for j in range(5))
       for y in range(N) for x in range(N) for dx,dy in ((1,0),(0,1),(1,1),(1,-1))
       if 0<=x+4*dx<N and 0<=y+4*dy<N]


def ranking(board):
    weights=[0,4,20,100,500]
    attack,defend={},{}
    for line in LINES:
        played=[board[p] for p in line if p in board]
        if not played or len(set(played))>1:
            continue
        values=attack if played[0]=='o' else defend
        for p in line:
            if p not in board:
                values[p]=values.get(p,0)+weights[len(played)]
    return {p:17*attack.get(p,0)//16+defend.get(p,0)
            for y in range(N) for x in range(N) if (p:=(x,y)) not in board}


def check(art):
    d=h['Desktop'](art)
    d.click(101,698)
    d.click(101,698)
    samples=[(106+x*16,149+y*16) for y in range(N) for x in range(N)]
    def state(f):
        # The X has its upper left pixel set, O its next pixel.
        first=h['pixels'](f,samples)
        second=h['pixels'](f,[(x+1,y) for x,y in samples])
        return {(i%N,i//N):v for i,(a,b) in enumerate(zip(first,second))
                if (v:='x' if a==X else 'o' if b==O else 'red' if RED in (a,b) else '')}
    d.wait('empty board',lambda f:h['pixels'](f,[(101,144),(104,147)])==((160,160,160),WHITE))
    prev={}
    moves=[(0,0),(1,0),(2,0),(3,0),(0,1),(1,1)]
    for p in moves:
        if p in prev:
            continue
        d.click(109+16*p[0],152+16*p[1])
        board=d.wait('human and computer moves',lambda f:(b:=state(f)) and len(b)==len(prev)+2 and b)
        assert board[p]=='x'
        opponent,=(set(board)-set(prev)-{p})
        ranked=ranking(dict(prev)|{p:'x'})
        assert board[opponent]=='o' and ranked[opponent]+3>=max(ranked.values())
        prev=board
    d.click(109,152)
    assert d.wait('occupied square rejects second move',lambda f:state(f)==prev)
    d.key('n')
    d.wait('new game',lambda f: not state(f))
    def autoplay(previous):
        def changed(frame):
            board=state(frame)
            return board if board and len(board)>len(previous) else None
        # A long game under TCG may exceed a wall-clock deadline while it
        # is still making legal moves. Check progress after each capture.
        while len(previous)<N*N:
            try:
                board=d.wait('next autoplay move',changed,timeout=30)
            except ValueError as exc:
                raise AssertionError(f'autoplay stalled at {len(previous)} stones') from exc
            red={p for p,piece in board.items() if piece=='red'}
            if red:
                assert len(red)==5 and any(set(line)==red for line in LINES)
                return board,True
            if all({'x','o'} <= {board.get(p) for p in line} for line in LINES):
                return board,False
            previous=board
        raise AssertionError('full board contains an unreported winning line')

    for attempt in range(4):
        d.click(170,134)
        done,won=autoplay({})
        empty=next(((x,y) for y in range(N) for x in range(N) if (x,y) not in done),(0,0))
        d.click(109+16*empty[0],152+16*empty[1])
        d.move(170,134)
        d.wait('completed board locked',lambda f:state(f)==done)
        if won: break
        d.click(116,134)
        d.wait('reset after independently verified draw',lambda f:not state(f))
    else:
        raise AssertionError('four drawn games without witnessing a five-cell victory')
    d.click(116,134)
    d.wait('new button',lambda f:not state(f))
    d.click(394,111)
    print('PASS: Gomoku legal moves, weighted opponent, occupied square, autoplay, five-cell victory and reset')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path)
    check(p.parse_args().art.resolve())
