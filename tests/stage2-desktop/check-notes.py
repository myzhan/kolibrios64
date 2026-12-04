#!/usr/bin/env python3
"""Use APP+ to edit stock Notes, then verify the guest FAT32 file and reopen it."""
import argparse
from pathlib import Path
import runpy
import time

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
root=h['ROOT']
fat=runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']


def check(art,disk):
    d=h['Desktop'](art)
    def launch():
        d.click(237,94);d.click(237,94);d.key('tab');d.key('ret')
        d.wait('extra software panel',lambda f:h['pixels'](f,[(145,285)])==((240,240,240),))
        d.key('end');d.key('left');d.key('left');d.key('ret');d.move(820,545)
    def checkbox(frame,x,y,on):
        img=(root/'user/notes/checkbox.bgr').read_bytes()
        return all(frame[3*((y+j)*1024+x):3*((y+j)*1024+x+12)]==
                   b''.join(img[a:a+3][::-1] for i in range(12) for a in
                            [3*((144 if on else 0)+12*j+i)]) for j in range(12))
    def rows():
        data=fat(disk.read_bytes()).read('/SYS/NOTES.TXT').decode('ascii').splitlines()
        assert data[0]=='notes'
        return data[1:]
    before=rows()
    launch()
    d.wait('original checked notebook',lambda f:checkbox(f,167,109,True))
    d.click(172,114);d.move(820,545)
    d.wait('unchecked first row',lambda f:checkbox(f,167,109,False))
    d.key('end');d.key('x')
    d.key('down');d.key('home');d.key('q');d.key('ctrl-spc')
    d.wait('keyboard checkbox',lambda f:checkbox(f,167,131,False))
    d.key('esc')
    saved=rows()
    assert saved[:2]==['- '+before[0][2:]+'x','- q'+before[1][2:]],saved[:2]
    assert len(saved)==13 and saved[2:len(before)]==before[2:]
    # The panel is still open and retains its selected native entry.
    d.key('ret');d.wait('saved notebook reopened',lambda f:checkbox(f,167,109,False))
    d.move(255,113)
    for state in (2,0):
        h['runtime']['monitor'](art,f'mouse_button {state}');time.sleep(.15)
    d.wait('delete action',lambda f:h['pixels'](f,[(370,106)])==((255,0,0),))
    d.click(389,114)
    d.move(250,60)
    h['runtime']['monitor'](art,'mouse_button 1');time.sleep(.2)
    d.move(285,80)
    h['runtime']['monitor'](art,'mouse_button 0');time.sleep(.4)
    d.wait('notebook after drag',lambda f:checkbox(f,202,129,False))
    d.key('esc')
    assert rows()[0]=='- ' and rows()[1:]==saved[1:]
    ini=fat(disk.read_bytes()).read('/SETTINGS/APP.INI')
    assert b'[Notes]' in ini and b'WinX=185' in ini and b'WinY=70' in ini,ini
    d.key('ret')
    d.wait('stored coordinates on relaunch',lambda f:checkbox(f,202,129,False))
    print('PASS: Notes stored window position and stock APP+ entry and checkbox art, editing, Ctrl+Space, FAT32 persistence, reopen and delete')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path);p.add_argument('disk',type=Path)
    args=p.parse_args();check(args.art,args.disk)
