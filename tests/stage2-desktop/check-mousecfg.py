#!/usr/bin/env python3
"""Operate the stock Mouse panel and verify the live input path and saved settings."""
import argparse
import configparser
from pathlib import Path
import re
import runpy
import time

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
rt=h['runtime']
fat=runpy.run_path(str(h['ROOT']/'tests/stage2-fs/fat32_model.py'))['Fat32']
X,Y=430,174


def check(art,disk,serial):
    d=h['Desktop'](art)
    def cmd(command):
        return rt['monitor'](art,command)
    def select_mouse(name):
        table=cmd('info mice')
        row=next((line for line in table.splitlines() if name.lower() in line.lower()),'')
        found=re.search(r'Mouse #(\d+)',row)
        if not found:
            raise ValueError(f'missing {name} in QEMU devices {table!r}')
        cmd('mouse_set '+found[1])
    if serial:
        select_mouse('PS/2')
    def open_panel():
        d.click(990,161)
        d.click(990,161)
        d.click(798,303)
        d.wait('configuration artwork',lambda f:h['pixels'](f,[(X+48+26,Y+34),(X+48+24,Y+34)]) ==
               ((45,53,61),(171,176,178)))
    def cfg():
        conf=configparser.ConfigParser()
        conf.read_string(fat(disk.read_bytes()).read('/SETTINGS/SYSTEM.INI').decode())
        return conf
    def mouse_field(idx):
        return (X+48+(21,30,27)[idx],Y+34+(2,2,8)[idx])
    def wait_value(key,n):
        until=time.monotonic()+3
        while time.monotonic()<until:
            if cfg().getint('mouse',key,fallback=-1)==n:
                return
            time.sleep(.05)
        raise ValueError(f'{key} did not become {n}')
    open_panel()
    d.move(620,255)
    for i in range(3):
        cmd(f'mouse_button {1<<i}')
        d.wait('mouse button '+str(i),lambda f:h['pixels'](f,[mouse_field(i)])==((255,0,0),),timeout=4)
        cmd('mouse_button 0')
        d.wait('mouse release',lambda f:h['pixels'](f,[mouse_field(i)])[0]!=(255,0,0),timeout=2)
    if serial:
        d.key('f2')
        deadline=time.monotonic()+5
        while cfg().getint('loaded drivers','com_mouse',fallback=0)!=1:
            if time.monotonic()>deadline:
                raise ValueError('serial mouse never identified')
            time.sleep(.08)
        select_mouse('Microsoft')
        # Moving out of the test area here used to expose the serial PnP
        # identification bytes being misread as pointer movement.
        for i in (1, 2, 0):
            cmd(f'mouse_button {1<<i}')
            d.wait('serial press '+str(i),lambda f:h['pixels'](f,[mouse_field(i)])==((255,0,0),))
            cmd('mouse_button 0')
            d.wait('serial release '+str(i),lambda f:h['pixels'](f,[mouse_field(i)])[0]!=(255,0,0))
        d.click(X+60,Y+231)
        wait_value('double_click_delay',72)
        print('PASS: UART identification, signed movement and all three serial mouse buttons')
        return
    # Standalone helpers claim the live pointer services without writing
    # SYSTEM.INI. Test both launcher names while MouseCfg stays open.
    run = runpy.run_path(str(Path(__file__).with_name('check-ac97snd.py')))['run_command']
    before_helpers = dict(cfg()['mouse'])
    def helpers(pad, edge):
        points = [(X+24,Y+263),(X+24,Y+317)]
        colors = tuple((88,103,134) if active else (255,255,255) for active in (pad,edge))
        d.wait(f'MouseMul {pad}, Mad Mouse {edge}',lambda f:h['pixels'](f,points)==colors)
    run(d,'mousemul')
    helpers(True,False)
    run(d,'/sys/madmouse')
    helpers(True,True)
    d.move(620,255)
    d.key('f1')
    helpers(False,True)
    d.click(X+80,Y+317)
    d.move(620,255)
    helpers(False,False)
    # Another refresh would re-check either box if its process survived.
    time.sleep(.65)
    helpers(False,False)
    assert dict(cfg()['mouse'])==before_helpers
    cmd('mouse_move 0 0 1')
    d.wait('wheel feedback',lambda f:h['pixels'](f,[mouse_field(2)])==((255,255,0),),interval=.015)
    d.wait('wheel feedback expires',lambda f:h['pixels'](f,[mouse_field(2)])==((45,53,61),))
    d.click(X+60,Y+171)                # divider 4 -> 5
    wait_value('speed',5)
    cmd('mouse_move 36 0')              # calibrated response 36 / 2 = 18
    d.cursor[0]+=18
    cmd('mouse_button 1')
    time.sleep(.12)
    cmd('mouse_button 0')
    wait_value('speed',4)
    d.click(X+60,Y+231)                # double-click delay +8
    wait_value('double_click_delay',72)
    d.key('f1')
    wait_value('emulation',1)
    d.move(620,255)
    d.key('num_lock')
    cmd('sendkey kp_5 450')
    d.wait('NumLock keypad click',lambda f:h['pixels'](f,[mouse_field(0)])==((255,0,0),),timeout=2)
    d.wait('keypad release',lambda f:h['pixels'](f,[mouse_field(0)])==((255,255,255),))
    d.click(X+23,Y+318)
    wait_value('wrap_edges',1)
    d.key('f3')
    wait_value('ps2_legacy_wheels',1)
    assert cfg()['screensaver']['program']=='/sys/demos/spiral'
    # Start over with the same disk; the program reloads settings via the kernel.
    before=(art/'serial.log').read_bytes().count(b'K64-FOUNDATION-OK')
    cmd('system_reset')
    deadline=time.monotonic()+45
    while (art/'serial.log').read_bytes().count(b'K64-FOUNDATION-OK')<=before:
        if time.monotonic()>deadline:
            raise ValueError('second desktop timed out')
        time.sleep(.1)
    d=h['Desktop'](art)
    open_panel()
    d.wait('persisted NumPad, wrap and legacy-wheel checkboxes',
           lambda f:h['pixels'](f,[(X+24,Y+263),(X+24,Y+317),(X+24,Y+344)])
           ==((88,103,134),)*3)
    print('PASS MouseMul and Mad Mouse state, temporary stop, three button colours, live motion divider, double-click delay, keypad click, INI preservation and reboot')


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art',type=Path)
    ap.add_argument('disk',type=Path)
    ap.add_argument('--serial',action='store_true')
    args=ap.parse_args()
    check(args.art,args.disk,args.serial)
