#!/usr/bin/env python3
"""Exercise Calendar and the classic ColorDialog communication area at the stock paths."""

import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
runner = runpy.run_path(str(HERE / 'check-runod.py'))
ROOT, HW = runner['ROOT'], runner['HW']
fat = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))
text = runner['text']
pixels = runner['DESKTOP']['pixels']
launch = runner['AC97SND']['run_command']
CALENDAR, COLOR = '/SYS/CALENDAR', '/SYS/COLRDIAL'


def caller(work):
    # Original proc_lib/colrdial.mac initializes a 4 KiB named region, passes
    # its name as the parameter and leaves it mapped across invocations.
    # 0xA..0xF use '0'+nibble in the original PID formatter.
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    source, binary = work / 'caller.asm', work / 'caller.bin'
    source.write_text(f"""
use64
include '{ROOT}/user/common/console.inc'
include '{ROOT}/user/common/process.inc'
include '{ROOT}/user/common/shared-memory.inc'
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
start:
        mov     eax,SYS_PROCESS
        mov     edi,PROCESS_NAMED_REGION_OPEN
        lea     rsi,[area]
        mov     edx,PROCESS_NAMED_REGION_CREATE or PROCESS_NAMED_REGION_WRITE
        mov     r10d,4096
        syscall
        test    rax,rax
        jle     .fail
        mov     r12,rax
        mov     dword [r12+4],(120 shl 16) or 420
        mov     dword [r12+8],(110 shl 16) or 320
        mov     r13,0x100600000
        mov     r14d,3
.next:
        mov     word [r12],2
        mov     dword [r12+12],0
        mov     eax,SYS_PROCESS
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[program]
        lea     rdx,[area]
        syscall
        test    rax,rax
        jle     .fail
        mov     rsi,rax
        mov     edi,PROC_WAIT_BLOCK
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     .fail
        mov     rdi,r13
        mov     rsi,r12
        mov     ecx,68
        cld
        rep     movsb
        mov     [rdi],edx
        add     r13,72
        dec     r14d
        jnz     .next
        mov     eax,11
        xor     edi,edi
        lea     rsi,[report]
        mov     rdx,0x100600000
        mov     r10d,3*72
        syscall
        xor     edi,edi
        jmp     .exit
.fail:
        mov     edi,1
.exit:
        xor     eax,eax
        syscall
        ud2
area    db '0000000:_color_dialog',0
program db '{COLOR}',0
report  db '/RESULT.BIN',0
""")
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", source, binary], check=True,
                   env=dict(os.environ, INCLUDE=str(fork / 'include')))
    return binary


def calendar(ui):
    launch(ui, CALENDAR.lower())
    x, y = ui.wait('Sunday-first calendar', lambda f: next(
        ((a, b) for a, b in ((192, 224), (320, 344))
         if text('Sun', a+36, b+49, 'ff9393')(f)), None))
    month = text('February', x+24, y+18, 'ade8f4')
    ui.key('tab')
    ui.key('down')
    ui.key('ctrl-f2')
    ui.wait('month shortcut closes list', lambda f:
            month(f) and text('Sun', x+36, y+49, 'ff9393')(f))
    ui.key('down')
    ui.wait('February selected in list', text('February', x+32, y+59, 'e9edf2', '365672'))
    ui.key('tab')
    for key in '2024':
        ui.key(key)
    ui.key('ret')
    ui.wait('Tab from list edits year', text('2024', x+112, y+18, 'ade8f4'))
    ui.click(x+380, y+202)  # Thursday, February 29
    ui.wait('Thursday selected', lambda f:
            pixels(f, [(x+370, y+191)]) == ((239,181,45),))
    ui.click(x+545, y+270)
    ui.key('ret')
    ui.wait('set the guest RTC', text('System clock updated.', x+24, y+300, 'acbccd'))
    ui.wait('Sunday column in February 2024', text('4', x+36, y+105, 'ff9393', '263b4c'))
    ui.key('left')
    marks = [(x+286, y+191), (x+370, y+191)]
    ui.wait('February 28 active, today independently marked', lambda f:
            pixels(f, marks) == ((239,181,45), (255,96,96)))
    ui.key('tab')
    ui.wait('selection remains visible with month focus', lambda f:
            pixels(f, marks) == ((117,185,213), (255,96,96)))
    ui.key('home')
    ui.wait('Home returns to leap day', text('29', x+372, y+195, 'ade8f4', '365672'))
    ui.key('esc')
    ui.wait('closed calendar', lambda f: not month(f))
    print('PASS /SYS/CALENDAR month list, focus, weekday, guest RTC and leap-day selection')


def colors(ui, disk):
    def swatch(x, y, rgb):
        return lambda f: pixels(f, [(x+15, y+10), (x+310, y+15)]) == ((255,0,0), rgb)

    launch(ui, COLOR.lower() + ' 1234ab')
    preview = swatch(200, 194, (18,52,171))
    ui.wait('standalone RGB argument', preview)
    ui.key('esc')
    ui.wait('closed standalone dialog', lambda f: not preview(f))

    launch(ui, 'caller')
    first = swatch(120, 134, (6,190,238))
    ui.wait('classic caller position and default color', first)
    ui.drag((210, 122), (250, 142))
    ui.wait('moved ColorDialog', swatch(160, 154, (6,190,238)))
    ui.key('tab')
    for key in 'ab907f':
        ui.key(key)
    picked = swatch(160, 154, (171,144,127))
    ui.wait('hex editor preview', picked)
    ui.click(480, 444)
    ui.wait('reopened at saved position with last accepted color', lambda f:
            picked(f) and pixels(f, [(568,184)]) == ((171,144,127),))
    ui.click(570, 208)
    ui.wait('recalled previous color', swatch(160, 154, (6,190,238)))
    ui.key('kp_enter')
    ui.wait('accepted history moved to front', lambda f:
            pixels(f, [(568,184),(568,208)]) == ((6,190,238), (171,144,127)))
    ui.click(175, 164)
    ui.move(900, 620)
    ui.wait('palette changed before cancellation', swatch(160, 154, (255,0,0)))
    ui.click(658, 142)  # system close must deliver cancel to the polling caller
    deadline = time.monotonic()+10
    while True:
        try:
            report = fat['Fat32'](disk.read_bytes()).read('/RESULT.BIN')
            if len(report) == 216:
                break
        except fat['Fat32Error']:
            pass
        if time.monotonic() > deadline:
            raise ValueError('caller did not receive the shared results')
        time.sleep(.1)
    expected = ((1, 0xab907f, 0x06beee), (1, 0x06beee, 0xab907f), (3, 0x06beee, 0xab907f))
    for i, (status, rgb, recent) in enumerate(expected):
        record = struct.unpack_from('<6H15I', report, 72*i)
        assert record[:6] == (status, 0, 510, 160, 328, 130), record
        assert record[6] > 0 and record[7:10] == (0, rgb, 1), record
        assert record[10:20] == (rgb, recent) + (0x06beee,)*8, record
        assert record[20] == (0x1000000 | rgb if status == 1 else 0), record
    print('PASS /SYS/COLRDIAL RGB, named region, slot, geometry, history, keypad Enter and title close')


def check(work, bin_dir, tools):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {k: files[k] for k in ('/PROGRAMS/RUN.BIN', CALENDAR, COLOR)}
    if tools:
        for name in (CALENDAR, COLOR):
            manifest[name] = tools / (Path(name).name.lower() + '.bin')
    manifest['/PROGRAMS/CALLER.BIN'] = caller(work)
    disk, serial = work / 'desktop.img', work / 'serial.log'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', drives=(drive,),
                       devices=('virtio-blk-pci,drive=desktop',)):
        ui = runner['DESKTOP']['Desktop'](work)
        ui.wait('desktop', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        calendar(ui)
        colors(ui, disk)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--tools', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cal-color.', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve(), args.tools)
