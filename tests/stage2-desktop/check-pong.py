#!/usr/bin/env python3
"""Verify both stock Pong games through their normal launchers and emulated keyboard."""
import argparse
from pathlib import Path
import runpy
from PIL import Image

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
root=h['ROOT']


def sprite_position(rgb, sprite, box):
    x,y,right,bottom=box
    raw=sprite.tobytes()
    w,height=sprite.size
    # Find a distinctive row first, then verify every RGB byte of the sprite.
    row=max(range(height),key=lambda j:len(set(raw[j*w*3:(j+1)*w*3])))
    needle=raw[row*w*3:(row+1)*w*3]
    for top in range(y,bottom-height+1):
        i=3*((top+row)*1024+x)
        pos=rgb.find(needle,i,i+3*(right-x))
        if pos<i or (pos-i)%3:
            continue
        start=pos-row*3072
        if all(rgb[start+j*3072:start+j*3072+w*3]==raw[j*w*3:(j+1)*w*3] for j in range(height)):
            return x+(pos-i)//3,top
    return None


def check(art):
    d=h['Desktop'](art)
    desktop=(root/'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    x,y=74,220
    bg=tuple(desktop[4*(1024*y+x):4*(1024*y+x)+3][::-1])
    d.wait('desktop',lambda f:h['pixels'](f,[(x,y)])==(bg,))
    # The desktop shortcut labelled PONG runs Pong3.
    d.click(854,698)
    d.click(854,698)
    atlas=Image.open(root/'user/pong3/pong.bmp').convert('RGB')
    player=atlas.crop((0,0,80,4))
    gravity=atlas.crop((0,10,80,30))
    ai=atlas.crop((0,4,80,8))
    ball=atlas.crop((5,38,20,53))
    def location(f,sprite,x,y):
        box=(10+x,56+y,10+x+sprite.width,56+y+sprite.height)
        return sprite_position(f,sprite,box)
    d.wait('original Pong3 player',lambda f:location(f,player,200,40))
    moving=d.wait('Pong3 ball',lambda f:sprite_position(f,ball,(10,57,650,513)))
    d.wait('Pong3 moving ball',lambda f:(p:=sprite_position(f,ball,(10,57,650,513))) and p!=moving)
    d.key('right')
    d.key('down')
    d.wait('Pong3 arrows',lambda f:location(f,player,232,56))
    d.key('spc')
    d.wait('gravity sprite',lambda f:location(f,gravity,232,66))
    p=d.wait('computer bat',lambda f:sprite_position(f,ai,(10,456,650,460)))
    d.wait('computer tracking',lambda f:(v:=sprite_position(f,ai,(10,456,650,460))) and v!=p)
    d.click(637,43)
    d.wait('closed Pong3',lambda f:h['pixels'](f,[(x,y)])==(bg,))
    # The separate Game Center Pong entry is the original two-player game.
    d.click(32,754)
    d.click(100,596)
    d.wait('Game Center',lambda f:h['pixels'](f,[(145,285)])==((240,240,240),))
    d.key('home')
    for _ in range(9):
        d.key('right')
    d.key('ret')
    d.wait('Pong start button',lambda f:h['pixels'](f,[(121,322),(119,321)])==
           ((144,0,0),(72,115,160)))
    d.click(157,330)
    paddle=Image.frombytes('RGB',(24,64),(root/'user/pong/paddle.raw').read_bytes(),'raw','BGR')
    ball=Image.frombytes('RGB',(16,16),(root/'user/pong/ball.raw').read_bytes(),'raw','BGR')
    def bat(f,x):
        return sprite_position(f,paddle,(x,148,x+24,305))
    d.wait('both original paddles',lambda f:bat(f,132) and bat(f,364))
    p=d.wait('two-player ball',lambda f:sprite_position(f,ball,(115,147,405,309)))
    d.wait('two-player rally',lambda f:(v:=sprite_position(f,ball,(115,147,405,309))) and v!=p)
    h['runtime']['monitor'](art,'sendkey q-up 300')
    d.wait('both players moved up',lambda f:(a:=bat(f,132)) and (b:=bat(f,364)) and a[1]<196 and b[1]<196)
    d.wait('held keys released',lambda f:bat(f,132))
    h['runtime']['monitor'](art,'sendkey a-down 600')
    d.wait('both players moved down',lambda f:(a:=bat(f,132)) and (b:=bat(f,364)) and a[1]>196 and b[1]>196)
    d.click(405,111)
    d.wait('closed Pong',lambda f:h['pixels'](f,[(145,285)])==((240,240,240),))
    print('PASS: Pong3 artwork, arrows, gravity and computer opponent; Pong two-player rally, key-down/up and exit')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art',type=Path)
    check(parser.parse_args().art.resolve())
