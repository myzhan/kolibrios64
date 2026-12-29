#!/usr/bin/env python3
"""Photograph the unattended HWPROBE report and compare its PCI IDs with QMP."""
import argparse
from functools import lru_cache
from pathlib import Path
import os
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
qemu_devices = runpy.run_path(str(HERE / 'check-pci.py'))['qemu_devices']


@lru_cache(None)
def glyphs(text):
    return HW['glyph_line'](text, bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))


def check(work, bin_dir):
    # Exercise the exact TERM command on boot. Do not send any input, even
    # though a keyboard and a mouse are connected on independent hosts.
    auto = work / 'autorun.dat'
    auto.write_text('/PROGRAMS/TERM.BIN "--exec /programs/hwprobe.bin" 0\n')
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {f'/PROGRAMS/{p}.BIN': files[f'/PROGRAMS/{p}.BIN']
                for p in ('LAUNCHER', 'TERM', 'HWPROBE')}
    manifest['/SETTINGS/AUTORUN.DAT'] = auto
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    devices = ('virtio-blk-pci,drive=boot,addr=0x05',
               'qemu-xhci,id=xhci,addr=0x08,p2=4,p3=4',
               'qemu-xhci,id=second,addr=0x09,p2=4,p3=4',
               'usb-kbd,bus=xhci.0,port=1,usb_version=1',
               'usb-mouse,bus=second.0,port=2',
               'e1000e,addr=0x0a', 'intel-hda,addr=0x0b')
    art = work / 'guest'
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, machine='q35', cpus=2, memory=256, qmp=True,
                       input_devices=False,
                       serial=f'file:{serial}', devices=devices,
                       drives=(f'if=none,id=boot,format=raw,file={disk}',)):
        HW['wait_frame'](art, 'boot', lambda _: serial.is_file() and
                         b'K64-FOUNDATION-OK' in serial.read_bytes())
        inventory = qemu_devices(art / 'qmp.sock')

        def finished(frame):
            for x, y in ((204, 234), (332, 354), (332, 350)):
                if HW['crop'](frame, x, y, 7*8, 16) != glyphs('HWPROBE'):
                    continue
                status = '[Program exited] Status 0'
                for row in range(17):
                    if HW['crop'](frame, x, y+row*16, len(status)*8, 16) == glyphs(status):
                        return frame, x, y

        frame, left, top = HW['wait_frame'](art, 'report', finished)
        width, height, _ = HW['runtime']['parse_ppm'](frame)

        def match(row, col, text):
            pixels = HW['crop'](frame, left+col*8, top+row*16, len(text)*8, 16)
            return pixels == glyphs(text)

        assert match(0, 0, 'HWPROBE  CPU 2/2 online  QEMU')
        assert match(1, 0, f'Output   {width}x{height}  32bpp BGRX  pitch {width*4} B  GOP')
        assert match(2, 0, 'Desktop  1024x768  32bpp BGRX  pitch ')
        for host in range(2):
            vendor, device = inventory[0, 8+host, 0]
            line = (f'xHCI{host} {vendor:04X}:{device:04X} stage=08 on=01 ports=08 '
                    f'pwr=08 conn=01 OC=00 HID={1 << host:02X}')
            line += (' K+M-', ' K-M+')[host]
            assert match(3+host, 0, line), line
        assert match(5, 0, 'PCI BDF VID:DID   Class  Type')
        # The BIOS selects the VGA slot. All other devices have a fixed
        # address in the Q35 fixture. Verify both multifunction and normal BDFs.
        vga = next(key for key, pair in inventory.items() if pair == (0x1234, 0x1111))
        classes = {vga: '030000 GPU', (0, 31, 0): '060100 PCH/LPC',
                   (0, 10, 0): '020000 Ethernet', (0, 8, 0): '0C0330 xHCI',
                   (0, 9, 0): '0C0330 xHCI', (0, 11, 0): '040300 HD Audio',
                   (0, 31, 2): '010601 SATA', (0, 5, 0): '010000 Storage'}
        for (bus, slot, function), label in classes.items():
            vendor, device = inventory[bus, slot, function]
            row = f'{bus:02X}:{slot:02X}.{function} {vendor:04X}:{device:04X} {label}'
            assert any(match(y, x, row) for y in range(6, 14) for x in (0, 41)), row
    print('PASS unattended HWPROBE CPU, GOP scanout, desktop, two xHCI hosts and QMP PCI IDs')


def check_dp(work, bin_dir):
    """Replay the NEC8 HDA report with real task sleeps and scripted status reads."""
    source = (ROOT / 'user/hwprobe/hwprobe.asm').read_text()
    start = source.index('        call    cpu_info')
    end = source.index('        lea     rsi,[report]', start)
    source = source[:start] + '''        mov     byte [audio_request],1
        mov     byte [dp_present],1
        lea     r15,[responses]
.next:
        call    audio_info
        lea     rax,[responses_end]
        cmp     r15,rax
        jb      .next
''' + source[end:]
    # Mock only hardware services. The 26 identical replies require
    # exactly 25 sleeps, and the next row must not consume an extra reply.
    source = source.replace('query   SYSTEM_PCM_PENDING', 'xor eax,eax').replace(
        'query   SYSTEM_HDA_INFO', 'mov eax,0x10ec0235\n        mov edx,0x01002114\n        xor r8d,r8d')
    source = source.replace('query   SYSTEM_HDA_DP', 'call test_dp')
    source += '''
test_dp:
        movsxd  rax,dword [r15]
        add     r15,4
        cmp     eax,0x51601
        jne     .out
        mov     byte [dp_present],0
.out:
        ret
responses:
        dd 0x50100,0x50601,0x50602,0x50603
        dd 26 dup 0x10100
        dd 26 dup 0x50201
        dd 0x50600,0x50604,0x40010605
        dd -7,0x50604
        dd -7,-7,3
        dd 26 dup 0x52e01
        dd 0x16e05,0x55e04
        dd 26 dup 0x51601
responses_end:
'''
    case = work / 'hwprobe'
    case.mkdir()
    (work / 'common').symlink_to(ROOT / 'user/common', target_is_directory=True)
    src, binary = case / 'test.asm', case / 'hwprobe.bin'
    src.write_text(source)
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", src, binary],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {f'/PROGRAMS/{p}.BIN': files[f'/PROGRAMS/{p}.BIN'] for p in ('LAUNCHER', 'TERM')}
    auto = work / 'autorun.dat'
    auto.write_text('/PROGRAMS/TERM.BIN "--exec /programs/hwprobe.bin" 0\n')
    manifest.update({'/PROGRAMS/HWPROBE.BIN': binary, '/SETTINGS/AUTORUN.DAT': auto})
    disk = work / 'dp.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    prefix = 'HDA codec 10EC:0235 CAD=0 OUT=14 HP=21 LINE=00 AUTO=01 DP '
    lines = [prefix + state for state in (
        '48k stereo', 'OFF Ahl:0001', 'WAIT aHl:0005', 'OFF aHL:0005',
        'NO PCM aHL:0005', 'NO HDA aHL:4001', 'NO PCM aHL:0005', '48k stereo',
        'HPD aHL:0005', 'NO CAD aHL:0001', 'EDID! aHL:0005', 'POWER aHL:0005')]
    assert max(map(len, lines)) < 74

    def complete(frame):
        return any(all(HW['crop'](frame, x, y+i*16, len(line)*8, 16) == glyphs(line)
                       for i, line in enumerate(lines))
                   for x, y in ((204, 234), (332, 354), (332, 350)))

    art = work / 'dp'
    with HW['machine'](art, bin_dir, disk, machine='q35', cpus=2, memory=256):
        # The longer diagnostic matrix crosses the default cursor position.
        # Wait until TERM is visible before moving the USB pointer away.
        HW['wait_frame'](art, 'dp-first', lambda frame: any(
            HW['crop'](frame, x, y, 8*len(lines[0]), 16) == glyphs(lines[0])
            for x, y in ((204, 234), (332, 354), (332, 350))))
        for _ in range(4):
            HW['monitor'](art, 'mouse_move -120 -120')
        HW['wait_frame'](art, 'dp', complete)
    print('PASS HWPROBE DP startup, bounded retries, manual off, codec mask and legacy query')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-hwprobe.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
        check_dp(Path(tmp), args.bin_dir.resolve())
