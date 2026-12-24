#!/usr/bin/env python3
"""Exercise CNC_editor on the guest desktop, including NC and PNG output."""
import io
from pathlib import Path
import runpy
import sys
import time
from PIL import Image

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
d=h['Desktop'](Path(sys.argv[1]))
disk=Path(sys.argv[2])
fat=runpy.run_path(str(h['ROOT']/'tests/stage2-fs/fat32_model.py'))['Fat32']
run=runpy.run_path(str(Path(__file__).with_name('check-ac97snd.py')))['run_command']
h['open_additional_panel'](d)
h['launch_additional_app'](d,'CncEditor')
d.move(970,675)


def pixel(f,x,y):
    return h['pixels'](f,[(x+45,y+79)])[0]


def click(x,y):
    d.click(x+45,y+79)
    d.move(970,675)


def tool(i):
    click(19+25*i+5*(i>=3)+5*(i>=16),15)


def plot(f):
    return b''.join(f[i:i+384*3] for y in range(114,459) for i in [(1024*y+254)*3])


def save(name):
    d.wait('Save file',lambda f:any(h['runtime']['caption_at'](f,'Save file',x,y)
                                   for x,y in [(200,204),(328,324)]))
    d.key('f4')
    for k in name:
        d.key('dot' if k=='.' else k)
    d.key('ret')
    d.wait(name,lambda f:pixel(f,580,340)==(255,255,207) and
           any(e.name.lower()==name for e in fat(disk.read_bytes(),long_names=True).root()))
    return fat(disk.read_bytes(),long_names=True).read('/'+name)


blue=b'\x00\x00\xbb'
d.wait('APP+ CNC editor',lambda f:pixel(f,580,340)==(255,255,207))
tool(0)
d.wait('shape parameters',lambda f:pixel(f,402,110)==(32,88,173))
# Shrink the open dialog to a single editable row, then restore it.
d.drag((638,460),(250,130))
d.move(970,675)
d.wait('minimum client and compact form',lambda f:
       pixel(f,230,40)==(32,88,173) and pixel(f,266,93)==(120,134,144))
d.key('tab')
d.drag((309,170),(638,460))
d.move(970,675)
d.wait('restored second field',lambda f:pixel(f,402,133)==(32,88,173))
click(340,80)
d.key('ret')
d.wait('rectangle',lambda f:plot(f).count(blue)>1200)
d.key('right')
d.wait('point selected',lambda f:plot(f).count(b'\xff\x22\x00')>=15)
d.key('ret')
d.wait('coordinates',lambda f:pixel(f,402,110)==(32,88,173))
d.key('2')
d.key('ret')
d.key('esc')
d.wait('confirm unsaved edits',lambda f:pixel(f,177,195)==(179,211,255))
d.key('esc')
d.wait('cancel close',lambda f:plot(f).count(blue)>900)
d.key('f2')
raw=save('draw.nc')
assert b'G1 F100 Z0\r\nX2 Y0\r\nX10 Y0\r\nX10 Y10\r\nX0 Y10\r\nX0 Y0\r\n' in raw,raw
# Paste always appends to the end of the active contour. Deleting the
# appended point must restore the original edited path exactly.
d.key('ctrl-c')
d.key('ctrl-v')
d.key('ctrl-a')
d.key('delete')
d.key('f2')
pasted=save('paste.nc')
assert pasted==raw.replace(b'X0 Y0\r\nG0 M5',b'X0 Y0\r\nX2 Y0\r\nG0 M5') and pasted!=raw,pasted
d.key('left')
d.key('delete')
d.key('f2')
assert save('undo.nc')==raw
# Right-click selects the edited first point. Left drag pans without
# changing that selection. Home restores the fitted world coordinates.
d.move(349,449)
for state in (2,0):
    h['runtime']['monitor'](d.art,f'mouse_button {state}')
    time.sleep(.15)
d.move(970,675)
red=(255,34,0)
d.wait('right-click point',lambda f:pixel(f,304,370)==red)
d.drag((435,277),(469,245))
d.move(970,675)
d.wait('left drag pan',lambda f:pixel(f,338,338)==red)
d.key('home')
d.wait('recenter selected point',lambda f:pixel(f,304,370)==red)
d.drag((638,460),(838,560))
d.move(970,675)
d.wait('expanded plot and grip',lambda f:
       pixel(f,770,445)==(255,255,207) and pixel(f,795,483)==(120,134,144))
d.click(807,67)
d.move(970,675)
d.wait('maximized plot',lambda f:h['pixels'](f,[(990,690),(15,60)])==
       ((255,255,207),(186,212,255)))
d.click(988,12)
d.move(970,675)
d.wait('restored canvas',lambda f:pixel(f,795,483)==(120,134,144))
tool(18)
png=Image.open(io.BytesIO(save('draw.png'))).convert('RGB')
assert png.size==(130,142) and 400<dict((rgb,n) for n,rgb in png.getcolors())[(0,0,128)]<600
d.key('esc')
run(d,'cnc_editor /k/utils/cnc_editor/kolibri.nc')
navy=b'\x00\x00\x80'
d.wait('stock PCB overview',lambda f:plot(f).count(navy)>1000 and plot(f).count(blue)==0)
click(90,139)
d.wait('first numbered contour',lambda f:plot(f).count(blue)>1800)
click(55,58)
d.wait('return to object',lambda f:plot(f).count(navy)>1000)
d.key('f2')
assert save('copy.nc')==(h['ROOT']/'user/cnc_editor/kolibri.NC').read_bytes()
d.key('esc')
print('PASS CNC editor, resize, coordinate edit, close guard, paste, deletion, mouse pan/selection, PNG and NC round trip')
