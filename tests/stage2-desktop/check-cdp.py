#!/usr/bin/env python3
"""Drive CDP against a mixed-mode TOC and capture the MMC commands."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
FONT = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()

# Only the transport for audio commands is replaced. The OS enumerates a
# real QEMU ATAPI device. Return two audio tracks separated by a data track.
MODEL = """
cdp_model_packet:
        push    rsi
        push    rdi
        mov     rdi,rdx
        mov     rsi,rcx
        mov     ecx,12
        mov     dx,0x505
        rep outsb
        cmp     byte [rsi-12],0x43
        jne     .done
        cmp     r8d,4
        je      .copy
        cmp     r8d,.end-.toc
        jne     .bad
.copy:
        mov     ecx,r8d
        lea     rsi,[.toc]
        rep movsb
.done:
        xor     eax,eax
        pop     rdi
        pop     rsi
        ret
.bad:
        mov     eax,BLK_EIO
        pop     rdi
        pop     rsi
        ret
.toc:
        db 0,34,1,3
        db 0,0x10,1,0,0,0,2,0
        db 0,0x14,2,0,0,2,2,0
        db 0,0x10,3,0,0,3,2,0
        db 0,0x10,0xaa,0,0,4,5,0
.end:
"""


def text_at(x, y, label, bg='ffffff'):
    paper = bytes.fromhex(bg)
    expected = [b''.join(b'\x11'*3 if FONT[ord(ch)*9+r] & (1 << bit) else paper
                         for ch in label for bit in range(6)) for r in range(9)]

    def matches(rgb):
        for row, line in enumerate(expected):
            off = ((y+row)*1024 + x)*3
            if rgb[off:off+len(line)] != line:
                return False
        return True
    return matches


def check(work, fixture, files):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = {path: files[path] for path in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/CDP.BIN')}
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    cd = work / 'mixed.iso'
    cd.write_bytes(runpy.run_path(str(HERE / 'check-virtdisk.py'))['make_iso']())
    serial = work / 'serial.log'
    trace = work / 'commands.bin'

    def commands():
        data = trace.read_bytes()
        return [data[i:i+12] for i in range(0, len(data)-11, 12)]

    def action(key, opcode):
        offset = len(commands())
        if isinstance(key, int):
            ui.click(key, 245)
            ui.move(900, 600)
        else:
            ui.key(key)
        until = time.monotonic()+5
        while time.monotonic() < until:
            for packet in commands()[offset:]:
                if packet[0] == opcode:
                    return packet
            time.sleep(.05)
        raise AssertionError((key, opcode, commands()[offset:]))

    def track(number):
        ui.wait(f'track {number}', text_at(146, 220, f'{number:02d}'))

    with HW['machine'](
            work, fixture, disk, cpus=2, serial=f'file:{serial}',
            drives=(f'if=none,id=disc,file={cd},format=raw,media=cdrom,readonly=on',),
            chardevs=(f'file,id=packets,path={trace}',),
            devices=('ide-cd,drive=disc,bus=ide.1,unit=0', 'isa-debugcon,iobase=0x505,chardev=packets')):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        ui.key('meta_l-r')
        for key in 'cdp':
            ui.key(key)
        ui.key('ret')
        ui.wait('normal mode', text_at(60, 220, 'Normal'))
        track(0)
        packet = action('p', 0x47)
        assert packet[3:9] == bytes((0, 2, 0, 2, 2, 0)), packet
        track(1)
        ui.wait('two minutes', text_at(235, 220, '02'))
        assert action(197, 0x4b)[8] == 0
        assert action('p', 0x4b)[8] == 1
        forward = action('f', 0x47)
        back = action('r', 0x47)
        assert forward[4] >= 7 and back[4] < forward[4], (forward, back)
        packet = action(122, 0x47)
        assert packet[3:9] == bytes((3, 2, 0, 4, 5, 0)), packet
        track(3)
        ui.wait('last track seconds', text_at(250, 220, '03'))
        action('b', 0x47)
        track(1)
        for mode in ('Rep trk', 'Rep all', 'Shuffle', 'Normal'):
            ui.key('m')
            ui.wait(mode, text_at(60, 220, mode))
        action(172, 0x4e)
        action('l', 0x43)
        track(0)
        ui.key('h')
        ui.wait('help', text_at(75, 130, 'HotKeys:', '0fe6f5'))
        ui.key('right')
        ui.key('right')
        ui.wait('about', text_at(75, 130, 'About:', '0fe6f5'))
        ui.key('esc')
        track(0)
        ui.key('esc')
    print('PASS CDP mixed-mode track selection, MMC seek, pause, resume, stop, refresh and help')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory(prefix='k64-cdp.', dir='/tmp') as tmp:
        work = Path(tmp)
        source = 'drivers/block/atapi-audio.inc'
        fixture = HW['fixture_kernel'](work / 'fixture', args.bin_dir.resolve(), [
            (source, 'atapi_audio_packet:', MODEL + '\natapi_audio_packet:'),
            (source, '        call    qword [ata_packet_exec]', '        call    cdp_model_packet'),
        ])
        check(work, fixture, files)
