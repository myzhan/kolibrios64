#!/usr/bin/env python3
"""Launch Marble Match 3 via Game Center, solve a move and verify the score."""
import runpy
import sys
from pathlib import Path

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
if sys.argv[1]=='--audio':
    audio = runpy.run_path(str(Path(__file__).with_name('check-playnote.py')))
    rate, pcm = audio['read_audio'](Path(sys.argv[2]))
    # Stock mono 16 kHz effects are expanded to triples on the 48 kHz device.
    nonzero = sum(abs(v)>200 for v in pcm)
    repeated = sum(a==b and abs(a)>200 for a,b in zip(pcm,pcm[1:]))
    if rate!=48000 or nonzero<5000 or repeated<nonzero//2:
        raise ValueError(f'bad marble PCM: {rate} Hz, {nonzero} active, {repeated} repeated')
    print('PASS: Marble Match synthesized effects via AC97')
    sys.exit(0)

d = helpers['Desktop'](Path(sys.argv[1]))


def region(frame, x, y, w, h):
    return b''.join(frame[i:i+w*3] for row in range(y,y+h)
                    for i in [3*(row*1024+x)])


def menu(frame):
    if board(frame):
        return False
    # Copper logo over the blue click-to-start prompt.
    logo = region(frame,310,187,400,128)
    prompt = region(frame,320,536,400,36)
    return (sum(r>b+25 for r,b in zip(logo[::3],logo[2::3]))>900 and
            sum(b>r+45 for r,b in zip(prompt[::3],prompt[2::3]))>200)


def board(frame):
    return region(frame,287,263,450,1) == bytes.fromhex('404060')*450


def center(i):
    return 312+i%11*40,288+i//11*40


def marble(frame,i):
    x,y = center(i)
    rgb = region(frame,x-14,y-14,28,28)
    # The same seven textures are alpha blended over a varying background.
    r,g,b = [sum(rgb[k::3])//784 for k in range(3)]
    return min(range(7),key=lambda j:(r-g-CHROMA[j][0])**2+(b-g-CHROMA[j][1])**2)


CHROMA = [(4,-34),(0,28),(53,-5),(40,46),(-33,13),(-25,-38),(0,6)]


def move(frame):
    cells = [marble(frame,i) for i in range(88)]
    for i in range(88):
        for j in (i+1,i+11):
            if j>=88 or (j==i+1 and j%11==0) or cells[i]==cells[j]:
                continue
            cells[i],cells[j] = cells[j],cells[i]
            for k in (i,j):
                for step in (1,11):
                    for start in (k,k-step,k-2*step):
                        end = start+2*step
                        if start<0 or end>=88 or (step==1 and start//11!=end//11):
                            continue
                        if cells[start]==cells[start+step]==cells[end]:
                            return i,j
            cells[i],cells[j] = cells[j],cells[i]
    raise ValueError('no legal swap found')


d.click(32,754)
d.click(100,596)
for key in ('home','right','right','ret'):
    d.key(key)
d.move(930,700)
d.wait('Marble Match 3 title screen',menu,timeout=65,interval=.5)
d.click(512,548)
d.move(930,700)
d.wait('11 by 8 playfield',board)
# Automatic matches drop cells every four guest frames. Require a complete
# game-clock second with unchanged cells instead of sleeping on the host.
def settled_board():
    previous = clock = None
    ticks = 0

    def settled(frame):
        nonlocal previous, clock, ticks
        if not board(frame):
            previous = None
            return None
        cells = region(frame, 292, 268, 440, 320)
        timer = region(frame, 466, 172, 96, 32)
        if cells != previous:
            ticks = 0
        elif timer != clock:
            ticks += 1
        previous, clock = cells, timer
        return frame if ticks >= 2 else None

    return settled


frame = d.wait('settled board', settled_board())
score = region(frame,466,204,69,32)
first,second = move(frame)
d.click(*center(first))
d.move(930,700)
x,y = center(first)
d.wait('selection ring',lambda f: region(f,x-20,y-20,40,40)!=region(frame,x-20,y-20,40,40))
d.click(*center(second))
d.move(930,700)
d.wait('updated score after swap',lambda f:board(f) and region(f,466,204,69,32)!=score)
if '--save' in sys.argv:
    d.wait('round completion',menu,timeout=150,interval=1)
    fat32 = runpy.run_path(str(helpers['ROOT']/'tests/stage2-fs/fat32_model.py'))['Fat32']
    saved = fat32(Path(sys.argv[2]).read_bytes()).read('/MARBLE.DAT')
    if len(saved)!=4 or int.from_bytes(saved,'little')<3:
        raise ValueError('missing or invalid high score')
    print('PASS: timed round and FAT32 high score')
    d.click(512,548)
    d.wait('new round',board)
d.key('esc')
d.wait('return to menu',menu)
d.key('esc')
d.wait('close from menu',lambda f:not menu(f) and not board(f))
print('PASS: Game Center, Marble Match 3 menu, selection, scoring swap and exit')
