#!/usr/bin/env python3
"""Exercise CPU and ThreadInfo at the original paths with actual worker threads."""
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
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
matches = runpy.run_path(str(HERE/'check-mp3info.py'))['matches']
fat = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))
runtime = setup['RUNTIME']

# Keep one CPU worker runnable and the rest in an event wait. X replaces
# the last worker at its old index, forcing a lifetime/slot distinction.
# Report the kernel's own numbers to FAT32 independently of either UI.
WORKERS = """
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 176
WINDOW_CLIENT_HEIGHT = 60
include 'window.inc'
include 'console.inc'
include 'events.inc'
include 'process.inc'
include 'screen.inc'
include 'system.inc'
include 'thread-info.inc'
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
record rb THREAD_INFO_SIZE
report:
pid rq 1
tid rq 1
slot rq 1
kib rq 1
base rq 1
report_end:
end virtual
start:
        cld
        cmp     byte [rdi],0
        je      .workers
        ; Named helper tasks launched by the real /SYS/LAUNCHER.
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,EVENT_THREAD_MESSAGE
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     .fail
.workers:
        ; Install this only after desktop startup so the boot loader
        ; cannot launch helpers on behalf of the CPU Run control.
        xor     edi,edi
        lea     rsi,[config]
        lea     rdx,[commands]
        mov     r10d,commands.end-commands
        mov     eax,11
        syscall
        test    rax,rax
        js      .fail
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,24 or (42 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        call    clear_canvas
        canvas_text 8,16,COLOR_TEXT,caption
        call    present_canvas
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     [pid],rax
        mov     ebx,1
.create:
        mov     edi,PROCESS_THREAD_CREATE_IDENTIFIED
        lea     rsi,[worker]
        mov     edx,ebx
        xor     r10d,r10d
        xor     r8d,r8d
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     .fail
        cmp     edx,ebx
        jne     .fail
        inc     ebx
        cmp     ebx,12
        jbe     .create
        mov     [tid],rax
        mov     rsi,rax
        mov     edx,7
        mov     edi,PROCESS_THREAD_SET_PRIORITY
        mov     eax,SYS_PROCESS
        syscall
        mov     rsi,[tid]
        mov     edi,PROCESS_THREAD_SLOT
        mov     eax,SYS_PROCESS
        syscall
        mov     [slot],rax
        mov     rsi,[tid]
        mov     rdx,-1
        lea     r10,[record]
        mov     edi,SYSTEM_THREAD_INFO
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .fail
        mov     rax,qword [record+THREAD_INFO_PRIVATE_KIB]
        mov     [kib],rax
        mov     rax,qword [record+THREAD_INFO_CODE]
        mov     [base],rax
        xor     edi,edi
        lea     rsi,[path]
        lea     rdx,[report]
        mov     r10d,report_end-report
        mov     eax,11
        syscall
.wait:
        mov     edi,EVENT_KEY
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,0x2d
        jne     .wait
        mov     edi,PROCESS_THREAD_SEND
        mov     rsi,[tid]
        lea     rdx,[path]
        mov     r10d,1
        mov     eax,SYS_PROCESS
        syscall
.retiring:
        mov     edi,PROC_SLEEP
        mov     esi,1
        mov     eax,SYS_PROCESS
        syscall
        mov     edi,PROCESS_THREAD_SLOT
        mov     rsi,[tid]
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     .retiring
        mov     ebx,12
        jmp     .create
.fail:
        mov     edi,1
        mov     eax,SYS_EXIT
        syscall
worker:
        cmp     edi,1
        je      .busy
        mov     edi,EVENT_THREAD_MESSAGE
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     edi,PROCESS_THREAD_EXIT
        mov     eax,SYS_PROCESS
        syscall
.busy:
        pause
        jmp     .busy
config db '/SYS/SETTINGS/AUTORUN.DAT',0
commands:
        db '/ICON "test" 0',10,'/IDLE "test" 0',10,'/OS "test" 0',10
        db '/@job "test" 0',10,'/ICONIC "test" 0',10
.end:
path db '/ids.bin',0
caption db 'X replaces worker',0
include 'canvas.inc'
"""


def check(work, bin_dir):
    fork = Path(os.getenv('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.getenv('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    asm = work/'workers.asm'
    asm.write_text(WORKERS)
    probe = work/'workers.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", asm, probe],
                   env=dict(os.environ, INCLUDE=f"{fork}/include;{ROOT}/user/common"), check=True)
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/SYS/CPU', '/SYS/TINFO', '/PROGRAMS/RUN.BIN',
                                      '/SYS/LAUNCHER', '/SYS/END', '/SYSTEM/END.RAW')}
    keep = work/'keep'
    keep.write_bytes(b'fixture')
    manifest['/SYS/SETTINGS/keep'] = keep
    for name in ('workers', 'ICON', 'IDLE', 'OS', '@job', 'ICONIC'):
        manifest['/'+name] = probe
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'

    def identity(old=0):
        try:
            data = fat['Fat32'](disk.read_bytes(), long_names=True).read('/IDS.BIN')
            pid, tid, slot, kib, base = struct.unpack('<5Q', data)
        except (fat['Fat32Error'], struct.error):
            return None
        if tid != old:
            return pid, tid, slot, kib, base

    with setup['machine'](art, bin_dir, disk, pcie=True, memory=256) as ui:
        def run(cmd):
            ui.open_run()
            for c in cmd:
                ui.key({' ': 'spc', '/': 'slash'}.get(c, c))
            ui.key('ret')
            ui.move(936, 710)

        run('/workers')
        pid, tid, slot, kib, base = ui.wait('worker report', lambda _: identity())
        assert (tid >> 62) == 1 and slot >= 13 and kib > 0 and base == 0x100400000
        run('/sys/cpu')
        title, ink, muted = (bytes.fromhex(c) for c in ('ade8f4', 'e9edf2', 'acbccd'))
        back, sel = bytes.fromhex('182532'), bytes.fromhex('365672')

        def locate(frame):
            return next(((x, y) for x, y in ((192, 224), (320, 344), (320, 340))
                         if matches(frame, x+12, y+12, 'Process manager', title, back)), None)

        left, top = ui.wait('process manager', locate)

        def cpu(value, x, y, fg=ink, bg=sel):
            ui.wait(str(value), lambda f: matches(f, left+x, top+y, str(value), fg, bg))

        def info(value, x, row):
            bg = bytes.fromhex('f4f4f4' if row%2 else 'eaeaea')
            ui.wait(str(value), lambda f: matches(f, 283+x, 188+13+22*row, str(value), bytes(3), bg))

        def read(f, x, y, width):
            for i in range(width):
                start = ((top+y)*1024+left+x+i*8)*3
                cell = b''.join(f[j:j+24] for j in range(start, start+16*3072, 3072))
                if cell not in digits:
                    return
                yield digits[cell]

        digits = {runtime['glyph_line'](d, ink, bg): d for d in '0123456789.' for bg in (sel, back)}
        cpu(2, 284, 12, ink, back)
        cpu(pid, 12, 59)
        cpu(kib, 388, 59)
        cpu(13, 484, 59)
        cpu(kib*1024, 428, 262, ink, back)
        samples = []

        def measured(frame):
            load = ''.join(read(frame, 328, 59, 5))
            ticks = ''.join(read(frame, 104, 262, 20))
            if load and ticks and 0 < float(load) <= 100:
                samples.append(int(ticks))
            return len(samples)>1 and samples[-1] > max(samples[0], 0xffffffff)

        ui.wait('busy worker CPU and increasing 64-bit cycle count', measured)
        print('PASS /SYS/CPU measured CPU load and SMP cycles', samples[0], samples[-1], 'private KiB', kib)

        ui.key('tab')
        cpu('Thread ID', 136, 36, muted, back)
        ui.key('pgdn')
        ui.key('down')
        cpu(slot, 12, 77)
        cpu(12, 72, 77)
        cpu(tid, 136, 77)
        cpu(7, 312, 77)
        cpu('Event', 568, 77)
        ui.key('pgup')
        ui.key('end')
        cpu(tid, 136, 77)
        ui.move(left+168, top+82)
        runtime['monitor'](art, 'mouse_button 2')
        time.sleep(.15)
        runtime['monitor'](art, 'mouse_button 0')
        ui.move(936, 710)
        info(f'Slot {slot}', 237, 0)
        info('wait event', 237, 1)
        info('msg', 237, 3)
        info(kib*1024, 129, 6)
        info(base, 129, 7)
        info(f'0x{base:016X}', 237, 7)
        info(tid, 237, 8)
        info(pid, 277, 9)
        info(7, 317, 10)
        info(12, 317, 11)
        print('PASS right-click /SYS/TINFO worker', tid, 'slot', slot, 'priority, mask and image address')

        ui.click(65, 94)
        ui.key('x')
        next_pid, new_tid, new_slot, _, _ = ui.wait('reused slot', lambda _: identity(tid))
        assert next_pid == pid and new_slot == slot and new_tid != tid
        ui.wait('old lifetime retired', lambda f: matches(f, 296, 201, 'Thread unavailable or exited.',
                                                           bytes(3), bytes.fromhex('ffffff')))
        ui.click(353, 224)
        ui.key('esc')
        run(f'/sys/tinfo p {pid} 12')
        info(new_tid, 237, 8)
        ui.key('up')
        info(f'Slot {slot-1}', 237, 0)
        info(11, 317, 11)
        ui.key('down')
        info(new_tid, 237, 8)
        ui.key('esc')
        run('/sys/tinfo 18446744073709551616')
        ui.wait('overflow rejected', lambda f: matches(f, 296, 201, 'Usage:', bytes(3), bytes.fromhex('ffffff')))
        ui.key('esc')
        print('PASS lifetime tracking, same slot replacement', new_tid, 'PID/index, slot navigation, overflow')

        ui.click(left+40, top+12)
        ui.key('tab')
        cpu(pid, 12, 59)
        ui.key('ret')
        info(pid, 277, 9)
        info(0, 317, 11)
        ui.key('esc')
        ui.key('delete')
        cpu('Terminate PID', 12, 262, title, back)
        ui.key('esc')
        cpu(kib*1024, 428, 262, ink, back)
        ui.key('delete')
        ui.key('ret')
        cpu('Termination requested.', 12, 262, title, back)
        # The old row can briefly say "13" or retain one last worker.
        # Wait until CPU itself has become the selected first process.
        cpu('cpu', 180, 59)
        cpu('1 ', 484, 59)
        ui.key('delete')
        cpu('Termination requested.', 12, 262, title, back)
        print('PASS main thread inspector, cancel, terminate and self protection')

        def click(x, y):
            ui.click(left+x, top+y)
            ui.move(936, 710)

        def listed(frame, name):
            return any(matches(frame, left+180, top+59+18*i, name+' ', ink, bg)
                       for i in range(11) for bg in (back, sel))

        panel = bytes.fromhex('263b4c')
        cpu('/sys/LAUNCHER', 16, 294, ink, panel)
        click(314, 300)
        ui.wait('LAUNCHER ran all five helpers', lambda f: listed(f, 'ICONIC'))
        hidden = ('ICON', 'IDLE', 'OS', '@job')

        def filtered(frame):
            return listed(frame, 'ICONIC') and not any(listed(frame, n) for n in hidden)

        ui.wait('default system filter', filtered)
        click(388, 19)
        ui.wait('show exact and prefixed system names', lambda f: all(listed(f, n) for n in hidden))
        cpu('X', 346, 12, title, panel)
        click(388, 19)
        ui.wait('filter restored', filtered)
        print('PASS CPU Run default /sys/LAUNCHER, system checkbox, ICONIC prefix retained')

        ui.key('f2')
        cpu('/sys/LAUNCHER', 16, 294)
        for c in 'missing':
            ui.key(c)
        cpu('missing', 16, 294, ink, panel)
        ui.key('ret')
        cpu('Could not start program.', 12, 262, title, back)
        ui.key('ctrl-a')
        for c in '/sys/tinfo':
            ui.key('slash' if c == '/' else c)
        cpu('/sys/tinfo', 16, 294, ink, panel)
        ui.key('ret')
        info('running', 237, 1)
        ui.key('esc')
        cpu('/sys/tinfo', 16, 294, ink, panel)
        click(36, 300)
        cpu('/sys/tinfo', 16, 294)
        ui.key('esc')
        cpu('/sys/tinfo', 16, 294, ink, panel)
        print('PASS CPU F2, rejected path, Ctrl+A, Enter to start TINFO, click and Escape')

        # Reboot means starting the unmodified /SYS/END confirmation UI.
        # Check all artwork pixels and require an explicit user decision.
        raw = (ROOT/'user/end/end.raw').read_bytes()
        rgb = bytearray(len(raw))
        for i in range(3):
            rgb[i::3] = raw[2-i::3]

        def power_dialog(frame):
            start = 3*(1024*307+354)
            return b''.join(frame[j:j+254*3] for j in range(start, start+155*3072, 3072)) == rgb

        click(560, 19)
        ui.wait('/SYS/END power confirmation', power_dialog)
        ui.key('esc')
        ui.wait('cancel returned to desktop and CPU exited', lambda f: not power_dialog(f) and not locate(f))
        run('/sys/cpu')
        left, top = ui.wait('reopened manager', locate)
        click(560, 19)
        ui.wait('reopened power confirmation', power_dialog)
        ui.key('ret')
        deadline = time.monotonic()+45
        while time.monotonic() < deadline:
            serial = (art/'serial.log').read_bytes()
            if serial.count(b'K64-FOUNDATION-OK') >= 2:
                assert b'K64-POWER-EFI-RESET' in serial and b'K64-POWER-EFI-RETURNED' not in serial
                print('PASS CPU reboot via /SYS/END, cancel, confirm and QEMU UEFI warm boot')
                break
            time.sleep(.2)
        else:
            raise ValueError('guest did not complete reboot from /SYS/END')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-task-tools-', dir='/tmp') as tmp:
        check(Path(tmp), parser.parse_args().bin_dir.resolve())
