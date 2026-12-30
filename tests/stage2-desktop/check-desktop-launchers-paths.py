#!/usr/bin/env python3
"""Start @ICON and @DOCKY via stock AUTORUN, post shortcuts and launch real pinned programs."""

import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE / 'check-setup.py'))
assemble = runpy.run_path(str(HERE / 'check-startup-paths.py'))['assemble']
lettering = runpy.run_path(str(HERE / 'check-desktop-icons.py'))['lettering']
ROOT = setup['ROOT']
DOCK, ICONS = '/SETTINGS/DOCKY64.CFG', '/SETTINGS/ICONS64.CFG'
INI, GRID = '/SYS/SETTINGS/DOCKY.INI', '/SYS/SETTINGS/ICON.INI'
ARG = 'a' * 4094 + '!'
TARGET = 'Tools and Files/' + 'x'*150 + '/Launch'

# A pin or icon has to start the executable with its complete parameter.
LOG = """
use64
include 'user/common/file-write.inc'
include 'user/common/process.inc'
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq PROCESS_IMAGE_LONG_ARGUMENTS
start:
        mov     rdx,rdi
        xor     eax,eax
        mov     ecx,PROCESS_ARGUMENT_BYTES
        repne scasb
        sub     rdi,rdx
        mov     r10,rdi
        mov     edi,MUTATE_APPEND_FILE
        lea     rsi,[log]
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
log db '/LAUNCH.LOG',0
"""

# Discover the single hidden receiver via its native thread slot. The payload
# inside each IPC record is the unmodified 32-bit IPCCreateIcon wire format.
POST = """
use64
include 'user/common/process.inc'
include 'user/common/thread-info.inc'
include 'user/common/events.inc'
include 'user/common/console.inc'
include 'user/common/file-write.inc'
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
virtual at 0x100600000
info: rb THREAD_INFO_SIZE
end virtual
start:
        cmp     byte [rdi],'s'
        je      .stop
        mov     ebx,1
        xor     r15d,r15d
.find:
        mov     edi,PROCESS_SLOT_INFO
        mov     esi,ebx
        lea     r10,[info]
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .exit
        cmp     dword [info+THREAD_INFO_WINDOW],THREAD_WINDOW_NONE
        jne     .advance
        cmp     dword [info+THREAD_INFO_EVENTS],EVENT_IPC
        jne     .advance
        mov     ecx,[info+THREAD_INFO_NAME]
        or      ecx,20202000h
        cmp     ecx,'@ico'
        jne     .advance
        movzx   ecx,word [info+THREAD_INFO_NAME+4]
        or      ecx,20h
        cmp     ecx,'n'
        jne     .advance
        test    r15,r15
        jnz     .exit
        mov     r15,rdx
.advance:
        inc     ebx
        cmp     ebx,eax
        jbe     .find
        test    r15,r15
        jz      .exit
        lea     rbp,[packets]
.next:
        mov     r14d,40
.retry:
        mov     edi,PROCESS_IPC_SEND
        mov     rsi,r15
        lea     rdx,[rbp+4]
        mov     r10d,[rbp]
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,-12
        jne     .sent
        dec     r14d
        jz      .exit
        mov     edi,PROC_SLEEP
        mov     esi,1
        mov     eax,SYS_PROCESS
        syscall
        jmp     .retry
.sent:
        test    rax,rax
        jnz     .exit
        mov     eax,[rbp]
        lea     rbp,[rbp+rax+4]
        cmp     dword [rbp],0
        jne     .next
        jmp     .exit
.stop:
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[dock]
        lea     rdx,[off]
        mov     r10d,end_off-off
        mov     eax,11
        syscall
.exit:
        xor     edi,edi
        xor     eax,eax
        syscall
dock db '/SYS/SETTINGS/DOCKY.INI',0
off db '[@]',13,10,'location=0',13,10
end_off:
packets:
        dd truncated_end-$-4
        dd 68,68
        db '9',0,'BAD',0,'log',0,'unterminated'
truncated_end:
        dd range_end-$-4
        dd 136,136
        db '131',0,'BAD',0,'log',0,0
range_end:
        dd duplicate_end-$-4
        dd 0,0
        db '9',0,'BAD',0,'log',0,0
duplicate_end:
        dd big_label_end-$-4
        dd 340,340
        db '76',0,'TWELVE-CHARS',0,'log',0,0
big_label_end:
        dd bad_position_end-$-4
        dd -40000,340
        db '9',0,'BAD',0,'log',0,0
bad_position_end:
        dd one_end-$-4
        dd 283,205
        db '130',0,'ENTRY',0,'TARGET_PATH',0,'space = test',0
one_end:
        dd two_end-$-4
        dd -67,-135
        db '4',0,'OTHER',0,'/SYS/log',0
        db 4094 dup 'a','!',0
two_end:
        dd 0
"""


def launch(ui, program):
    ui.open_run()
    for ch in program:
        ui.key({'/': 'slash', '@': 'shift-2', ' ': 'spc'}.get(ch, ch))
    ui.key('ret')


def check(work, bin_dir, tools):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    required = ('/SYS/@DOCKY', '/SYS/@ICON', '/SYS/LAUNCHER', '/PROGRAMS/RUN.BIN')
    manifest = {key: files[key] for key in required}
    if tools:
        manifest['/SYS/@DOCKY'] = tools/'docky.bin'
        manifest['/SYS/@ICON'] = tools/'icon_new.bin'
    manifest['/SYS/LOG'] = manifest['/SYS/'+TARGET] = assemble(work, 'log', LOG)
    manifest['/POST'] = assemble(work, 'post', POST.replace('TARGET_PATH', TARGET))

    def put(path, data):
        source = work/Path(path).name
        source.write_bytes(data)
        manifest[path] = source

    put('/SYS/SETTINGS/AUTORUN.DAT', b'/SYS/@ICON "" 0\r\n/SYS/@DOCKY "" 0\r\n')
    put(GRID, b'[00]\r\nname=START\r\npath=/SYS/LOG\r\nparam=a\r\nico=9\r\nx=0\r\ny=0\r\n')
    dock = '[@]\r\nlocation=3\r\nfsize=1\r\nashow=1\r\n'
    for index in range(16):
        dock += (f'[Pin{index}]\r\npath={TARGET if not index else "log"}\r\n'
                 f'param={ARG}\r\nicon={index}\r\n$={int(index == 0)}\r\n')
    assert len(dock) > 65536
    put(INI, dock.encode())
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])

    def read(path):
        volume = setup['FAT'](disk.read_bytes(), long_names=True)
        parent, _, name = path.rpartition('/')
        if any(e.name == name for e in volume.readdir(parent or '/')):
            return volume.read(path)
        return b''

    def border(frame, x, y):
        start = (y*1024+x)*3
        return frame[start:start+3] == bytes.fromhex('8499ad')

    def caption(frame, x, y, name):
        return lettering(frame, x+19, y+53, name, b'\xff'*3)

    def shortcuts(frame):
        return (caption(frame, 0, 0, 'START') and caption(frame, 283, 205, 'ENTRY')
                and caption(frame, 956, 604, 'OTHER'))

    def opened(ui, contents):
        ui.wait('shortcut delivered exact argument', lambda _: read('/LAUNCH.LOG') == contents)

    with setup['machine'](work/'edit', bin_dir, disk) as ui:
        ui.wait('stock dock startup', lambda f: border(f, 40, 696) and border(f, 980, 696))
        record = read(DOCK)
        assert struct.unpack_from('<4sIII', record) == (b'KDK2', 3, 3, 16)
        assert len(record) == 131728 and struct.unpack_from('<I', record, 20)[0] == 1
        assert record[56:4152].split(b'\0')[0] == ('/SYS/'+TARGET).encode()
        assert record[-4096:] == ARG.encode()+b'\0'
        ui.click(182, 718)
        log = ARG.encode()+b'\0'
        opened(ui, log)
        launch(ui, '/sys/@icon')  # Must join, not create a second receiver.
        launch(ui, '/post')
        ui.wait('original IPC fields and both coordinate anchors', shortcuts)
        layout = read(ICONS)
        assert struct.unpack_from('<4sI', layout) == (b'KIC2', 3)
        assert struct.unpack_from('<iiIbb2s', layout, 8+8224) == (4, 3, 130, 11, 1, b'PX')
        assert struct.unpack_from('<iiI', layout, 8+2*8224) == (-1, -2, 4)
        ui.click(317, 232)
        ui.click(317, 232)
        log += b'space = test\0'
        opened(ui, log)
        launch(ui, '/post stop')
        ui.wait('settings-only INI', lambda _: read(INI) == b'[@]\r\nlocation=0\r\n')
        launch(ui, '/sys/@docky')
        ui.wait('stop retains pinned records', lambda f: not border(f, 40, 696)
                and read(DOCK) == struct.pack('<4sII', b'KDK2', 0, 3 | (3 << 8)) + record[12:])
        launch(ui, '/sys/@icon ini')
        ui.wait('explicit one-shot import', lambda f: caption(f, 0, 0, 'START')
                and not caption(f, 283, 205, 'ENTRY'))
        assert read(ICONS) == layout

    with setup['machine'](work/'restore', bin_dir, disk) as ui:
        ui.wait('AUTORUN preserved saved grid', shortcuts)
        ui.click(990, 631)
        ui.click(990, 631)
        opened(ui, log + ARG.encode()+b'\0')
        assert read(ICONS) == layout and read(GRID) == manifest[GRID].read_bytes()
    # No AUTORUN, no dock and no native settings directory. @ICON must
    # also accept the first write when started directly from the Run box.
    bare = {key: manifest[key] for key in ('/SYS/@ICON', '/PROGRAMS/RUN.BIN', GRID,
                                           '/POST', '/SYS/LOG', '/SYS/'+TARGET)}
    disk.write_bytes(builder['build_image'](manifest=bare)[0])
    with setup['machine'](work/'bare', bin_dir, disk) as ui:
        launch(ui, '/sys/@icon')
        launch(ui, '/post')
        ui.wait('IPC creates native storage on a stock-only installation', shortcuts)
        assert read(ICONS) == layout
    print('PASS original @DOCKY and @ICON startup, 16 wide pins, IPC, clicks, stop and cold restore')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='optional staged application directory')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-desktop-launchers.', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve(), args.tools and args.tools.resolve())
