#!/usr/bin/env python3
"""Exercise the real AP sampling path with per-vCPU sensor readings."""
import argparse
from pathlib import Path
import runpy
import tempfile
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
hw = runpy.run_path(str(here/'check-hardware-boot.py'))
desktop = runpy.run_path(str(here/'demo-session.py'))['Desktop']
root = hw['REPO']

# The low byte of the initial APIC ID is unique for this 10-vCPU guest.
# Sample on the executing CPU, independent of the requested topology index.
sample = '''coretemp_read:
        push    rbx
        mov     eax,1
        cpuid
        shr     ebx,24
        lea     eax,[rbx+40]
        cmp     ebx,2
        jne     .scale
        ; Repeat both values so a slow screendump cannot permanently
        ; miss the first reading. The test still requires a transition.
        xor     byte [cpu_two_sampled],1
        jnz     .scale
        add     eax,10
.scale:
        imul    eax,1000
        cmp     ebx,3
        jne     .valid
        mov     rax,APP_ENOENT
.valid:
        pop     rbx
        ret
cpu_two_sampled db 0
'''


def check(work, binary):
    work.mkdir(exist_ok=True, parents=True)
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root/'user/desktop-manifest.json')
    disk = work/'cpu.img'
    disk.write_bytes(builder['build_image'](manifest={p: files[p] for p in
                     ('/PROGRAMS/CPUID.BIN','/PROGRAMS/RUN.BIN')})[0])
    fixture = hw['fixture_kernel'](work,binary,[
        ('drivers/sensors/coretemp.inc','coretemp_read:',sample+'unused_read:')])
    case = work/'guest'
    serial = case/'serial.log'
    with hw['machine'](case,fixture,disk,machine='q35',memory=256,cpus=10,
                       serial=f'file:{serial}'):
        hw['wait_frame'](case,'boot',lambda _: serial.exists() and
                         b'K64-FOUNDATION-OK' in serial.read_bytes())
        ui = desktop(case)
        ui.key('meta_l-r')
        hw['text'](case,'run',214,252,'Open a program','ade8f4','182532')
        for key in (*'cpuid','ret'):
            ui.key(key)
        ui.move(850,400)
        origin = []
        def match(frame,x,y,label,ink='161616'):
            pixels = hw['glyph_line'](label, bytes.fromhex(ink), bytes.fromhex('f0f0f0'))
            return hw['crop'](frame,x,y,len(label)*8,16)==pixels

        def locate(frame):
            for x,y in ((192,224),(320,344)):
                if match(frame,x+22,y+268,'Online OS processors','585858') and match(frame,x+204,y+268,'10'):
                    origin[:] = x,y
                    return True
            return False
        hw['wait_frame'](case,'cpuid',locate)
        x,y = origin
        def page(frame,start,refreshed=False):
            for index in range(start,min(start+9,10)):
                row = y+94+(index-start)*21
                if not match(frame,x+22,row,str(index)) or not match(frame,x+204,row,str(index)):
                    return False
                value = 'Unavailable' if index==3 else str(index+40)
                if index==2 and refreshed:
                    value = '52'
                if not match(frame,x+336,row,value):
                    return False
            return True
        ui.key('4')
        hw['wait_frame'](case,'sensors',lambda frame: page(frame,0))
        hw['wait_frame'](case,'refreshed',lambda frame: page(frame,0,True))
        ui.key('pgdn')
        hw['wait_frame'](case,'last-ap',lambda frame: page(frame,9))
        ui.click(x+40,y+300)
        hw['wait_frame'](case,'previous',lambda frame: page(frame,0,True))
        ui.key('esc')
    print('PASS per-CPU thermal samples, missing sensor and paging across 10 CPUs')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    parser.add_argument('--art-dir',type=Path)
    args=parser.parse_args()
    if args.art_dir:
        check(args.art_dir.resolve(),args.bin_dir.resolve())
    else:
        with tempfile.TemporaryDirectory(prefix='k64-dts-',dir='/tmp') as temp:
            check(Path(temp),args.bin_dir.resolve())
