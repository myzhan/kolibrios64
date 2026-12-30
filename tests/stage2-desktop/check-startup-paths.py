#!/usr/bin/env python3
"""Boot the installed Launcher and LoadDrv, then query the actual registered drivers."""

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
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))
DRIVER = '/SYS/DRIVERS/' + 'subdirectory/' * 10 + 'echo.sys'
CLIENT = '/SYS/DEVELOP/' + 'startup tests/' * 10 + 'Service Check'
FIRST = 'private "quoted  path" # ' + 'x' * 2000 + ' end'
SECOND = 'name mode  # "other parameters"'
SUM = struct.pack('<i', 42)

# This driver returns the exact first-load command on its control channel.
# Service registration and the message loop are the same as for asm_drv.
ECHO = """
define DRIVER_INIT remember_command
include 'drivers/service.inc'
virtual at driver_bss
payload rb PROCESS_ARGUMENT_BYTES
count   rq 1
end virtual
service_name db 'echo',0
remember_command:
        mov     rsi,rdi
        lea     rdi,[payload]
        xor     ecx,ecx
.next:
        lodsb
        test    al,al
        jz      .done
        stosb
        inc     ecx
        jmp     .next
.done:
        mov     [count],rcx
        xor     eax,eax
        ret
service_proc:
        mov     rcx,[count]
        cmp     rcx,[rdi+DRIVER_REQUEST_OUTPUT_BYTES]
        ja      .fail
        mov     rax,rcx
        mov     rdi,rsi
        lea     rsi,[payload]
        rep     movsb
        ret
.fail:
        or      eax,-1
        ret
"""

# Query the service list, never LOAD, so the client cannot accidentally
# start a missing service. Append its handle, status and IOCTL response.
INSPECT = """
use64
include 'user/common/system.inc'
include 'user/common/drivers.inc'
include 'user/common/file-write.inc'
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
virtual at 0x100600000
info   rb DRIVER_INFO_SIZE
io     rq DRIVER_IO_SIZE/8
name   rb 16
handle rq 1
status rq 1
length rq 1
output rb DRIVER_IO_MAX
end virtual
start:
        cld
        mov     rsi,rdi
        lea     rdi,[name]
        mov     ecx,15
.copy:
        lodsb
        stosb
        test    al,al
        jz      .head
        loop    .copy
.head:
        xor     esi,esi
        mov     ebx,DRIVER_SERVICE_LIMIT+1
.next:
        mov     edi,SYSTEM_DRIVER_INFO
        lea     rdx,[info]
        mov     r10d,DRIVER_INFO_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .error
        lea     rsi,[info+DRIVER_INFO_NAME]
        lea     rdi,[name]
        mov     ecx,16
        repe    cmpsb
        je      .found
        mov     rsi,qword [info+DRIVER_INFO_NEXT]
        test    rsi,rsi
        jz      .absent
        dec     ebx
        jnz     .next
.error:
        mov     qword [status],-1
        jmp     .record
.absent:
        mov     qword [status],-3
        jmp     .record
.found:
        mov     rax,qword [info+DRIVER_INFO_HANDLE]
        mov     [handle],rax
        mov     [io+DRIVER_IO_HANDLE],rax
        lea     rax,[numbers]
        mov     [io+DRIVER_IO_INPUT],rax
        mov     qword [io+DRIVER_IO_INPUT_BYTES],8
        lea     rax,[output]
        mov     [io+DRIVER_IO_OUTPUT],rax
        mov     qword [io+DRIVER_IO_OUTPUT_BYTES],DRIVER_IO_MAX
        lea     rsi,[io]
        mov     edi,SYSTEM_DRIVER_CONTROL
        mov     eax,SYS_SYSTEM
        syscall
        mov     [status],rax
        cmp     rdx,DRIVER_IO_MAX
        ja      .error
        mov     [length],rdx
.record:
        mov     edi,MUTATE_APPEND_FILE
        lea     rsi,[report]
        lea     rdx,[name]
        mov     r10,[length]
        add     r10,output-name
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
numbers dd 41,1
report db '/CHECK.LOG',0
"""


def assemble(work, name, source):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    src, app = work / (name + '.asm'), work / name
    src.write_text(source.replace("include '", f"include '{ROOT}/"))
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", src, app], check=True, cwd=ROOT,
                   env=dict(os.environ, INCLUDE=str(fork / 'include')))
    return app


def config():
    def command(arg):
        return '/SYS/LOADDRV "' + arg.replace('"', '""') + '" -1'

    def inspect(name):
        return f'"{CLIENT}" {name} -1'

    return ('\r\n'.join((
        '# Original stock name syntax. The delay can touch the comment.',
        '/SYS/LOADDRV\tasm_drv\t-2147483648# wait for registration',
        inspect('asm_drv'),
        command('-u Asm_drv'),                   # case-sensitive mismatch
        inspect('asm_drv'),
        command('-u\t  asm_drv   '),
        inspect('asm_drv'),
        command(f'"{DRIVER}"   {FIRST}'),
        inspect('echo'),
        command('echo duplicate'),               # same name, no reinitialization
        inspect('echo'),
        command('-u echo'),
        inspect('echo'),
        command('echo\t  ' + SECOND),
        inspect('echo'),
        command('-u echo extra'),                 # must not unload
        inspect('echo'),
        command('-u echo'),
        command('echo.sys'),                     # by-name takes no extension
        command('echo/bad ignored'),
        command('"echo"bad'),
        '/SYS/LOADDRV echo -2147483649',
        '/SYS/LOADDRV echo 0 stray',
        '/SYS/LOADDRV "echo 0',
        inspect('echo'),
        '/SYS/DEVELOP/BOARD "/START.LOG" 0',
    ))).encode()


def check(work, bin_dir, tools):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = {p.upper(): value for p, value in
             fixture_manifest(builder, ROOT / 'user/desktop-manifest.json').items()}
    # Kernel startup chooses the original path. Neither .BIN alias is on disk.
    manifest = {p: files[p] for p in ('/SYS/LAUNCHER', '/SYS/LOADDRV', '/SYS/DEVELOP/BOARD',
                                       '/SYS/DRIVERS/ASM_DRV.SYS')}
    if tools:
        for program in ('launcher', 'loaddrv'):
            manifest['/SYS/' + program.upper()] = tools / (program + '.bin')
    startup = work / 'autorun.dat'
    startup.write_bytes(config())
    echo = assemble(work, 'echo.sys', ECHO)
    manifest.update({'/SYS/SETTINGS/AUTORUN.DAT': startup, DRIVER: echo,
                     '/SYS/DRIVERS/echo.sys': echo, CLIENT: assemble(work, 'inspect', INSPECT)})
    disk, serial = work / 'desktop.img', work / 'serial.log'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       drives=[f'if=virtio,format=raw,file={disk}']):
        deadline = time.monotonic()+45
        while time.monotonic() < deadline:
            try:
                log = FAT['Fat32'](disk.read_bytes()).read('/START.LOG')
                if b'L: AUTORUN.DAT processed' in log:
                    break
            except FAT['Fat32Error']:
                pass
            time.sleep(.2)
        else:
            raise ValueError('Launcher did not finish and publish its Board log')
    assert FIRST.encode() not in log and SECOND.encode() not in log
    assert b'/SYS/LOADDRV' in log and CLIENT.encode() in log
    assert log.count(b'L: skipped AUTORUN.DAT at byte ') == 3, log[-1600:]
    assert b'E: LoadDrv: Error loading driver' in log and b'E: LoadDrv: Error unloading driver' in log
    assert log.count(b'I: LoadDrv: Driver unloaded\r\n') == 3
    records = FAT['Fat32'](disk.read_bytes()).read('/CHECK.LOG')
    offset, handles = 0, []
    for driver, expected in (('asm_drv', SUM), ('asm_drv', SUM), ('asm_drv', None),
                             ('echo', FIRST.encode()), ('echo', FIRST.encode()), ('echo', None),
                             ('echo', SECOND.encode()), ('echo', SECOND.encode()), ('echo', None)):
        name, handle, status, size = struct.unpack_from('<16sQqQ', records, offset)
        offset += 40
        assert name.split(b'\0')[0] == driver.encode()
        if expected is None:
            assert (handle, status, size) == (0, -3, 0), (driver, handle, status, size)
        else:
            assert handle > 0 and status == 0 and size == len(expected), (driver, handle, status, size)
            assert records[offset:offset+size] == expected
        handles.append(handle)
        offset += size
    assert offset == len(records)
    assert handles[0] == handles[1] and handles[3] == handles[4] and handles[6] == handles[7]
    assert handles[3] != handles[6]
    print('PASS /SYS/LAUNCHER and /SYS/LOADDRV, startup syntax, real asm_drv IOCTL, '
          'long driver path and arguments, duplicate handles, unloading and Board messages')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory containing isolated launcher.bin and loaddrv.bin')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-startup.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools)
