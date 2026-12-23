#!/usr/bin/env python3
"""Solve a match in Pharaoh's Crypt and check the original high-score round trip."""
import argparse
from pathlib import Path
import lzma
import runpy
import struct

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']
Fat32 = runpy.run_path(str(HERE.parent/'stage2-fs/fat32_model.py'))['Fat32']
X, Y = 64, 88
GX, GY = 135, 44
SIDE = 41
PATH = '/KOLIBRIOS/GAMES/FARA/'


def area(f, x, y, w, h):
    i = ((Y+y)*1024+X+x)*3
    return b''.join(f[p:p+w*3] for p in range(i, i+h*3072, 3072))


def tile(f, i):
    return area(f, GX+SIDE*(i%8), GY+SIDE*(i//8), SIDE, SIDE)


def tiles(raw):
    w, h, length, offset, size = struct.unpack_from('<HHIII', raw, 36)
    decoder = lzma.LZMADecompressor(format=lzma.FORMAT_RAW, filters=[
        {'id':lzma.FILTER_LZMA1, 'dict_size':1 << 20}])
    data = decoder.decompress(raw[offset:offset+length])
    assert (w,h,len(data)) == (SIDE,SIDE*15,size)
    rgb = bytearray(size)
    for i in range(3):
        rgb[i::3] = data[2-i::3]
    step = SIDE*SIDE*3
    return {bytes(rgb[i*step:(i+1)*step]):i for i in range(1,7)}


def lines(board):
    return any(board[i] == board[i+d] == board[i+2*d] for i in range(64)
               for d in (1,8) if (i%8 < 6 if d==1 else i<48))


def legal(board):
    for i in range(64):
        for j in (i+1,i+8):
            if j >= 64 or (j == i+1 and i%8 == 7):
                continue
            swapped = board[:]
            swapped[i],swapped[j] = board[j],board[i]
            if lines(swapped):
                return i,j


def check(art, disk):
    atlas = tiles(Fat32(disk.read_bytes(),long_names=True).read(PATH+'FARA.GFX'))
    ui = helpers['Desktop'](art)

    def menu(f):
        # Interior samples of the first JPEG, allowing IJG rounding differences.
        points = [(22,111),(112,129),(223,134),(175,91),(232,82)]
        expected = [(199,142,65),(201,139,52),(150,163,233),(143,75,12),(164,186,246)]
        pixels = helpers['pixels'](f,[(X+x,Y+y) for x,y in points])
        return all(abs(a-b)<12 for p,q in zip(pixels,expected) for a,b in zip(p,q))

    def board(f):
        cells = [atlas.get(tile(f,i)) for i in range(64)]
        if all(cells) and not lines(cells):
            return cells

    def launch():
        run_command(ui,'fara')
        ui.move(702,570)
        ui.wait('original JPEG menu',menu)
        ui.key('ret')
        return ui.wait('8x8 board with original LZMA tiles',lambda f:f if board(f) else None)

    def click(i):
        ui.click(X+GX+SIDE*(i%8)+20,Y+GY+SIDE*(i//8)+20)
        ui.move(X+GX+SIDE*8+5,Y+GY+SIDE*(i//8)+20)

    f = launch()
    move = legal(board(f))
    # An initial board can be dead. Skip it via the original top-ten menu.
    if not move:
        ui.key('esc')
        ui.wait('empty leaderboard',lambda f:b'\xff\xff\x55' in area(f,112,2,48,9))
        ui.key('esc')
        ui.wait('return to start',menu)
        ui.key('ret')
        f = ui.wait('new board',lambda f:f if board(f) else None)
        move = legal(board(f))
    assert move, 'no legal moves'
    i,j = move
    zero = area(f,9,57,72,20)
    highlighted = bytes(min(255,v*185//100) for v in tile(f,i))
    click(i)
    ui.wait('selected hieroglyph',lambda f:tile(f,i)==highlighted)
    click(j)
    ui.wait('match settles and scores',lambda f:area(f,9,57,72,20)!=zero and board(f))
    ui.key('esc')
    first = lambda f:area(f,6,2,154,9)
    ui.wait('score qualifies',lambda f:b'\0\xff\0' in first(f))
    for key in ('a','x','backspace','b','ret'):
        ui.key(key)
    saved = ui.wait('submitted score',lambda f:first(f) if b'\xff\xff\xff' in first(f)
                    and b'\xff\xff\x55' in first(f) and b'\0\xff\0' not in first(f) else None)
    ui.key('esc')
    ui.wait('return to start',menu)
    ui.key('esc')
    ui.wait('close and save',lambda f:not menu(f))
    assert len(Fat32(disk.read_bytes(),long_names=True).read(PATH+'FARA.T10'))==512
    launch()
    ui.key('esc')
    ui.wait('saved row restored',lambda f:first(f)==saved)
    ui.key('esc')
    ui.wait('title restored',menu)
    ui.key('esc')
    ui.wait('exit',lambda f:not menu(f))
    print("PASS Pharaoh's Crypt JPEG menu, original tiles, scoring swap and FAT32 top ten")


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art',type=Path)
    parser.add_argument('disk',type=Path)
    args = parser.parse_args()
    check(args.art.resolve(),args.disk.resolve())
