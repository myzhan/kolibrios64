#!/usr/bin/env python3
"""Phoenix menu, original sprite sheet, flight, weapons and victory screen."""
from argparse import ArgumentParser
from pathlib import Path
import runpy
from zlib import crc32

HERE = Path(__file__).resolve().parent
session = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']
X,Y = 100,74


def rect(f,x,y,w,h):
    i = ((Y+y)*1024+X+x)*3
    return b''.join(f[p:p+w*3] for p in range(i,i+h*3072,3072))


def menu(f):
    return (rect(f,300,320,60,2) == bytes.fromhex('990000')*120
            and rect(f,160,160,336,72).count(bytes.fromhex('ff0000')) > 500)


def check(art):
    ui = session['Desktop'](art)
    ui.move(900,700)
    before = ui.wait('desktop',lambda f: rect(f,160,160,200,30))
    run_command(ui,'phenix')
    ui.wait('Phoenix menu',menu)
    ui.click(X+320,Y+347)
    # Top-down RGB checksums from the original GIF over the gray help panel.
    ui.wait('Phoenix help',lambda f:
            crc32(rect(f,90,90,32,32)) == 0x12aa63d2 and
            crc32(rect(f,90,330,32,32)) == 0xb8a2f864)
    ui.click(X+528,Y+405)
    ui.wait('back to menu',menu)
    ui.click(X+320,Y+326)
    ui.move(900,700)
    laser,plasma = ui.wait('ship and ammunition',lambda f:
            (rect(f,220,11,32,9),rect(f,220,2,32,9))
            if crc32(rect(f,309,424,32,32)) == 0x31e2a94a else None)
    ui.key('p')
    ui.key('right')
    ui.wait('pause suppresses movement',lambda f:
            crc32(rect(f,309,424,32,32)) == 0x31e2a94a)
    ui.key('p')
    ui.key('right')
    ui.wait('fly right',lambda f:any(crc32(rect(f,x,424,32,32)) == 0x31e2a94a
                                     for x in range(315,609,6)))
    ui.key('spc')
    ui.wait('laser ammunition used',lambda f: rect(f,220,11,32,9) != laser)
    ui.key('down')
    ui.wait('plasma nuke',lambda f: rect(f,220,2,32,9) != plasma)
    # The original debug build includes W to enter the final fireworks.
    ui.key('w')
    ui.wait('victory and return button',lambda f:
            rect(f,285,300,80,2) == bytes.fromhex('990000')*160 and
            bytes.fromhex('ffffff') in rect(f,205,135,240,45))
    ui.click(X+315,Y+307)
    # The tail of the cursor covers the first button after returning.
    ui.move(900,700)
    ui.wait('back after victory',menu)
    ui.click(X+320,Y+367)
    ui.wait('closed',lambda f: rect(f,160,160,200,30)==before)
    print('PASS Phoenix controls, original artwork, ammunition, pause, victory and exit')


if __name__ == '__main__':
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('art',type=Path)
    check(parser.parse_args().art.resolve())
