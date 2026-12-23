#!/usr/bin/env python3
"""Exercise jj's Arcanoid II title board, level transition, launch and lost ball."""
import argparse
from pathlib import Path
import runpy
from zlib import crc32

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']
X,Y = 100,124


def area(frame,x,y,w,h):
    start = ((Y+y)*1024+X+x)*3
    return b''.join(frame[i:i+3*w] for i in range(start,start+h*3072,3072))


# CRCs are over top-down RGB rectangles in the original 8-bit Arcanii BMP.
def brick(frame,col,row):
    return crc32(area(frame,col*40,row*20,40,20))


def ready(frame,x):
    return (area(frame,x,280,40,1)==b'\xff\0\0'*40 and
            crc32(area(frame,x+20,270,10,10))==0x0dc1a0a9)


def check(art):
    ui = helpers['Desktop'](art)
    desktop = ui.wait('desktop',lambda f: area(f,0,0,400,20))
    run_command(ui,'arcanii')
    ui.move(X+117,Y+140)
    title = ui.wait('title board and gradient',lambda f:
                    area(f,0,-23,260,22) if brick(f,1,1)==0x0033f8ef
                    and area(f,0,0,1,2)==b'\0\0\xff'*2 else None)
    ui.key('spc')
    ui.wait('level one and level info',lambda f:
            brick(f,0,0)==0xf59886d6 and brick(f,0,7)==0x34afe184 and
            brick(f,1,1)==0x727ef2f3 and b'\0\0\xff' in area(f,179,210,60,18))
    ui.key('spc')
    ui.wait('docked ball',lambda f: ready(f,117) and b'\0\0\xff' not in area(f,179,210,60,18))
    ui.move(X+390,Y+140)
    ui.wait('right paddle stop',lambda f: ready(f,359))
    ui.move(X+117,Y+140)
    ui.wait('ball follows paddle',lambda f: ready(f,117))
    ui.key('f2')
    ui.key('spc')
    ui.move(X+342,Y+140)
    ui.wait('ball launched',lambda f: not ready(f,117) and area(f,342,280,40,1)==b'\xff\0\0'*40)
    ui.key('f3')
    # Starting at (137,270), the (+1,-1) ball strikes column 5 on row 9.
    ui.wait('brick removed and one life lost',lambda f:
            ready(f,342) and brick(f,5,9)!=0xf59886d6
            and brick(f,4,9)==brick(f,6,9)==0xf59886d6
            and area(f,0,-23,260,22)!=title)
    ui.key('esc')
    ui.wait('close',lambda f: area(f,0,0,400,20)==desktop)
    print('PASS Arcanoid II intro, level, paddle, shot, first brick, lost life and exit')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art',type=Path)
    check(parser.parse_args().art.resolve())
