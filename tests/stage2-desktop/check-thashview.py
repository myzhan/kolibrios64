#!/usr/bin/env python3
"""Open an actual file through APP+ and compare all three guest checksums with hashlib."""
import argparse
import hashlib
from pathlib import Path
import runpy

here = Path(__file__).resolve().parent
helpers = runpy.run_path(str(here / 'demo-session.py'))
root = helpers['ROOT']
fat32 = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']
rendered = runpy.run_path(str(here / 'check-ftpc.py'))['rendered']


def check(art,disk):
    fat = fat32(disk.read_bytes(),long_names=True)
    name = 'EXAMPLE.ASM'
    payload = fat.read('/'+name)
    assert len(payload)>4096
    hashes = [alg(payload).hexdigest() for alg in (hashlib.md5,hashlib.sha1,hashlib.sha256)]
    index = next(i for i,e in enumerate(fat.root()) if e.name==name)
    d = helpers['Desktop'](art)
    d.click(237,94)
    d.click(237,94)
    d.key('tab')
    d.key('ret')
    d.wait('additional software panel', lambda f: helpers['pixels'](f,[(145,285)])==((240,240,240),))
    d.key('end')
    for _ in range(5): d.key('left')
    d.key('ret')
    d.wait('file picker', lambda f:helpers['pixels'](f,[(322,347),(322,393)])==((24,37,50),(48,75,101)))
    for _ in range(index//11): d.key('right')
    for _ in range(index%11): d.key('down')
    x,y = 260,300
    d.move(x,y)
    d.key('ret')
    pos = x,y+24
    d.move(950,610)
    d.wait('checksum prompt',lambda f:rendered(f,pos,80,10,"Click the 'MD5:'",0,0xf0f0f0))
    icons = (root/'kernel/desktop/assets/notify-icons.bgrx').read_bytes()
    def notice(frame,slot,message,kind):
        left = 1024-12-(max(25,len(message))*6+60)
        top = 12+slot*48
        points = [(left+12+x,top+6+y) for y in range(24) for x in range(24)]
        base = (kind-1)*24*24*4
        rgb = tuple(tuple(icons[base+i:base+i+3][::-1]) for i in range(0,24*24*4,4))
        return helpers['pixels'](frame,points)==rgb
    corners = [(1004,12+slot*48+5) for slot in range(15)]
    undisturbed = d.wait('area behind notifications',lambda f:helpers['pixels'](f,corners))
    for i,want in enumerate(hashes):
        d.click(x+31,pos[1]+16+30*i)
        d.wait('guest digest '+str(i),lambda f:rendered(f,pos,80,10+30*i,want,0,0xf0f0f0))
        d.click(x+630,pos[1]+16+30*i)
        if i==0:
            d.wait('first stock information icon',lambda f:notice(f,0,'Copied to clipboard!',6))
        d.click(x+558,pos[1]+106)
        d.click(x+619,pos[1]+106)
        d.wait('clipboard text matches',lambda f:rendered(f,pos,14,98,want,0x067d06,0xffffff))
        if i==0:
            d.wait('three stacked notifications',lambda f:notice(f,1,'Pasted from clipboard!',6)
                   and notice(f,2,'The checksum matches :)',4))
            d.click(990,24)
            d.move(950,610)
            d.wait('click dismisses only first notice',lambda f:
                   helpers['pixels'](f,corners[:1])==undisturbed[:1] and notice(f,2,'The checksum matches :)',4))
            d.key('backspace')
            d.wait('notification click preserves keyboard focus',lambda f:rendered(f,pos,14,98,want[:-1],0,0xffffff))
    # Turn a valid 64-digit digest into another digest of the same length.
    d.key('backspace')
    digit='a' if hashes[-1][-1]!='a' else 'b'
    d.key(digit)
    d.key('ret')
    d.wait('mismatch',lambda f:rendered(f,pos,14,98,hashes[-1][:-1]+digit,0xff0000,0xffffff))
    d.wait('notifications expire and reveal the desktop',lambda f:helpers['pixels'](f,corners)==undisturbed,timeout=15)
    d.key('esc')
    print('PASS TinyHashView APP+, picker, multi-read MD5/SHA1/SHA256, clipboard, comparison and mismatch')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path)
    p.add_argument('disk',type=Path)
    args=p.parse_args()
    check(args.art,args.disk)
