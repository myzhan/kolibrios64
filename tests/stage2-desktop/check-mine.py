#!/usr/bin/env python3
"""Replay one random field with QEMU snapshots to verify both endings and chording."""
import argparse
from pathlib import Path
import runpy
import time
from PIL import Image

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
rt=h['runtime']
CLOSED, FLAG, QUESTION, MINE = -1,-2,-3,-4
COLOURS=[(68,68,208),(17,136,17),(208,68,68),(17,17,153),
         (153,17,17),(17,112,137),(0,0,0),(128,128,128)]


def check(art):
    d=h['Desktop'](art)
    d.click(990,698)
    d.click(990,698)
    left,top=105,156
    def shot():
        frame=rt['logical_capture'](art,'mine.ppm')
        return Image.frombytes('RGB',(1024,768),rt['parse_ppm'](frame)[2])
    def ready(cols,rows):
        xy=[(left+21*x,top+21*y) for x,y in [(0,0),(cols-1,rows-1)]]
        return lambda rgb:h['pixels'](rgb,xy)==((255,255,255),)*2
    d.wait('default 16x16',ready(16,16))
    d.click(120,138)
    d.wait('expert 30x16',ready(30,16))
    d.click(120,138)
    d.wait('beginner 9x9',lambda f:ready(9,9)(f) and not ready(16,16)(f))
    def button(i,mask):
        x,y=i%9,i//9
        d.move(left+21*x+10,top+21*y+10)
        rt['monitor'](art,f'mouse_button {mask}')
        time.sleep(.1)
        rt['monitor'](art,'mouse_button 0')
        time.sleep(.08)
    def field():
        d.move(92,151)
        im=shot()
        cells=[]
        for i in range(81):
            x,y=left+i%9*21,top+i//9*21
            inks={col for _,col in im.crop((x+2,y+2,x+19,y+20)).getcolors(400)}
            if im.getpixel((x,y))==(255,255,255):
                cells.append(FLAG if COLOURS[2] in inks else QUESTION if (18,18,136) in inks else CLOSED)
            elif (238,17,17) in inks:
                cells.append(MINE)
            else:
                cells.append(next((j for j,col in enumerate(COLOURS,1) if col in inks),0))
        return cells
    for expected in (FLAG,QUESTION,CLOSED):
        button(0,2)
        assert field()[0]==expected, 'right-click marker cycle'
    button(40,1)
    first=field()
    assert first[40]>=0 and MINE not in first, 'first move must be safe'
    pos=d.cursor[:]
    def snapshot(command):
        reply=rt['monitor'](art,command,timeout=30)
        if isinstance(reply,bytes):
            reply=reply.decode(errors='replace')
        if 'Error' in reply or 'does not support' in reply:
            raise ValueError(reply[-500:])
    snapshot('savevm field')
    # Reveal the board by playing to a mine. Restore before using the information.
    for i,value in enumerate(first):
        if value==CLOSED:
            button(i,1)
            current=field()
            if MINE in current:
                break
    else:
        raise ValueError('no mine revealed')
    bombs={i for i,v in enumerate(current) if v==MINE}
    assert len(bombs)==10, 'beginner field must contain exactly ten mines'
    snapshot('loadvm field')
    d.cursor=pos
    assert field()==first, 'snapshot must restore the same playable board'
    def near(i):
        return {j for j in range(81) if j!=i and max(abs(j%9-i%9),abs(j//9-i//9))==1}
    # Chord on a numbered cell with at least one covered safe neighbour.
    options=[i for i in range(81) if i not in bombs and
             near(i)&bombs and any(j not in bombs and first[j]==CLOSED for j in near(i))]
    assert options
    pivot=min(options,key=lambda i:first[i]==CLOSED)
    if first[pivot]==CLOSED:
        button(pivot,1)
    for i in sorted(near(pivot)&bombs):
        button(i,2)
    before=field()
    button(pivot,3)
    after=field()
    assert all(after[i]>=0 for i in near(pivot)-bombs) and before!=after, 'two-button chord'
    for i in range(81):
        if i not in bombs and after[i]==CLOSED:
            button(i,1)
    won=field()
    assert {i for i,v in enumerate(won) if v==FLAG}==bombs
    for i in set(range(81))-bombs:
        assert won[i]==len(near(i)&bombs), 'all displayed numbers must match adjacent mines'
    button(next(iter(bombs)),2)
    assert field()==won, 'won board must be locked'
    d.click(200,138)
    d.wait('new game',ready(9,9))
    assert set(field())=={CLOSED}
    d.key('esc')
    print('PASS: Mine sizes, three marker states, safe opening, ten revealed mines, chord, full win and restart')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art',type=Path)
    check(parser.parse_args().art.resolve())
