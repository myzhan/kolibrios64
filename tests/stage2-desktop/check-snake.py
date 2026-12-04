#!/usr/bin/env python3
"""Play classic and levels Snake from the stock desktop shortcut."""
import argparse
import configparser
from fixture_manifest import fixture_manifest
from pathlib import Path
import runpy
import tempfile

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
root=h['ROOT']
fat=runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']
logo=bytes.fromhex('f4992f86a549f5a58f15bd48f4a52f')
blue=(68,136,255)
head=(107,107,255)
stone=(95,135,0)
body=(17,17,255)


def prepare(disk):
    builder=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest=fixture_manifest(builder, root/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        prefs=Path(tmp)/'snake.ini'
        prefs.write_bytes((root/manifest['/SETTINGS/SNAKE.INI']).read_bytes().replace(b'Speed=80',b'Speed=9'))
        manifest['/SETTINGS/SNAKE.INI']=str(prefs)
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art,disk):
    d=h['Desktop'](art)
    def origin(size):
        edge=(size//2)+(size//2)//2
        w=28*size+2*(size+edge)
        height=14*size+2*(edge+25)+5
        return ((1024-w)//2+size+edge,(716-height)*3//4+24+edge+25)
    def cell(f,x,y,size=20):
        gx,gy=origin(size)
        return h['pixels'](f,[(gx+x*size+3,gy+y*size+3)])[0]
    def logo_at(f,size):
        return all((cell(f,2+x,1+y,size)==blue)==bool(logo[y*3+x//8]&(128>>(x%8)))
                   for y in range(5) for x in range(24))
    for _ in range(2):
        d.click(922,625)
    d.move(960,500)
    d.wait('original Snake menu bitmap',lambda f:logo_at(f,20))
    d.key('u')
    d.wait('increase by one cell pixel',lambda f:logo_at(f,21))
    config=configparser.ConfigParser()
    config.read_string(fat(disk.read_bytes()).read('/SNAKE.INI').decode('cp866'))
    assert config['Reserved'].getint('Square_side_length')==20
    assert config['Preferences'].getint('Speed')==9
    d.key('i')
    d.wait('restore cell size',lambda f:logo_at(f,20))
    d.key('ret')
    seed=d.wait('classic seed',lambda f:f if cell(f,5,3)==head and cell(f,3,3)==body else None)
    outward=2 if cell(seed,6,3)==(255,255,17) else 3
    d.key('right')
    d.wait('clock starts on first direction',lambda f:cell(f,6,3)==head)
    d.key('tab')
    d.wait('reverse advances from the previous tail',lambda f:cell(f,outward,3)==head)
    d.key('spc')
    d.wait('original PAUSE bitmap',lambda f:cell(f,2,4)==(17,255,17))
    d.key('esc')
    d.wait('menu after pause',lambda f:logo_at(f,20))
    d.key('spc')
    d.key('ret')
    d.wait('original first obstacle map',lambda f:all(cell(f,x,0)==stone for x in range(5))
           and cell(f,5,0)!=stone and cell(f,5,3)==head)
    d.key('left')
    d.wait('opposite direction reverses',lambda f:cell(f,2,3)==head)
    d.key('up')
    d.wait('wall collision and level splash',lambda f:cell(f,0,0)==(170,170,0),timeout=8)
    d.key('ret')
    d.wait('same level respawns after losing a life',lambda f:cell(f,0,0)==stone and cell(f,5,3)==head)
    print('PASS: stock Snake menu, dynamic sizing and INI persistence, classic directions/reversal/pause, level map, collision and respawn')


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art',type=Path)
    ap.add_argument('disk',type=Path,nargs='?')
    ap.add_argument('--prepare',action='store_true')
    args=ap.parse_args()
    if args.prepare:
        prepare(args.art)
    else:
        check(args.art,args.disk)
