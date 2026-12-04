#!/usr/bin/env python3
"""Compare Kosilka's sprites, built-in map, and external levels in QEMU."""
import argparse
from pathlib import Path
import re
import runpy
import tempfile
from fixture_manifest import fixture_manifest

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
root=h['ROOT']
stock=root.parent/'kolibrios/programs/games/kosilka'
X,Y=50,74


def tiles():
    source=(stock/'images.cpp').read_text(encoding='latin1')
    palette,gfx=source.split('Byte kosilka_gfx[]=',1)
    palette=[int(v,16).to_bytes(3,'big') for v in re.findall(r'0x[\da-f]+',palette,re.I)]
    ids=bytes(int(v,0) for v in re.findall(r'0x[\da-f]+|\d+',gfx.split('}',1)[0],re.I))
    assert len(ids)==8*576
    return [list(b''.join(palette[v] for v in ids[n*576+y*24:n*576+(y+1)*24])
                 for y in range(24)) for n in range(8)]


def prepare(disk):
    builder=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest=fixture_manifest(builder,root/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        pack=Path(tmp)/'KOSLEVEL.PAK'
        first,second=bytearray(400),bytearray(400)
        first[21:23]=bytes((2,1))
        second[41]=2; second[61]=1
        pack.write_bytes(bytes([2])+first+second)
        manifest['/PROGRAMS/KOSLEVEL.PAK']=str(pack)
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art,pack):
    d=h['Desktop'](art)
    sprites=tiles()
    def rgb(f,x,y):
        start=3*((Y+y)*1024+X+x)
        return int.from_bytes(f[start:start+3],'big')
    def sprite(f,x,y,which):
        for j,row in enumerate(sprites[which]):
            off=3*((Y+y+j)*1024+X+x)
            if f[off:off+len(row)]!=row: return False
        return True
    def see(label,fn): d.wait(label,fn,timeout=12)
    d.click(168,696); d.click(168,696); d.move(810,525)
    see('stock mower welcome sprite',lambda f:sprite(f,305,150,0))
    d.key('a'); d.key('g')
    see('flat graphics menu',lambda f:rgb(f,311,156)==0x00aaaa)
    d.key('ret')
    if pack:
        d.key('2')
        see('first external starting position',lambda f:rgb(f,31,31)==0x00aaaa)
        d.key('right')
        see('second external starting position',lambda f:rgb(f,31,55)==0x00aaaa)
        d.key('down')
        see('external pack victory',lambda f:rgb(f,20,175)==0x3bcf46)
        d.key('q')
        see('return to menu',lambda f:rgb(f,311,156)==0x00aaaa)
    else:
        source=(stock/'kosilka.cpp').read_text(encoding='latin1')
        level=source.split('if (levnum==1)',1)[1].split('}};',1)[0]
        level=re.findall(r"'([gsknt])'",level)
        assert len(level)==400
        hero=level.index('k')
        def cell(f,i): return rgb(f,i%20*24+11,i//20*24+11)
        colors=dict(k=0x00aaaa,g=0xaaaa00,s=0x555555,t=0x005500,n=0xaaaaaa)
        see('all 400 cells of the stock first level',lambda f:all(cell(f,i)==colors[v] for i,v in enumerate(level)))
        name,delta=next((key,step) for key,step in [('left',-1),('right',1),('up',-20),('down',20)]
                        if 0<=hero+step<400 and level[hero+step]=='g' and
                        abs((hero+step)%20-hero%20)+abs((hero+step)//20-hero//20)==1)
        d.key(name)
        see('grass cut',lambda f:cell(f,hero)==colors['n'] and cell(f,hero+delta)==colors['k'])
        d.key('backspace')
        see('undo',lambda f:cell(f,hero)==colors['k'] and cell(f,hero+delta)==colors['g'])
        for _ in range(3): d.key('esc')
        see('attempts exhausted',lambda f:rgb(f,20,175)==0xcf3b3b)
        d.key('r')
        see('retry',lambda f:cell(f,hero)==colors['k'])
    print('PASS: Kosilka '+('external pack selection, transitions and victory' if pack else
          'desktop shortcut, original artwork, all 400 first level cells, movement, undo, loss and retry'))


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('path',type=Path); p.add_argument('--pack',action='store_true')
    p.add_argument('--prepare',action='store_true'); args=p.parse_args()
    if args.prepare: prepare(args.path)
    else: check(args.path,args.pack)
