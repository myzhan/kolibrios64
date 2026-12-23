#!/usr/bin/env python3
"""Exercise the active-low ZX Spectrum matrix with individual QMP make/break events."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest


HERE = Path(__file__).resolve().parent
hotkeys = runpy.run_path(str(HERE/'check-classic-hotkeys.py'))
HW, ROOT = hotkeys['HW'], hotkeys['ROOT']
tools = runpy.run_path(str(HERE/'check-cmm-tools.py'))
PORTS = (0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f,0)


def check(work, bin_dir, usb):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest.setdefault('/PROGRAMS/KEYZXTST.BIN',str(ROOT/'build/user-keyzxtst/keyzxtst.bin'))
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = work/'guest'
    serial = guest/'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    devices = ('virtio-blk-pci,drive=desktop',)
    if usb:
        devices += ('qemu-xhci,id=xhci,p2=4,p3=4','usb-kbd,bus=xhci.0,port=1,usb_version=1',
                    'usb-mouse,bus=xhci.0,port=2')
    with HW['machine'](guest,bin_dir,serial=f'file:{serial}',qmp=True,drives=(drive,),
                       devices=devices,machine='pc,i8042=off' if usb else 'pc'):
        ui = hotkeys['Desktop'](guest)
        ui.wait('boot',lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        tools['launch'](ui,'keyzxtst')

        def matrix(name, down=()):
            # Check all bits, including #00 (wired AND of all eight rows).
            values=[255]*9
            for port, mask in down:
                values[PORTS.index(port)] &= ~mask
                values[8] &= ~mask

            def match(rgb):
                # Like the original program the tester follows system colors.
                origin=3*(104*1024+50)
                paper=rgb[origin:origin+3]
                sample=rgb[origin+6*3072:origin+6*3072+24]
                ink=next((sample[j:j+3] for j in range(0,24,3) if sample[j:j+3]!=paper),None)
                if ink is None:
                    return False
                for i,port in enumerate(PORTS):
                    text=f'#{port:02X}: {values[i]:08b}'
                    glyphs=HW['glyph_line'](text,ink,paper)
                    offset=origin+3*(i%4*128+i//4*20*1024)
                    width=len(text)*24
                    if any(rgb[offset+n*3072:offset+n*3072+width]!=glyphs[n*width:(n+1)*width]
                           for n in range(16)):
                        return False
                return True
            ui.wait(name,match)

        matrix('all switches open')
        with hotkeys['keyboard'](guest) as key:
            key('a',True)
            key('f',True)
            key('p',True)
            matrix('three keys, two rows',[(0xfd,9),(0xdf,1)])
            key('a',False)
            matrix('independent release',[(0xfd,8),(0xdf,1)])
            key('f',False)
            key('p',False)
            key('left',True)
            key('up',True)
            matrix('cursor chords',[(0xfe,1),(0xf7,16),(0xef,8)])
            key('left',False)
            matrix('cursor shares Caps Shift',[(0xfe,1),(0xef,8)])
            key('shift',True)
            key('up',False)
            matrix('physical Shift remains down',[(0xfe,1)])
            key('shift',False)
            key('ctrl',True)
            key('comma',True)
            matrix('comma is Symbol Shift + N',[(0x7f,10)])
            key('comma',False)
            matrix('control still holds Symbol Shift',[(0x7f,2)])
            key('ctrl',False)
            key('esc',True)
            matrix('Escape is Spectrum BREAK',[(0xfe,1),(0x7f,1)])
            key('esc',False)
            key('ret',True)
            key('kp_enter',True)
            key('ret',False)
            matrix('extended and ordinary Enter',[(0xbf,1)])
            key('kp_enter',False)
            key('kp_8',True)
            matrix('keypad navigation with Num Lock off',[(0xfe,1),(0xef,8)])
            key('num_lock',True)
            key('num_lock',False)
            matrix('Num Lock change keeps prior mapping',[(0xfe,1),(0xef,8)])
            key('kp_8',False)
            key('kp_8',True)
            matrix('keypad digit with Num Lock on',[(0xef,4)])
            key('kp_8',False)
            key('num_lock',True)
            key('num_lock',False)
            key('q',True)
            matrix('Q before focus change',[(0xfb,1)])
            ui.click(32,754)
            key('q',False)
            ui.key('esc')
            ui.move(900,640)
            matrix('focus loss clears held contacts')
        print('PASS keyZXtst matrix, simultaneous contacts, shared chords, E0 Enter, BREAK and focus loss')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,required=True)
    parser.add_argument('--usb',action='store_true')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-zx-',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve(),args.usb)
