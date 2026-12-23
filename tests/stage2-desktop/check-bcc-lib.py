#!/usr/bin/env python3
"""Exercise the native BCC32 C library examples and both BinClock ports."""
import argparse
from pathlib import Path
import runpy
import subprocess
import tempfile
from types import SimpleNamespace

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE / 'check-setup.py'))
root = setup['ROOT']
font = (root / 'kernel/desktop/assets/classic-font.raw').read_bytes()
pixels = setup['DESKTOP']['pixels']
run = setup['AC97SND']['run_command']
match = setup['MATCH']


def lib_example(ui):
    left, top = (1024-1024//3)//2, (768-768//3)//2+24
    def painted(frame):
        return pixels(frame,[(left+2,top+2)])==((192,221,238),) and match(
            frame,left+8,top+25,'Press Enter to quit',bytes(3),bytes([255])*3)
    run(ui,'kolibrios_lib')
    ui.wait('KolibriOS.lib background and text', painted)
    ui.key('x')
    ui.wait('non-Enter key ignored', painted)
    ui.key('ret')
    ui.wait('Enter closes window',lambda f:not painted(f))
    print('PASS KolibriOS.lib centered one-third-size window and Enter')


def hello(ui):
    run(ui,'bcc_hello')
    def line(s):
        ui.wait('console '+s,lambda f:any(match(f,x,y+i*16,s,bytes.fromhex('e9edf2'),bytes.fromhex('10171f'))
                                         for x,y in ((204,234),(332,354),(332,350)) for i in range(17)))
    line('hello')
    line('[Program exited] Status 0')
    ui.key('esc')
    print('PASS newlib printf and console return status')


def clock(ui, name):
    on,off = (255,0,0),(16,48,0)
    def at(f,x,y):
        i=3*((124+y)*1024+100+x)
        return tuple(f[i:i+3])

    def glyph(f,x,y,c,back):
        for row in range(9):
            bits=font[9*ord(c)+row]
            # The source baseline sits three pixels into a 10px bar.
            if y+row>=86: back=(0,0,128)
            for col in range(6):
                if at(f,x+col,y+row)!=((255,255,255) if bits&(1<<col) else back):
                    return False
        return True

    def stamp(f):
        digits=[]
        for x in (22,34,48,60,74,86):
            value=0
            for y in (28,40,52,64):
                led=at(f,x+4,y+4)
                if led not in (on,off): return None
                value=2*value+(led==on)
            if value>9 or not glyph(f,x+2,79,str(value),(128,0,0)):
                return None
            digits.append(value)
        if digits[:4]!=[2,1,4,2] or digits[4]>=6: return None
        heading=all(glyph(f,3+6*i,3,c,(0,0,128)) for i,c in enumerate('BinClock'))
        if heading!=(name=='menuet_clock'): return None
        return 1+10*digits[4]+digits[5]

    run(ui,name)
    first=ui.wait(name+' packed BCD and digit labels', stamp)
    ui.key('a')
    ui.wait(name+' seconds advance',lambda f:stamp(f) not in (None,first))
    ui.click(214,112)
    ui.wait(name+' closes', lambda f:at(f,26,32) not in (on,off))
    print('PASS',name,'RTC bits, decimal digits, heading and clock ticks')


def check(work,bin_dir):
    builder=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files=fixture_manifest(builder,root/'user/desktop-manifest.json')
    apps=('RUN','TERM','KOLIBRIOS_LIB','BCC_HELLO','BINCLOCK','MENUET_CLOCK')
    names=[f'/PROGRAMS/{app}.BIN' for app in apps]
    disk=work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={p:files[p] for p in names},include_roms=False)[0])
    runner=setup['RUNNER']
    esp=runner['make_esp'](str(work),str(bin_dir))
    opts=SimpleNamespace(qemu='qemu-system-x86_64',mem=128,cpu='qemu64,+popcnt',
                         disk=str(disk),desktop=True,display='none',rtc_base='2026-02-11T21:42:00')
    argv=runner['qemu_argv'](opts,str(work),esp)
    with subprocess.Popen(argv,cwd=work) as proc:
        try:
            ui=setup['DESKTOP']['Desktop'](work)
            ui.wait('boot',lambda _:'K64-FOUNDATION-OK' in (work/'serial.log').read_text())
            clock(ui,'binclock')
            clock(ui,'menuet_clock')
            lib_example(ui)
            hello(ui)
        finally:
            proc.terminate()
            proc.wait(timeout=10)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-bcclib.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
