#!/usr/bin/env python3
"""Enter a Lo Shu square and compare original number glyphs and row/column totals."""
import argparse
from pathlib import Path
import runpy

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))


def check(art):
    d=h['Desktop'](art)
    d.click(32,754)
    d.click(100,596)
    d.key('end')
    for _ in range(3):
        d.key('left')
    d.key('ret')
    d.move(690,498)
    def text(f,x,y,label,color='083459'):
        buf=h['runtime']['glyph_line'](label,bytes.fromhex(color),b'\xff'*3)
        n=len(label)*24
        start=(1024*(124+y)+100+x)*3
        return all(f[start+r*3072:start+r*3072+n]==buf[r*n:(r+1)*n] for r in range(16))
    def totals(f,n,value):
        return all(text(f,x,y,value) for j in range(n) for x,y in
                   [(10,60+j*30),(50+n*30,60+j*30),(45+j*30,30),(45+j*30,65+n*30)])
    d.wait('initial three by three board',lambda f:totals(f,3,'000'))
    square=(8,1,6,3,5,7,4,9,2)
    for i,v in enumerate(square):
        d.key(str(v))
        d.key('right')
        if i%3==2:
            d.key('down')
    font=(h['ROOT']/'user/msquare/digits.fnt').read_bytes()
    def digit(f,n,c,r,selected=False,tens=False):
        x=100+55+30*c-8*tens
        y=124+58+30*r
        bg=bytes.fromhex('dddddd' if selected else 'ffffff')
        return all(f[p:p+3]==(b'\x00'*3 if bits&(128>>col) else bg)
                   for row,bits in enumerate(font[16*n:16*n+16]) for col in range(8)
                   for p in [3*((y+row)*1024+x+col)])
    d.wait('Lo Shu rows and columns equal fifteen',lambda f:totals(f,3,'015') and
           all(digit(f,v,i%3,i//3,i==0) for i,v in enumerate(square)))
    d.key('left')
    d.key('1')
    d.key('7')
    d.wait('two digit bitmap, row and column totals',lambda f:digit(f,1,2,0,True,True)
           and digit(f,7,2,0,True) and text(f,10,60,'026') and text(f,105,30,'026'))
    d.key('minus')
    d.wait('shrinking hides last column and clamps cursor',lambda f:text(f,10,60,'009'))
    d.key('equal')
    d.wait('growing restores hidden values',lambda f:text(f,10,60,'026'))
    for _ in range(8):
        d.key('equal')
    d.key('x')
    d.wait('full ten by ten board with zero totals',lambda f:totals(f,10,'000'))
    d.key('9')
    d.click(123,134)
    d.wait('clear button',lambda f:totals(f,10,'000'))
    print('PASS: Magical square original font, wrapped input, two digits, row/column sums, resizing and clear')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path)
    check(p.parse_args().art)
