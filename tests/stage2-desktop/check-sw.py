#!/usr/bin/env python3
"""Place the original Sea War fleet manually, then play a complete auto-fill game."""
import argparse
from collections import Counter
from pathlib import Path
import runpy
import time

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
GREEN=b'\x00\xaa\x66'
WHITE=b'\xff'*3
BLUE=b'\x50\x8c\xec'
GRAY=b'\x55'*3
RED=b'\xff\x00\x00'


def check(art):
    d=h['Desktop'](art)
    def point(x,y,side):
        return 101+220*side+20*x,151+20*y
    def field(f,side):
        out=[]
        for y in range(10):
            for x in range(10):
                px,py=point(x,y,side)
                i=3*(1024*(py+5)+px+3)
                color=f[i:i+3]
                m=3*(1024*(py+10)+px+10)
                out.append(BLUE if f[m:m+3]==BLUE else color)
        return out
    def snap():
        frame=h['runtime']['logical_capture'](art,'demo.ppm')
        return h['runtime']['parse_ppm'](frame)[2]
    def press(x,y,side,mask=1):
        px,py=point(x,y,side)
        d.move(px+17,py+16)
        h['runtime']['monitor'](art,f'mouse_button {mask}')
        time.sleep(.035)
        h['runtime']['monitor'](art,'mouse_button 0')
        time.sleep(.07)
    d.click(923,697)
    d.click(923,697)
    d.wait('empty manual fleet and concealed opponent',lambda f:field(f,0)==[WHITE]*100 and field(f,1)==[WHITE]*100)
    press(8,7,0,2)
    assert field(snap(),0)==[WHITE]*100, 'horizontal four-decker cannot cross the board edge'
    press(0,0,0)
    expected={0,10,20,30}
    def matches(f):
        return {i for i,c in enumerate(field(f,0)) if c==GREEN}==expected
    d.wait('left click places four decks vertically',matches)
    press(1,1,0,2)
    assert matches(snap()), 'ships cannot touch, even diagonally'
    # Each tuple is a legal position in original decreasing length order.
    for x,y,size,mask in ((3,0,3,2),(7,0,3,1),(2,3,2,2),(5,3,2,1),(8,4,2,2),
                          (0,6,1,1),(3,6,1,1),(6,7,1,1),(9,8,1,1)):
        press(x,y,0,mask)
        expected.update((y+(j if mask==1 else 0))*10+x+(j if mask==2 else 0) for j in range(size))
        d.wait('manual fleet placement',matches)
    press(4,4,1)
    d.wait('shot accepted on hidden grid',lambda f:field(f,1)[44] in (BLUE,RED,GRAY))
    d.click(359,139)
    d.move(600,389)
    def complete_fleet(f):
        cells=field(f,0)
        if cells.count(GREEN)!=20 or field(f,1)!=[WHITE]*100:
            return False
        occupied={i for i,c in enumerate(cells) if c==GREEN}
        sizes=[]
        while occupied:
            ship={occupied.pop()}
            nearby=set(ship)
            while nearby:
                i=nearby.pop()
                for j in (i-10,i+10,i-1,i+1):
                    if j in occupied and abs(j%10-i%10)+abs(j//10-i//10)==1:
                        occupied.remove(j)
                        ship.add(j)
                        nearby.add(j)
            assert len({p%10 for p in ship})==1 or len({p//10 for p in ship})==1
            assert all(not any(abs(a%10-b%10)<=1 and abs(a//10-b//10)<=1 for b in occupied) for a in ship)
            sizes.append(len(ship))
        return sorted(sizes)==[1,1,1,1,2,2,2,3,3,4]
    d.wait('automatic placement of ten legal ships',complete_fleet)
    # Finish trading shots. Wounds get priority and sunk cells forbid adjacent ships.
    for _ in range(100):
        f=snap()
        left,right=field(f,0),field(f,1)
        if left.count(GRAY)==20 or right.count(GRAY)==20:
            break
        candidates=[i for i,v in enumerate(right) if v==WHITE]
        def rank(i):
            around=[j for j in range(100) if max(abs(i%10-j%10),abs(i//10-j//10))==1]
            hits=sum(right[j]==RED for j in around if j%10==i%10 or j//10==i//10)
            return (not any(right[j]==GRAY for j in around),hits,(i//10+i%10)%2,-i)
        i=max(candidates,key=rank)
        press(i%10,i//10,1)
    else:
        raise ValueError('no fleet was sunk')
    assert Counter(left)[BLUE] and Counter(right)[BLUE], 'both players took turns on misses'
    d.click(251,139)
    d.wait('New clears both boards and restores manual placement',lambda f:field(f,0)==[WHITE]*100 and field(f,1)==[WHITE]*100)
    print('PASS: Sea War left/right placement, bounds and moat checks, auto fleet, turn-taking, hits, sinking, victory and new game')


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art',type=Path)
    check(ap.parse_args().art)
