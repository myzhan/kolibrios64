#!/usr/bin/env python3
"""Exercise xHCI enumeration, Boot HID input and PS/2 coexistence."""

import argparse
import json
from pathlib import Path
import re
import runpy
import socket
import time

REPO = Path(__file__).resolve().parents[2]
hardware = runpy.run_path(str(Path(__file__).with_name('check-hardware-boot.py')))
DEVICES = (
    'qemu-xhci,id=xhci,p2=4,p3=4',
    'usb-kbd,bus=xhci.0,port=1,usb_version=1',
    'usb-mouse,id=hidmouse,bus=xhci.0,port=2',
    'usb-tablet,bus=xhci.0,port=3',
    'usb-uas,bus=xhci.0,port=4',
)
USB_RECORDS = [
    'K64-USB-DEVICE port=04 vid=46F4 pid=0003 flags=04',
    'K64-USB-DEVICE port=05 vid=0627 pid=0001 flags=01',
    'K64-USB-DEVICE port=06 vid=0627 pid=0001 flags=02',
    'K64-USB-DEVICE port=07 vid=0627 pid=0001 flags=00',
]
RAMDISK = REPO / 'build/fs-v1/disk-desktop.img'
TABLET_WIDTH, TABLET_HEIGHT = 1280, 768
TABLET_MARGIN = (TABLET_WIDTH - 1024) // 2


def tablet_crop(ppm, x, y, width, height):
    screen_width, screen_height, rgb = hardware['runtime']['parse_ppm'](ppm)
    if (screen_width, screen_height) != (TABLET_WIDTH, TABLET_HEIGHT):
        return b''
    return b''.join(
        rgb[start:start + width * 3]
        for row in range(y, y + height)
        for start in ((row * screen_width + TABLET_MARGIN + x) * 3,)
    )


def boot(case, bin_dir, *, ps2, exercise=None, tablet_only=False):
    serial = case / 'serial.log'
    controller = 'on' if ps2 else 'off'
    classic = (REPO / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    offset = (200 * 1024 + 10) * 4
    devices = DEVICES
    crop = hardware['crop']
    vga = 'std'
    if tablet_only:
        devices = tuple(device for device in DEVICES if not device.startswith('usb-mouse,'))
        devices += (f'virtio-vga,xres={TABLET_WIDTH},yres={TABLET_HEIGHT}',)
        crop = tablet_crop
        vga = 'none'
    with hardware['machine'](case, bin_dir, RAMDISK, machine=f'pc,i8042={controller}',
                             serial=f'file:{serial}', devices=devices, qmp=tablet_only, vga=vga):
        def running(frame):
            logs = serial.read_bytes() if serial.exists() else b''
            return (b'K64-FOUNDATION-OK' in logs
                    and crop(frame, 10, 200, 1, 1)
                    == classic[offset:offset + 3][::-1])

        hardware['wait_frame'](case, 'desktop', running)
        messages = serial.read_text().splitlines()
        if exercise is not None:
            exercise(case, messages)
        return messages


def expect(messages, input_status, controller_status=None, *, records=()):
    if input_status not in messages:
        raise ValueError(f'missing {input_status}')
    xhci = [message for message in messages if message.startswith('K64-XHCI-')]
    expected = [] if controller_status is None else [controller_status]
    if xhci != expected:
        raise ValueError(f'expected {expected}, got xHCI messages {xhci}')
    enumerated = [message for message in messages if message.startswith('K64-USB-DEVICE ')]
    if enumerated != list(records):
        raise ValueError(f'expected USB records {records}, got {enumerated}')


def open_tinypad_with_pointer(case):
    monitor = hardware['monitor']
    x, y = 517, 387
    while (x, y) != (34, 92):
        dx = min(100, max(-100, 34 - x))
        dy = min(100, max(-100, 92 - y))
        monitor(case, f'mouse_move {dx} {dy}')
        x += dx
        y += dy
        time.sleep(0.09)
    for state in (1, 0, 1, 0):
        monitor(case, f'mouse_button {state}')
        time.sleep(0.10)
    text = hardware['text']
    text(case, 'hid-tinypad', 204, 234, 'Untitled', 'ade8f4', '182532')


def exercise_hid(case, messages):
    if 'K64-USB-HID-OK' not in messages:
        raise ValueError('missing USB HID initialization')
    open_tinypad_with_pointer(case)
    monitor = hardware['monitor']
    text = hardware['text']
    # Exercise modifier translation, a cursor key and both hardware ring wraps.
    tail = 'abcdefghijklmnopqrstuvwxyzabcdefghi'
    for key in ('shift-u', 's', 'b', 'left', 'x', 'end', *tail):
        monitor(case, f'sendkey {key} 35')
        time.sleep(0.08)
    text(case, 'hid-text', 206, 269, 'Usxb' + tail, 'e9edf2', '263b4c', rows=14)
    print('PASS: USB mouse opens Tinypad and USB keyboard types across ring wraps')

    for key in ('esc', 'ret'):
        monitor(case, f'sendkey {key} 35')
        time.sleep(0.15)
    monitor(case, 'device_del hidmouse')
    crop = hardware['crop']
    wait_frame = hardware['wait_frame']
    wait_frame(case, 'hid-mouse-removed',
               lambda frame: crop(frame, 324, 10, 1, 1) == bytes.fromhex('36455b'))
    # Start at (34, 92) after closing Tinypad, then click Start with the keyboard.
    for key in ['down'] * 41 + ['ret']:
        monitor(case, f'sendkey alt-{key} 30')
        time.sleep(0.07)
    wait_frame(case, 'hid-fallback-menu',
               lambda frame: crop(frame, 197, 734, 1, 1) == bytes.fromhex('ddd7cf'))
    print('PASS: unplugging the USB mouse activates keyboard pointer controls')
    reply = monitor(case, 'device_add usb-mouse,id=hidmouse2,bus=xhci.0,port=2')
    if 'Error:' in reply:
        raise ValueError(f'QEMU could not reconnect the root mouse: {reply}')
    wait_frame(case, 'root-pointer-reconnected',
               lambda frame: crop(frame, 324, 10, 1, 1) != bytes.fromhex('36455b'))
    print('PASS: the root USB port binds a replacement mouse after boot')

    monitor(case, 'device_del hidmouse2')
    wait_frame(case, 'second-root-mouse-removed',
               lambda frame: crop(frame, 324, 10, 1, 1) == bytes.fromhex('36455b'))
    for device in ('usb-hub,id=newhub,bus=xhci.0,port=2',
                   'usb-mouse,bus=xhci.0,port=2.1,usb_version=1'):
        reply = monitor(case, 'device_add ' + device)
        if 'Error:' in reply:
            raise ValueError(f'QEMU could not hot-plug {device}: {reply}')
    wait_frame(case, 'mouse-behind-live-hub-ready',
               lambda frame: crop(frame, 324, 10, 1, 1) != bytes.fromhex('36455b'))
    print('PASS: a hot-plugged root hub enumerates its downstream mouse')


def exercise_tablet(case, messages, *, numbered=False, digitizer=None):
    if 'K64-USB-HID-OK' not in messages:
        raise ValueError('missing USB HID initialization')
    with socket.socket(socket.AF_UNIX) as connection:
        connection.settimeout(10)
        connection.connect(str(case / 'qmp.sock'))
        with connection.makefile('rwb') as stream:
            if 'QMP' not in json.loads(stream.readline()):
                raise ValueError('missing QMP greeting')

            def command(name, **arguments):
                stream.write(json.dumps({'execute': name, 'arguments': arguments}).encode() + b'\n')
                stream.flush()
                for line in stream:
                    reply = json.loads(line)
                    if 'error' in reply:
                        raise ValueError(f'{name}: {reply["error"]}')
                    if 'return' in reply:
                        return
                raise ValueError(f'missing reply from {name}')

            command('qmp_capabilities')
            if numbered or digitizer:
                capture = hardware['capture']
                def cursors(frame):
                    return (tablet_crop(frame, 517, 387, 16, 16),
                            tablet_crop(frame, 960, 20, 24, 24))

                before = cursors(capture(case, name='numbered-before.ppm'))
                command('input-send-event', events=[
                    {'type': 'abs', 'data': {'axis': 'x', 'value': 28000}},
                    {'type': 'abs', 'data': {'axis': 'y', 'value': 1000}},
                ])
                time.sleep(0.25)
                after = cursors(capture(case, name='numbered-other-id.ppm'))
                if not all(before) or before != after:
                    problem = 'an inactive digitizer report' if digitizer else 'an unrelated report ID'
                    raise ValueError(f'{problem} moved the pointer')
                if numbered:
                    command('input-send-event', events=[
                        {'type': 'abs', 'data': {'axis': 'x', 'value': 23000}},
                        {'type': 'abs', 'data': {'axis': 'y', 'value': 1300}},
                    ])
                    time.sleep(0.25)
                    if before != cursors(capture(case, name='numbered-truncated.ppm')):
                        raise ValueError('a truncated report moved the pointer')
            command('input-send-event', events=[
                {'type': 'abs', 'data': {'axis': 'x', 'value': (TABLET_MARGIN + 34) * 32767 // (TABLET_WIDTH - 1)}},
                {'type': 'abs', 'data': {'axis': 'y', 'value': 92 * 32767 // (TABLET_HEIGHT - 1)}},
            ])
            time.sleep(0.15)
            for down in (True, False, True, False):
                command('input-send-event', events=[
                    {'type': 'btn', 'data': {'button': 'left', 'down': down}},
                ])
                time.sleep(0.10)
    title = 'Untitled'
    expected = hardware['glyph_line'](title, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
    hardware['wait_frame'](case, 'tablet-tinypad',
                           lambda ppm: tablet_crop(ppm, 204, 234, len(title) * 8, 16) == expected)
    if numbered:
        log = case / 'serial.log'
        if 'HID fixture lost a held button' in log.read_text():
            raise ValueError('a wheel report changed button state carried by another report')
        print('PASS: split HID axes, buttons and wheel, unrelated IDs and truncated reports')

        def wait_report(expected):
            deadline = time.monotonic() + 3
            while time.monotonic() < deadline:
                reports = [row.removeprefix('Test keyboard LED: ') for row in log.read_text().splitlines()
                           if row.startswith('Test keyboard LED: ')]
                if reports == expected:
                    return
                time.sleep(.06)
            raise ValueError(f'keyboard LED reports were {reports}, expected {expected}')

        expected = ['0']
        wait_report(expected)
        for key, led in (('caps_lock', '2'), ('num_lock', '3'), ('scroll_lock', '7'),
                         ('caps_lock', '5'), ('num_lock', '4'), ('scroll_lock', '0')):
            hardware['monitor'](case, f'sendkey {key} 35')
            expected = [*expected, led]
            wait_report(expected)
        print('PASS: Boot keyboard acknowledges asynchronous Caps, Num and Scroll Lock LED updates')
    elif digitizer:
        print(f'PASS: USB {digitizer} ignores inactive reports and opens Tinypad with tip clicks')
    else:
        print('PASS: absolute USB tablet coordinates and double-click across scanout margins')


def numbered_tablet_fixture(case, bin_dir):
    # QEMU provides real unnumbered tablet packets. The fixture gives the
    # descriptor and completed report the same prefix a physical device
    # would use, while preserving the controller and endpoint events.
    descriptor = '''
test_numbered_hid:
        db 0x05,0x0c, 0x09,0x01, 0xa1,0x01, 0x85,0x03
        db 0x75,0x08, 0x95,0x01, 0x81,0x02, 0xc0
        db 0x05,0x01, 0x09,0x02, 0xa1,0x01, 0x85,0x07
        db 0x09,0x01, 0xa1,0x00
        db 0x75,3, 0x95,1, 0x81,3                         ; padding before X
        db 0x09,0x30, 0x16,0,0x80, 0x26,0xfe,0x7f
        db 0x75,17, 0x95,1, 0x81,2                        ; signed X on ID 7
        db 0x85,9, 0xa4, 0x05,9, 0x09,3, 0x09,1, 0x09,2 ; reordered buttons on ID 9
        db 0x15,0, 0x25,1, 0x75,1, 0x95,3, 0x81,2, 0xb4
        db 0x85,8, 0x09,0x31, 0x16,0xe8,3, 0x27,0xe6,3,1,0
        db 0x75,20, 0x95,1, 0x81,2                        ; unsigned Y on ID 8
        db 0x85,10, 0x09,0x38, 0x16,0,0xf8, 0x26,0xff,7
        db 0x75,12, 0x95,1, 0x81,6                        ; relative wheel on ID 10
        db 0xc0,0xc0
test_numbered_hid_end:
test_pointer_lost_buttons db 0
test_pointer_lost_message db 'HID fixture lost a held button',13,10,0
'''
    return hardware['fixture_kernel'](case, bin_dir, [
        ('drivers/usb/xhci-hid.inc',
         '        lea     rsi,[xhci_descriptor]\n        call    xhci_mouse_report_layout',
         '        lea     rsi,[test_numbered_hid]\n'
         '        mov     ecx,test_numbered_hid_end-test_numbered_hid\n'
         '        call    xhci_mouse_report_layout'),
        ('drivers/usb/xhci-hid.inc', '.mouse:\n        cmp     dword [r12 + XHCI_HID_LAYOUT],0',
         """.mouse:
        ; Deliver the live tablet coordinate and button state as separate IDs.
        ; Use private scratch because each dispatch sees only its packet's bytes.
        push    rsi
        push    rbp
        sub     rsp,16
        mov     rsi,rcx
        movzx   eax,word [rsi+1]
        cmp     eax,24000
        ja      .test_other
        cmp     eax,22000
        jae     .test_short

        lea     eax,[rax*2-32768]
        and     eax,0x1ffff
        shl     eax,11
        or      eax,7
        mov     [rsp],eax
        mov     rcx,rsp
        mov     edx,4
        call    xhci_pointer_report

        movzx   eax,word [rsi+3]
        lea     eax,[rax*2+1000]
        shl     eax,8
        or      eax,8
        mov     [rsp],eax
        mov     rcx,rsp
        mov     edx,4
        call    xhci_pointer_report

        movzx   ebp,byte [rsi]
        and     ebp,7
        mov     eax,ebp
        and     eax,3
        shl     eax,1
        mov     ecx,ebp
        shr     ecx,2
        or      eax,ecx
        shl     eax,8
        or      eax,9
        mov     [rsp],eax
        mov     rcx,rsp
        mov     edx,2
        call    xhci_pointer_report

        movsx   eax,byte [rsi+5]
        and     eax,0xfff
        shl     eax,8
        or      eax,10
        mov     [rsp],eax
        mov     rcx,rsp
        mov     edx,3
        call    xhci_pointer_report
        cmp     [input_usb_pointer_buttons],ebp
        je      .test_done
        test    byte [test_pointer_lost_buttons],1
        jnz     .test_done
        mov     byte [test_pointer_lost_buttons],1
        lea     rsi,[test_pointer_lost_message]
        call    com1_puts
        jmp     .test_done
.test_other:
        mov     byte [rsp],3
        mov     rcx,rsp
        mov     edx,2
        call    xhci_pointer_report
        jmp     .test_done
.test_short:
        mov     byte [rsp],7
        mov     rcx,rsp
        mov     edx,2
        call    xhci_pointer_report
.test_done:
        add     rsp,16
        pop     rbp
        pop     rsi
        jmp     .resubmit
        ; Keep the production branch in the fixture source.
        cmp     dword [r12 + XHCI_HID_LAYOUT],0"""),
        ('drivers/usb/xhci-hid.inc', "include 'hid-pointer.inc'",
         descriptor + "\ninclude 'hid-pointer.inc'"),
        ('drivers/usb/hid-boot-keys.inc',
         '        mov     [xhci_keyboard_led_sent],al\n.out:',
         '        mov     [xhci_keyboard_led_sent],al\n'
         '        sub     rsp,40\n'
         '        add     al,\'0\'\n'
         '        mov     dword [rsp+32],0x000a0d00\n'
         '        mov     [rsp+32],al\n'
         '        lea     rsi,[test_keyboard_led_prefix]\n'
         '        call    com1_puts\n'
         '        lea     rsi,[rsp+32]\n'
         '        call    com1_puts\n'
         '        add     rsp,40\n.out:'),
        ('drivers/usb/hid-boot-keys.inc', 'xhci_keyboard_led_event:',
         "test_keyboard_led_prefix db 'Test keyboard LED: ',0\nxhci_keyboard_led_event:"),
    ])


def digitizer_fixture(case, bin_dir, *, touch=False):
    application, transducer = (4, 0x22) if touch else (2, 0x20)
    switches = '0x09,0x42, 0x09,0x47' if touch else '0x09,0x42, 0x09,0x44, 0x09,0x32'
    count = 2 if touch else 3
    buttons, active = (1, 2) if touch else (3, 4)
    descriptor = f"""
test_pen_hid:
        db 0x05,0x0d, 0x09,{application}, 0xa1,1, 0x85,7
        db 0x09,{transducer}, 0xa1,0
        db {switches}, 0x15,0, 0x25,1, 0x75,1, 0x95,{count}, 0x81,2
        db 0x75,{8 - count}, 0x95,1, 0x81,3
        db 0x05,1, 0x09,0x30, 0x09,0x31, 0x26,0xff,0x7f, 0x75,16, 0x95,2, 0x81,2
        db 0xc0,0xc0
test_pen_hid_end:
"""
    return hardware['fixture_kernel'](case, bin_dir, [
        ('drivers/usb/xhci-hid.inc',
         '        lea     rsi,[xhci_descriptor]\n        call    xhci_mouse_report_layout',
         '        lea     rsi,[test_pen_hid]\n'
         '        mov     ecx,test_pen_hid_end-test_pen_hid\n'
         '        call    xhci_mouse_report_layout'),
        ('drivers/usb/xhci-hid.inc', '.mouse:\n        cmp     dword [r12 + XHCI_HID_LAYOUT],0',
         f""".mouse:
        cmp     edx,6
        jb      .resubmit
        mov     rax,[rcx]
        shl     rax,8
        mov     al,7
        and     ah,{buttons}
        cmp     word [rcx+1],24000
        ja      .test_out_of_range
        or      ah,{active}
.test_out_of_range:
        mov     [rcx],rax
        mov     edx,6
        cmp     dword [r12 + XHCI_HID_LAYOUT],0"""),
        ('drivers/usb/xhci-hid.inc', "include 'hid-pointer.inc'",
         descriptor + "\ninclude 'hid-pointer.inc'"),
    ])


def legacy_handoff_fixture(case, bin_dir):
    # QEMU has no USB Legacy Support capability. Emulate its semaphores
    # only during ownership; enumerate and exercise the real xHCI rings.
    return hardware['fixture_kernel'](case, bin_dir, [
        ('drivers/usb/xhci-pci.inc', 'xhci_take_ownership:\n        sub     rsp, 40',
         '''xhci_take_ownership:
        sub     rsp, 40
        lea     rcx, [test_usb_legacy]
        mov     edx, [rcx]
        jmp     .legacy'''),
        ('drivers/usb/xhci-pci.inc', '        mov     [rcx], edx\n        mov     edx, XHCI_BIOS_OWNED',
         '''        mov     [rcx], edx
        and     dword [rcx], not XHCI_BIOS_OWNED ; firmware releases on request
        mov     edx, XHCI_BIOS_OWNED'''),
        ('drivers/usb/xhci-data.inc', 'xhci_tsc_hz:',
         '''test_usb_legacy dd XHCI_LEGACY_ID or XHCI_BIOS_OWNED, 0
xhci_tsc_hz:'''),
        ('drivers/input/i8042-runtime.inc', 'input_ps2_probe:\n        input_enter',
         '''input_ps2_probe:
        test    dword [test_usb_legacy], XHCI_BIOS_OWNED
        jz      .test_physical
        mov     eax, INPUT_PS2_KBD or INPUT_PS2_MOUSE
        ret
.test_physical:
        input_enter'''),
    ])


def check_legacy_handoff(art, bin_dir):
    fixture = legacy_handoff_fixture(art, bin_dir)
    messages = boot(art, fixture, ps2=False, exercise=exercise_hid)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK', records=USB_RECORDS)
    print('PASS: xHCI takes ownership before probing firmware-emulated PS/2 input')


def check_root_power(art, bin_dir):
    # QEMU starts with PORTSC.PP set and doesn't advertise PPC. Clear its
    # real PP bits and advertise PPC to exercise the driver's power writes.
    # Present an Intel PCI ID to cover the reset guard on the same boot.
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('drivers/usb/xhci.asm', '        mov     [xhci_host_id], eax',
         '        mov     dword [xhci_host_id], 0xa36d8086'),
        ('drivers/usb/xhci.asm', '        call    xhci_delay_ms\n.wait_reset:',
         '''        call    xhci_delay_ms
        mov     byte [xhci_ports_ppc], 0xff
.wait_reset:
        cmp     byte [xhci_ports_ppc], 0xff
        jne     .restore
        mov     byte [xhci_ports_ppc], 0'''),
        ('drivers/usb/xhci-enumeration.inc',
         '        test    dword [rax + XHCI_HCCPARAMS1], XHCI_CAP_PPC\n        jz      .settle',
         '''        xor     ecx, ecx
.test_power_off:
        mov     rdx, rcx
        shl     rdx, 4
        mov     eax, [r12 + rdx]
        and     eax, XHCI_PORT_INDICATOR
        mov     [r12 + rdx], eax
        test    dword [r12 + rdx], XHCI_PORT_POWER
        jnz     .test_power_failed
        inc     ecx
        cmp     ecx, r13d
        jb      .test_power_off
        jmp     .test_power_ok
.test_power_failed:
        mov     eax, -1
        jmp     .out
.test_power_ok:'''),
    ])
    messages = boot(art, fixture, ps2=False, exercise=exercise_hid)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK', records=USB_RECORDS)
    ports = [line for line in messages if line.startswith('K64-USB-PORTS ')]
    if ports != ['K64-USB-PORTS total=08 pp=08 conn=04 oc=00 ppc=1']:
        raise ValueError(f'root ports were not powered after reset: {ports}')
    if not any('id=8086:A36D stage=08' in line for line in messages):
        raise ValueError('Intel xHCI did not finish initialization')
    print('PASS: Intel reset guard runs and all QEMU root-port PP bits are restored')


def select_mouse(case, name):
    monitor = hardware['monitor']
    table = monitor(case, 'info mice')
    for line in table.splitlines():
        match = re.search(r'Mouse #(\d+):', line)
        if match and re.search(name, line, re.IGNORECASE):
            monitor(case, f'mouse_set {match[1]}')
            return
    raise ValueError(f'missing QEMU mouse {name}: {table!r}')


def exercise_coexistence(case, messages):
    if 'K64-USB-HID-OK' not in messages:
        raise ValueError('missing USB HID initialization alongside PS/2')
    select_mouse(case, r'(?:USB|HID) Mouse')
    open_tinypad_with_pointer(case)
    select_mouse(case, 'PS/2 Mouse')
    crop = hardware['crop']
    before = crop((case / 'hid-tinypad.ppm').read_bytes(), 34, 92, 12, 18)
    hardware['monitor'](case, 'mouse_move 48 0')
    hardware['wait_frame'](case, 'ps2-mouse-moved',
                           lambda frame: crop(frame, 34, 92, 12, 18) != before)
    print('PASS: USB mouse remains usable when a physical PS/2 mouse also probes successfully')


def check_diagnostic_display(art, bin_dir):
    prefix = 'USB-DIAG 1B36:000D S=08 PP=08/08 C=04 OC=00 HID=02 PS2=03 RX='
    font = (REPO / 'kernel/desktop/assets/classic-font.raw').read_bytes()

    def pixel_text(label):
        return b''.join(
            b'\xff\xff\xff' if c < 5 and font[ord(ch) * 9 + r] & (1 << c)
            else bytes.fromhex('36455b')
            for r in range(9) for ch in label for c in range(6)
        )

    initial = pixel_text(prefix + '0'), pixel_text(prefix + '1')

    def crop_status(frame):
        return hardware['crop'](frame, 334, 48, (len(prefix) + 1) * 6, 9)

    with hardware['machine'](art, bin_dir, RAMDISK, devices=DEVICES):
        hardware['wait_frame'](art, 'diagnostic-initial', lambda f: crop_status(f) in initial)
        select_mouse(art, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(art)
        hardware['wait_frame'](art, 'diagnostic-status', lambda f: crop_status(f) == initial[1])
    print('PASS: no-serial USB-DIAG row is visible with healthy PS/2 and actual USB reports')


def check(art, bin_dir):
    messages = boot(art / 'xhci', bin_dir, ps2=False, exercise=exercise_hid)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK', records=USB_RECORDS)
    print('PASS: xHCI command round-trips and USB 2/3 device descriptor enumeration')
    check_legacy_handoff(art / 'legacy-handoff', bin_dir)
    check_root_power(art / 'root-power', bin_dir)

    messages = boot(art / 'tablet', bin_dir, ps2=False, exercise=exercise_tablet,
                    tablet_only=True)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK',
           records=[entry for entry in USB_RECORDS if 'port=06' not in entry])

    numbered = art / 'numbered-tablet'
    fixture = numbered_tablet_fixture(numbered, bin_dir)
    messages = boot(numbered, fixture, ps2=False, tablet_only=True,
                    exercise=lambda case, log: exercise_tablet(case, log, numbered=True))
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK',
           records=[entry for entry in USB_RECORDS if 'port=06' not in entry])

    for tool, touch in (('pen', False), ('touchscreen', True)):
        case = art / tool
        fixture = digitizer_fixture(case, bin_dir, touch=touch)
        messages = boot(case, fixture, ps2=False, tablet_only=True,
                        exercise=lambda path, log: exercise_tablet(path, log, digitizer=tool))
        expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK',
               records=[entry for entry in USB_RECORDS if 'port=06' not in entry])

    messages = boot(art / 'ps2', bin_dir, ps2=True, exercise=exercise_coexistence)
    expect(messages, 'K64-INPUT-OK', 'K64-XHCI-OK', records=USB_RECORDS)

    failure = art / 'err'
    fixture = hardware['fixture_kernel'](failure, bin_dir, [
        ('drivers/platform/pit-calibration.inc', 'mov     [rcx + rdx*8], rax',
         'shr     rax, 1\n        mov     [rcx + rdx*8], rax'),
        ('drivers/usb/xhci.asm', 'XHCI_TRB_NOP shl 10',
         'XHCI_TRB_DISABLE shl 10'),
    ])
    messages = boot(failure, fixture, ps2=False)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-UNAVAILABLE')
    if not any(line.startswith('K64-USB-HOST ') and 'stage=06' in line for line in messages):
        raise ValueError('the xHCI failure did not identify the command-ring stage')
    if 'K64-IRQ-OK' not in messages:
        raise ValueError('missing IRQ bring-up with half-rate calibration fixture')
    print('PASS: the IRQ and desktop paths survive a non-nominal rate and xHCI command error')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument('--root-power-only', action='store_true')
    modes.add_argument('--diagnostic-only', action='store_true')
    options = parser.parse_args()
    test = check
    if options.root_power_only:
        test = check_root_power
    elif options.diagnostic_only:
        test = check_diagnostic_display
    test(options.art_dir.resolve(), options.bin_dir.resolve())
