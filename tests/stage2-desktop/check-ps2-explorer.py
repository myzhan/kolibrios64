#!/usr/bin/env python3
"""Negotiate Explorer mode in QEMU and exercise both wheels and side buttons."""

import argparse
import os
from pathlib import Path
import runpy
import socket
import subprocess
import tempfile


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
QMP = runpy.run_path(str(HERE / 'check-hot-angles.py'))['qmp']


def usb_report_fixture(case, bin_dir):
    descriptor = """
test_usb_mouse_descriptor:
        db 0x05,1, 0x09,2, 0xa1,1, 0x85,1
        db 0x09,0x30, 0x09,0x31, 0x15,0x81, 0x25,0x7f, 0x75,8, 0x95,2, 0x81,6
        db 0x85,2, 0x05,9, 0x09,1, 0x09,4, 0x09,32
        db 0x15,0, 0x25,1, 0x75,1, 0x95,3, 0x81,2
        db 0x75,5, 0x95,1, 0x81,3
        db 0x85,3, 0x05,1, 0x09,0x38, 0x05,0x0c, 0x0a,0x38,0x02
        db 0x15,0x81, 0x25,0x7f, 0x75,8, 0x95,2, 0x81,6, 0xc0
test_usb_mouse_descriptor_end:
"""
    return HW['fixture_kernel'](case, bin_dir, [
        ('drivers/usb/xhci-hid.inc', '        lea     rsi,[xhci_descriptor]\n'
         '        call    xhci_mouse_report_layout',
         '        lea     rsi,[test_usb_mouse_descriptor]\n'
         '        mov     ecx,test_usb_mouse_descriptor_end-test_usb_mouse_descriptor\n'
         '        call    xhci_mouse_report_layout'),
        ('drivers/usb/xhci-hid.inc', '.mouse:\n        cmp     dword [r12 + XHCI_HID_LAYOUT],0', """
.mouse:
        cmp     edx,4
        jb      .resubmit
        push    rsi
        push    rbp
        sub     rsp,48
        mov     rsi,rcx
        movzx   eax,word [rsi+1]
        shl     eax,8
        or      eax,1
        mov     [rsp+32],eax
        lea     rcx,[rsp+32]
        mov     edx,3
        call    xhci_pointer_report

        movzx   ebp,byte [rsi]
        mov     eax,ebp
        shr     eax,3
        and     eax,3
        shl     eax,1
        and     ebp,1
        or      ebp,eax
        mov     byte [rsp+32],2
        mov     byte [rsp+33],bpl
        lea     rcx,[rsp+32]
        mov     edx,2
        call    xhci_pointer_report

        movzx   eax,byte [rsi+3]
        test    eax,eax
        jz      .test_complete
        cmp     ebp,6
        je      .wheel_value
        neg     al
        shl     eax,8
.wheel_value:
        shl     eax,8
        or      eax,3
        mov     [rsp+32],eax
        lea     rcx,[rsp+32]
        mov     edx,3
        call    xhci_pointer_report
.test_complete:
        add     rsp,48
        pop     rbp
        pop     rsi
        jmp     .resubmit
        cmp     dword [r12 + XHCI_HID_LAYOUT],0"""),
        ('drivers/usb/xhci-hid.inc', "include 'hid-pointer.inc'",
         descriptor + "\ninclude 'hid-pointer.inc'"),
    ])


def check(art, bin_dir, legacy, usb=False):
    fork = Path(os.environ.get('FASM2_DIR', str(ROOT.parent / 'fasm2'))).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    probe = art / 'xmouse.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", str(HERE / 'ps2-explorer-probe.asm'), str(probe)],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = builder['load_manifest'](ROOT / 'user/desktop-manifest.json')
    manifest['/PROGRAMS/XMOUSE.BIN'] = probe
    if legacy:
        settings = art / 'system.ini'
        default = Path(manifest['/SETTINGS/SYSTEM.INI']).read_bytes()
        # Other sections follow [mouse], including [touchpad].
        section = b'[mouse]'
        assert section in default
        settings.write_bytes(default.replace(section, section + b'\nps2_legacy_wheels=1', 1))
        manifest['/SETTINGS/SYSTEM.INI'] = settings
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    devices = ()
    machine = 'pc'
    if usb:
        bin_dir = usb_report_fixture(art / 'fixture', bin_dir)
        machine = 'pc,i8042=off'
        devices = ('qemu-xhci,id=xhci,p2=4,p3=4', 'usb-kbd,bus=xhci.0,port=1',
                   'usb-mouse,id=reportmouse,bus=xhci.0,port=2')
    guest = art / 'guest'
    serial = guest / 'serial.log'
    glyphs = [HW['glyph_line'](f'Exit status: {code}', b'\xe9\xed\xf2', b'\x10\x17\x1f')
              for code in range(5)]

    def exit_status(frame):
        for row in range(17):
            line = HW['crop'](frame, 204, 234 + row*16, 14*8, 16)
            if line in glyphs:
                code = glyphs.index(line)
                if code:
                    raise ValueError(f'Explorer probe failed at stage {code}')
                return True
        return False

    def mark(label, color):
        def match(frame):
            exit_status(frame)
            return HW['crop'](frame, 700, 342, 1, 1) == bytes.fromhex(color)
        HW['wait_frame'](guest, label, match)

    with HW['machine'](guest, bin_dir, disk, serial=f'file:{serial}', qmp=True, cpus=2,
                       memory=256, machine=machine, devices=devices):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = DESKTOP(guest)
        ui.click(854, 160)
        ui.click(854, 160)
        special = {' ': 'spc', '/': 'slash', '.': 'dot'}
        command = 'run /programs/xmouse.bin'
        if legacy:
            command += ' legacy'
        if usb:
            command += ' usb'
        for char in command:
            ui.key(special.get(char, char))
        ui.key('ret')
        mark('explorer-ready', '9647cf')
        ui.move(750, 390)
        with socket.socket(socket.AF_UNIX) as sock:
            sock.settimeout(10)
            sock.connect(str(guest / 'qmp.sock'))
            with sock.makefile('rwb') as stream:
                stream.readline()
                QMP(stream, 'qmp_capabilities')

                def buttons(*states):
                    events = [{'type': 'btn', 'data': {'button': button, 'down': down}}
                              for button, down in states]
                    QMP(stream, 'input-send-event', events=events)

                def wheel(button, steps=1):
                    buttons(*([(button, True), (button, False)]*steps))

                buttons(('side', True))
                if usb:
                    wheel('wheel-down')
                elif legacy:
                    wheel('wheel-down', 2)
                else:
                    wheel('wheel-right')
                mark('wheel-right', '5c90dc')
                buttons(('extra', True))
                wheel('wheel-down', 1 if legacy else 2)
                mark('wheel-down', 'e25833')
                buttons(('side', False), ('extra', False))
                if usb:
                    wheel('wheel-up')
                elif legacy:
                    wheel('wheel-up', 2)
                else:
                    wheel('wheel-left')
                if usb:
                    mark('usb-left', '7ad162')
                    buttons(('extra', True))
                    mark('usb-held-before-unplug', 'df9962')
                    QMP(stream, 'device_del', id='reportmouse')
                HW['wait_frame'](guest, 'explorer-exit', exit_status)
    protocol = 'USB HID report' if usb else 'legacy dual-wheel' if legacy else 'Explorer'
    print(f'PASS: {protocol} side buttons, wheel directions, axes and client coordinates')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument('--legacy', action='store_true')
    modes.add_argument('--usb-reports', action='store_true')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ps2x.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve(), options.legacy, options.usb_reports)
