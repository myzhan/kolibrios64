#!/usr/bin/env python3
"""Exercise RU095's Almaz maze, bullets, movement and diamond pickup."""
import argparse
from pathlib import Path
import runpy
from zlib import crc32

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']


def area(frame,x,y,w,h):
    start = ((74+y)*1024+100+x)*3
    return b''.join(frame[i:i+3*w] for i in range(start,start+h*3072,3072))


def tile(frame,col,row):
    return crc32(area(frame,col*32,row*32,32,32))


def check(art):
    ui = helpers['Desktop'](art)
    ui.move(920,685)
    desktop = ui.wait('desktop',lambda f: area(f,0,0,128,32))
    run_command(ui,'almaz')
    ui.move(920,685)
    # Checksums of original BMP tiles and GIF sprites over oldkirpich.bmp.
    ui.wait('brick border, ladder, door, player and diamond',lambda f:
            tile(f,0,0)==0x13a02e4c and tile(f,1,0)==0xa3aa4fe9 and
            tile(f,7,14)==0x2b9cb954 and tile(f,11,14)==0xb2b38415 and
            tile(f,1,14)==0xccf5c94e and
            tile(f,4,14) in (0x69b9b2d8,0xf51c5e53,0x977c4b88))
    ui.key('x')
    ui.wait('bullet travels right along bottom corridor',lambda f:
            bytes.fromhex('ff0000')*8 in area(f,80,464,384,1),interval=.03)
    ui.key('right')
    ui.wait('hero has crossed the first gem',lambda f:
            tile(f,1,14)==tile(f,4,14)==0xc2961d4d and
            tile(f,7,14)==0x2b9cb954)
    ui.key('left')
    ui.wait('return to wall with diamond still collected',lambda f:
            tile(f,1,14)==0xccf5c94e and tile(f,4,14)==0xc2961d4d)
    ui.key('esc')
    ui.wait('close',lambda f: area(f,0,0,128,32)==desktop)
    print('PASS Almaz original tiles, animated player, shot, gem pickup, turn and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art',type=Path)
    check(parser.parse_args().art.resolve())
