#!/usr/bin/env python3
"""Test fNav against the same private FAT32 fixture as Classic KFM."""
from pathlib import Path
import runpy
import socket
import sys
import time

import media_hid

kfm=runpy.run_path(str(Path(__file__).with_name('check-kfm.py')))
long_name='Report '+('я'*120)+'.txt'
if sys.argv[2]=='--prepare':
    kfm['FIXTURES']['/LONG/'+long_name]=b'long utf8'
    for i in range(60):
        kfm['FIXTURES'][f'/SCROLL/F{i:02d}.TXT']=b'row'
    kfm['prepare'](Path(sys.argv[1]))
    sys.exit()
ui=kfm['UI']
font=(kfm['ROOT']/'user/fnav/font.raw').read_bytes()
d=ui['Desktop'](Path(sys.argv[1]))
disk=Path(sys.argv[2])
media_hid.ready(d.art)
ui['open_additional_panel'](d)
ui['launch_additional_app'](d,'fNav')
d.move(940,680)


def text(x,y,s,fg='000000',bg='ffffff'):
    rows=[b''.join(bytes.fromhex(fg if font[ord(c)*9+j] & (1<<i) else bg)
                   for c in s for i in range(6)) for j in range(9)]
    offset=((120+y)*1024+148+x)*3
    d.wait(s,lambda f:all(f[offset+3072*j:offset+3072*j+len(row)]==row for j,row in enumerate(rows)))


def address(path):
    # The next cell still contains the caret while the path is being edited.
    text(90,10,path.rstrip()+" ")


def type_name(value):
    for c in value:
        d.key({'/':'slash','.':'dot'}.get(c,c))
    d.key('ret')


def files(label,test):
    def ready(_):
        try:
            return test(kfm['Fat32'](disk.read_bytes(),long_names=True))
        except ValueError:
            return False
    d.wait(label,ready,timeout=12)


address('/')
d.key('ctrl-l')
type_name('/aaa')
address('/aaa')
text(25,54,'FOLDER','ffffff','3269a1')
d.key('ret')
address('/aaa/FOLDER')
d.key('backspace')
address('/aaa')
text(25,54,'FOLDER','ffffff','3269a1')
d.key('left')
address('/aaa/FOLDER')
d.key('right')
text(25,54,'FOLDER','ffffff','3269a1')
# Change the global sort from a child. The parent's selected directory
# must follow its name from row zero to row two, across history visits.
d.key('ret')
address('/aaa/FOLDER')
d.key('ctrl-f3')
media_hid.key(d, 'ac_back')
address('/aaa')
text(25,92,'FOLDER','ffffff','3269a1')
qmp=runpy.run_path(str(Path(__file__).with_name('check-hot-angles.py')))['qmp']
d.move(398,270)
with socket.socket(socket.AF_UNIX) as sock:
    sock.settimeout(10)
    sock.connect(str(d.art / 'qmp.sock'))
    with sock.makefile('rwb') as stream:
        stream.readline()
        qmp(stream,'qmp_capabilities')
        for button,path in [('extra','/aaa/FOLDER'),('side','/aaa ')]:
            for down in (True,False):
                qmp(stream,'input-send-event',events=[{'type':'btn','data':{'button':button,'down':down}}])
            address(path)
d.move(940,680)
d.key('ctrl-f2')
text(25,54,'FOLDER','ffffff','3269a1')
d.key('down')
d.key('shift-down')
text(25,73,'A.TXT','ffffff','3269a1')
text(25,92,'B.TXT','ffffff','3269a1')
d.key('ctrl-c')
d.key('ctrl-l')
type_name('/aab')
address('/aab')
d.key('ctrl-v')
text(190,178,'Copy 2 clipboard items here?',bg='ececec')
d.key('esc')
text(25,54,'KEEP.DAT','ffffff','3269a1')
assert {e.name.upper() for e in kfm['Fat32'](disk.read_bytes()).readdir('/AAB')} - {'.','..'} == {'KEEP.DAT'}
d.key('ctrl-v')
text(190,178,'Copy 2 clipboard items here?',bg='ececec')
d.click(148+352,120+242)
d.move(940,680)
files('multi-copy',lambda fs:fs.read('/AAB/A.TXT')==b'alpha' and fs.read('/AAB/B.TXT')==kfm['LARGE'])
d.key('ctrl-f5')
text(25,92,'B.TXT','15191e')
d.key('end')
d.key('ctrl-r')
type_name('new.txt')
files('rename',lambda fs:fs.read('/AAB/NEW.TXT')==kfm['LARGE'])
d.key('insert')
type_name('empty.txt')
files('create',lambda fs:fs.read('/AAB/EMPTY.TXT')==b'')
d.key('delete')
text(190,178,'Delete selected items?',bg='ececec')
d.key('ret')
files('delete',lambda fs:'EMPTY.TXT' not in {e.name.upper() for e in fs.readdir('/AAB')})
d.key('shift-insert')
type_name('stash')
files('new directory',lambda fs:any(e.name.upper()=='STASH' for e in fs.readdir('/AAB')))
d.key('n')
d.key('ctrl-x')
d.key('s')
d.key('ret')
address('/aab/STASH')
d.key('ctrl-v')
text(190,178,'Move 1 clipboard item here?',bg='ececec')
d.key('ret')
files('cut and paste',lambda fs:fs.read('/AAB/STASH/NEW.TXT')==kfm['LARGE'] and
      'NEW.TXT' not in {e.name.upper() for e in fs.readdir('/AAB')})

def gesture(button,dx,dy):
    d.move(398,270)
    ui['runtime']['monitor'](d.art,f'mouse_button {button}')
    time.sleep(.15)
    d.move(398+dx,270+dy)
    time.sleep(.15)
    ui['runtime']['monitor'](d.art,'mouse_button 0')
    time.sleep(.15)
    d.move(940,680)

gesture(2,0,0)
text(260,157,'Open','ffffff','3269a1')
d.key('esc')
gesture(4,0,-50)
text(90,10,'/aab ')
gesture(4,-70,0)
address('/aab/STASH')
gesture(4,70,0)
text(90,10,'/aab ')
d.key('ctrl-l')
type_name('/aaa')
address('/aaa')
d.key('f')
text(25,54,'FOLDER','ffffff','3269a1')
d.key('ctrl-c')
d.key('ctrl-l')
type_name('/aab')
address('/aab')
d.key('ctrl-v')
text(190,178,'Copy 1 clipboard item here?',bg='ececec')
d.key('ret')
files('recursive paste',lambda fs:fs.read('/AAB/FOLDER/DATA.DAT')==b'nested')
d.key('f')
d.key('delete')
text(190,206,'FOLDER',bg='ececec')
d.key('ret')
files('recursive deletion',lambda fs:fs.read('/AAA/FOLDER/DATA.DAT')==b'nested' and
      'FOLDER' not in {e.name.upper() for e in fs.readdir('/AAB')})
d.key('ctrl-l')
type_name('/scroll')
address('/scroll')
d.drag((828,174),(828,525))
d.move(940,680)
text(25,54,'F41.TXT','15191e','ffffff')
d.click(828,174)
d.move(940,680)
text(25,54,'F22.TXT','15191e','ffffff')
d.key('ctrl-l')
type_name('/aac')
address('/aac')
text(25+4*6,54,'.TXT','ffffff','3269a1')
d.key('ctrl-r')
text(190,178,'Rename',bg='ececec')
d.key('ctrl-c')
d.click(148+194+12,120+208)
d.move(940,680)
d.key('x')
d.key('ret')
files('insert between wide characters',lambda fs:fs.read('/AAC/中x文.TXT')==b'wide')
d.key('insert')
d.key('ctrl-v')
d.key('ret')
files('restore name from clipboard',lambda fs:fs.read('/AAC/中文.TXT')==b'')
d.key('ctrl-l')
type_name('/long')
address('/long')
text(25,54,'Report ','ffffff','3269a1')
d.key('ctrl-c')
text(277,418,'Copied file list.',fg='183757',bg='ececec')
d.key('esc')
kfm['launch_manager'](d, 'fNav')
d.move(940,680)
text(90,10,'/ ')
d.key('ctrl-l')
type_name('/aab')
address('/aab')
d.key('ctrl-v')
text(190,178,'Copy 1 clipboard item here?',bg='ececec')
d.key('ret')
files('long UTF-8 name across fNav processes',lambda fs:fs.read('/AAB/'+long_name)==b'long utf8')
d.key('ctrl-v')
text(277,418,'Destination already exists.',fg='183757',bg='ececec')
d.drag((831,547),(931,647))
d.move(940,680)
text(93,518,'Dirs:',bg='ececec')
text(458,35,'Ext','202830','d9e5ef')
d.click(148+788-36,108)
d.wait('fNav maximized at native size',lambda f:ui['pixels'](f,[(1023,60),(10,55)])==
       ((217,229,239),(217,229,239)))
d.click(988,12)
text(93,518,'Dirs:',bg='ececec')
d.key('esc')
dialog=runpy.run_path(str(Path(__file__).with_name('check-runod.py')))
dialog['AC97SND']['run_command'](d,'files /aaa')
d.key('ctrl-v')
d.key('ret')
files('fNav to Files',lambda fs:fs.read('/AAA/'+long_name)==b'long utf8')
d.key('esc')
dialog['AC97SND']['run_command'](d,'kfm /long')
kfm['small_text'](d, 'Report ', 17, 81, 0xffffff)
d.key('down')
d.key('f4')
# Like LOD, KFM may open Tinypad at either of its two cascade positions.
titles=[dialog['text']('/long/Report ',x+12,y+10,'ade8f4','182532')
        for x,y in ((192,224),(320,344))]
d.wait('Tinypad long document',lambda frame:any(title(frame) for title in titles))
d.key('ctrl-home')
d.key('x')
d.key('ctrl-s')
files('Tinypad saved full name',lambda fs:fs.read('/LONG/'+long_name)==b'xlong utf8')
d.key('esc')
d.key('f12')
print('PASS fNav menu, APP+, history, range copy, sort, rename, create, delete, move and gestures')
