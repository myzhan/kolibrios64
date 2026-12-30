#!/usr/bin/env python3
"""Launch Notify, AMDtemp and Reshare from the original paths without BIN aliases."""
import argparse
from decimal import Decimal
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
import zlib

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
runtime = setup['RUNTIME']
matches = setup['MATCH']
Fat32 = setup['FAT']

# Independent native service with the k10temp.sys contract. No emulated
# board registers or changes to the kernel or installed app are needed.
SENSOR = """
include 'drivers/service.inc'
include 'user/common/k10temp.inc'
service_name db 'tprobe',0
service_proc:
        mov     eax,-1
        cmp     qword [rdi+DRIVER_REQUEST_CODE],K10TEMP_READ
        jne     .done
        cmp     qword [rdi+DRIVER_REQUEST_OUTPUT_BYTES],K10TEMP_SIZE
        jne     .done
        mov     rdx,rdi
        mov     rdi,rsi
        mov     ecx,K10TEMP_SIZE/4
        rep     stosd
        cmp     qword [rdx+DRIVER_REQUEST_INPUT_BYTES],0
        je      .default
        cmp     qword [rdx+DRIVER_REQUEST_INPUT_BYTES],4
        jne     .done
        cmp     dword [rdx+DRIVER_REQUEST_DATA],1
        jne     .done
        mov     dword [rsi+K10TEMP_TCTL],42250
        jmp     .ok
.default:
        mov     dword [rsi+K10TEMP_TCTL],-12500
        mov     dword [rsi+K10TEMP_TDIE],-12875
.ok:
        mov     eax,K10TEMP_SIZE
.done:
        ret
"""

CLIENT = """
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
include 'user/common/shared-memory.inc'
start:
        cld
        lea     rbx,[resources]
.next:
        lea     rsi,[rbx]
        mov     edi,PROCESS_NAMED_REGION_OPEN
        mov     edx,PROCESS_NAMED_REGION_WRITE
        xor     r10d,r10d
        mov     eax,10
        syscall
        cmp     rax,-5                 ; APP_EPERM, not an absent resource
        jne     bad
        mov     edi,PROCESS_THREAD_REGION_OPEN
        xor     edx,edx
        xor     r10d,r10d
        mov     rsi,rbx
        mov     eax,10
        syscall
        test    rax,rax
        js      bad
        cmp     rdx,[rbx+16]
        jne     bad
        mov     r12,rax
        lea     rax,[resources]
        cmp     rbx,rax
        je      .compare
        mov     edi,PROCESS_REGION_OPEN
        mov     rsi,[rbx]
        mov     edx,PROCESS_REGION_WRITE
        xor     r10d,r10d
        mov     eax,10
        syscall
        cmp     rax,-5
        jne     bad
        mov     edi,PROCESS_REGION_OPEN
        mov     rsi,[rbx]
        xor     edx,edx
        xor     r10d,r10d
        mov     eax,10
        syscall
        cmp     rax,r12
        jne     bad
        cmp     rdx,[rbx+16]
        jne     bad
        mov     edi,PROCESS_REGION_CLOSE
        mov     rsi,r12
        mov     eax,10
        syscall
        test    rax,rax
        jnz     bad
.compare:
        mov     rsi,[rbx+24]
        mov     rdi,r12
        mov     rcx,[rbx+16]
        repe    cmpsb
        jne     bad
        lea     rax,[data_ICONS18W]
        cmp     rax,[rbx+24]
        jne     .close
        ; Keep a live reader across an explicit desktop palette refresh.
        mov     edi,121
        lea     rsi,[style]
        mov     edx,24
        mov     eax,13
        syscall
        cmp     rax,24
        jne     bad
        mov     edi,110
        mov     eax,13
        syscall
        mov     r14d,200
.changed:
        xor     edi,edi
        mov     esi,2
        mov     eax,15
        syscall
        mov     rdi,r12
        lea     rsi,[updated]
        mov     rcx,[rbx+16]
        repe    cmpsb
        je      .close
        dec     r14d
        jnz     .changed
        jmp     bad
.close:
        mov     edi,PROCESS_THREAD_REGION_CLOSE
        mov     rsi,rbx
        mov     eax,10
        syscall
        test    rax,rax
        jnz     bad
        add     rbx,32
        cmp     byte [rbx],0
        jne     .next
        lea     rdx,[ok]
        jmp     finish
bad:
        mov     rdx,rbx
finish:
        mov     eax,11
        xor     edi,edi
        lea     rsi,[result]
        mov     r10d,16
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
style   dd 0x586786,0xfefefe,0x124365,0xf2efec,0x333333,0x765432
ok      db 'complete',8 dup 0
result  db '/CHECK.TXT',0
resources:
"""


def assemble(work, name, source):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    asm, binary = work/(name+'.asm'), work/name
    asm.write_text(source)
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", asm, binary], check=True,
                   env=dict(os.environ, INCLUDE=f'{fork}/include;{ROOT}'))
    return binary


def shared_client(work, large=None, small=None):
    assets = ROOT/'user/reshare/assets'
    if small is None:
        small = zlib.decompress((assets/'icons18.bgra.z').read_bytes())
    if large is None:
        large = zlib.decompress((assets/'icons32.bgra.z').read_bytes())

    def recolor(work_color, dark):
        colors = {0xffffffff: work_color, 0xffcacbd6: dark}
        return b''.join(struct.pack('<I', colors.get(c, c)) for c, in struct.iter_unpack('<I', small))

    themed = recolor(0xffddd7cf, 0xffc5bdb9)
    changed = recolor(0xff765432, 0xff124365)
    assert themed != changed
    resources = {'RESHARE_META': struct.pack('<9I', 131, 32, 75, 18, 75, 18, 13, 13, 507),
                 'ICONS32': large,
                 'ICONS18': small, 'ICONS18W': themed,
                 'CHECKBOX': (assets/'checkbox.bgr').read_bytes()}
    table, images = [], []
    for key, data in resources.items():
        path = work/(key+'.raw')
        path.write_bytes(data)
        table.append(f"db '{key}',{16-len(key)} dup 0\ndq {len(data)},data_{key}")
        images.append(f"data_{key} file '{path}'")
    updated = work/'updated.raw'
    updated.write_bytes(changed)
    images.append(f"updated file '{updated}'")
    source = CLIENT+'\n'.join(table+['db 0']+images)
    return assemble(work, 'reader', source)


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/SYS/@NOTIFY', '/SYS/@RESHARE', '/KOLIBRIOS/UTILS/AMDTEMP',
                                      '/SYS/File Managers/OPENDIAL', '/PROGRAMS/RUN.BIN',
                                      '/LIB/UNICODE.K64')}
    manifest['/SYS/DRIVERS/tprobe.sys'] = assemble(work, 'tprobe.sys', SENSOR)
    manifest['/reader'] = shared_client(work)
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])

    def read(name):
        return Fat32(disk.read_bytes(), long_names=True).read(name)

    with setup['machine'](work/'vm', bin_dir, disk, pcie=True, memory=256) as ui:
        def type_text(command):
            special = {' ': 'spc', '/': 'slash', '.': 'dot', '-': 'minus', '"': 'shift-apostrophe',
                       '@': 'shift-2', chr(92): 'backslash'}
            for c in command:
                ui.key(special.get(c, 'shift-'+c.lower() if c.isupper() else c))
            ui.key('ret')

        def launch(command):
            ui.open_run()
            type_text(command)
            ui.move(950, 694)

        def click(x, y):
            ui.click(x, y)
            ui.move(950, 694)

        def text(value, x, y, ink='e9edf2', bg='182532'):
            ui.wait(value, lambda f: matches(f, x, y, value, bytes.fromhex(ink), bytes.fromhex(bg)))

        font = (ROOT/'kernel/desktop/assets/classic-font.raw').read_bytes()

        def notice(value, x, y, color):
            ui.wait(value, lambda f: all(
                f[((y+row)*1024+x+6*i+col)*3:((y+row)*1024+x+6*i+col)*3+3] ==
                bytes([color if font[ord(c)*9+row] & (1 << col) else 34])*3
                for i,c in enumerate(value) for row in range(9) for col in range(5)))

        launch('/sys/@notify')
        left = 1000-6*len('O ok   N network   I info   F folder')
        notice('NOTIFY 3', left, 27, 255)
        notice('S audio player', left, 111, 208)
        click(990, 48)
        launch('/sys/@notify "Live\\nSample" I d t -p25')
        notice('Live', 850, 27, 255)
        notice('Sample', 850, 39, 208)
        sheet = (ROOT/'kernel/desktop/assets/notify-icons.bgrx').read_bytes()
        icon = b''.join(sheet[i:i+3][::-1] for i in range(5*24*24*4, 6*24*24*4, 4))
        ui.wait('information icon', lambda f: b''.join(f[i:i+72] for i in
                range((18*1024+814)*3, (42*1024+814)*3, 3072)) == icon)
        ui.wait('25 percent progress', lambda f: f[(61*1024+886)*3:(61*1024+888)*3] ==
                bytes([170]*3+[85]*3))
        click(990, 24)
        print('PASS /SYS/@NOTIFY pinned help, separated icon/title flags, two lines and progress')

        def app():
            return ui.wait('AMD Temperature', lambda f: next(((x,y) for x,y in
                           ((192,224), (320,344), (320,340)) if matches(f, x+20, y+16, 'AMD Temperature',
                           bytes.fromhex('ade8f4'), bytes.fromhex('182532'))), None))

        amd = '/kolibrios/utils/amdtemp'
        launch(amd+' -d/sys/drivers/none.sys')
        x,y = app()
        text('Temperature sensor unavailable.', x+20, y+80)
        click(x+458, y+24)
        text('Start logging before saving.', x+20, y+248)
        ui.key('esc')
        launch(amd+' -s"/temp log.grf" -D"/sys/drivers/tprobe.sys"')
        x,y = app()
        text('-12.500 C', x+180, y+80, 'ade8f4')
        text('-12.875 C', x+180, y+104, 'ade8f4')
        text('Graph log saved.', x+20, y+248)
        click(x+208, y+24)
        text('Details', x+176, y+16, bg='263b4c')
        ui.key('1')
        text('42.250 C', x+180, y+80, 'ade8f4')
        click(x+312, y+24)
        text('Start log', x+304, y+16, bg='263b4c')
        click(x+458, y+24)
        ui.wait('Save file', lambda f: any(runtime['caption_at'](f, 'Save file', a, b)
                                           for a,b in ((200,204), (328,324), (328,320))))
        ui.key('tab')
        type_text('manual.grf')
        text('Graph log saved.', x+20, y+248)
        auto = read('/temp log.grf')
        assert auto == read('/MANUAL.GRF')
        bounds, sample = auto.decode('ascii').splitlines()
        xmin,xmax,ymin,ymax = map(Decimal, bounds.split())
        minute, temp = map(Decimal, sample.split())
        assert xmin == minute == 0 < xmax and ymin <= temp == Decimal('-12.500') < ymax
        ui.key('esc')
        print('PASS /KOLIBRIOS/UTILS/AMDTEMP -d/-s, missing service, node switching, two Graph exports')

        launch('/sys/@reshare')
        launch('/sys/@reshare')
        text('ICONS32', 146, 118, bg='365672')
        ui.key('tab')
        text('ICONS18', 338, 118, bg='365672')
        click(760, 122)
        text('CHECKBOX', 722, 118, bg='365672')
        text('Open RESHARE_META', 138, 644, 'acbccd')
        ui.key('esc')
        launch('/reader')
        ui.wait('resource reader', lambda f: any(e.name=='CHECK.TXT' for e in Fat32(disk.read_bytes()).root()))
        result = read('/CHECK.TXT').rstrip(bytes(1))
        assert result == b'complete', result
        print('PASS /SYS/@RESHARE publisher, viewer, 68.22 metadata, aliases and all four read-only resources')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-service-tools.', dir='/tmp') as d:
        check(Path(d), parser.parse_args().bin_dir.resolve())
