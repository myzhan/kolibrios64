#!/usr/bin/env python3
"""Play Just Clicks to a dead end using an independent component/gravity model."""
import argparse
from pathlib import Path
import runpy
from PIL import Image

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
EMPTY=6


def groups(board,n):
    todo={i for i,c in enumerate(board) if c!=EMPTY}
    components=[]
    while todo:
        i=todo.pop()
        component={i}
        queue=[i]
        while queue:
            p=queue.pop()
            for dx,dy in ((1,0),(-1,0),(0,1),(0,-1)):
                x,y=p%n+dx,p//n+dy
                q=y*n+x
                if 0<=x<n and 0<=y<n and q in todo and board[q]==board[i]:
                    todo.remove(q)
                    queue.append(q)
                    component.add(q)
        components.append(component)
    return components


def collapse(board,n,group):
    cols=[]
    for x in range(n):
        col=[board[i] for i in range(x,n*n,n) if i not in group and board[i]!=EMPTY]
        if col:
            cols.append([EMPTY]*(n-len(col))+col)
    cols+= [[EMPTY]*n for _ in range(n-len(cols))]
    return tuple(cols[x][y] for y in range(n) for x in range(n))


def check(art):
    d=h['Desktop'](art)
    raw=(h['ROOT']/'user/clicks/boxes.raw').read_bytes()
    sprites=[Image.frombytes('RGB',(21,21),raw[i:i+1323],'raw','BGR')
             for i in range(0,len(raw),1323)]
    palette={s.getpixel((10,10)):i for i,s in enumerate(sprites)}
    palette[(178,180,191)]=EMPTY
    def read(f,n):
        return tuple(palette.get(c,-1) for c in h['pixels'](f,[(310+21*x,210+21*y)
                     for y in range(n) for x in range(n)]))
    def fresh(n):
        return lambda f:(b:=read(f,n)) and set(b)==set(range(5)) and b
    d.click(854,633)
    d.click(854,633)
    initial=d.wait('medium board',fresh(12))
    for i,kind in enumerate(initial):
        if kind!=0:
            continue
        x,y=300+(i%12)*21,200+(i//12)*21
        d.wait('complete original tile artwork',lambda f:Image.frombytes('RGB',(1024,768),f)
               .crop((x,y,x+21,y+21)).tobytes()==sprites[kind].tobytes())
        break
    d.click(415,200+252+15)
    d.wait('large board',fresh(16))
    d.click(415,200+336+15)
    current=d.wait('small board',fresh(9))
    d.key('f2')
    current=d.wait('F2 fresh board',lambda f:(b:=fresh(9)(f)) and b!=current and b)
    n=9
    def click(i):
        d.click(310+(i%n)*21,210+(i//n)*21)
        d.move(505,183)
    singleton=next(min(g) for g in groups(current,n) if len(g)==1)
    click(singleton)
    d.wait('isolated tile unchanged',lambda f:read(f,n)==current)
    for _ in range(n*n//2+1):
        legal=[g for g in groups(current,n) if len(g)>1]
        if not legal:
            break
        # Prefer a column collapse when one is available.
        def order(g):
            next_board=collapse(current,n,g)
            return next_board[-1]==EMPTY and current[-1]!=EMPTY,len(g)
        group=max(legal,key=order)
        wanted=collapse(current,n,group)
        click(min(group))
        if any(len(g)>1 for g in groups(wanted,n)):
            d.wait('all tile positions after removing a group',lambda f:read(f,n)==wanted)
        current=wanted
    else:
        raise ValueError('board never ended')
    d.wait('terminal result dialog',lambda f:h['pixels'](f,[(300+94-70,200+94-20)])==((102,102,102),))
    d.click(394,294)
    d.move(505,183)
    d.wait('result starts a new board',fresh(9))
    d.key('esc')
    print('PASS: Clicks stock tiles, 3 sizes, singleton, component removal, gravity, column collapse and end dialog')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path)
    check(p.parse_args().art.resolve())
