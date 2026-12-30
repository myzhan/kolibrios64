#!/usr/bin/env python3
"""Launch the original C-- popup helper and Notes with no short aliases."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from cmm_pixels import check_menu
from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
matches = setup['MATCH']
Fat32 = setup['FAT']
MENU, NOTES = '/SYS/DEVELOP/MENU', '/KOLIBRIOS/UTILS/NOTES'
EXAMPLE = '/KOLIBRIOS/DEVELOP/C--/EXAMPLES/MENU'
BOOK = '/work list.txt'
REPORT = '/RESULT.BIN'


# Original programs/cmm/lib/gui/menu.h reuses a 16-byte LMENU section
# and reads its first DWORD only after the child exits. Record both this
# channel and native exit status. A native request must leave LMENU alone.
def caller(work):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    source, binary = work/'caller.asm', work/'caller'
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
        mov     r13,0x100600000
        mov     r10d,16
        call    create
        mov     dword [r12],2
        mov     dword [r12+4],160
        mov     dword [r12+8],180
        mov     dword [r12+12],0
        lea     rdx,[items]
        call    show
        mov     dword [r12],3
        mov     dword [r12+4],780
        mov     dword [r12+8],390
        mov     dword [r12+12],3
        lea     rdx,[items]
        call    show
        mov     dword [r12],1
        mov     dword [r12+4],700
        mov     dword [r12+8],510
        mov     dword [r12+12],1
        lea     rdx,[items]
        call    show
        mov     dword [r12],77
        lea     rdx,[private_args]
        call    show
        mov     edi,PROCESS_NAMED_REGION_CLOSE
        lea     rsi,[area]
        mov     eax,SYS_PROCESS
        syscall
        mov     r10d,4
        call    create
        mov     dword [r12],1
        lea     rdx,[items]
        call    show
        mov     eax,11
        xor     edi,edi
        lea     rsi,[report]
        mov     rdx,0x100600000
        mov     r10d,5*8
        syscall
        xor     edi,edi
        jmp     finish
create:
        mov     eax,SYS_PROCESS
        mov     edi,PROCESS_NAMED_REGION_OPEN
        lea     rsi,[area]
        mov     edx,PROCESS_NAMED_REGION_CREATE or PROCESS_NAMED_REGION_WRITE
        syscall
        test    rax,rax
        jle     fail
        mov     r12,rax
        ret
show:
        mov     eax,SYS_PROCESS
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[program]
        syscall
        test    rax,rax
        jle     fail
        mov     rsi,rax
        mov     edi,PROC_WAIT_BLOCK
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     fail
        mov     eax,[r12]
        mov     [r13],eax
        mov     [r13+4],edx
        add     r13,8
        ret
fail:
        mov     edi,1
finish:
        xor     eax,eax
        syscall
        ud2
area    db 'LMENU',0
program db '{MENU}',0
report  db '{REPORT}',0
private_args db '@01900140002'
items   db 'Build|F9',13,10,'-',13,10,'Run',13,10,'Exit',0
""")
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", source, binary], check=True,
                   env=dict(os.environ, INCLUDE=str(fork/'include')))
    return binary


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {path: files[path] for path in (MENU, NOTES, EXAMPLE, '/PROGRAMS/RUN.BIN',
                '/LIB/BOXLIB.K64', '/LIB/UNICODE.K64')}
    manifest['/caller'] = caller(work)
    # Stock CRLF, a CP866 label and the extra empty record written by
    # Notes v1.1's inclusive loop, including a trailing line ending.
    first = b'build \x80'
    book = work/'book.txt'
    book.write_bytes(b'notes\r\n+ '+first+b'\r\n- run'+b'\r\n- '*12+b'\r\n')
    manifest[BOOK] = book
    report = work/'result.bin'
    report.write_bytes(bytes(40))
    manifest[REPORT] = report
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=(BOOK, REPORT))[0])

    def read(name):
        return Fat32(disk.read_bytes(), long_names=True).read(name)

    art = (ROOT/'user/notes/checkbox.bgr').read_bytes()
    def checkbox(frame, row, checked):
        y = 109+22*row
        return all(frame[3*((y+j)*1024+167):3*((y+j)*1024+179)] ==
                   b''.join(art[a:a+3][::-1] for i in range(12)
                            for a in [3*(144*checked+12*j+i)]) for j in range(12))

    def active(frame, row):
        return setup['DESKTOP']['pixels'](frame, [(342, 113+22*row)]) == ((255,240,169),)

    def menu(frame, x, y, marked):
        return (matches(frame, x+13, y+6, 'Build', bytes(3), bytes.fromhex('ddd7cf')) and
                setup['DESKTOP']['pixels'](frame, [(x+6, y+(14,42,66)[marked-1])]) == ((238,0,0),))

    with setup['machine'](work/'vm', bin_dir, disk, pcie=True, memory=256) as ui:
        def launch(command):
            ui.open_run()
            for c in command:
                ui.key({' ': 'spc', '/': 'slash', '-': 'minus', '.': 'dot', '"': 'shift-apostrophe'}.get(c,c))
            ui.key('ret')
            ui.move(975, 692)

        launch('/caller')
        ui.wait('LMENU marked Run', lambda f: menu(f,160,180,2))
        ui.key('up')
        ui.key('ret')
        ui.wait('LMENU bottom right', lambda f: menu(f,678,310,3))
        ui.click(720,352)
        ui.move(975,692)
        ui.wait('LMENU cancel', lambda f: menu(f,598,510,1))
        ui.key('esc')
        ui.wait('native MENU with LMENU present', lambda f: menu(f,400,320,2))
        ui.key('ret')
        ui.wait('LMENU caller report', lambda f: read(REPORT) != bytes(40))
        results = struct.unpack('<10I', read(REPORT))
        assert results == (3,3, 2,2, 0,0, 77,2, 1,0), results
        print('PASS', MENU, 'LMENU keys, separators, anchors, click, Esc, native isolation, short region',results)

        def text(x,y,value,ink='000000',bg='ded7ce'):
            return lambda f: matches(f,x,y,value,bytes.fromhex(ink),bytes.fromhex(bg))

        launch(EXAMPLE.lower())
        check_menu(ui,text)
        print('PASS', EXAMPLE, 'C-- client remembers independent menu selections')

        command = f'{NOTES.lower()} "{BOOK}"'
        launch(command)
        ui.wait('stock CRLF row', lambda f: active(f,0) and checkbox(f,0,True))
        ui.key('ctrl-up')  # boundary
        ui.key('ctrl-down')
        ui.wait('moved checkbox', lambda f: active(f,1) and checkbox(f,1,True))
        ui.key('ret')
        ui.key('a')
        ui.wait('Enter advances', lambda f: active(f,2))
        suffix = b' run\r\n+ '+first+b'\r\n- a'+b'\r\n- '*10
        assert read(BOOK)==b'notes\r\n-'+suffix, read(BOOK)
        launch(command)
        ui.wait('second window', lambda f: active(f,0) and checkbox(f,0,False))
        ui.key('ctrl-spc')
        ui.wait('second window saved', lambda f: checkbox(f,0,True))
        ui.key('esc')
        ui.wait('first window', lambda f: active(f,2) and checkbox(f,0,False))
        ui.key('z')
        ui.key('ctrl-spc')
        assert read(BOOK)==b'notes\r\n+'+suffix, read(BOOK)
        ui.key('f5')
        ui.wait('conflict reloaded', lambda f: active(f,2) and checkbox(f,0,True))
        ui.key('end')
        ui.key('x')
        ui.key('esc')
        ui.wait('notes closed', lambda f: not checkbox(f,0,True))
        expected = b'notes\r\n+'+suffix.replace(b'- a', b'- ax')
        assert read(BOOK)==expected, read(BOOK)
        print('PASS', NOTES, 'quoted file, CRLF, CP866, move, Enter, stale edit, reload, FAT32 save')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-editing.', dir='/tmp') as d:
        check(Path(d), parser.parse_args().bin_dir.resolve())
