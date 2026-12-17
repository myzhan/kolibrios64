#!/usr/bin/env python3
"""Launch VoxelEditor via APP+, paint and reopen a native VOX file."""
from pathlib import Path
import runpy
import sys
import time
from zlib import crc32

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
d=h['Desktop'](Path(sys.argv[1]))
disk=Path(sys.argv[2])
fat=runpy.run_path(str(h['ROOT']/'tests/stage2-fs/fat32_model.py'))['Fat32']
h['open_additional_panel'](d)
h['launch_additional_app'](d,'VoxelEditor')
d.move(970,675)


def pixel(f,x,y):
    return h['pixels'](f,[(x+10,y+34)])[0]


def cell(f,x,z):
    return pixel(f,408+8*x,48+8*(3-z))


def click(x,y):
    d.click(x+10,y+34)
    d.move(970,675)


def tool(i):
    click(15+25*i+(5 if i>=3 else 0),15)


def cursor(index):
    raw=(h['ROOT']/'user/voxel/cursors.raw').read_bytes()[4096*index:4096*(index+1)]
    assert len(raw)==4096 and raw[3::4].count(255)>60
    expected=b''.join(raw[i:i+3][::-1] if raw[i+3] else bytes([200])*3
                      for i in range(0,4096,4))
    d.move(760,400)
    left=760-(15 if index==2 else 9)
    def match(f):
        return all(f[i:i+96]==expected[96*y:96*(y+1)]
                   for y in range(32) for i in [3*((391+y)*1024+left)])
    d.wait(f'cursor {index} mask and hotspot',match)


bg=(239,255,255)
blue=(0,0,255)
d.wait('empty slice',lambda f:pixel(f,46,33)==blue and cell(f,1,1)==bg)
cursor(0)
tool(14)
cursor(3)
d.wait('Gray code palette',lambda f:pixel(f,12,49)==(159,31,31) and pixel(f,32,49)==(159,31,63))
tool(11)
click(416,64)
# (1,0,1) has base depth 8. The first nonempty sample adds 1.
d.wait('pencil and depth tint',lambda f:cell(f,1,1)==blue and
       pixel(f,193,272)==(0,0,182) and pixel(f,6,47)==blue)
tool(12)
cursor(1)
tool(17)
click(424,64)
tool(18)
d.wait('copied voxel',lambda f:cell(f,1,1)==cell(f,2,1)==blue)
tool(13)
cursor(2)
click(416,64)
# A parent whose final child is erased reappears as one outlined 2x2 leaf.
d.wait('coarse parent after erase',lambda f:cell(f,0,0)==cell(f,1,1)==blue and
       pixel(f,406,62)==(119,127,254) and cell(f,2,1)==blue)
tool(9)
d.wait('empty adjacent layer',lambda f:cell(f,2,1)==bg)
tool(10)
d.wait('previous layer',lambda f:cell(f,2,1)==blue)
# With 550x390 clients the toolbar wraps, cells are 4px, and the plane
# slider starts below the resized 230x250 preview.
d.drag((935,599),(480,370))
d.move(970,675)
grip=(120,134,144)
d.wait('compact slice',lambda f:pixel(f,547,387)==grip and pixel(f,254,79)==blue)
click(80,324)
d.wait('compact plane 1',lambda f:pixel(f,254,79)==bg and pixel(f,62,324)==(66,102,160))
click(10,324)
d.wait('compact plane 0',lambda f:pixel(f,254,79)==blue)
click(15,40)
d.wait('wrapped copy tool activates brush',lambda f:pixel(f,310,5)==(36,87,164))
d.click(524,22)
d.move(970,675)
d.wait('maximized native toolbar',lambda f:h['pixels'](f,[(310,29),(1021,737)])==
       ((36,87,164),grip))
d.click(988,12)
d.move(970,675)
d.wait('restore compact slice',lambda f:pixel(f,547,387)==grip)
d.drag((555,419),(935,599))
d.move(970,675)
tool(11)
d.wait('restore stock grid',lambda f:pixel(f,927,567)==grip and cell(f,2,1)==blue)
d.key('f2')
d.wait('Save file',lambda f:any(h['runtime']['caption_at'](f,'Save file',x,y)
                                for x,y in [(200,204),(328,324)]))
d.key('f4')
for k in 'paint.vox':
    d.key('dot' if k=='.' else k)
d.key('ret')
d.wait('saved',lambda f:cell(f,2,1)==blue and pixel(f,46,33)==blue and
       any(e.name.lower()=='paint.vox' for e in fat(disk.read_bytes(),long_names=True).root()))
raw=fat(disk.read_bytes(),long_names=True).read('/paint.vox')
# The erased leaf leaves its coarse parent in place at zoom 1.
assert raw==bytes.fromhex('02000000 00010203 04050607 00000003 ff000000 ff000010 ff000000'),raw.hex()
tool(0)
d.wait('new model',lambda f:cell(f,2,1)==bg)
d.move(426,98)
shift_end=time.monotonic()+1.2
h['runtime']['monitor'](d.art,'sendkey shift 1100')
click(416,64)
d.wait('Shift draws parent',lambda f:cell(f,0,0)==blue and pixel(f,406,62)==(119,127,254))
# The QEMU monitor queues the key release. Do not carry Shift into Run.
time.sleep(max(0,shift_end-time.monotonic()))
d.key('esc')
d.wait('close after Shift edit',lambda f:pixel(f,46,33)!=blue)
run=runpy.run_path(str(Path(__file__).with_name('check-ac97snd.py')))['run_command']
run(d,'voxel /paint.vox')
d.wait('reopened painted layer',lambda f:cell(f,2,1)==blue and pixel(f,406,62)==(119,127,254))
d.key('esc')
run(d,'voxel /kolibrios/3d/voxel_editor/house1.vox')
d.move(970,675)


def preview(f):
    rgb=b''.join(f[i:i+390*3] for y in range(79,534) for i in [(1024*y+15)*3])
    area=390*455-rgb.count(bytes(bg))
    if 1500<area<100000:
        return crc32(rgb),area


initial=d.wait('original House1',preview)
tool(6)
d.wait('oriented house',lambda f:(p:=preview(f)) and p!=initial)
for _ in range(3):
    tool(6)
d.wait('orientation restored',lambda f:preview(f)==initial)
tool(15)
unlit=d.wait('unlit preview',lambda f:(p:=preview(f)) and p[0]!=initial[0] and p[1]==initial[1] and p)
tool(16)
d.wait('supersampled preview',lambda f:pixel(f,411,5)==(36,87,164) and (p:=preview(f)) and p!=unlit)
d.key('esc')
run(d,'voxel /kolibrios/3d/voxel_editor/transfiguration.vox')
d.move(970,675)
d.wait('large model starts on populated tile',lambda f:preview(f) and
       pixel(f,665,562)==(66,102,160) and pixel(f,920,370)==(66,102,160))
d.key('esc')
print('PASS VoxelEditor brush, eraser, planes, VOX round trip, House1 rendering and large model')
