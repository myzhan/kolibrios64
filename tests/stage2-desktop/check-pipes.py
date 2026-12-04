#!/usr/bin/env python3
"""Play Pipes through a collision and a solved route, using the stock tile artwork."""
import argparse
from heapq import heappop, heappush
from pathlib import Path
import runpy

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
W = 14
ORIGINAL = [
    '99999999999999','97132011034439','95022130311649','94046033260129','93012464512419',
    '95326321212609','94023041232349','92045631304109','91035422416089','99999999999999',
]
DELTA = (-W,W,-1,1)
# Open edges on the tile, expressed as up/down/left/right.
PORTS = ('ud','lr','ur','dr','dl','ul','udlr')


def scramble(board,half):
    board=board.copy()
    board[15],board[124]=7,8
    for i in range(16,124):
        if board[i]!=9:
            n=(board[i]+1)%7
            if n==6:
                half-=1
                n=half
                if not half:
                    half=7
            board[i]=n
    return board,half


def solve(board):
    # Minimize rotations; both ends are fixed. A simple path suffices for this board.
    queue=[(0,29,1,())]
    best={}
    while queue:
        cost,i,travel,actions=heappop(queue)
        if i==124 and travel==1:
            return actions
        if (i,travel) in best or board[i]>=7 or any(cell==i for cell,_ in actions):
            continue
        best[i,travel]=cost
        tile=board[i]
        for turns in range(1 if tile==6 else 2 if tile<2 else 4):
            kind=tile if tile==6 else ((tile+turns)%2 if tile<2 else 2+(tile-2+turns)%4)
            incoming='durl'[travel]
            if incoming not in PORTS[kind]:
                continue
            out='udlr'[travel] if kind==6 else PORTS[kind].replace(incoming,'')
            direction='udlr'.index(out)
            heappush(queue,(cost+turns,i+DELTA[direction],direction,actions+((i,turns),)))
    raise AssertionError('no simple route from source to sink')


def check(art):
    d=h['Desktop'](art)
    raw=(h['ROOT']/'user/pipes/pipes.raw').read_bytes()
    tiles=[b''.join(raw[n:n+3][::-1] for n in range(i*3072,(i+1)*3072,3)) for i in range(10)]
    palette={bytes.fromhex(s) for s in ('b0b4b0','a0a4a0','909490','808480','707470')}
    wet=[b''.join((c[:2]+bytes((c[2]+64,))) if c in palette else c
                  for k in range(0,len(t),3) for c in [t[k:k+3]]) for t in tiles]
    def point(i):
        return 115+i%W*33,150+i//W*33
    def tile_matches(f,i,t):
        x,y=point(i)
        offset=(1024*y+x)*3
        return all(f[offset+3072*r:offset+3072*r+96]==t[r*96:(r+1)*96] for r in range(32))
    def number(f,x,y,text):
        expected=h['runtime']['glyph_line'](text,bytes.fromhex('e0b0a0'),bytes.fromhex('74744a'))
        offset=(x+1024*y)*3
        stride=len(text)*24
        return all(f[offset+3072*r:offset+3072*r+stride]==expected[r*stride:(r+1)*stride] for r in range(16))
    d.click(34,630)
    d.click(34,630)
    d.move(680,480)
    initial=list(map(int,''.join(ORIGINAL)))
    board,half=scramble(initial,1)
    d.wait('desktop shortcut and original pipe art',lambda f:all(tile_matches(f,i,tiles[initial[i]]) for i in (0,15,16,17,29,122,124)))
    d.click(390,137) # Hard: ten seconds before flow starts.
    d.move(680,480)
    d.wait('scrambled board',lambda f:all(tile_matches(f,i,tiles[n]) for i,n in enumerate(board)))
    # Force a horizontal straight or an elbow with no open top beneath the tap.
    i=29
    while 'u' in PORTS[board[i]]:
        x,y=point(i)
        d.click(x+14,y+14)
        board[i]=1-board[i] if board[i]<2 else 2+(board[i]-1)%4
    d.move(680,480)
    d.wait('source fills and score increases by five',lambda f:tile_matches(f,15,wet[7]) and number(f,240,495,'00005'),timeout=18)
    d.wait('game over panel',lambda f:h['pixels'](f,[(249,294)])==((231,199,80),))
    board[15]=17
    board,half=scramble(board,half)
    route=solve(board)
    d.click(220,137) # Easy: time to lay out the full route before the flow.
    for cell,turns in route:
        x,y=point(cell)
        for _ in range(turns):
            d.click(x+15,y+15)
    d.move(680,480)
    score=len(route)+2
    d.wait('solved route reaches the wet sink and scores each segment',lambda f:
           tile_matches(f,124,wet[8]) and number(f,240,495,f'{score:05d}'),timeout=82)
    d.wait('level two starts after win message',lambda f:number(f,344,495,'02') and tile_matches(f,15,tiles[7]),timeout=10)
    print('PASS: Pipes desktop launch, original sprites, hard collision, rotation, easy win and level transition')


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art',type=Path)
    check(ap.parse_args().art)
