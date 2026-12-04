#!/usr/bin/env python3
"""Play a stock level, edit a user level and read the saved FAT32 data."""
import argparse
import configparser
from pathlib import Path
import runpy
import struct

here = Path(__file__).resolve().parent
helpers = runpy.run_path(str(here / 'demo-session.py'))
fat32 = runpy.run_path(str(helpers['ROOT']/'tests/stage2-fs/fat32_model.py'))['Fat32']


def check(art, disk):
    d = helpers['Desktop'](art)
    catalogue = configparser.ConfigParser()
    catalogue.read(helpers['ROOT']/'user/settings/games.ini')
    names = [key for group in catalogue.sections() if group != 'Config' for key in catalogue[group]]
    d.click(32,754)
    d.click(100,596)
    d.key('home')
    for _ in range(names.index('nsider')):
        d.key('right')
    d.key('ret')
    d.move(930,700)

    def selection(frame, y, color=b'\xff\0\0'):
        for row in range(y+84,y+99):
            start = 3*(row*1024+312)
            if frame[start:start+360].count(color)>4:
                return True
        return False

    d.wait('start game selected',lambda f:selection(f,300))
    d.key('ret')
    d.wait('stock level floor',lambda f:helpers['pixels'](f,[(232,584),(762,584)])==((255,255,255),)*2)
    d.key('space')
    d.key('esc')
    d.wait('return to main menu',lambda f:selection(f,300))
    d.key('s')
    for _ in range(3):
        d.key('a')
    d.key('f')
    d.wait('user level editor grid',lambda f:helpers['pixels'](f,[(255,95),(298,220)])==((255,255,255),)*2)
    for key in ('s','e','ret','q','s','s','s','ret'):
        d.key(key)
    exported = fat32(disk.read_bytes()).read('/LEVEL2D.TXT')
    assert exported.startswith(b'unsigned char NEW_LEVEL[9][LEVEL_MAXLEN]=\n{{1,')
    assert exported.count(b',') >= 9*399
    d.key('esc')
    d.wait('choose level selected',lambda f:selection(f,320))
    for key in ('s','d','s','s','s'):
        d.key(key)
    orange = bytes.fromhex('ff4700')
    d.wait('save selected in orange',lambda f:selection(f,420,orange))
    d.key('ret')
    d.wait('save completed',lambda f:selection(f,320,orange))
    profile = fat32(disk.read_bytes()).read('/PROFILE.BIN')
    assert len(profile)==10830 and struct.unpack_from('<c4iB',profile)==(b'N',1,0,0xffffff,0,3)
    assert profile[22]==1
    for key in ('s','a','s','s','ret'):
        d.key(key)
    d.wait('load restored palette',lambda f:selection(f,320,orange))
    d.key('esc')
    d.wait('closed',lambda f:not selection(f,320,orange))
    print('PASS N-Sider stock level, editor, tile export, profile save/load and exit')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art',type=Path)
    parser.add_argument('disk',type=Path)
    args=parser.parse_args()
    check(args.art,args.disk)
