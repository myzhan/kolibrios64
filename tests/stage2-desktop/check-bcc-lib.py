#!/usr/bin/env python3
"""Exercise the native BCC32 C library examples and both BinClock ports."""
import argparse
import faulthandler
import json
from pathlib import Path
import runpy
import subprocess
import tempfile
import time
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
        hour,minute,second=(10*digits[i]+digits[i+1] for i in (0,2,4))
        if hour>=24 or minute>=60 or second>=60: return None
        heading=all(glyph(f,3+6*i,3,c,(0,0,128)) for i,c in enumerate('BinClock'))
        if heading!=(name=='menuet_clock'): return None
        # Compiling, running the GUI and host sleep can all advance the
        # RTC past the boot minute. Compare all six digits with QEMU's
        # clock, allowing for a display tick and the screenshot round trip.
        reply=setup['DESKTOP']['runtime']['monitor'](ui.art,'qom-get rtc date')
        rtc=json.loads(reply[reply.index('{'):reply.rindex('}')+1])
        expected=rtc['tm_hour']*3600+rtc['tm_min']*60+rtc['tm_sec']
        shown=hour*3600+minute*60+second
        if (expected-shown)%86400>2: return None
        return 1+shown

    run(ui,name)
    first=ui.wait(name+' packed BCD and digit labels', stamp)
    ui.key('a')
    ui.wait(name+' seconds advance',lambda f:stamp(f) not in (None,first))
    ui.click(214,112)
    ui.wait(name+' closes', lambda f:at(f,26,32) not in (on,off))
    print('PASS',name,'RTC bits, decimal digits, heading and clock ticks')


def basic_gui(ui, compile_command, line):
    compile_command('tcc -o /gui.bin /demo.c')
    line('TCC: /gui.bin')
    line('[Program exited] Status 0')
    ui.key('esc')
    run(ui,'/gui.bin')

    def status(frame, text):
        # Sample the gradient separately on each row of the status bar.
        for row in range(9):
            start=3*((40+24+385+row)*1024+20)
            bg=frame[start-6:start-3]
            for i,c in enumerate(text):
                bits=font[9*ord(c)+row]
                for col in range(6):
                    p=start+3*(6*i+col)
                    if (frame[p:p+3]!=bg)!=bool(bits&(1<<col)):
                        return False
        return True

    ui.wait('initial status',lambda f:status(f,'Program running'))
    ui.key('a')
    ui.click(45,104)
    ui.wait('button 10',lambda f:status(f,'POP pressed'))
    ui.click(145,104)
    ui.wait('button 11',lambda f:status(f,'UNLOCK pressed'))
    ui.move(62,143)
    for state in (1,0,1,0):
        setup['DESKTOP']['runtime']['monitor'](ui.art,f'mouse_button {state}')
        time.sleep(.08)
    text='click on str(1), clip slot(8)'
    ui.wait('double click on second line',lambda f:status(f,text))
    ui.click(596,52)
    ui.wait('close GUI',lambda f:not status(f,text))
    print('PASS KTCC basic_gui thread geometry, keyboard, buttons and double click')


def check(work,bin_dir):
    builder=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files=fixture_manifest(builder,root/'user/desktop-manifest.json')
    apps=('RUN','TERM','KOLIBRIOS_LIB','BCC_HELLO','BINCLOCK','MENUET_CLOCK')
    names=[f'/PROGRAMS/{app}.BIN' for app in apps]
    names.append('/PROGRAMS/TCC.BIN')
    names.extend(p for p in files if '/TCC/INCLUDE/' in p)
    names.append('/KOLIBRIOS/DEVELOP/TCC/BINCLOCK.C')
    disk=work/'desktop.img'
    manifest={p:files[p] for p in names}
    manifest['/DEMO.C']=files['/KOLIBRIOS/DEVELOP/TCC/BASIC_GUI.C']
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    runner=setup['RUNNER']
    esp=runner['make_esp'](str(work),str(bin_dir))
    opts=SimpleNamespace(qemu='qemu-system-x86_64',mem=128,cpu='qemu64,+popcnt',
                         disk=str(disk),desktop=True,display='none',rtc_base='2026-02-11T21:42:00')
    argv=runner['qemu_argv'](opts,str(work),esp)
    with subprocess.Popen(argv,cwd=work) as proc:
        try:
            compiler=runpy.run_path(str(HERE/'check-ktcc.py'))
            ui,compile_command,line,binary=compiler['compiler_session'](work,disk)
            ui.wait('boot',lambda _:'K64-FOUNDATION-OK' in (work/'serial.log').read_text())
            basic_gui(ui,compile_command,line)
            clock(ui,'binclock')
            clock(ui,'menuet_clock')
            compile_command('tcc -o /test.bin /kolibrios/develop/tcc/binclock.c')
            line('TCC: /test.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            # Host and guest link the same units at the same virtual addresses.
            assert binary()==(root/files['/PROGRAMS/BINCLOCK.BIN']).read_bytes()
            clock(ui,'/test.bin')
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
        # Leave a Python stack trace in the per-case log before the CI
        # process-group watchdog fires, even for a blocked monitor read.
        faulthandler.dump_traceback_later(240)
        try:
            check(Path(tmp),args.bin_dir.resolve())
        finally:
            faulthandler.cancel_dump_traceback_later()
