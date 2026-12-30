#!/usr/bin/env python3
"""Check both original APP+ launch paths, tree editing and 3D preview."""
from pathlib import Path
import runpy
import sys
import struct
from zlib import crc32

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))


def check(art, user, disk_path, original=False):
    d = h['Desktop'](art)
    if original:
        run = runpy.run_path(str(Path(__file__).with_name('check-ac97snd.py')))['run_command']
        run(d, '/kolibrios/3d/info3ds/info3ds' + ('_u' if user else ''))
    else:
        h['open_additional_panel'](d)
        h['launch_additional_app'](d, 'Info3DsUser' if user else 'Info3DsPro')
    d.move(900,690)


    def pixel(f,x,y):
        return h['pixels'](f,[(10+x,64+y)])[0]


    def region(f,x,y,w,h):
        return b''.join(f[p:p+3*w] for j in range(h) for p in [3*((64+y+j)*1024+10+x)])


    def model(f):
        rgb = region(f,320,76,352,352)
        background = rgb[:3]
        area = 352**2-rgb.count(background)
        if background[0]==0 and 24<=background[1]<=36 and 50<=background[2]<=70 and area>500:
            return crc32(rgb),area


    d.wait('indexed model',lambda f:pixel(f,300,60)==(255,225,146) and
           pixel(f,300,81)==(255,255,255) and (user or pixel(f,42,173)!=(255,255,255)))
    if not user:
        d.wait('hex dump',lambda f:region(f,320,81,210,14).count(bytes.fromhex('183759'))>70)
        d.key('ret')
        d.wait('root folded',lambda f:pixel(f,42,173)==(255,255,255))
        d.key('ret')
        d.key('down')
        d.key('delete')
        d.wait('modified after deleting version',lambda f:
               region(f,613,12,66,10).count(bytes.fromhex('991c00'))>10)
        d.click(335,80)
    solid=d.wait('3D preview',model)
    if user:
        d.key('m')
        d.wait('plain color',lambda f:(m:=model(f)) and m[0]!=solid[0] and m[1]==solid[1])
        d.key('m')
        d.wait('material colors restored',lambda f:model(f)==solid)
    d.key('s')
    d.wait('smoothed vertex normals',lambda f:(m:=model(f)) and m[0]!=solid[0])
    d.key('s')
    d.wait('flat shading restored',lambda f:model(f)==solid)
    d.key('spc')
    wire=d.wait('edge rendering',lambda f:(m:=model(f)) and m[1]<solid[1] and m)
    d.key('spc')
    d.key('spc')
    d.wait('solid rendering restored',lambda f:model(f)==solid)
    if not user:
        d.click(140,194)
        d.wait('vertex list selected',lambda f:pixel(f,300,128)==(255,225,146))
        d.key('e')
        def editor(f):
            return pixel(f,270+300,160+60)==(255,225,146)
        d.wait('independent coordinate window',editor)
        d.key('x')
        d.wait('X input active',lambda f:pixel(f,270+13,160+418)==(255,225,146))
        for key in ['1','2','3','dot','5','ret']:
            d.key(key)
        d.wait('vertex edited',lambda f:region(f,270+17,160+62,6,9).count(bytes.fromhex('bc3000'))>2)
        d.key('spc')
        d.key('down')
        d.key('spc')
        d.wait('two marked vertices',lambda f:all(pixel(f,280,y+160)==(22,133,160) for y in (63,79)))
        d.click(480,240)
        d.move(905,710)
        d.wait('X averaged',lambda f:region(f,270+54,160+62,84,9).count(bytes.fromhex('183759'))>10 and
               region(f,270+17,160+78,6,9).count(bytes.fromhex('bc3000'))>2)
        d.key('esc')
        d.wait('edits reach main preview',lambda f:not editor(f) and (m:=model(f)) and m[0]!=solid[0])
        d.key('f2')
        d.wait('Save file',lambda f:any(h['runtime']['caption_at'](f,'Save file',x,y)
                                        for x,y in [(200,204),(328,324)]))
        d.key('f4')
        for key in 'edited.3ds':
            d.key('dot' if key=='.' else key)
        d.key('ret')
        d.wait('saved edits',lambda f:model(f) and
               bytes.fromhex('991c00') not in region(f,613,12,66,10))
        fat=runpy.run_path(str(h['ROOT']/'tests/stage2-fs/fat32_model.py'))['Fat32']
        disk=fat(disk_path.read_bytes(),long_names=True)
        original=(h['ROOT']/'user/view3ds/house.3ds').read_bytes()
        assert disk.read('/3D/HOUSE.3DS')==original
        expected=bytearray(original[:6]+original[16:])
        struct.pack_into('<I',expected,2,len(expected))
        vertex=expected.index(b'\x10\x41')+8
        avg=(123.5+struct.unpack_from('<f',expected,vertex+12)[0])/2
        for i in (vertex,vertex+12):
            struct.pack_into('<f',expected,i,avg)
        assert disk.read('/edited.3ds')==expected
        d.key('e')
        d.wait('coordinate window reopened',editor)
        d.click(120,53)
        d.key('esc')
        d.wait('parent and editor closed',lambda f:not editor(f) and pixel(f,300,128)!=(255,225,146))
    else:
        d.key('esc')
    print('PASS Info3DS','info3ds-user' if user else 'info3ds',solid,wire)


if __name__ == '__main__':
    check(Path(sys.argv[1]), sys.argv[2] == 'info3ds-user', Path(sys.argv[3]) if len(sys.argv) > 3 else None)
