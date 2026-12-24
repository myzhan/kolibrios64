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
        # APP+ grows as new ports land. Find Notes in the packaged menu.
        config=fat(disk.read_bytes()).read('/SETTINGS/APP_PLUS.INI')
        labels=[line.split(b'=',1)[0] for line in config.splitlines()
                if b'=' in line and not line.startswith((b';',b'#'))]
        d.key('end')
        for _ in range(labels[::-1].index(b'Notes')):
            d.key('left')
        d.key('ret');d.move(820,545)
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
    d.wait('original Notes bevels and stacked paper',lambda f:
           h['pixels'](f,[(151,75),(388,96),(398,79),(365,393),(365,390)])==
           ((239,191,164),(221,132,82),(230,163,127),(234,234,234),(216,216,216)))
    d.click(172,114);d.move(820,545)
    d.wait('unchecked first row',lambda f:checkbox(f,167,109,False))
    d.key('end');d.key('x')
    d.key('down');d.key('home');d.key('q');d.key('ctrl-spc')
    d.wait('keyboard checkbox',lambda f:checkbox(f,167,131,False))
    # Exercise the original BoxLib editor on two blank rows.
    for _ in range(4):d.key('down')
    d.key('a');d.key('b');d.key('c')
    d.key('shift-left');d.key('ctrl-x')
    d.key('home');d.key('ctrl-v')  # cab
    d.key('ctrl-a');d.key('ctrl-c')
    d.key('down');d.key('ctrl-v')
    d.key('home');d.key('insert');d.key('z');d.key('insert')  # zab
    # Drag over the first word on row 1, then replace row 8 via clipboard.
    d.drag((181,114),(211,114))
    d.move(820,545)
    d.wait('BoxLib selection',lambda f:h['pixels'](f,[(182,120),(206,120)])==((148,174,206),)*2)
    d.key('ctrl-c')
    d.click(190,268);d.key('ctrl-v')
    d.key('esc')
    saved=rows()
    assert saved[:2]==['- '+before[0][2:]+'x','- q'+before[1][2:]],saved[:2]
    assert len(saved)==13 and saved[2:len(before)]==before[2:]
    assert saved[5:8]==['- cab','- zab','- '+before[0][2:7]],saved[5:8]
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
    # The original orange caption is a drag handle within the client.
    # Keep its pointer offset, then close via the orange X and relaunch.
    d.drag((285,106),(353,150))
    d.move(820,545)
    d.wait('notebook moved by stock caption',lambda f:checkbox(f,270,173,False))
    d.click(508,150)
    d.wait('stock close button',lambda f:not checkbox(f,270,173,False))
    after=fat(disk.read_bytes()).read('/SETTINGS/APP.INI')
    assert after==ini.replace(b'WinX=185',b'WinX=253').replace(b'WinY=70',b'WinY=114'),after
    d.key('ret')
    d.wait('saved stock caption position',lambda f:checkbox(f,270,173,False))
    assert rows()[0]=='- ' and rows()[1:]==saved[1:]
    d.key('esc')
    d.wait('default notebook closed', lambda f:not checkbox(f,270,173,False))
    run=runpy.run_path(str(Path(__file__).with_name('check-ac97snd.py')))['run_command']

    def open_blank():
        run(d,'notes /blank.txt')
        d.move(820,545)
        d.wait('blank notebook',lambda f:checkbox(f,270,173,False))

    def close_frame():
        d.click(511,125)
        d.move(820,545)
        d.wait('native close button',lambda f:not checkbox(f,270,173,False))

    # EventExitApp creates a new notebook even without an edit. Closing
    # the native frame must reach the same code as pressing Esc.
    open_blank()
    close_frame()
    assert fat(disk.read_bytes()).read('/BLANK.TXT')==b'notes'+b'\n- '*13
    open_blank()
    d.key('a');d.key('ctrl-spc')
    close_frame()
    assert fat(disk.read_bytes()).read('/BLANK.TXT')==b'notes\n+ a'+b'\n- '*12
    # A malformed custom notebook stays locked even on native close.
    config=fat(disk.read_bytes()).read('/SETTINGS/APP.INI')
    run(d,'notes /settings/app.ini')
    d.wait('read-only notebook',lambda f:checkbox(f,270,173,False))
    d.key('z');d.key('ctrl-spc')
    close_frame()
    assert fat(disk.read_bytes()).read('/SETTINGS/APP.INI')==config
    assert rows()[0]=='- ' and rows()[1:]==saved[1:]
    print('PASS: Notes new notebooks, native frame close, invalid file protection, stock title and close button, native and client dragging, stored window position and stock APP+ entry and checkbox art, drag and Shift selection, cut/copy/paste, overwrite, Ctrl+Space, FAT32 persistence, reopen and delete')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('art',type=Path);p.add_argument('disk',type=Path)
    args=p.parse_args();check(args.art,args.disk)
