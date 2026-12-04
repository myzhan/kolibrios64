#!/usr/bin/env python3
"""Cross-check Sudoku rendering, solving, two windows, IPC and FAT32 round trips."""
import argparse
from fixture_manifest import fixture_manifest
from pathlib import Path
import runpy
import tempfile
from PIL import Image

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT=h['ROOT']
PUZZLE=('53##7####','6##195###','#98####6#','8###6###3','4##8#3##1',
        '7###2###6','#6####28#','###419##5','####8##79')
SOLUTION=('534678912','672195348','198342567','859761423','426853791',
          '713924856','961537284','287419635','345286179')


def encode(rows):
    return ('\r\n'.join(rows)+'\r\n').encode()


def prepare(disk):
    builder=runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    entries=fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as folder:
        src=Path(folder)/'data'
        src.write_bytes(encode(PUZZLE))
        entries['/INPUT.SDK']=str(src)
        bad=src.with_name('bad')
        bad.write_bytes(b'X'+encode(PUZZLE)[1:])
        entries['/BAD.SDK']=str(bad)
        image,_=builder['build_image'](manifest=entries)
        disk.write_bytes(image)


def check(art,disk):
    d=h['Desktop'](art)
    d.click(34,698)
    d.click(34,698)
    d.move(350,420)
    digits=(ROOT/'user/sudoku/sudoku.fnt').read_bytes()
    shapes={tuple(int(b) for b in digits[i:i+16]):str(i//16+1) for i in range(0,144,16)}
    shapes[(0,)*16]='#'
    def board(f):
        im=Image.frombytes('RGB',(1024,768),f)
        rows=[]
        for y in range(9):
            row=[]
            for x in range(9):
                left,top=110+24*x,150+24*y
                pixels=list(im.crop((left,top,left+8,top+16)).get_flattened_data())
                raw=tuple(sum(1<<(7-col) for col in range(8) if pixels[i*8+col] in [(0,0,0),(51,85,51)])
                          for i in range(16))
                row.append(shapes.get(raw,'?'))
            rows.append(''.join(row))
        return tuple(rows)
    def generated(f):
        if h['pixels'](f,[(101,145),(125,145)])!=((120,0,0),(176,176,176)):
            return None
        b=board(f)
        joined=''.join(b)
        return b if '?' not in joined and 10<joined.count('#')<80 else None
    original=d.wait('generated puzzle and stock font',generated)
    d.key('spc')
    solved=d.wait('generated solution',lambda f:(b:=board(f)) and all(set(r)==set('123456789') for r in b) and b)
    units=list(zip(*solved))+[tuple(solved[r+i][c+j] for i in range(3) for j in range(3))
                             for r in (0,3,6) for c in (0,3,6)]
    assert all(set(unit)==set('123456789') for unit in units)
    assert all(a=='#' or a==b for a,b in zip(''.join(original),''.join(solved)))
    d.key('spc')
    d.wait('original puzzle after peek',lambda f:board(f)==original)
    i=next(i for i,c in enumerate(''.join(original)) if c!='#')
    d.click(112+i%9*24,153+i//9*24)
    d.key('0')
    d.move(350,420)
    d.wait('clue protected',lambda f:board(f)==original)
    d.key('i')
    d.key('5')
    d.key('right')
    d.key('5')
    d.key('r')
    d.key('spc')
    d.wait('conflicting puzzle has no solution',lambda f:board(f)==('#'*9,)*9)
    d.key('spc')
    d.key('t')
    px=(52,139)
    dialog=lambda f:h['pixels'](f,[px])[0]==(136,136,136)
    def open_dialog(key):
        d.key(key)
        d.wait('separate filename window',dialog)
    def enter(name):
        for c in name:
            d.key({'.':'dot','/':'slash'}.get(c,c))
        d.key('ret')
    open_dialog('l')
    enter('bad.sdk')
    d.wait('invalid load keeps dialog open',dialog)
    d.key('esc')
    d.wait('cancel leaves edited board intact',lambda f:board(f)[0].startswith('55'))
    open_dialog('l')
    enter('input.sdk')
    d.wait('load the original nine-line format',lambda f:board(f)==PUZZLE)
    d.key('r')
    d.key('spc')
    d.wait('known unique solution',lambda f:board(f)==SOLUTION)
    d.key('spc')
    fat=runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))['Fat32']
    def saved(name,payload):
        try:
            return fat(disk.read_bytes()).read('/'+name)==payload
        except (KeyError,ValueError,FileNotFoundError):
            return False
    for key,name,rows in [('a','SOL.SDK',SOLUTION),('s','GAME.SDK',PUZZLE)]:
        open_dialog(key)
        enter(name.lower())
        d.wait('saved '+name,lambda f: not dialog(f) and saved(name,encode(rows)))
    d.click(312,385)
    d.wait('expanded command panel',lambda f:h['pixels'](f,[(105,438)])==((255,255,255),))
    d.click(304,111)
    print('PASS: Sudoku clues, 27 solution units, own input, a failed solve/load, dialog cancellation, solve and two FAT32 saves')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('path',type=Path)
    p.add_argument('disk',type=Path,nargs='?')
    p.add_argument('--prepare',action='store_true')
    args=p.parse_args()
    if args.prepare:
        prepare(args.path.resolve())
    else:
        check(args.path.resolve(),args.disk.resolve())
