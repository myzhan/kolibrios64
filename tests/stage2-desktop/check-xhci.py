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
    'usb-kbd,id=hidkbd,bus=xhci.0,port=1,usb_version=1',
    'usb-mouse,id=hidmouse,bus=xhci.0,port=2',
    'usb-tablet,id=hidtablet,bus=xhci.0,port=3',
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


def boot(case, bin_dir, *, ps2, exercise=None, tablet_only=False, devices=DEVICES):
    serial = case / 'serial.log'
    controller = 'on' if ps2 else 'off'
    classic = (REPO / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    offset = (200 * 1024 + 10) * 4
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
    select_mouse(case, r'(?:USB|HID) Mouse')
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
    monitor(case, 'device_del hidtablet')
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


def check_hid_recovery(case, bin_dir):
    # Inject completion errors on live IN rings. Stop Endpoint puts the
    # real QEMU context in Stopped state before Set TR Dequeue Pointer.
    driver = 'drivers/usb/xhci-hid.inc'
    recovery = 'drivers/usb/xhci-hid-recovery.inc'
    fixture = hardware['fixture_kernel'](case, bin_dir, [
        ('drivers/usb/hid-boot-keys.inc', '        call    xhci_control_submit',
         '''        bts     rcx,15              ; unsupported LED request stalls EP0
        call    xhci_control_submit'''),
        (driver, 'xhci_dispatch_event:\n        input_enter',
         '''test_ep0_msg db 'K64-TEST-LED-RECOVERED',13,10,0
test_mouse_fault db 0
xhci_dispatch_event:
        input_enter'''),
        (driver, '        cmp     eax, XHCI_TRB_SHORT\n        je      .packet',
         '''        cmp     eax, XHCI_TRB_SHORT
        je      .test_packet'''),
        (driver, '        cmp     eax, XHCI_TRB_SUCCESS\n        je      .packet',
         '''        cmp     eax, XHCI_TRB_SUCCESS
        jne     .test_short
.test_packet:
        imul    ecx,edi,4096
        lea     rdx,[xhci_hid_pages+XHCI_HID_REPORT]
        add     rdx,rcx
        cmp     edi,XHCI_KEYBOARD_LIMIT
        jae     .test_mouse
        cmp     byte [rdx+2],7          ; keyboard rejects halt removal
        jne     .test_a
        mov     eax,XHCI_TRB_STALL
        jmp     .test_short
.test_a:
        cmp     byte [rdx+2],4          ; lose the A press while Shift is held
        jne     .packet
        mov     eax,XHCI_TRB_TRANSACTION_ERROR
        jmp     .test_short
.test_mouse:
        cmp     byte [test_mouse_fault],0
        jne     .test_repeat
        inc     byte [test_mouse_fault]
        mov     eax,XHCI_TRB_STALL
        jmp     .test_short
.test_repeat:
        test    byte [rdx],6
        jnz     .test_fail
        cmp     byte [test_mouse_fault],2
        jne     .packet
.test_fail:
        mov     byte [test_mouse_fault],2
        mov     eax,XHCI_TRB_TRANSACTION_ERROR
.test_short:'''),
        (recovery, '        call    xhci_hid_repair_control\n        jmp     .out',
         '''        call    xhci_hid_repair_control
        test    eax,eax
        jnz     .out
        lea     rcx,[test_ep0_msg]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        jmp     .out'''),
        # QEMU HID rejects CLEAR_FEATURE on an endpoint with an injected
        # fault. Verify its setup, then use SET_IDLE for a successful status
        # stage on the mouse. The keyboard takes the actual rejection path.
        (recovery, '        call    xhci_control_request_optional',
         '''        mov     rax,0x008100000102
        cmp     rcx,rax
        jne     .test_wrong_endpoint
        cmp     r15d,2
        jne     .test_send
        mov     ecx,0x0a21
        jmp     .test_send
.test_wrong_endpoint:
        mov     ecx,0xff21
.test_send:
        call    xhci_control_request_optional'''),
        (recovery, '        imul    eax,[r14+HID_CTL_STRIDE]',
         '''        mov     r8d,ebx
        or      r8d,XHCI_TRB_STOP_EP shl 10
        xor     ecx,ecx
        xor     edx,edx
        call    xhci_command
        test    eax,eax
        jnz     .failed
        mov     eax,[r12+XHCI_HID_DCI]
        imul    eax,[r14+HID_CTL_STRIDE]'''),
    ])
    serial = case / 'serial.log'
    monitor = hardware['monitor']

    def wait(label, marker, count=1):
        hardware['wait_frame'](case, label, lambda _: serial.exists() and
                               serial.read_text().count(marker) == count)

    with hardware['machine'](case, fixture, RAMDISK, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=DEVICES[:3]):
        wait('led-recovered', 'K64-TEST-LED-RECOVERED')
        select_mouse(case, r'(?:USB|HID) Mouse')
        monitor(case, 'mouse_move 1 0')
        wait('mouse-rearmed', 'cc=06 rearm=1')
        open_tinypad_with_pointer(case)
        monitor(case, 'sendkey shift-a 120')
        wait('keyboard-rearmed', 'cc=04 rearm=1')
        time.sleep(.2)
        monitor(case, 'sendkey b 35')
        hardware['text'](case, 'no-held-shift', 206, 269, 'b', 'e9edf2', '263b4c', rows=14)
        monitor(case, 'mouse_button 2')
        wait('retry-once', 'cc=04 rearm=1', 2)
        monitor(case, 'mouse_button 0')
        wait('retry-exhausted', 'cc=04 rearm=0')
        monitor(case, 'sendkey c 35')
        hardware['text'](case, 'keyboard-still-live', 206, 269, 'bc', 'e9edf2', '263b4c', rows=14)
        monitor(case, 'sendkey d 35')
        wait('halt-clear-rejected', 'cc=06 rearm=0')
        monitor(case, 'device_del hidkbd')
        wait('removed', 'K64-USB-SLOT-RELEASED')
        monitor(case, 'device_add usb-kbd,id=replacement,bus=xhci.0,port=1,usb_version=1')
        wait('replacement-ready', 'K64-TEST-LED-RECOVERED', 2)
        monitor(case, 'sendkey e 35')
        hardware['text'](case, 'replug', 206, 269, 'bce', 'e9edf2', '263b4c', rows=14)
        if serial.read_text().count('K64-HID-RECOVERY') != 5:
            raise ValueError('unexpected number of recovery attempts')
    print('PASS: LED EP0 recovery, mouse and keyboard rearm, bounded consecutive failures')


def check_receiver(case, bin_dir):
    # QEMU has one real keyboard IN endpoint. Advertise two siblings on
    # its slot. Keep QEMU's EP0 and remap class requests only at submission.
    driver = 'drivers/usb/xhci-hid.inc'
    fixture = hardware['fixture_kernel'](case, bin_dir, [
        (driver, 'xhci_hid_candidates_read:\n        input_enter',
         '''test_receiver db 0
test_receiver_led db 'K64-RECEIVER-LED-'
test_receiver_iface db '0-'
test_receiver_mask db '0',13,10,0
xhci_hid_candidates_read:
        input_enter
        cmp     word [xhci_descriptor+15],0x0101
        jne     .plain
        cmp     byte [test_receiver],0
        jne     .plain
        inc     byte [test_receiver]
        mov     word [xhci_descriptor+2],84
        mov     byte [xhci_descriptor+4],3
        lea     rsi,[xhci_descriptor+9]
        lea     rdi,[xhci_descriptor+34]
        mov     ecx,50
        rep movsb
        mov     byte [xhci_descriptor+36],1
        mov     byte [xhci_descriptor+54],0x82
        mov     byte [xhci_descriptor+61],2
        mov     word [xhci_descriptor+65],0
        mov     byte [xhci_descriptor+79],0x83
.plain:'''),
        (driver, '        or      rcx,0x22000681          ; interface GET_DESCRIPTOR(report)',
         '''        or      rcx,0x22000681
        btr     rcx,33'''),
        (driver, '        call    xhci_control_request_optional',
         '''        btr     rcx,32
        call    xhci_control_request_optional'''),
        ('drivers/usb/hid-boot-keys.inc', '        call    xhci_control_submit',
         '''        btr     rcx,32
        btr     rcx,33
        call    xhci_control_submit'''),
        ('drivers/usb/hid-boot-keys.inc', '        mov     [r12+KBD_LED_SENT],al\n.out:',
         '''        mov     [r12+KBD_LED_SENT],al
        add     al,'0'
        mov     [test_receiver_mask],al
        mov     al,[r12+KBD_IFACE]
        add     al,'0'
        mov     [test_receiver_iface],al
        lea     rcx,[test_receiver_led]
        mov     edx,CPU_PUTS_MAX
        jmp     cpu_com1_puts
.out:'''),
        (driver, '        mov     [rax + rdx*4], ecx\n        ret',
         '''        cmp     ecx,3
        jne     .synthetic
        mov     [rax + rdx*4], ecx
.synthetic:
        ret'''),
        (driver, '        call    xhci_boot_keyboard\n        jmp     .resubmit',
         '''        cmp     byte [rcx+2],5
        jne     .real
        ; Inject Shift via the report-only sibling's actual pending TRB.
        mov     rsi,rcx
        mov     qword [xhci_hid_pages+8192+XHCI_HID_REPORT],2
        mov     rdx,[xhci_hid_endpoints+2*XHCI_HID_ENDPOINT_SIZE+XHCI_HID_PENDING]
        mov     r9d,[r12+XHCI_HID_SLOT]
        shl     r9d,24
        or      r9d,(7 shl 16) or (XHCI_TRB_TRANSFER shl 10)
        mov     r8d,XHCI_TRB_SUCCESS shl 24
        call    xhci_dispatch_event
        mov     rcx,rsi
.real:
        call    xhci_boot_keyboard
        jmp     .resubmit'''),
    ])
    serial = case / 'serial.log'
    monitor = hardware['monitor']

    def wait_led(mask, count):
        def ready(_):
            interfaces = re.findall(rf'K64-RECEIVER-LED-(\d)-{mask}', serial.read_text())
            return interfaces == ['0', '1', '2'] * count
        hardware['wait_frame'](case, f'led-{mask}-{count}', ready)

    with hardware['machine'](case, fixture, RAMDISK, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=DEVICES[:3]):
        hardware['wait_frame'](case, 'desktop', lambda _: serial.is_file() and
                               'K64-FOUNDATION-OK' in serial.read_text())
        wait_led(0, 1)
        open_tinypad_with_pointer(case)
        monitor(case, 'sendkey caps_lock 35')
        wait_led(2, 1)
        monitor(case, 'sendkey caps_lock 35')
        wait_led(0, 2)
        monitor(case, 'sendkey b 35')
        hardware['text'](case, 'shared', 206, 269, 'B', 'e9edf2', '263b4c', rows=14)
        monitor(case, 'device_del hidkbd')
        hardware['wait_frame'](case, 'removed', lambda _: 'K64-USB-SLOT-RELEASED' in serial.read_text())
        monitor(case, 'device_add usb-kbd,id=newkbd,bus=xhci.0,port=1,usb_version=1')
        hardware['wait_frame'](case, 'replacement', lambda _:
                               serial.read_text().count('K64-RECEIVER-LED-0-0') == 3)
        monitor(case, 'sendkey c 35')
        hardware['text'](case, 'released', 206, 269, 'Bc', 'e9edf2', '263b4c', rows=14)
    print('PASS: two Boot keyboards and a report keyboard share EP0, input and retirement')


def check_keyboard_media(case, bin_dir):
    # Right Ctrl and Right Shift in QEMU's packet represent Next Track
    # and Volume Up. Both share an interrupt report with the letter keys.
    driver = 'drivers/usb/xhci-hid.inc'
    fixture = hardware['fixture_kernel'](case, bin_dir, [
        # On refresh put Tinypad in the popup's layer. Repainting the
        # focused client alone would cover the existing volume indicator.
        ('desktop/volume-hotkey.inc', '        call    app_window_stack_front',
         '''        mov     rax,[app_window_front]
        test    rax,rax
        jz      .no_editor
        mov     byte [rax+window_layer],WINDOW_LAYER_TOP
.no_editor:
        call    app_window_stack_front'''),
        (driver, '        lea     rsi,[xhci_descriptor]\n        call    xhci_mouse_report_layout',
         '''        cmp     edi,XHCI_KEYBOARD_LIMIT
        lea     rsi,[xhci_descriptor]
        jae     .ordinary
        lea     rsi,[test_combo]
        mov     ecx,test_combo_end-test_combo
.ordinary:
        call    xhci_mouse_report_layout'''),
        (driver, 'xhci_hid_optional:\n        sub     rsp, 40',
         '''test_combo:
        db 5,1,9,6,0xa1,1,5,7,0x19,0xe0,0x29,0xe3,0x15,0,0x25,1
        db 0x75,1,0x95,4,0x81,2,5,12,9,0xb5,9,0xe9,0x95,2,0x81,2
        db 0x95,10,0x81,3,5,7,0x19,0,0x29,101,0x25,101,0x75,8,0x95,6,0x81,0
        db 5,8,0x19,1,0x29,5,0x25,1,0x75,1,0x95,5,0x91,2,0x95,3,0x91,3,0xc0
test_combo_end:
test_combo_attempt db 0
xhci_hid_optional:
        sub     rsp, 40
        cmp     cx,USB_SET_IDLE
        je      .ordinary
        test    edi,edi
        jnz     .ordinary
        bt      rcx,16
        jnc     .boot
        inc     byte [test_combo_attempt]
        cmp     byte [test_combo_attempt],1
        je      .ordinary
        jmp     .stall
.boot:
        cmp     byte [test_combo_attempt],3
        jne     .ordinary
.stall:
        bts     rcx,15
.ordinary:'''),
        ('drivers/usb/hid-consumer.inc', '        call    xhci_emit_key',
         '''        mov     [rsp+32],edx
        lea     rcx,[.down]
        cmp     edx,INPUT_RAW_E0_FLAG or 0x19
        je      .mark
        lea     rcx,[.up]
        cmp     edx,INPUT_RAW_E0_FLAG or INPUT_SCANCODE_BREAK or 0x19
        jne     .send
.mark:
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        jmp     .send
.down db 'K64-COMBO-DOWN',13,10,0
.up db 'K64-COMBO-UP',13,10,0
.send:
        mov     edx,[rsp+32]
        call    xhci_emit_key'''),
    ])
    serial = case/'serial.log'
    monitor = hardware['monitor']
    with hardware['machine'](case, fixture, RAMDISK, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=DEVICES[:3]):
        hardware['wait_frame'](case, 'desktop', lambda _: serial.is_file() and
                               'K64-FOUNDATION-OK' in serial.read_text())
        select_mouse(case, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(case)
        volume = runpy.run_path(str(Path(__file__).with_name('check-volume.py')))
        ui = volume['desktop']['Desktop'](case)
        # A new popup and a refresh of the same popup must both leave
        # queued letters and subsequent keyboard input with Tinypad.
        for level, text in ((6, 'x'), (7, 'xy')):
            monitor(case, f'sendkey shift_r-{text[-1]} 80')
            volume['check_volume'](ui, level)
            hardware['text'](case, f'volume-{level}', 206, 269, text, 'e9edf2', '263b4c', rows=14)
        monitor(case, 'sendkey z 35')
        hardware['text'](case, 'focus-kept', 206, 269, 'xyz', 'e9edf2', '263b4c', rows=14)
        volume['check_volume'](ui, 7)
        for i, text in enumerate(('xyza', 'xyzaB', 'xyzaBc')):
            if i:
                monitor(case, 'device_del hidkbd')
                hardware['wait_frame'](case, f'released-{i}', lambda _:
                                       serial.read_text().count('K64-USB-SLOT-RELEASED') == i)
                monitor(case, 'device_add ' + DEVICES[1])
                hardware['wait_frame'](case, f'rebound-{i}', lambda _:
                                       serial.read_text().count(USB_RECORDS[1]) == i + 1)
            modifier = 'shift_r' if i == 1 else 'ctrl_r'
            monitor(case, f'sendkey {modifier}-{text[-1].lower()} 80')
            hardware['text'](case, f'combo-{i}', 206, 269, text, 'e9edf2', '263b4c', rows=14)
            time.sleep(.2)
            events = re.findall('K64-COMBO-(DOWN|UP)', serial.read_text())
            if events != ['DOWN', 'UP'] * (1 + (i == 2)):
                raise ValueError(f'unexpected keyboard media transitions {events}')
    print('PASS: volume popup preserves typed letters, embedded media keys, Boot fallback and default report after two stalls')


def check_pointer_receiver(case, bin_dir):
    # One real Boot mouse interface plus a second report-only interface
    # with two full pointer applications plus an independent side-button bank.
    driver = 'drivers/usb/xhci-hid.inc'
    fixture = hardware['fixture_kernel'](case, bin_dir, [
        (driver, 'xhci_hid_candidates_read:\n        input_enter',
         '''test_sibling_descriptor:
        repeat 2
        db 5,1,9,2,0xa1,1,0x85,%,5,9,0x19,1,0x29,8,0x15,0,0x25,1,0x75,1,0x95,8,0x81,2
        db 5,1,9,0x30,9,0x31,0x15,0x81,0x25,127,0x75,8,0x95,2,0x81,6
        if %=2
        ; The second mouse also has two 4-bit selectors on ID 3.
        ; Usages are buttons 2,3,5,7,8 in descriptor order.
        db 0x85,3,5,9,0x19,2,0x29,3,9,5,0x19,7,0x29,8
        db 0x15,1,0x25,5,0x75,4,0x95,2,0x81,0x40
        end if
        db 0xc0
        end repeat
        db 5,1,9,2,0xa1,1,0x85,4,5,9,0x19,1,0x29,8,0x15,0,0x25,1,0x75,1,0x95,8,0x81,2,0xc0
test_sibling_end:
test_sibling_done db 0
test_sibling_ok db 'K64-POINTER-SIBLINGS',13,10,0
test_sibling_clear db 'K64-POINTER-CLEAR',13,10,0
xhci_hid_candidates_read:
        input_enter
        cmp     word [xhci_descriptor+15],0x0201
        jne     .plain
        mov     word [xhci_descriptor+2],59
        mov     byte [xhci_descriptor+4],2
        lea     rsi,[xhci_descriptor+9]
        lea     rdi,[xhci_descriptor+34]
        mov     ecx,25
        rep movsb
        mov     byte [xhci_descriptor+36],1
        mov     word [xhci_descriptor+40],0
        mov     byte [xhci_descriptor+54],0x82
        mov     word [xhci_descriptor+56],4
.plain:'''),
        (driver,'        call    xhci_control_request_optional',
         '        btr     rcx,32\n        call    xhci_control_request_optional'),
        (driver,'        or      rcx,0x22000681          ; interface GET_DESCRIPTOR(report)',
         '        or      rcx,0x22000681\n        btr     rcx,32'),
        (driver,'        lea     rsi,[xhci_descriptor]\n        call    xhci_mouse_report_layout',
         '''        cmp     dword [rsi+XHCI_CAND_IFACE],1
        lea     rsi,[xhci_descriptor]
        jne     .ordinary
        lea     rsi,[test_sibling_descriptor]
        mov     ecx,test_sibling_end-test_sibling_descriptor
.ordinary:
        call    xhci_mouse_report_layout'''),
        (driver, '        mov     [rax + rdx*4], ecx\n        ret',
         '''        cmp     ecx,5
        je      .synthetic
        mov     [rax + rdx*4], ecx
.synthetic:
        ret'''),
        (driver, '.resubmit:\n        call    xhci_hid_submit',
         '''.resubmit:
        cmp     edi,XHCI_KEYBOARD_LIMIT
        jne     .submit
        cmp     dword [r12+XHCI_HID_BUTTONS],1
        jne     .submit
        cmp     byte [test_sibling_done],0
        jne     .submit
        inc     byte [test_sibling_done]
        ; Check the aggregate after every completion on the other DCI.
        lea     rsi,[.reports]
.inject:
        movzx   eax,word [rsi]
        mov     dword [xhci_hid_pages+(XHCI_KEYBOARD_LIMIT+1)*4096+XHCI_HID_REPORT],eax
        mov     rdx,[r12+XHCI_HID_ENDPOINT_SIZE+XHCI_HID_PENDING]
        mov     r9d,[r12+XHCI_HID_SLOT]
        shl     r9d,24
        or      r9d,(5 shl 16) or (XHCI_TRB_TRANSFER shl 10)
        mov     r8d,XHCI_TRB_SUCCESS shl 24
        call    xhci_dispatch_event
        movzx   eax,byte [rsi+2]
        cmp     [input_usb_pointer_buttons],eax
        jne     .submit
        add     rsi,3
        cmp     byte [rsi],0
        jne     .inject
        lea     rcx,[test_sibling_ok]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        jmp     .submit
.reports db 1,2,3, 2,6,7, 1,0,7, 3,0x31,23, 2,0,19, 3,0x54,193, 3,0,1, 1,8,9, 4,24,25, 1,0,25, 4,8,9, 0
.submit:
        call    xhci_hid_submit'''),
        (driver,'        call    xhci_pointer_relative\n.out:',
         '''        call    xhci_pointer_relative
        cmp     dword [input_usb_pointer_buttons],0
        jne     .out
        test    byte [input_usb_devices],2
        jnz     .out
        lea     rcx,[test_sibling_clear]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
.out:'''),
    ])
    serial = case / 'serial.log'
    with hardware['machine'](case, fixture, RAMDISK, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=(DEVICES[0], DEVICES[2])):
        def wait(marker):
            hardware['wait_frame'](case, marker, lambda _: serial.is_file() and
                                   marker in serial.read_text())
        wait('K64-FOUNDATION-OK')
        select_mouse(case, r'(?:USB|HID) Mouse')
        hardware['monitor'](case, 'mouse_button 1')
        wait('K64-POINTER-SIBLINGS')
        hardware['monitor'](case, 'device_del hidmouse')
        wait('K64-POINTER-CLEAR')
        wait('K64-USB-SLOT-RELEASED')
    print('PASS: independent pointer interfaces, overlapping report buttons and slot removal')


def check_shared_hid(case, bin_dir):
    # QEMU supplies a real keyboard interrupt pipe. Model a receiver with
    # a keyboard and two mice in the same unnumbered eight-byte report.
    # Each mouse carries two buttons and two signed five-bit deltas.
    driver = 'drivers/usb/xhci-hid.inc'
    fixture = hardware['fixture_kernel'](case, bin_dir, [
        (driver, 'xhci_hid_candidates_read:\n        input_enter',
         '''test_receiver_count db 0
test_receiver:
        db 5,1,9,6,0xa1,1,5,7,0x19,0xe0,0x29,0xe7,0x15,0,0x25,1
        db 0x75,1,0x95,8,0x81,2,0x81,3
        db 0x19,0,0x29,101,0x25,101,0x75,8,0x95,3,0x81,0
        db 5,8,0x19,1,0x29,5,0x25,1,0x75,1,0x95,5,0x91,2,0x95,3,0x91,3,0xc0
        repeat 2
                db 5,1,9,2,0xa1,1,5,9,9,4,9,5,0x15,0,0x25,1,0x75,1,0x95,2,0x81,2
                db 5,1,9,0x30,9,0x31,0x15,0xf0,0x25,15,0x75,5,0x95,2,0x81,6,0xc0
        end repeat
test_receiver_end:
xhci_hid_candidates_read:
        input_enter
        cmp     word [xhci_descriptor+15],0x0101
        jne     .ordinary
        inc     byte [test_receiver_count]
        cmp     byte [test_receiver_count],2
        jne     .ordinary
        mov     word [xhci_descriptor+15],0
.ordinary:'''),
        (driver, '        lea     rsi,[xhci_descriptor]\n        call    xhci_mouse_report_layout',
         '''        lea     rsi,[xhci_descriptor]
        cmp     edi,XHCI_KEYBOARD_LIMIT
        jb      .receiver
        cmp     byte [test_receiver_count],2
        jne     .original
.receiver:
        lea     rsi,[test_receiver]
        mov     ecx,test_receiver_end-test_receiver
.original:
        call    xhci_mouse_report_layout'''),
        (driver, '        test    dword [r12+XHCI_HID_LAYOUT],2',
         '''        cmp     dword [r12+XHCI_HID_LAYOUT],5
        jne     .unchanged
        cmp     byte [rcx+2],4           ; A holds button 4 and button 5
        jne     .unchanged
        mov     word [rcx+5],0xa005       ; dx=1 in first mouse, dx=2 in second
.unchanged:
        test    dword [r12+XHCI_HID_LAYOUT],2'''),
        (driver, '        call    xhci_pointer_report\n        jmp     .resubmit',
         '''        call    xhci_pointer_report
        cmp     dword [r12+XHCI_HID_LAYOUT],5
        jne     .resubmit
        cmp     dword [input_usb_pointer_buttons],24
        jne     .resubmit
        lea     rcx,[.button]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        jmp     .resubmit
.button db 'K64-RECEIVER-BUTTON',13,10,0'''),
        (driver, '        call    xhci_pointer_relative\n.out:',
         '''        call    xhci_pointer_relative
        cmp     dword [input_usb_pointer_buttons],0
        jne     .out
        cmp     byte [input_usb_devices],2
        jne     .out
        lea     rcx,[.released]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        jmp     .out
.released db 'K64-RECEIVER-RELEASE',13,10,0
.out:'''),
        ('drivers/usb/hid-boot-keys.inc','        mov     [r12+KBD_LED_SENT],al\n.out:',
         '''        mov     [r12+KBD_LED_SENT],al
        cmp     dword [r12+XHCI_HID_LAYOUT],5
        jne     .out
        lea     rcx,[.led_ok]
        mov     edx,CPU_PUTS_MAX
        jmp     cpu_com1_puts
.led_ok db 'K64-RECEIVER-LED',13,10,0
.out:'''),
    ])
    serial = case / 'serial.log'
    monitor = hardware['monitor']
    with hardware['machine'](case, fixture, RAMDISK, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=DEVICES[:3]):
        hardware['wait_frame'](case, 'desktop', lambda _: serial.is_file() and
                               'K64-FOUNDATION-OK' in serial.read_text())
        select_mouse(case, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(case)
        for i in (1, 2):
            if i == 2:
                monitor(case, 'device_add ' + DEVICES[1])
            def marker(name, count=i):
                hardware['wait_frame'](case, f'{name}-{count}', lambda _:
                                       serial.read_text().count('K64-RECEIVER-' + name) >= count)
            marker('LED')
            monitor(case, 'sendkey a 5000')
            marker('BUTTON')
            hardware['text'](case, f'typed-{i}', 206, 269, 'a' * i, 'e9edf2', '263b4c', rows=14)
            monitor(case, 'device_del hidkbd')
            marker('RELEASE')
            hardware['wait_frame'](case, f'retired-{i}', lambda _:
                                   serial.read_text().count('K64-USB-SLOT-RELEASED') == i)
    print('PASS: shared keyboard and two packed pointer collections, LED output and unplug in both HID banks')


def check_report_keyboard(case, bin_dir):
    # First use QEMU's actual keyboard report descriptor on a non-Boot
    # interface. On hotplug, force SET_PROTOCOL(Boot) to stall on EP0.
    driver = 'drivers/usb/xhci-hid.inc'
    fixture = hardware['fixture_kernel'](case, bin_dir, [
        (driver, 'xhci_hid_candidates_read:\n        input_enter',
         '''test_kbd_mode db 0
test_kbd_report db 'K64-TEST-KBD-REPORT',13,10,0
test_kbd_stall db 'K64-TEST-KBD-STALL',13,10,0
xhci_hid_candidates_read:
        input_enter
        cmp     word [xhci_descriptor+15],0x0101
        jne     .ordinary
        cmp     byte [test_kbd_mode],0
        jne     .ordinary
        mov     word [xhci_descriptor+15],0
        mov     byte [test_kbd_mode],1
.ordinary:'''),
        (driver, 'xhci_hid_optional:\n        sub     rsp, 40',
         '''xhci_hid_optional:
        sub     rsp, 40
        cmp     cx,USB_SET_IDLE
        je      .normal
        test    edi,edi
        jnz     .normal
        bts     rcx,15
.normal:'''),
        ('drivers/usb/hid-boot-keys.inc', '        mov     [r12+KBD_LED_SENT],al\n.out:',
         '''        mov     [r12+KBD_LED_SENT],al
        add     al,'0'
        mov     [.test_report_led_value],al
        lea     rcx,[.test_report_led]
        mov     edx,CPU_PUTS_MAX
        jmp     cpu_com1_puts
.test_report_led db 'K64-TEST-REPORT-LED-'
.test_report_led_value db '0',13,10,0
.out:'''),
        (driver, '        mov     [r12 + XHCI_HID_LAYOUT], eax',
         '''        mov     [r12 + XHCI_HID_LAYOUT], eax
        test    eax,4
        jz      .unrelated
        lea     rcx,[test_kbd_report]
        cmp     dword [rsi+XHCI_CAND_REPORT_ONLY],0
        jne     .mark
        lea     rcx,[test_kbd_stall]
.mark:
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
.unrelated:'''),
    ])
    serial = case / 'serial.log'
    monitor = hardware['monitor']
    with hardware['machine'](case, fixture, RAMDISK, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=DEVICES[:3]):
        hardware['wait_frame'](case, 'desktop', lambda _: serial.is_file() and
                               'K64-FOUNDATION-OK' in serial.read_text())
        if 'K64-TEST-KBD-REPORT' not in serial.read_text():
            raise ValueError('report-only keyboard did not bind')
        select_mouse(case, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(case)
        for value, count in ((0, 1), (2, 1), (0, 2)):
            if value or count == 2:
                monitor(case, 'sendkey caps_lock 35')
            hardware['wait_frame'](case, f'keyboard-led-{value}-{count}', lambda _:
                                   serial.read_text().count(f'K64-TEST-REPORT-LED-{value}') == count)
        for key in ('shift-a', 'c', 'left', 'b', 'end'):
            monitor(case, f'sendkey {key} 35')
            time.sleep(.10)
        hardware['text'](case, 'report-keys', 206, 269, 'Abc', 'e9edf2', '263b4c', rows=14)
        monitor(case, 'sendkey shift-d 5000')
        hardware['text'](case, 'held', 206, 269, 'AbcD', 'e9edf2', '263b4c', rows=14)
        monitor(case, 'device_del hidkbd')
        hardware['wait_frame'](case, 'retired', lambda _: 'K64-USB-SLOT-RELEASED' in serial.read_text())
        monitor(case, 'device_add usb-kbd,id=replug,bus=xhci.0,port=1,usb_version=1')
        hardware['wait_frame'](case, 'fallback', lambda _:
                               'K64-TEST-KBD-STALL' in serial.read_text() and
                               serial.read_text().count('K64-TEST-REPORT-LED-0') == 3)
        monitor(case, 'sendkey e 35')
        hardware['text'](case, 'after-stall', 206, 269, 'AbcDe', 'e9edf2', '263b4c', rows=14)
    print('PASS: report keyboard input, unplug release and default report after a Boot protocol stall')


def check_nkro(case, bin_dir):
    # Keep the Boot interface and QEMU's real interrupt transfers. Replace
    # the descriptor and convert its A packet to an eight-key bitmap.
    driver = 'drivers/usb/xhci-hid.inc'
    fixture = hardware['fixture_kernel'](case, bin_dir, [
        (driver, '        lea     rsi,[xhci_descriptor]\n        call    xhci_mouse_report_layout',
         '''        cmp     edi,XHCI_KEYBOARD_LIMIT
        lea     rsi,[xhci_descriptor]
        jae     .original
        lea     rsi,[test_bitmap]
        mov     ecx,test_bitmap_end-test_bitmap
.original:
        call    xhci_mouse_report_layout'''),
        (driver, 'xhci_hid_optional:\n        sub     rsp, 40',
         '''test_bitmap:
        db 5,1,9,6,0xa1,1,5,7,0x15,0,0x25,1,0x75,1
        db 0x19,0xe0,0x29,0xe7,0x95,8,0x81,2
        db 0x19,4,0x29,29,0x19,30,0x29,59,0x95,56,0x81,2
        db 5,8,0x19,1,0x29,5,0x95,5,0x91,2,0x95,3,0x91,3,0xc0
test_bitmap_end:
test_attempt db 0
xhci_hid_optional:
        sub     rsp, 40
        cmp     cx,USB_SET_IDLE
        je      .normal
        cmp     edi,XHCI_KEYBOARD_LIMIT
        jae     .normal
        bt      rcx,16
        jnc     .normal
        inc     byte [test_attempt]
        cmp     byte [test_attempt],2
        jne     .normal
        bts     rcx,15                 ; reject Report on reconnection
.normal:'''),
        (driver, '        call    xhci_keyboard_report',
         '''        cmp     edx,8
        jne     .dispatch_bitmap
        cmp     byte [rcx+2],4
        jne     .dispatch_bitmap
        mov     word [rcx+1],0xff
.dispatch_bitmap:
        call    xhci_keyboard_report'''),
        (driver, '        mov     [r12 + XHCI_HID_LAYOUT], eax',
         '''        mov     [r12 + XHCI_HID_LAYOUT], eax
        cmp     edi,XHCI_KEYBOARD_LIMIT
        jae     .not_test
        cmp     byte [test_attempt],2
        jne     .not_test
        test    eax,eax
        jnz     .not_test
        lea     rcx,[.boot_ok]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        jmp     .not_test
.boot_ok db 'K64-NKRO-BOOT',13,10,0
.not_test:'''),
    ])
    serial = case / 'serial.log'
    monitor = hardware['monitor']
    with hardware['machine'](case, fixture, RAMDISK, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=DEVICES[:3]):
        def wait(marker):
            hardware['wait_frame'](case, marker, lambda _: serial.is_file() and
                                   marker in serial.read_text())
        wait('K64-FOUNDATION-OK')
        select_mouse(case, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(case)
        for i in (1, 2):
            monitor(case, 'sendkey a 35')
            hardware['text'](case, f'bitmap-{i}', 206, 269, 'abcdefgh'*i, 'e9edf2', '263b4c', rows=14)
            time.sleep(.15)
        monitor(case, 'device_del hidkbd')
        wait('K64-USB-SLOT-RELEASED')
        monitor(case, 'device_add usb-kbd,id=replug,bus=xhci.0,port=1,usb_version=1')
        wait('K64-NKRO-BOOT')
        monitor(case, 'sendkey a 35')
        hardware['text'](case, 'boot', 206, 269, 'abcdefgh'*2+'a', 'e9edf2', '263b4c', rows=14)
    print('PASS: Boot-capable keyboard negotiates NKRO, releases eight keys, falls back after STALL')


def check_multiple_keyboards(case, bin_dir):
    # QEMU routes sendkey to a single keyboard. On its first B packet,
    # inject a second report on the other live endpoint, then remove that
    # keyboard physically while it still holds Shift.
    fixture = hardware['fixture_kernel'](case, bin_dir, [
        ('drivers/usb/xhci-hid.inc', '        call    xhci_boot_keyboard\n        jmp     .resubmit',
         """        cmp     byte [rcx+2],5
        jne     .test_normal
        cmp     byte [test_second_kbd],0
        jne     .test_normal
        inc     byte [test_second_kbd]
        mov     rsi,rcx
        mov     rbp,r12
        lea     r12,[xhci_hid_endpoints]
        lea     rcx,[test_first_kbd]
        cmp     r12,rbp
        jne     .test_inject
        add     r12,XHCI_HID_ENDPOINT_SIZE
        lea     rcx,[test_next_kbd]
.test_inject:
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        lea     rcx,[test_shift]
        call    xhci_boot_keyboard
        mov     r14,r12
        mov     r12,rbp
        mov     rcx,rsi
        call    xhci_boot_keyboard
        mov     r12,r14
        lea     rcx,[test_shift_b]
        call    xhci_boot_keyboard
        lea     rcx,[test_shift]
        call    xhci_boot_keyboard
        lea     rcx,[test_rollover]
        call    xhci_boot_keyboard
        mov     r12,rbp
        jmp     .resubmit
.test_normal:
        call    xhci_boot_keyboard
        jmp     .resubmit"""),
        ('drivers/usb/xhci-hid.inc', 'xhci_empty_report dq 0',
         """xhci_empty_report dq 0
test_shift dq 2
test_shift_b dq 0x05050002
test_rollover dq 0x0101010101010000
test_first_kbd db 'K64-TEST-HOLDER-1',13,10,0
test_next_kbd db 'K64-TEST-HOLDER-2',13,10,0"""),
        ('drivers/usb/hid-boot-keys.inc', '        mov     [r12+KBD_LED_SENT],al\n.out:',
         """        mov     [r12+KBD_LED_SENT],al
        add     al,'0'
        mov     [test_led_value],al
        mov     al,[r12+XHCI_HID_SLOT]
        add     al,'0'
        mov     [test_led_slot],al
        lea     rcx,[test_led_message]
        mov     edx,CPU_PUTS_MAX
        jmp     cpu_com1_puts
.out:"""),
        ('drivers/usb/xhci-data.inc', 'xhci_digitizer_owner: dq 0',
         """xhci_digitizer_owner: dq 0
test_second_kbd db 0
test_led_message db 'K64-TEST-LED-'
test_led_slot db '0-'
test_led_value db '0',13,10,0
align 4"""),
    ])
    serial = case / 'serial.log'
    monitor = hardware['monitor']
    devices = ('qemu-xhci,id=xhci,p2=8,p3=8',
               *(f'usb-kbd,id=k{i},bus=xhci.0,port={i},usb_version=1' for i in range(1, 5)),
               'usb-mouse,bus=xhci.0,port=5')

    def wait_led(value, expected):
        def ready(_):
            slots = re.findall(rf'K64-TEST-LED-(\d)-{value}', serial.read_text())
            return len(slots) == expected and len(set(slots)) == 4
        hardware['wait_frame'](case, f'led-{value}-{expected}', ready)

    with hardware['machine'](case, fixture, RAMDISK, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=devices):
        hardware['wait_frame'](case, 'desktop', lambda _: serial.is_file() and
                               'K64-FOUNDATION-OK' in serial.read_text())
        wait_led(0, 4)
        open_tinypad_with_pointer(case)
        monitor(case, 'sendkey caps_lock 35')
        wait_led(2, 4)
        monitor(case, 'sendkey caps_lock 35')
        wait_led(0, 8)
        for key in ('b', 'c'):
            monitor(case, f'sendkey {key} 35')
            time.sleep(.15)
        hardware['text'](case, 'combined', 206, 269, 'BC', 'e9edf2', '263b4c', rows=14)
        holder = re.search(r'K64-TEST-HOLDER-([12])', serial.read_text()).group(1)
        monitor(case, f'device_del k{holder}')
        hardware['wait_frame'](case, 'removed', lambda _: 'K64-USB-SLOT-RELEASED' in serial.read_text())
        monitor(case, 'sendkey d 35')
        hardware['text'](case, 'released', 206, 269, 'BCd', 'e9edf2', '263b4c', rows=14)
        monitor(case, 'sendkey caps_lock 35')
        wait_led(2, 7)
        monitor(case, f'device_add usb-kbd,id=replacement,bus=xhci.0,port={holder},usb_version=1')
        wait_led(2, 8)
        monitor(case, 'sendkey e 35')
        hardware['text'](case, 'replaced', 206, 269, 'BCdE', 'e9edf2', '263b4c', rows=14)
        monitor(case, 'sendkey f 900')
        hardware['text'](case, 'repeat', 206, 269, 'BCdEFF', 'e9edf2', '263b4c', rows=14)
    print('PASS: four USB keyboards share modifiers, duplicate keys, rollover, LEDs and hotplug')


def check_multiple_pointers(case, bin_dir):
    # Feed a relative mouse and absolute tablet through distinct live rings.
    # A held mouse button must survive a tablet report and clear on removal.
    fixture = hardware['fixture_kernel'](case, bin_dir, [
        ('drivers/usb/hid-pointer.inc', '        dec     r11d\n        jnz     .next\n        ret',
         """        dec     r11d
        jnz     .next
        lea     rax,[usb1_keys]
        cmp     r12,rax
        jne     .test_xhci
        cmp     dword [r12+XHCI_HID_BUTTONS],1
        jne     .test_last
        mov     byte [test_second_down],1
        lea     rax,[test_both]
        jmp     .test_log
.test_last:
        test    r10d,r10d
        jnz     .test_done
        cmp     byte [test_second_down],1
        jne     .test_done
        lea     rax,[test_released]
        jmp     .test_log
.test_xhci:
        lea     rax,[xhci_hid_endpoints+XHCI_POINTER_BASE]
        cmp     r12,rax
        je      .test_mouse
        cmp     dword [rax+XHCI_HID_BUTTONS],1
        jne     .test_done
        cmp     dword [r12+XHCI_HID_BUTTONS],0
        jne     .test_done
        cmp     r10d,1
        jne     .test_done
        lea     rax,[test_preserved]
        jmp     .test_log
.test_mouse:
        cmp     dword [r12+XHCI_HID_SLOT],0
        je      .test_removed
        cmp     r10d,1
        jne     .test_done
        lea     rax,[test_down]
        jmp     .test_log
.test_removed:
        cmp     r10d,1
        jne     .test_done
        test    byte [input_usb_devices],2
        jz      .test_done
        lea     rax,[test_still]
.test_log:
        push    rcx
        push    rdx
        push    r10
        sub     rsp,32
        mov     rcx,rax
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        add     rsp,32
        pop     r10
        pop     rdx
        pop     rcx
.test_done:
        ret
test_second_down db 0
test_both db 'K64-TEST-BOTH',13,10,0
test_still db 'K64-TEST-STILL',13,10,0
test_down db 'K64-TEST-HELD',13,10,0
test_preserved db 'K64-TEST-MERGED',13,10,0
test_released db 'K64-TEST-RELEASED',13,10,0"""),
        ('drivers/usb/xhci-hid.inc', '.pointer_result:',
         """.pointer_result:
        mov     [rsp+32],rax
        mov     ebp,ecx
        cmp     ecx,XHCI_MEDIA_FIRST-1
        jb      .test_candidate_skip
        lea     rax,[.test_fourth]
        je      .test_candidate_log
        lea     rax,[.test_full]
.test_candidate_log:
        mov     rcx,rax
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        jmp     .test_candidate_ready
.test_fourth db 'K64-TEST-FOURTH',13,10,0
.test_full db 'K64-TEST-FULL',13,10,0
.test_candidate_ready:
        mov     rax,[rsp+32]
        mov     ecx,ebp
.test_candidate_skip:"""),
    ])
    serial = case / 'serial.log'
    devices = ('qemu-xhci,id=xhci,p2=8,p3=8', DEVICES[2], DEVICES[3],
               *(f'usb-tablet,bus=xhci.0,port={port}' for port in (4, 5)),
               'usb-tablet,id=overflow,bus=xhci.0,port=6', 'pci-ohci,id=legacy',
               f'virtio-vga,xres={TABLET_WIDTH},yres={TABLET_HEIGHT}')
    monitor = hardware['monitor']

    def wait(marker):
        hardware['wait_frame'](case, marker, lambda _: serial.is_file() and
                               marker in serial.read_text())

    with hardware['machine'](case, fixture, RAMDISK, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=devices, qmp=True, vga='none'):
        wait('K64-FOUNDATION-OK')
        log = serial.read_text()
        if log.count('K64-TEST-FOURTH') != 1 or log.count('K64-TEST-FULL') != 1:
            raise ValueError('expected four active pointers and one overflow device')
        # Remove the rejected tablet before selecting a live absolute pointer.
        monitor(case, 'device_del overflow')
        select_mouse(case, r'(?:USB|HID) Mouse')
        monitor(case, 'mouse_button 1')
        wait('K64-TEST-HELD')
        select_mouse(case, r'Tablet')

        def release_mouse(command):
            command('input-send-event', events=[
                {'type': 'abs', 'data': {'axis': 'x', 'value': 20000}},
                {'type': 'abs', 'data': {'axis': 'y', 'value': 18000}},
            ])
            wait('K64-TEST-MERGED')
            # Keep both controllers active. Select the newly connected
            # mouse by its QEMU index, since the models have identical names.
            def mice():
                return set(re.findall(r'Mouse #(\d+):.*Mouse', monitor(case, 'info mice')))
            original = mice()
            monitor(case, 'device_add usb-mouse,id=second,bus=legacy.0,port=1,usb_version=1')
            time.sleep(1.2)
            index, = mice() - original
            monitor(case, f'mouse_set {index}')
            # HMP tracks the previous button mask across mouse_set.
            monitor(case, 'mouse_button 0')
            monitor(case, 'mouse_move 1 0')
            time.sleep(.15)
            monitor(case, 'mouse_button 1')
            wait('K64-TEST-BOTH')
            monitor(case, 'device_del hidmouse')
            wait('K64-TEST-STILL')
            monitor(case, 'device_del second')
            wait('K64-TEST-RELEASED')
            select_mouse(case, r'Tablet')
            monitor(case, 'mouse_button 0')

        exercise_tablet(case, serial.read_text().splitlines(), before_click=release_mouse)
    print('PASS: simultaneous xHCI and OHCI mice and tablet, held buttons and removal')


def exercise_tablet(case, messages, *, numbered=False, digitizer=None, before_click=None):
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
            if before_click:
                before_click(command)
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
        if 'K64-MIXED-AXES-OK' not in log.read_text():
            raise ValueError('mixed pointer scaling, wrapping or wide-delta saturation failed')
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
        reports = (case / 'serial.log').read_text()
        if not re.search(r'Test digitizer pressure: contact.*Test digitizer pressure: release',
                         reports, re.DOTALL):
            raise ValueError(f'{digitizer} did not publish normalized pressure and clear it on release')
        print(f'PASS: USB {digitizer} ignores inactive reports and opens Tinypad with tip clicks')
    else:
        print('PASS: absolute USB tablet coordinates and double-click across scanout margins')


def check_consumer(case, bin_dir):
    # Use QEMU's tablet transport and describe the first three report bits
    # as independent Consumer controls. No pointer should bind this endpoint.
    fixture = hardware['fixture_kernel'](case, bin_dir, [
        ('drivers/usb/xhci-hid.inc',
         '        lea     rsi,[xhci_descriptor]\n        call    xhci_mouse_report_layout',
         """        cmp     dword [rsi+XHCI_CAND_REPORT_ONLY],0
        lea     rsi,[xhci_descriptor]
        je      .original
        lea     rsi,[test_media_descriptor]
        mov     ecx,test_media_end-test_media_descriptor
.original:
        call    xhci_mouse_report_layout"""),
        ('drivers/usb/xhci-hid.inc', "include 'hid-consumer.inc'",
         """test_media_bound db 'K64-TEST-MEDIA-BOUND',13,10,0
test_media_descriptor:
        db 5,12,9,1,0xa1,1,0x15,0,0x25,1,0x75,1,0x95,3
        db 9,0xe9,9,0xea,9,0xe2,0x81,2,0xc0
test_media_end:
include 'hid-consumer.inc'"""),
        # Only a Consumer-only report in the media bank may mark the
        # binding. Leave the real pointer/keyboard classification intact.
        ('drivers/usb/xhci-hid.inc', '.report_profile:\n        test    eax,1',
         '''.report_profile:
        cmp     edi,XHCI_MEDIA_FIRST
        jb      .not_test_media
        cmp     eax,2
        jne     .not_test_media
        lea     rcx,[test_media_bound]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     eax,[r12+XHCI_HID_LAYOUT]
.not_test_media:
        test    eax,1'''),
        ('drivers/usb/hid-consumer.inc', '        call    xhci_emit_key',
         '''        mov     [rsp+32],edx
        sub     rsp,32
        lea     rcx,[rsp+32]
        mov     r8d,3
        call    xhci_hex
        mov     dword [rsp+35],0x000a0d
        lea     rcx,[test_media_key]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        lea     rcx,[rsp+32]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        add     rsp,32
        mov     edx,[rsp+32]
        call    xhci_emit_key'''),
        ('drivers/usb/hid-consumer.inc', 'xhci_consumer_scans:',
         "test_media_key db 'K64-TEST-MEDIA-KEY-',0\nxhci_consumer_scans:"),
    ])
    volume = runpy.run_path(str(Path(__file__).with_name('check-volume.py')))
    monitor = hardware['monitor']
    serial = case / 'serial.log'
    with hardware['machine'](case, fixture, RAMDISK, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=DEVICES[:4], qmp=True):
        hardware['wait_frame'](case, 'desktop', lambda _: serial.is_file() and
                               'K64-FOUNDATION-OK' in serial.read_text())
        if serial.read_text().splitlines().count('K64-TEST-MEDIA-BOUND') != 1:
            raise ValueError('expected exactly one Consumer Control endpoint in the media bank')
        ui = volume['desktop']['Desktop'](case)
        select_mouse(case, r'(?:USB|HID) Mouse')
        ui.move(750, 540)
        select_mouse(case, 'Tablet')
        with socket.socket(socket.AF_UNIX) as connection:
            connection.settimeout(10)
            connection.connect(str(case / 'qmp.sock'))
            with connection.makefile('rwb') as stream:
                assert 'QMP' in json.loads(stream.readline())
                stream.write(b'{"execute":"qmp_capabilities"}\n')
                stream.flush()
                assert 'return' in json.loads(stream.readline())

                def button(name, down):
                    events = [{'type': 'btn', 'data': {'button': name, 'down': down}},
                              {'type': 'abs', 'data': {'axis': 'x', 'value': 20000 if down else 10000}}]
                    stream.write(json.dumps({'execute': 'input-send-event',
                                             'arguments': {'events': events}}).encode()+b'\n')
                    stream.flush()
                    assert 'return' in json.loads(stream.readline())

                for name, level in (('left', 6), ('right', 5)):
                    button(name, True)
                    volume['check_volume'](ui, level)
                    button(name, False)
                    time.sleep(.12)
                button('middle', True)
                volume['check_volume'](ui, 5, muted=True)
        monitor(case, 'device_del hidtablet')
        hardware['wait_frame'](case, 'released', lambda _:
                               'K64-TEST-MEDIA-KEY-1A0' in serial.read_text())
        scans = re.findall(r'K64-TEST-MEDIA-KEY-([0-9A-F]+)', serial.read_text())
        if scans != ['130', '1B0', '12E', '1AE', '120', '1A0']:
            raise ValueError(f'unexpected media key sequence {scans}')
    print('PASS: Consumer Control volume up/down, mute and unplug release')


def check_hid_descriptors(case, bin_dir):
    # Advertise a mouse with no defined Boot protocol. Its Report descriptor
    # follows a Physical descriptor. The preceding interface lies about its
    # table length and must never consume an interrupt ring or issue SET_IDLE.
    driver = 'drivers/usb/xhci-hid.inc'
    fixture = hardware['fixture_kernel'](case, bin_dir, [
        (driver, 'xhci_hid_candidates_read:\n        input_enter',
         '''test_idle_stall db 'K64-TEST-IDLE-RECOVERED',13,10,0
test_idle_valid db 'K64-TEST-REPORT-SECOND',13,10,0
test_bad_hid:
        db 9,4,2,0,1,3,0,0,0, 9,0x21,0x11,1,0,2,0x22,16,0, 7,5,0x81,3,8,0,10
xhci_hid_candidates_read:
        input_enter
        cmp     word [xhci_descriptor+15],0x0201
        jne     .plain
        cmp     word [xhci_descriptor+2],34
        jne     .plain
        lea     rsi,[xhci_descriptor+9]
        lea     rdi,[xhci_descriptor+34]
        mov     ecx,15
        rep movsb
        mov     byte [rdi],0x23
        mov     word [rdi+1],8
        add     rdi,3
        mov     ecx,10
        rep movsb
        lea     rsi,[test_bad_hid]
        lea     rdi,[xhci_descriptor+9]
        mov     ecx,25
        rep movsb
        mov     word [xhci_descriptor+2],62
        mov     byte [xhci_descriptor+4],2
        mov     byte [xhci_descriptor+36],3
        mov     byte [xhci_descriptor+41],0
        mov     byte [xhci_descriptor+43],12
        mov     byte [xhci_descriptor+48],2
.plain:'''),
        (driver, '        or      rcx,USB_SET_IDLE\n        call    xhci_hid_optional',
         '''        or      rcx,USB_SET_IDLE
        mov     rax,(3 shl 32) or USB_SET_IDLE
        cmp     rcx,rax
        jne     .ordinary_idle
        cmp     dword [xhci_hid_report_count],1
        jne     .ordinary_idle
        ; Unsupported bRequest makes QEMU halt EP0. Require its recovery
        ; before letting this same interface read the real mouse report.
        mov     ecx,0xff21
        call    xhci_hid_optional
        cmp     eax,1
        jne     .out
        lea     rcx,[test_idle_stall]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        xor     eax,eax
        jmp     .idle_done
.ordinary_idle:
        call    xhci_hid_optional
.idle_done:'''),
        (driver, '        or      rcx,0x22000681          ; interface GET_DESCRIPTOR(report)',
         '''        or      rcx,0x22000681
        btr     rcx,32
        btr     rcx,33'''),
        (driver, '.published_contexts:\n        lea     rsi, [xhci_hid_candidates]',
         '''.published_contexts:
        lea     rsi,[xhci_hid_candidates+XHCI_KEYBOARD_LIMIT*XHCI_HID_CANDIDATE_SIZE]
        cmp     dword [rsi+XHCI_CAND_IFACE],3
        jne     .publish_test_done
        cmp     dword [rsi+XHCI_CAND_REPORT_ONLY],1
        jne     .publish_test_done
        test    dword [rsi+XHCI_CAND_LAYOUT],1
        jz      .publish_test_done
        lea     rcx,[test_idle_valid]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
.publish_test_done:
        lea     rsi, [xhci_hid_candidates]'''),
    ])

    def interact(vm, messages):
        for marker in ('K64-TEST-IDLE-RECOVERED', 'K64-TEST-REPORT-SECOND'):
            if messages.count(marker) != 1:
                raise ValueError(f'expected one {marker} in {messages}')
        select_mouse(vm, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(vm)

    messages = boot(case, fixture, ps2=False, exercise=interact)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK', records=USB_RECORDS)
    print('PASS: HID subordinate descriptor bounds, report-only mouse and optional SET_IDLE stall')


def check_composite_pointer(case, bin_dir):
    # Put two report-only interfaces before the live QEMU tablet. The first
    # stalls EP0, and the second carries Consumer Control rather than a pointer.
    fixture = hardware['fixture_kernel'](case, bin_dir, [
        ('drivers/usb/xhci-hid.inc', 'xhci_hid_candidates_read:\n        input_enter',
         """xhci_hid_candidates_read:
        input_enter
        cmp     dword [xhci_current_id],0x00010627
        jne     .fixture_done
        cmp     word [xhci_descriptor + 2],34
        jne     .fixture_done
        cmp     word [xhci_descriptor + 15],0
        jne     .fixture_done
        lea     rsi,[xhci_descriptor + 9]
        lea     rdi,[xhci_descriptor + 59]
        mov     ecx,25
        rep movsb
        lea     rsi,[test_composite_interfaces]
        lea     rdi,[xhci_descriptor + 9]
        mov     ecx,50
        rep movsb
        mov     word [xhci_descriptor + 2],84
        mov     byte [xhci_descriptor + 4],3
.fixture_done:"""),
        ('drivers/usb/xhci-hid.inc',
         '        or      rcx,0x22000681          ; interface GET_DESCRIPTOR(report)',
         """        or      rcx,0x22000681
        cmp     dword [rsi + XHCI_CAND_IFACE],1
        jne     .fixture_index
        bts     rcx,24                  ; unsupported descriptor type (0x23)
.fixture_index:
        btr     rcx,32                  ; use QEMU's actual interface zero
        btr     rcx,33"""),
        ('drivers/usb/xhci-hid.inc',
         '        lea     rsi,[xhci_descriptor]\n        call    xhci_mouse_report_layout',
         """        cmp     dword [rsi + XHCI_CAND_IFACE],2
        lea     rsi,[xhci_descriptor]
        jne     .fixture_layout
        lea     rsi,[test_consumer_report]
        mov     ecx,test_consumer_report_end-test_consumer_report
.fixture_layout:
        call    xhci_mouse_report_layout"""),
        ('drivers/usb/xhci-hid.inc', '.stall:\n        call    xhci_control_continue',
         """.stall:
        lea     rcx,[test_composite_stall]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        call    xhci_control_continue"""),
        ('drivers/usb/xhci-hid.inc', '        jnz     .probe_report\n        call    xhci_hid_commit',
         """        jnz     .probe_report
        cmp     byte [xhci_hid_configured+XHCI_KEYBOARD_LIMIT],7
        jne     .fixture_replace
        cmp     dword [xhci_hid_candidates+XHCI_KEYBOARD_LIMIT*XHCI_HID_CANDIDATE_SIZE+XHCI_CAND_DCI],3
        jne     .fixture_replace
        cmp     dword [xhci_hid_report_count],3
        jne     .fixture_replace
        lea     rcx,[test_composite_switch]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
.fixture_replace:
        call    xhci_hid_commit"""),
        ('drivers/usb/xhci-hid.inc', "include 'hid-pointer.inc'", """
test_composite_interfaces:
        db 9,4,1,0,1,3,0,0,0, 9,0x21,0x11,1,0,1,0x22,16,0, 7,5,0x83,3,8,0,10
        db 9,4,2,0,1,3,0,0,0, 9,0x21,0x11,1,0,1,0x22,16,0, 7,5,0x82,3,8,0,10
test_consumer_report:
        db 5,0x0c,9,1,0xa1,1,0x15,0,0x25,1,0x75,1,0x95,1,0x81,2,0xc0
test_consumer_report_end:
test_composite_stall db 'K64-TEST-HID-STALL',13,10,0
test_composite_switch db 'K64-TEST-HID-SWITCH',13,10,0
include 'hid-pointer.inc'"""),
    ])
    messages = boot(case, fixture, ps2=False, tablet_only=True, exercise=exercise_tablet)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK',
           records=[entry for entry in USB_RECORDS if 'port=06' not in entry])
    for marker in ('K64-TEST-HID-STALL', 'K64-TEST-HID-SWITCH'):
        if marker not in messages:
            raise ValueError(f'missing composite HID fixture marker {marker}')
    print('PASS: composite HID skips a stalled interface and a Consumer Control endpoint')


def check_protocol_stall(case, bin_dir):
    driver = 'drivers/usb/xhci-hid.inc'
    fixture = hardware['fixture_kernel'](case, bin_dir, [
        (driver, '''        movzx   r12d, word [xhci_descriptor + 2]
        lea     rsi, [xhci_descriptor]''',
         '''        ; Provide a sibling Boot keyboard with a distinct unpolled DCI.
        cmp     dword [xhci_current_id], 0x00010627
        jne     .read_config
        cmp     word [xhci_descriptor + 15], 0x0201
        jne     .read_config
        mov     dword [xhci_hid_candidates + XHCI_CAND_DCI], 5
        mov     dword [xhci_hid_candidates + XHCI_CAND_PACKET], 8
        mov     dword [xhci_hid_candidates + XHCI_CAND_INTERVAL], 6
        mov     dword [xhci_hid_candidates + XHCI_CAND_IFACE], 1
.read_config:
        movzx   r12d, word [xhci_descriptor + 2]
        lea     rsi, [xhci_descriptor]'''),
        (driver, '''xhci_hid_optional:
        sub     rsp, 40
        mov     r8d, r15d''',
         '''xhci_hid_optional:
        sub     rsp, 40
        cmp     cx, USB_SET_IDLE
        je      .test_request
        ; Change bRequest to an unsupported class request, so the emulated
        ; device generates an actual xHCI STALL completion on EP0.
        test    edi, edi
        jz      .test_stall
        bt      rcx, 16
        jc      .test_stall
        ; The second QEMU USB2 port also rejects the fallback Boot request.
        lea     rax, [xhci_slot_paths]
        test    dword [rax + r15*4], 1 shl 24
        jnz     .test_request
.test_stall:
        bts     rcx, 15
.test_request:
        mov     r8d, r15d'''),
        (driver, '''        jnz     .done
        mov     eax, 1
.done:
        add     rsp, 40''',
         '''        jnz     .done
        lea     rcx, [test_protocol_stall]
        mov     edx, CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     eax, 1
.done:
        add     rsp, 40'''),
        (driver, '.published_contexts:\n        lea     rsi, [xhci_hid_candidates]',
         '''.published_contexts:
        cmp     dword [xhci_hid_candidates + XHCI_CAND_DCI], 0
        jne     .test_publish
        cmp     dword [xhci_hid_candidates + XHCI_KEYBOARD_LIMIT*XHCI_HID_CANDIDATE_SIZE + XHCI_CAND_LAYOUT], 0
        je      .test_publish
        lea     rcx, [test_protocol_report]
        mov     edx, CPU_PUTS_MAX
        call    cpu_com1_puts
.test_publish:
        lea     rsi, [xhci_hid_candidates]'''),
        (driver, "include 'hid-pointer.inc'", '''
test_protocol_stall db 'K64-TEST-HID-PROTOCOL-STALL', 13, 10, 0
test_protocol_report db 'K64-TEST-HID-DEFAULT-REPORT', 13, 10, 0
include 'hid-pointer.inc' '''),
    ])
    for port, default_report in ((1, False), (2, True)):
        vm = case / ('default-report' if default_report else 'boot-fallback')
        serial = vm / 'serial.log'
        devices = ('qemu-xhci,id=xhci,p2=4,p3=4', f'usb-mouse,bus=xhci.0,port={port}')
        with hardware['machine'](vm, fixture, RAMDISK, machine='pc,i8042=off',
                                 serial=f'file:{serial}', devices=devices):
            hardware['wait_frame'](vm, 'desktop', lambda _: serial.is_file() and
                                   'K64-FOUNDATION-OK' in serial.read_text())
            messages = serial.read_text()
            stalls = 3 if default_report else 2
            if messages.count('K64-TEST-HID-PROTOCOL-STALL') != stalls:
                raise ValueError(f'expected {stalls} recovered SET_PROTOCOL stalls:\n{messages}')
            if ('K64-TEST-HID-DEFAULT-REPORT' in messages) != default_report:
                raise ValueError('the mouse bound with the wrong report mode')
            select_mouse(vm, r'(?:USB|HID) Mouse')
            open_tinypad_with_pointer(vm)
    print('PASS: EP0 recovery preserves Boot pointer fallback and the default report layout')


def check_multi_tt(case, bin_dir):
    hub = 'drivers/usb/xhci-hub.inc'
    fixture = hardware['fixture_kernel'](case, bin_dir, [
        ('drivers/usb/xhci-control.inc', 'xhci_identify_device:\n        input_enter',
         '''test_nested_attempt db 0
test_nested_marker db 'K64-TEST-NESTED-RETRY',13,10,0
xhci_identify_device:
        input_enter
        cmp     r12d,0x12
        jne     .test_read_device
        inc     byte [test_nested_attempt]
        test    byte [test_nested_attempt],1
        jz      .test_read_device
        lea     rcx,[test_nested_marker]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        jmp     .error
.test_read_device:'''),
        # The shared-TT mouse reports overcurrent at boot and during
        # the first two periodic polls. A premature reset fails the test.
        (hub, '        test    byte [xhci_descriptor],USB_HUB_CONNECTED',
         '''        cmp     r13d,6
        jne     .test_oc_done
        cmp     r12d,3
        jne     .test_oc_done
        cmp     byte [test_oc_polls],0
        je      .test_oc_done
        cmp     byte [xhci_live_binding],0
        jne     test_tt_failed
        or      byte [xhci_descriptor],USB_HUB_OVERCURRENT
.test_oc_done:
        test    byte [xhci_descriptor],USB_HUB_CONNECTED'''),
        (hub, '        mov     ecx,USB_HUB_SET_PORT or (USB_HUB_RESET shl 16)',
         '''        cmp     r13d,6
        jne     .test_reset_allowed
        cmp     byte [test_oc_polls],0
        jne     test_tt_failed
.test_reset_allowed:
        mov     ecx,USB_HUB_SET_PORT or (USB_HUB_RESET shl 16)'''),
        ('drivers/usb/xhci-hub-runtime.inc', '        mov     eax,[r12+XHCI_HUB_STATUS]',
         '''        cmp     dword [r12+XHCI_HUB_PATH],6 shl 24
        jne     .test_status_ready
        cmp     ebx,3
        jne     .test_status_ready
        cmp     byte [test_oc_polls],0
        je      .test_status_ready
        dec     byte [test_oc_polls]
        jz      .test_status_ready
        or      dword [r12+XHCI_HUB_STATUS],USB_HUB_OVERCURRENT
.test_status_ready:
        mov     eax,[r12+XHCI_HUB_STATUS]'''),
        (hub, '        mov     [rsp+72],r12d            ; route up to this hub',
         '''        mov     [rsp+72],r12d
        test    r12d,r12d
        jnz     .test_descriptor_ready
        ; QEMU's hub is full speed. Model a root-connected high-speed hub
        ; and use QEMU to execute the actual control and child transfers.
        mov     r14d,3
        movzx   eax,word [xhci_descriptor+2]
        lea     rdi,[xhci_descriptor]
        mov     byte [rdi+11],7
        add     rdi,rax
        lea     rsi,[test_alternate]
        mov     ecx,9
        rep movsb
        add     word [xhci_descriptor+2],9
.test_descriptor_ready:'''),
        (hub, '        or      rcx,USB_HUB_SET_MULTI_TT\n        mov     r8d,r15d',
         '''        or      rcx,USB_HUB_SET_MULTI_TT
        mov     rax,(7 shl 32) or USB_HUB_SET_MULTI_TT
        cmp     rcx,rax
        jne     test_tt_failed
        ; Send the request to QEMU's interface zero. Port 1 acknowledges
        ; its supported alternate 0, whereas port 2 really stalls on 1.
        mov     ecx,USB_HUB_SET_MULTI_TT
        test    r13d,1
        jz      .test_set_interface
        btr     ecx,16
.test_set_interface:
        mov     r8d,r15d'''),
        (hub, '        mov     [r10+rbx+8],edx\n        mov     r8d,r15d',
         '''        mov     [r10+rbx+8],edx
        cmp     r14d,3
        jne     .test_context_ready
        mov     eax,[r10+rbx]
        and     eax,XHCI_SLOT_MTT or (1 shl 26)
        mov     ecx,r13d
        and     ecx,1
        shl     ecx,25
        or      ecx,1 shl 26
        cmp     eax,ecx
        jne     test_tt_failed
.test_context_ready:
        mov     r8d,r15d'''),
        (hub, '; EAX = hub port status, EDX = parent\'s route, ECX = parent\'s TT fields.',
         '''test_oc_polls db 3
test_alternate db 9,4,7,1,1,9,0,2,0
test_tt_failed:
        lea     rcx,[test_tt_failure]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        ud2
test_tt_failure db 'K64-TEST-TT-BAD-CONTEXT',13,10,0
; EAX = hub port status, EDX = parent's route, ECX = parent's TT fields.'''),
        ('drivers/usb/xhci-enumeration.inc',
         '        mov     [r10 + rbx + 8], esi\n        lea     r9, [r10 + rbx*2]',
         '''        mov     [r10 + rbx + 8], esi
        test    r12d,r12d
        jz      .test_address
        mov     eax,r13d
        and     eax,1
        shl     eax,25
        mov     ecx,[r10 + rbx]
        and     ecx,XHCI_SLOT_MTT
        cmp     eax,ecx
        jne     test_tt_failed
        ; The high-speed hub is the first slot. A nested child inherits
        ; its parent's translator port, even though the physical port differs.
        mov     eax,0x0201
        test    r13d,1
        jnz     .test_port
        mov     eax,0x0301
.test_port:
        cmp     esi,eax
        jne     test_tt_failed
.test_address:
        lea     r9, [r10 + rbx*2]'''),
    ])

    def wait_log(serial, marker, count):
        deadline = time.monotonic() + 20
        while time.monotonic() < deadline:
            if serial.is_file() and serial.read_text().count(marker) >= count:
                return
            time.sleep(.05)
        raise ValueError(f'{serial.parent.name}: missing {marker}')

    for multi, ports in ((True, ('1.2', '1.2.1')), (False, (None, '2.3'))):
        vm = case / ('multi' if multi else 'shared')
        serial = vm / 'serial.log'
        root_port = 1 if multi else 2
        devices = ['qemu-xhci,id=xhci,p2=4,p3=4', f'usb-hub,bus=xhci.0,port={root_port}']
        nested, mouse = ports
        if nested:
            devices.append(f'usb-hub,bus=xhci.0,port={nested}')
        device = f'usb-mouse,bus=xhci.0,port={mouse},usb_version=1'
        devices.append(device + ',id=ttmouse')
        with hardware['machine'](vm, fixture, RAMDISK, machine='pc,i8042=off',
                                 serial=f'file:{serial}', devices=devices):
            wait_log(serial, 'K64-FOUNDATION-OK', 1)
            if nested:
                wait_log(serial, 'retry=05/2.00012', 1)
                wait_log(serial, 'vid=0627 pid=0001', 1)
                monitor = hardware['monitor']
                released = 'K64-USB-SLOT-RELEASED'
                count = serial.read_text().count(released)
                monitor(vm, 'device_del ttmouse')
                wait_log(serial, released, count + 1)
                reply = monitor(vm, 'device_add ' + device + ',id=ttmouse2')
                if 'Error' in reply:
                    raise ValueError(f'could not reattach the nested mouse: {reply}')
                wait_log(serial, 'K64-TEST-NESTED-RETRY', 2)
                wait_log(serial, 'vid=0627 pid=0001', 2)
            else:
                wait_log(serial, 'vid=0627 pid=0001', 1)
                log = serial.read_text()
                if log.index('vid=0627 pid=0001') < log.index('K64-FOUNDATION-OK'):
                    raise ValueError('mouse enumerated before hub overcurrent cleared')
            select_mouse(vm, r'(?:USB|HID) Mouse')
            open_tinypad_with_pointer(vm)
    print('PASS: per-port and shared TT contexts, overcurrent recovery and nested mouse retries at boot and replug')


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
        db 0x85,11,9,0x30,0x15,0,0x26,255,0,0x75,8,0x81,2
        db 9,0x31,0x15,0x81,0x25,127,0x81,6                ; absolute X + relative Y
        db 0x85,12,9,0x30,0x17,0,0,0,0x80,0x27,255,255,255,127,0x75,32,0x81,6
        db 9,0x31,0x15,0,0x26,255,0,0x75,8,0x81,2        ; relative X + absolute Y
        db 0xc0,0xc0
test_numbered_hid_end:
test_mixed_once db 0
test_mixed_ok db 'K64-MIXED-AXES-OK',13,10,0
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
        cmp     byte [test_mixed_once],0
        jne     .test_regular
        inc     byte [test_mixed_once]
        ; Double only the relative component, crossing the bottom edge.
        sub     rsp,32
        mov     [rsp+24],rsi
        mov     rax,[input_pointer_settings+POINTER_SPEED*8]
        mov     [rsp+8],rax
        mov     rax,[input_pointer_settings+POINTER_WRAP*8]
        mov     [rsp+16],rax
        mov     qword [input_pointer_settings+POINTER_SPEED*8],3
        mov     qword [input_pointer_settings+POINTER_WRAP*8],1
        mov     qword [input_mouse_y],767
        mov     dword [rsp],0x01ff0b
        mov     rcx,rsp
        mov     edx,3
        call    xhci_pointer_report
        cmp     qword [input_mouse_x],1023
        jne     .test_restore
        cmp     qword [input_mouse_y],1
        jne     .test_restore
        mov     byte [rsp],12
        mov     dword [rsp+1],-2
        mov     byte [rsp+5],0
        mov     rcx,rsp
        mov     edx,6
        call    xhci_pointer_report
        cmp     qword [input_mouse_x],1019
        jne     .test_restore
        cmp     qword [input_mouse_y],0
        jne     .test_restore
        ; With shift 3, (2^31)^2 << 3 used to overflow the divisor.
        mov     dword [rsp+1],0x7ffffffd
        mov     rcx,rsp
        mov     edx,6
        call    xhci_pointer_report
        cmp     qword [input_mouse_x],1018
        jne     .test_restore
        lea     rsi,[test_mixed_ok]
        call    com1_puts
.test_restore:
        mov     rax,[rsp+8]
        mov     [input_pointer_settings+POINTER_SPEED*8],rax
        mov     rax,[rsp+16]
        mov     [input_pointer_settings+POINTER_WRAP*8],rax
        mov     rsi,[rsp+24]
        add     rsp,32
        movzx   eax,word [rsi+1]
.test_regular:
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
         '        mov     [r12+KBD_LED_SENT],al\n.out:',
         '        mov     [r12+KBD_LED_SENT],al\n'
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
        db 0x05,0x0d, 0x09,0x30, 0x26,0,4, 0x95,1, 0x81,2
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
        shl     rax,16
        shr     rax,16
        mov     r8,512 shl 48
        or      rax,r8
        mov     [rcx],rax
        mov     edx,8
        cmp     dword [r12 + XHCI_HID_LAYOUT],0"""),
        ('drivers/usb/hid-pointer.inc',
         '        call    hid_pointer_decode\n        test    eax,eax',
         '''        call    hid_pointer_decode
        test    eax,eax
        jz      .out
        mov     edx,[r12+XHCI_HID_DIGITIZER+HID_DIGITIZER_SAMPLE_OFFSET]
        test    edx,DIGITIZER_HAS_PRESSURE
        jz      .test_pressure_done
        test    edx,DIGITIZER_CONTACT
        jz      .test_released
        cmp     dx,32768
        jne     .test_pressure_done
        lea     rsi,[test_contact_pressure]
        jmp     .test_emit
.test_released:
        test    dx,dx
        jnz     .test_pressure_done
        lea     rsi,[test_released_pressure]
.test_emit:
        sub     rsp,48
        call    com1_puts
        add     rsp,48
        mov     eax,1
.test_pressure_done:
        test    eax,eax'''),
        ('drivers/usb/hid-pointer.inc', "include 'hid-pointer-core.inc'",
         "test_contact_pressure db 'Test digitizer pressure: contact',13,10,0\n"
         "test_released_pressure db 'Test digitizer pressure: release',13,10,0\n"
         "include 'hid-pointer-core.inc'"),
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


def check_no_ps2(art, bin_dir):
    # Leave the controller enabled in QEMU to distinguish skipping the
    # probe in the kernel from booting a machine without an i8042.
    def exercise(case, messages):
        expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK', records=USB_RECORDS)
        exercise_hid(case, messages)

    boot(art, bin_dir, ps2=True, exercise=exercise)
    print('PASS: K64_NO_PS2 uses USB HID with the i8042 controller present')


def check_setup_retry(art, bin_dir):
    # Use real slots, control transfers and interrupt rings. Hide the first
    # USB2 port's enable bit once, and lose both reset completions on port 7.
    enum = 'drivers/usb/xhci-enumeration.inc'
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('kernel64.asm', "include 'fasm2_compat.inc'", "K64_USB_DIAG = 1\ninclude 'fasm2_compat.inc'"),
        (enum, '.read_status:\n        mov     eax, [r12]',
         '''.read_status:
        mov     eax, [r12]
        cmp     r13d,5
        jne     .test_read
        test    r15d,r15d
        jnz     .test_read
        and     eax,not XHCI_PORT_ENABLED
.test_read:'''),
        (enum, '        call    xhci_wait_tsc',
         '''        call    xhci_wait_tsc
        cmp     r13d,7
        jne     .test_waited
        mov     eax,-1
.test_waited:'''),
        ('drivers/usb/xhci-hid.inc', '        or      ecx, USB_SET_CONFIG',
         '''        or      ecx, USB_SET_CONFIG
        cmp     word [xhci_descriptor+15],0x0201
        jne     .test_setup
        cmp     byte [xhci_retry_stage],3
        jne     .test_setup
        ; An unsupported request triggers a real STALL on the mouse EP0.
        mov     ecx,0xff21
.test_setup:'''),
    ])

    def use_inputs(case, messages):
        if case.name=='root':
            label = 'HID1 K=00000010 M=00000020 RX=00000000 OC=00000000 EDGE=00000000 FAIL=00000040 T=00000000'
            hardware['wait_frame'](case,'reset-history',lambda f: diag_row(f,90,label))
        select_mouse(case, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(case)
        hardware['monitor'](case, 'sendkey k 35')
        hardware['text'](case, 'typed', 206, 269, 'k', 'e9edf2', '263b4c', rows=14)

    messages = boot(art/'root', fixture, ps2=False, exercise=use_inputs)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK', records=USB_RECORDS[:3]+USB_RECORDS[2:3])
    if not any(line.endswith('retry=07/B.00000') for line in messages):
        raise ValueError('missing exhausted root reset retry')

    # Reuse the fixture to check a downstream failure. The hub on root
    # port 5 recovers from its first reset before its children are probed.
    case = art/'hub'
    serial = case/'serial.log'
    devices = (DEVICES[0], 'usb-hub,bus=xhci.0,port=1',
               'usb-kbd,bus=xhci.0,port=1.1,usb_version=1', 'usb-mouse,bus=xhci.0,port=1.2')
    with hardware['machine'](case, fixture, RAMDISK, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=devices):
        hardware['wait_frame'](case, 'desktop', lambda _: serial.is_file() and
                               'K64-FOUNDATION-OK' in serial.read_text())
        messages = serial.read_text().splitlines()
        if not any(line.endswith('retry=05/4.00002') for line in messages):
            raise ValueError('missing HID control retry on downstream port 2')
        if sum('vid=0627 pid=0001 flags=02' in line for line in messages) != 2:
            raise ValueError('mouse was not identified exactly twice')
        use_inputs(case, messages)
    print('PASS: root reset retry and bounded mouse setup recovery on direct and hub ports')


def check_root_busy(art, bin_dir):
    # Hold the keyboard behind the mouse and leave the tablet in reset.
    # The mouse's first genuine reset fails. Its retry spans several polls.
    enum = 'drivers/usb/xhci-enumeration.inc'
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        (enum, 'xhci_enumerate_port:', '''test_mouse_wait db 3
test_mouse_ready db 0
test_busy_error db 'K64-TEST-RESET-OVERLAP',13,10,0
test_busy_fail:
        lea     rcx,[test_busy_error]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        ud2
xhci_enumerate_port:'''),
        (enum, '        ; An earlier reset may outlive handoff or the first wait timeout.',
         '''        cmp     r13d,7
        je      .test_busy
        cmp     r13d,5
        jne     .test_mouse
        cmp     byte [test_mouse_ready],0
        jne     .test_clear
        or      eax,XHCI_PORT_WARM_RESET
        jmp     .test_clear
.test_mouse:
        cmp     r13d,6
        jne     .test_clear
        test    r15d,r15d
        jnz     .test_retry
        cmp     byte [test_mouse_wait],3
        jne     test_busy_fail
        jmp     .test_clear
.test_retry:
        cmp     byte [test_mouse_wait],0
        je      .test_clear
        dec     byte [test_mouse_wait]
.test_busy:
        or      eax,XHCI_PORT_RESET
.test_clear:'''),
        (enum, '.reset:\n        mov     [r12], eax',
         '''.reset:
        cmp     r13d,7
        je      test_busy_fail
        cmp     r13d,5
        jne     .test_submit
        cmp     byte [test_mouse_ready],1
        jne     test_busy_fail
.test_submit:
        mov     [r12], eax'''),
        (enum, '.read_status:\n        mov     eax, [r12]',
         '''.read_status:
        mov     eax, [r12]
        cmp     r13d,6
        jne     .test_read
        test    r15d,r15d
        jnz     .test_ready
        and     eax,not XHCI_PORT_ENABLED
        jmp     .test_read
.test_ready:
        cmp     byte [test_mouse_wait],0
        jne     test_busy_fail
        mov     byte [test_mouse_ready],1
.test_read:'''),
    ])

    def recovered(case, messages):
        def records():
            log = (case / 'serial.log').read_text()
            if 'K64-TEST-RESET-OVERLAP' in log:
                raise ValueError('overlapping reset or lost retry state')
            return [line for line in log.splitlines() if line.startswith('K64-USB-DEVICE ')]
        hardware['wait_frame'](case, 'reset-completed', lambda _: USB_RECORDS[1] in records())
        select_mouse(case, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(case)
        hardware['monitor'](case, 'sendkey r 35')
        hardware['text'](case, 'resumed-key', 206, 269, 'r', 'e9edf2', '263b4c', rows=14)
        if records() != [USB_RECORDS[i] for i in (0, 2, 1)]:
            raise ValueError(f'unexpected delayed reset order {records()}')

    boot(art, fixture, ps2=False, exercise=recovered)
    print('PASS: pending resets preserve retry state and allow sibling HID input')


def check_root_retry(art, bin_dir):
    # Fail the first keyboard address and first mouse descriptor, then
    # fail every tablet descriptor. The other two devices must remain live.
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('drivers/usb/xhci-enumeration.inc', '        call    xhci_address_port',
         '''        call    xhci_address_port
        cmp     r13d,5
        jne     .address_done
        cmp     byte [xhci_retry_port],0
        jne     .address_done
        mov     eax,-1
.address_done:'''),
        ('drivers/usb/xhci-control.inc', 'xhci_identify_device:\n        input_enter',
         '''xhci_identify_device:
        input_enter
        cmp     r13d,7
        je      .error
        cmp     r13d,6
        jne     .read_device
        cmp     byte [xhci_retry_port],5
        je      .error
.read_device:'''),
    ])
    messages = boot(art, fixture, ps2=False, exercise=exercise_hid)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK', records=USB_RECORDS[:3])
    if 'K64-USB-RESET-POWER pp=008/008 fw=008 retry=07/A.00000' not in messages:
        raise ValueError('persistent descriptor failure did not exhaust the root retry')
    print('PASS: USB keyboard and mouse recover while a failing tablet is skipped')


def check_root_edge(art, bin_dir):
    # CCS stays asserted across both replacements. Two events for the mouse
    # reach the driver before hotplug starts. For the tablet only PORTSC
    # carries the change. Inject the bits, keep all slot and HID I/O real.
    enum = 'drivers/usb/xhci-enumeration.inc'
    runtime = 'drivers/usb/xhci-root-runtime.inc'
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('kernel64.asm', "include 'fasm2_compat.inc'", "K64_USB_DIAG = 1\ninclude 'fasm2_compat.inc'"),
        (enum, '.next:\n        mov     eax, [rdx]\n        cmp     eax, -1',
         '''.next:
        mov     eax, [rdx]
        cmp     byte [xhci_host_stage],XHCI_STAGE_HANDOFF
        jne     .normal
        cmp     ecx,[xhci_ports]
        jne     .normal
        or      eax,XHCI_PORT_OVERCURRENT_CHANGE
.normal:
        cmp     eax, -1'''),
        (enum, '        test    dword [rax + XHCI_HCCPARAMS1], XHCI_CAP_PPC\n        jz      .done',
         '''        ; An empty port lost its power and OC latch during HCRST.'''),
        (enum, '.power:\n        mov     eax,[rdx]',
         '''.power:
        mov     eax,[rdx]
        cmp     ecx,[xhci_ports]
        jne     .ordinary
        and     eax,not XHCI_PORT_POWER
        bt      qword [xhci_root_no_repower],1
        jnc     test_edge_failed
.ordinary:'''),
        (enum, '        mov     [rdx],eax\n.next_power:',
         '''        cmp     ecx,[xhci_ports]
        je      test_edge_failed
        mov     [rdx],eax
.next_power:'''),
        ('desktop/desktop.inc','        mov     byte [xhci_ports_live],1',
         '''        mov     byte [test_boot_edge],1
        mov     edx,6 shl 24
        mov     r9d,XHCI_TRB_PORT_EVENT shl 10
        call    xhci_dispatch_event
        mov     edx,6 shl 24
        mov     r9d,XHCI_TRB_PORT_EVENT shl 10
        call    xhci_dispatch_event
        mov     byte [test_boot_edge],0
        bt      qword [xhci_root_rescan],6
        jnc     test_edge_failed
        mov     byte [xhci_ports_live],1'''),
        ('drivers/usb/xhci-hid.inc','        mov     eax, [rcx + XHCI_PORTSC]',
         '''        mov     eax, [rcx + XHCI_PORTSC]
        cmp     byte [test_boot_edge],0
        je      .normal_sample
        or      eax,XHCI_PORT_CONNECT_CHANGE
.normal_sample:'''),
        (runtime, 'xhci_root_reconcile:',
         '''test_boot_edge db 0
test_lost_edge db 1
test_edge_failed:
        lea     rcx,[test_edge_message]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        ud2
test_edge_message db 'K64-TEST-ROOT-EDGE-FAILED',13,10,0
xhci_root_reconcile:'''),
        (runtime, '        mov     eax,[rsi]',
         '''        mov     eax,[rsi]
        cmp     ebx,7
        jne     .sampled
        cmp     byte [test_lost_edge],0
        je      .sampled
        dec     byte [test_lost_edge]
        or      eax,XHCI_PORT_CONNECT_CHANGE or XHCI_PORT_WAKE_BITS
.sampled:'''),
        (runtime,'        mov     [rsi],r8d',
         '''        cmp     ebx,7
        jne     .ack
        test    r8d,XHCI_PORT_ENABLED or XHCI_PORT_RESET or XHCI_PORT_WARM_RESET
        jnz     test_edge_failed
        mov     edx,r8d
        and     edx,XHCI_PORT_WAKE_BITS
        cmp     edx,XHCI_PORT_WAKE_BITS
        jne     test_edge_failed
.ack:
        mov     [rsi],r8d'''),
    ])

    def exercise(case, messages):
        serial = case/'serial.log'
        released = 'K64-USB-SLOT-RELEASED'
        hardware['wait_frame'](case, 'rebound', lambda _:
                               serial.read_text().count(USB_RECORDS[3])>=2)
        select_mouse(case, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(case)
        hardware['monitor'](case, 'sendkey r 35')
        hardware['text'](case, 'typed', 206, 269, 'r', 'e9edf2', '263b4c', rows=14)
        label = 'HID1 K=00000010 M=00000060 RX=00000020 OC=00000001 EDGE=00000060 FAIL=00000000 T=00000000'
        hardware['wait_frame'](case, 'edge-masks', lambda frame: diag_row(frame,90,label))
        events = [line for line in serial.read_text().splitlines()
                  if line==released or line.startswith('K64-USB-DEVICE ')]
        if events!=USB_RECORDS+[released,released]+USB_RECORDS[2:]:
            raise ValueError(f'expected one fenced rebind per changed port: {events}')

    boot(art,fixture,ps2=False,exercise=exercise)
    print('PASS: coalesced boot replacement, missed CSC, handoff OC latch and sibling input')


def check_root_reconcile(art, bin_dir):
    # Suppress the boot keyboard observation and its initial change bit.
    # The mouse has a live slot when we clear PP during desktop takeover.
    # One empty port reports OC, another refuses all power writes.
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('drivers/usb/xhci-enumeration.inc', '.port:\n        mov     eax, [r12]\n        test    eax,XHCI_PORT_OVERCURRENT',
         '''.port:
        cmp     r14d,5
        jne     .ordinary
        mov     eax,[r12]
        and     eax,XHCI_PORT_POWER or XHCI_PORT_INDICATOR or XHCI_PORT_CHANGES
        mov     [r12],eax
        jmp     .next
.ordinary:
        mov     eax, [r12]
        test    eax,XHCI_PORT_OVERCURRENT'''),
        ('desktop/desktop.inc', '        mov     byte [xhci_ports_live],1',
         '''        mov     byte [xhci_ports_live],1
        mov     byte [xhci_ports_ppc],1
        mov     rax,[xhci_operational]
        mov     dword [rax+XHCI_PORTSC+5*XHCI_PORT_STRIDE],0'''),
        ('drivers/usb/xhci-root-runtime.inc', '        mov     eax,[rsi]',
         '''        mov     eax,[rsi]
        cmp     ebx,2
        ja      .actual
        xor     eax,eax
        cmp     ebx,1
        jne     .actual
        cmp     byte [test_oc],0
        jne     .actual
        mov     byte [test_oc],1
        mov     eax,XHCI_PORT_OVERCURRENT
.actual:'''),
        ('drivers/usb/xhci-root-runtime.inc','        mov     [rsi],edx',
         '''        cmp     ebx,1
        je      .violation
        cmp     ebx,2
        jne     .actual_write
        inc     byte [test_writes]
        cmp     byte [test_writes],1
        je      .level
.violation:
        mov     byte [xhci_online],0
        jmp     .done
.actual_write:
        mov     [rsi],edx'''),
        ('drivers/usb/xhci-root-runtime.inc','xhci_root_reconcile:',
         '''test_oc db 0
test_writes db 0
xhci_root_reconcile:'''),
        ('drivers/usb/xhci-root-runtime.inc','        mov     [rcx+rdx*8],rax',
         '''        cmp     edx,5
        jne     .store_due
        add     rax,160
.store_due:
        mov     [rcx+rdx*8],rax'''),
    ])

    def recovered(case, messages):
        def records():
            return [line for line in (case / 'serial.log').read_text().splitlines()
                    if line.startswith('K64-USB-DEVICE ')]
        hardware['wait_frame'](case, 'root-recovered', lambda _: USB_RECORDS[1] in records())
        expected = [USB_RECORDS[i] for i in (0, 2, 3, 2, 1)]
        if records() != expected:
            raise ValueError(f'unexpected root recovery order: {records()}')
        select_mouse(case, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(case)
        hardware['monitor'](case, 'sendkey k 35')
        hardware['text'](case, 'recovered-key', 206, 269, 'k', 'e9edf2', '263b4c', rows=14)
        if records() != expected:
            raise ValueError('reappearing device was enumerated repeatedly')

    boot(art, fixture, ps2=False, exercise=recovered)
    print('PASS: late keyboard and repowered mouse bind independently without resetting stable ports')


def check_hub_disabled(art, bin_dir):
    # Disable the mouse twice on the first attachment, then once on replug.
    # Real class requests leave the hub and sibling keyboard operational.
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('drivers/usb/xhci-hub.inc', 'xhci_hub_bind_port:',
         '''test_disables db 3
test_key_sample db 1
test_failed_reset db 'K64-TEST-RESET-DISABLED',13,10,0
xhci_hub_bind_port:'''),
        ('drivers/usb/xhci-hub.inc', '.out:\n        input_leave\n        ret\n\n; R12D = downstream port',
         '''.out:
        test    eax,eax
        jnz     .leave
        cmp     r12d,2
        jne     .leave
        cmp     byte [test_disables],0
        je      .leave
        dec     byte [test_disables]
        mov     ecx,USB_HUB_CLEAR_PORT or (1 shl 16)
        call    xhci_hub_port_request
.leave:
        input_leave
        ret

; R12D = downstream port'''),
        ('drivers/usb/xhci-hub.inc', '        test    bl,USB_HUB_ENABLED',
         '''        cmp     r12d,3
        jne     .normal_reset
        lea     rcx,[test_failed_reset]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        and     ebx,not USB_HUB_ENABLED
.normal_reset:
        test    bl,USB_HUB_ENABLED'''),
        ('drivers/usb/xhci-hub-runtime.inc', '        mov     eax,[r12+XHCI_HUB_STATUS]',
         '''        mov     eax,[r12+XHCI_HUB_STATUS]
        cmp     ebx,1
        jne     .ordinary
        cmp     byte [test_key_sample],0
        je      .ordinary
        dec     byte [test_key_sample]
        and     eax,not USB_HUB_ENABLED
        or      eax,USB_HUB_CHANGED_ENABLE
.ordinary:'''),
    ])
    mouse = 'usb-mouse,bus=xhci.0,port=1.2,usb_version=1'
    devices = ('qemu-xhci,id=xhci,p2=4,p3=4', 'usb-hub,bus=xhci.0,port=1',
               'usb-kbd,bus=xhci.0,port=1.1,usb_version=1', mouse + ',id=hm',
               'usb-hub,bus=xhci.0,port=1.3')
    serial = art/'serial.log'
    released = 'K64-USB-SLOT-RELEASED'
    bound = 'vid=0627 pid=0001 flags=02'
    with hardware['machine'](art, fixture, RAMDISK, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=devices):
        hardware['wait_frame'](art, 'retired',
                               lambda _: serial.exists() and serial.read_text().count(released) >= 2)
        time.sleep(1)
        log = serial.read_text()
        if log.count(released) != 2 or log.count(bound) != 2:
            raise ValueError('disabled port reset repeatedly or disturbed the keyboard')
        hardware['monitor'](art, 'device_del hm')
        time.sleep(.5)
        hardware['monitor'](art, 'device_add ' + mouse + ',id=hm2')
        hardware['wait_frame'](art, 'recovered', lambda _: serial.read_text().count(bound) >= 4)
        select_mouse(art, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(art)
        hardware['monitor'](art, 'sendkey j 35')
        hardware['text'](art, 'hub-key', 206, 269, 'j', 'e9edf2', '263b4c', rows=14)
        log = serial.read_text()
        if log.count('K64-TEST-RESET-DISABLED') != 2:
            raise ValueError('initial reset failure did not receive exactly one retry')
        if log.count(released) != 3 or log.count(bound) != 4 or log.count('vid=0627 pid=0001 flags=01') != 1:
            raise ValueError('wrong hub retry count after physical replug')
    print('PASS: hub port disable retries once per attachment and preserves sibling input')


def check_hub_power(art, bin_dir):
    # Model independent switches and power loss in GET_STATUS. The controller
    # handles the real SET_FEATURE, slot removal, resets and HID transfers.
    hub = 'drivers/usb/xhci-hub.inc'
    runtime = 'drivers/usb/xhci-hub-runtime.inc'
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('kernel64.asm', "include 'fasm2_compat.inc'", "K64_USB_DIAG = 1\ninclude 'fasm2_compat.inc'"),
        (hub, '        mov     [rsp+56],eax             ; wHubCharacteristics',
         '''        and     eax,not 3
        or      eax,1
        mov     [rsp+56],eax
        mov     dword [rsp+52],350'''),
        (hub, '        mov     eax,[xhci_descriptor]\n        test    eax,USB_HUB_OVERCURRENT or USB_HUB_CHANGED_OVERCURRENT\n        jz      .power_status',
         '''        mov     eax,[xhci_descriptor]
        or      eax,USB_HUB_POWERED
        cmp     r12d,2
        jb      .startup_sample
        je      .startup_off
        cmp     r12d,3
        je      .startup_fault
        cmp     r12d,4
        jne     .startup_sample
        or      eax,USB_HUB_OVERCURRENT
        jmp     .startup_off
.startup_fault:
        or      eax,USB_HUB_CHANGED_OVERCURRENT
.startup_off:
        and     eax,not USB_HUB_POWERED
.startup_sample:
        test    eax,USB_HUB_OVERCURRENT or USB_HUB_CHANGED_OVERCURRENT
        jz      .power_status'''),
        (hub, '.switch_on:', '''.switch_on:
        cmp     r12d,2
        jne     test_power_failed
        inc     byte [test_startup_writes]'''),
        (hub, '.power_wait:', '''.power_wait:
        cmp     byte [test_startup_writes],1
        jne     test_power_failed
        test    qword [xhci_hub_no_repower],8
        jz      test_power_failed
        ; Verify the active fault separately, then isolate the runtime latch.
        btr     qword [xhci_hub_no_repower],4
        jnc     test_power_failed
        btr     qword [xhci_hub_oc],4'''),
        (hub, '        mov     ecx,USB_HUB_SET_PORT or (USB_HUB_RESET shl 16)',
         '''        cmp     byte [xhci_live_binding],0
        je      .allow_reset
        cmp     r12d,2
        jne     test_power_failed
        cmp     byte [test_power_complete],1
        jne     test_power_failed
        mov     rax,[irq_tick_count]
        cmp     rax,[test_power_deadline]
        jb      test_power_failed
.allow_reset:
        mov     ecx,USB_HUB_SET_PORT or (USB_HUB_RESET shl 16)'''),
        (runtime, 'xhci_hub_control_event:',
         '''test_startup_writes db 0
test_power_complete db 0
test_power_samples db 0
test_power_glitch db 1
test_power_oc db 1
test_power_deadline dq 0
test_power_error db 'K64-TEST-HUB-POWER-FAILED',13,10,0
test_power_ok db 'K64-TEST-HUB-POWER-OK',13,10,0
test_power_failed:
        lea     rcx,[test_power_error]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        ud2
xhci_hub_control_event:'''),
        (runtime, '        mov     eax,[r12+XHCI_HUB_STATUS]',
         '''        mov     eax,[r12+XHCI_HUB_STATUS]
        or      eax,USB_HUB_POWERED
        cmp     ebx,2
        je      .mouse
        cmp     ebx,3
        je      .loss                   ; startup fault must remain latched
        cmp     ebx,4
        jne     .keyboard
        ; An active fault cancels a pending bind and inhibits later writes.
        and     eax,not USB_HUB_POWERED
        cmp     byte [test_power_oc],0
        je      .sampled
        dec     byte [test_power_oc]
        cmp     dword [xhci_downstream_rebind_index],-1
        jne     test_power_failed
        mov     [xhci_downstream_rebind_index],ebx
        mov     qword [xhci_downstream_rebind_due],-1
        or      eax,USB_HUB_CONNECTED or USB_HUB_OVERCURRENT or USB_HUB_CHANGED_OVERCURRENT
        jmp     .sampled
.keyboard:
        cmp     ebx,1
        jne     .sampled
        cmp     byte [test_power_glitch],0
        je      .sampled
        dec     byte [test_power_glitch]
        jmp     .loss
.mouse:
        cmp     byte [test_power_complete],0
        jne     .sampled
        inc     byte [test_power_samples]
.loss:
        and     eax,not USB_HUB_POWERED
.sampled:'''),
        (runtime, '        mov     byte [xhci_hub_probe_feature],USB_HUB_POWER',
         '''        cmp     ebx,2
        jne     test_power_failed
        cmp     byte [test_power_samples],2
        jb      test_power_failed
        cmp     byte [test_power_complete],0
        jne     test_power_failed
        mov     byte [xhci_hub_probe_feature],USB_HUB_POWER'''),
        (runtime, '        mov     eax,[r12+XHCI_HUB_POWER_TICKS]',
         '''        inc     byte [test_power_complete]
        mov     rax,[irq_tick_count]
        add     rax,35
        mov     [test_power_deadline],rax
        lea     rcx,[test_power_ok]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     eax,[r12+XHCI_HUB_POWER_TICKS]'''),
    ])
    devices = ('qemu-xhci,id=xhci,p2=4,p3=4', 'usb-hub,bus=xhci.0,port=1',
               'usb-kbd,bus=xhci.0,port=1.1,usb_version=1',
               'usb-mouse,bus=xhci.0,port=1.2,usb_version=1')
    serial = art/'serial.log'
    bound = 'vid=0627 pid=0001 flags=02'
    with hardware['machine'](art, fixture, RAMDISK, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=devices):
        def rebound(_):
            log = serial.read_text() if serial.exists() else ''
            if 'K64-TEST-HUB-POWER-FAILED' in log:
                raise ValueError('incorrect port, timing or repeated power request')
            return log.count(bound)>=2

        hardware['wait_frame'](art, 'repowered', rebound)
        font = (REPO / 'kernel/desktop/assets/classic-font.raw').read_bytes()
        # QEMU versions differ in the number of unused hub ports. Check PP
        # for ports 1..3, and all attachment, fault and attempted-write bits.
        suffix = '6 C=0000000000000006 OC=0000000000000018 W=0000000000000004'
        def matches(frame, offset, text):
            pixels = b''.join(b'\xff\xff\xff' if c < 5 and font[ord(ch)*9+r] & (1 << c)
                              else bytes.fromhex('36455b')
                              for r in range(9) for ch in text for c in range(6))
            return hardware['crop'](frame,334+offset*6,104,len(text)*6,9)==pixels

        hardware['wait_frame'](art, 'hub-masks', lambda frame:
                               matches(frame,0,'HUB1 PP=') and matches(frame,23,suffix))
        select_mouse(art, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(art)
        hardware['monitor'](art, 'sendkey h 35')
        hardware['text'](art, 'hub-key', 206, 269, 'h', 'e9edf2', '263b4c', rows=14)
        log = serial.read_text()
        if (log.count('K64-TEST-HUB-POWER-OK')!=1 or log.count(bound)!=2 or
                log.count('K64-USB-SLOT-RELEASED')!=1 or 'K64-TEST-HUB-POWER-FAILED' in log):
            raise ValueError('unexpected power recovery count or sibling disruption')
    print('PASS: USB2 per-port power recovery, debounce, overcurrent inhibit and sibling keyboard')


def check_hub_resume(art, bin_dir):
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('drivers/usb/xhci-hub.inc', '        call    xhci_hub_bind_port',
         '''        call    xhci_hub_bind_port
        test    eax,eax
        jnz     .test_done
        cmp     r12d,2
        jne     .test_done
        mov     ecx,USB_HUB_SET_PORT or (USB_HUB_PORT_SUSPEND shl 16)
        call    xhci_hub_port_request
.test_done:'''),
        ('drivers/usb/xhci-hub-runtime.inc', '.awake:\n        btr     qword [xhci_hub_resume_sent],rbx',
         '''.awake:
        btr     qword [xhci_hub_resume_sent],rbx
        jnc     .unaffected
        cmp     ebx,2
        jne     .unaffected
        input_enter
        mov     ebp,eax
        lea     rcx,[test_hub_woke]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     eax,ebp
        input_leave
.unaffected:'''),
        ('drivers/usb/xhci-hub-runtime.inc', 'xhci_hub_control_event:',
         '''test_hub_timeout db 'K64-TEST-HUB-TIMEOUT',13,10,0
test_hub_woke db 'K64-TEST-HUB-RESUMED',13,10,0
xhci_hub_control_event:'''),
        ('drivers/usb/xhci-hub-runtime.inc', '        mov     eax,[r12+XHCI_HUB_STATUS]',
         '''        mov     eax,[r12+XHCI_HUB_STATUS]
        cmp     ebx,3
        jne     .unchanged
        or      eax,USB_HUB_SUSPENDED    ; new tablet ignores CLEAR_FEATURE
.unchanged:'''),
        ('drivers/usb/xhci-hub-runtime.inc', '        call    xhci_release_suspended_input',
         '''        call    xhci_release_suspended_input
        input_enter
        mov     ebp,eax
        lea     rcx,[test_hub_timeout]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     eax,ebp
        input_leave'''),
    ])
    devices = ('qemu-xhci,id=xhci,p2=4,p3=4', 'usb-hub,bus=xhci.0,port=1',
               'usb-kbd,bus=xhci.0,port=1.1,usb_version=1',
               'usb-mouse,id=hm,bus=xhci.0,port=1.2,usb_version=1')
    serial = art/'serial.log'
    with hardware['machine'](art, fixture, RAMDISK, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=devices):
        hardware['wait_frame'](art, 'hub-awake',
                               lambda _: serial.is_file() and 'K64-TEST-HUB-RESUMED' in serial.read_text())
        select_mouse(art, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(art)
        hardware['monitor'](art, 'sendkey h 35')
        hardware['text'](art, 'hub-key', 206, 269, 'h', 'e9edf2', '263b4c', rows=14)
        log = serial.read_text()
        if log.count('K64-TEST-HUB-RESUMED') != 1 or 'K64-USB-SLOT-RELEASED' in log:
            raise ValueError('hub resume repeated or detached a device')
        reply = hardware['monitor'](art, 'device_add usb-tablet,id=stuck,bus=xhci.0,port=1.3,usb_version=1')
        if 'Error' in reply:
            raise ValueError(reply)
        marker = 'K64-TEST-HUB-TIMEOUT'
        hardware['wait_frame'](art, 'hub-retry-limit', lambda _: serial.read_text().count(marker) >= 2)
        hardware['monitor'](art, 'sendkey i 35')
        hardware['text'](art, 'hub-still-live', 206, 269, 'hi', 'e9edf2', '263b4c', rows=14)
        time.sleep(1.2)
        log = serial.read_text()
        if log.count(marker) != 2 or log.count('K64-USB-SLOT-RELEASED') != 1:
            raise ValueError('a persistently suspended tablet should be re-enumerated exactly once')
    print('PASS: USB2 hub resumes a mouse, retries a stuck tablet once and preserves keyboard input')


def check_root_disabled(art, bin_dir):
    # QEMU 8.2 does not implement a write-one disable on PORTSC.PED.
    # Change only the sampled enable level, keeping real USB devices, rings,
    # slot retirement, resets and descriptor reads in the guest.
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('drivers/usb/xhci-root-runtime.inc', 'xhci_root_reconcile:',
         '''test_keyboard_seen db 0
test_mouse_rebound db 0
xhci_root_reconcile:'''),
        ('drivers/usb/xhci-root-runtime.inc', '        mov     eax,[rsi]',
         '''        mov     eax,[rsi]
        cmp     ebx,5
        jne     .test_mouse
        ; One scan only. A transient PED drop must not retire the keyboard.
        cmp     byte [test_keyboard_seen],0
        jne     .ordinary
        mov     byte [test_keyboard_seen],1
        jmp     .test_disabled
.test_mouse:
        cmp     ebx,7
        je      .test_disabled          ; tablet remains disabled even after retry
        cmp     ebx,6
        jne     .ordinary
        cmp     byte [test_mouse_rebound],0
        jne     .ordinary
.test_disabled:
        and     eax,not XHCI_PORT_ENABLED
.ordinary:'''),
        ('drivers/usb/xhci-root-runtime.inc', '        call    xhci_enumerate_port',
         '''        cmp     edx,6
        jne     .bind_port
        mov     byte [test_mouse_rebound],1
.bind_port:
        call    xhci_enumerate_port'''),
    ])

    def exercise(case, messages):
        serial = case/'serial.log'
        released = 'K64-USB-SLOT-RELEASED'
        hardware['wait_frame'](case, 'disabled-retired',
                               lambda _: serial.read_text().count(released) >= 3)
        select_mouse(case, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(case)
        hardware['monitor'](case, 'sendkey k 35')
        hardware['text'](case, 'keyboard-stable', 206, 269, 'k', 'e9edf2', '263b4c', rows=14)
        log = serial.read_text().splitlines()
        devices = [m for m in log if m.startswith('K64-USB-DEVICE ')]
        if devices != USB_RECORDS + USB_RECORDS[2:] or log.count(released) != 3:
            raise ValueError(f'unexpected slot recovery: {devices}, releases={log.count(released)}')
        events = [m for m in log if m == released or m.startswith('K64-USB-DEVICE ')]
        if events[4:6] != [released, released]:
            raise ValueError('a replacement slot was published before both DMA fences')
        # A real detach must clear the retry budget and allow a fresh tablet.
        hardware['monitor'](case, 'device_del hidtablet')
        time.sleep(.4)
        hardware['monitor'](case, 'device_add usb-tablet,id=tablet2,bus=xhci.0,port=3')
        hardware['wait_frame'](case, 'tablet-replug',
                               lambda _: serial.read_text().count(USB_RECORDS[3]) >= 4
                               and serial.read_text().splitlines().count(released) >= 5)
        time.sleep(1.3)
        log = serial.read_text().splitlines()
        if log.count(USB_RECORDS[3]) != 4 or log.count(released) != 5:
            raise ValueError('tablet retry budget did not restart exactly once after hotplug')

    boot(art, fixture, ps2=False, exercise=exercise)
    print('PASS: transient disable, one recovery per attachment, retirement fences and hotplug')


def check_root_resume(art, bin_dir):
    # Put the real QEMU USB2 keyboard and mouse links in U3 after their
    # endpoints have outstanding reports. Observe the actual PORTSC return
    # to U0 and require both input streams to survive without a new slot.
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('desktop/desktop.inc', '        mov     byte [xhci_ports_live],1',
         '''        mov     byte [xhci_ports_live],1
        mov     rax,[xhci_operational]
        mov     ecx,XHCI_PORT_POWER or XHCI_PORT_LWS or XHCI_PORT_U3
        mov     [rax+XHCI_PORTSC+4*XHCI_PORT_STRIDE],ecx
        mov     [rax+XHCI_PORTSC+5*XHCI_PORT_STRIDE],ecx'''),
        ('drivers/usb/xhci-root-resume.inc', 'xhci_root_resume:',
         '''test_resume_started dq 0
test_resume_seen dd 0
test_resume_ok db 'K64-TEST-HID-RESUMED',13,10,0
xhci_root_resume:'''),
        ('drivers/usb/xhci-root-resume.inc', '        or      ecx,XHCI_PORT_RESUME',
         '''        bts     dword [test_resume_seen],ebx
        jc      .violation
        mov     rax,[irq_tick_count]
        mov     [test_resume_started],rax
        or      ecx,XHCI_PORT_RESUME'''),
        ('drivers/usb/xhci-root-resume.inc', '.u0:',
         '''.violation:
        mov     byte [xhci_online],0
        ret
.u0:
        mov     rax,[irq_tick_count]
        sub     rax,[test_resume_started]
        cmp     rax,3
        jb      .violation
        test    ecx,XHCI_PORT_ENABLED or XHCI_PORT_RESET or XHCI_PORT_CHANGES
        jnz     .violation'''),
        ('drivers/usb/xhci-root-resume.inc', '.active:\n        cmp     qword [r10],0',
         '''.active:
        cmp     qword [r10],0
        jge     .return_active
        lea     ecx,[rbx+8]
        bts     dword [test_resume_seen],ecx
        cmp     dword [test_resume_seen],0x6060
        jne     .return_active
        input_enter
        lea     rcx,[test_resume_ok]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        input_leave
        lea     r10,[xhci_resume_due]
        lea     r10,[r10+rbx*8]
.return_active:
        cmp     qword [r10],0'''),
    ])

    def resumed(case, messages):
        serial = case/'serial.log'
        hardware['wait_frame'](case, 'links-active',
                               lambda _: 'K64-TEST-HID-RESUMED' in serial.read_text())
        select_mouse(case, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(case)
        hardware['monitor'](case, 'sendkey w 35')
        hardware['text'](case, 'resumed-key', 206, 269, 'w', 'e9edf2', '263b4c', rows=14)
        records = [line for line in serial.read_text().splitlines() if line.startswith('K64-USB-DEVICE ')]
        if records != USB_RECORDS:
            raise ValueError(f'unexpected re-enumeration on resume: {records}')

    boot(art, fixture, ps2=False, exercise=resumed)
    print('PASS: suspended root keyboard and mouse resume and deliver input on the original slots')
    check_stuck_resume(art / 'stuck', bin_dir)


def check_stuck_resume(art, bin_dir):
    # Model links stuck in remote wake. Keep the real connect, power,
    # enable and change bits, and the real Disable Slot / reset path.
    driver = 'drivers/usb/xhci-root-resume.inc'
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        (driver, 'xhci_root_resume_status:\n        mov     eax,[rsi]',
         """test_u0_tick dq 4 dup 0
test_timeout_count dd 4 dup 0
test_timeout_ok db 'K64-TEST-RESUME-TIMEOUT',13,10,0
test_timeout_bad db 'K64-TEST-RESUME-ERROR',13,10,0
xhci_root_resume_status:
        mov     eax,[rsi]
        cmp     ebx,6
        jb      .real
        and     eax,not XHCI_PORT_PLS
        or      eax,XHCI_PORT_RESUME
.real:"""),
        (driver, '.u0:\n        mov     [rsi],ecx',
         """.u0:
        lea     r8,[test_u0_tick]
        mov     rax,[irq_tick_count]
        mov     [r8+rbx*8-40],rax
        mov     [rsi],ecx"""),
        (driver, '.timeout:\n        mov     qword [r10],-1',
         """.timeout:
        mov     qword [r10],-1
        input_enter
        lea     rcx,[test_timeout_bad]
        lea     r8,[test_u0_tick]
        mov     rax,[irq_tick_count]
        sub     rax,[r8+rbx*8-40]
        cmp     rax,51
        jb      .log
        lea     r8,[test_timeout_count]
        inc     dword [r8+rbx*4-20]
        cmp     dword [r8+4],2           ; port 6, once before and once after rebind
        ja      .log
        cmp     dword [r8+8],1           ; port 7, empty hub
        ja      .log
        cmp     dword [r8+12],1          ; port 8, hub with a tablet
        ja      .log
        lea     rcx,[test_timeout_ok]
.log:
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        input_leave"""),
    ])
    devices = (*DEVICES[:3], 'usb-hub,bus=xhci.0,port=3',
               'usb-hub,bus=xhci.0,port=4', 'usb-tablet,bus=xhci.0,port=4.1,usb_version=1')

    def exercise(case, messages):
        serial = case / 'serial.log'
        marker = 'K64-TEST-RESUME-TIMEOUT'
        hardware['wait_frame'](case, 'bounded-wake', lambda _: serial.read_text().count(marker) >= 4)
        select_mouse(case, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(case)
        hardware['monitor'](case, 'sendkey t 35')
        hardware['text'](case, 'surviving-input', 206, 269, 't', 'e9edf2', '263b4c', rows=14)
        time.sleep(1.2)
        log = serial.read_text().splitlines()
        if log.count(marker) != 4 or 'K64-TEST-RESUME-ERROR' in log:
            raise ValueError('resume timed out too early or retried without a new attachment')
        released = 'K64-USB-SLOT-RELEASED'
        if log.count(released) != 1 or log.count(USB_RECORDS[2]) != 2:
            raise ValueError('expected exactly one slot replacement for the direct mouse')
        if log.index(released) > log.index(USB_RECORDS[2], log.index(USB_RECORDS[2])+1):
            raise ValueError('replacement preceded Disable Slot completion')

    boot(art, fixture, ps2=False, exercise=exercise, devices=devices)
    print('PASS: bounded root resume timeout, one mouse rebind and no hub reset')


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
        ('drivers/usb/xhci.asm',
         '        call    xhci_capture_ports\n        movzx   eax,byte [xhci_ports_powered]\n'
         '        mov     [xhci_pp_before_reset],ax',
         '''        ; Simulate a power loss on one port during handoff.
        mov     eax,[r13 + XHCI_PORTSC]
        and     eax,XHCI_PORT_INDICATOR
        mov     [r13 + XHCI_PORTSC],eax
        call    xhci_capture_ports
        movzx   eax,byte [xhci_ports_powered]
        mov     [xhci_pp_before_reset],ax'''),
        ('drivers/usb/xhci.asm',
         '        call    xhci_capture_ports\n        movzx   eax,byte [xhci_ports_powered]\n'
         '        mov     [xhci_pp_after_reset],ax',
         '''        mov     ecx,[xhci_ports]
        lea     rdx,[r13 + XHCI_PORTSC]
.test_power_off:
        mov     eax,[rdx]
        and     eax, XHCI_PORT_INDICATOR
        mov     [rdx],eax
        test    dword [rdx],XHCI_PORT_POWER
        jnz     .restore
        add     rdx,XHCI_PORT_STRIDE
        dec     ecx
        jnz     .test_power_off
        call    xhci_capture_ports
        movzx   eax,byte [xhci_ports_powered]
        mov     [xhci_pp_after_reset],ax'''),
        ('drivers/usb/xhci-enumeration.inc',
         '        test    dword [rax + XHCI_HCCPARAMS1], XHCI_CAP_PPC\n        jz      .done',
         '''        ; Model a controller that ignores PORTSC writes while halted.
        mov     rax,[xhci_operational]
        test    dword [rax + XHCI_USBSTS], XHCI_HALTED
        jnz     .done'''),
    ])
    messages = boot(art, fixture, ps2=False, exercise=exercise_hid)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK', records=USB_RECORDS)
    ports = [line for line in messages if line.startswith('K64-USB-PORTS ')]
    if ports != ['K64-USB-PORTS total=08 pp=08 conn=04 oc=00 ppc=1']:
        raise ValueError(f'root ports were not powered after reset: {ports}')
    if 'K64-USB-RESET-POWER pp=007/000 fw=008 retry=00/0.00000' not in messages:
        raise ValueError('diagnostic missed the simulated handoff or reset power drop')
    if not any('id=8086:A36D stage=08' in line for line in messages):
        raise ValueError('Intel xHCI did not finish initialization')
    print('PASS: Intel reset guard runs and root-port power is restored after Run')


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


def check_keyboard_coexistence(case, bin_dir):
    # Interleave real USB reports with partial PS/2 sequences. QEMU chooses
    # one keyboard for sendkey, so inject the 8042 bytes at its decoder.
    fixture = hardware['fixture_kernel'](case, bin_dir, [
        ('drivers/usb/hid-boot-keys.inc', 'xhci_emit_key:\n        jmp     input_keyboard_irq.usb',
         """xhci_emit_key:
        cmp     edx,0x1e
        je      .a
        cmp     edx,0x30
        je      .b
        cmp     edx,0x2e
        je      .c
        cmp     edx,0x20
        je      .d
        jmp     input_keyboard_irq.usb
.a:
        sub     rsp,40
        mov     al,INPUT_SC_LSHIFT
        call    input_keyboard_irq.decode
        mov     al,INPUT_SCANCODE_E0
        call    input_keyboard_irq.decode
        mov     edx,0x1e
        call    input_keyboard_irq.usb
        cmp     qword [input_kbd_e0],1
        jne     .bad
        mov     al,0x9d
        call    input_keyboard_irq.decode
        jmp     .done
.b:
        sub     rsp,40
        ; PS/2 and USB hold the same Shift and B. Dropping the USB
        ; modifier must not release the Shift still owned by PS/2.
        mov     edx,INPUT_SC_LSHIFT
        call    input_keyboard_irq.usb
        mov     edx,INPUT_SC_LSHIFT or INPUT_SCANCODE_BREAK
        call    input_keyboard_irq.usb
        mov     edx,0x30
        call    input_keyboard_irq.usb
        mov     al,0x30
        call    input_keyboard_irq.decode
        mov     al,0xb0
        call    input_keyboard_irq.decode
        cmp     byte [input_key_sources+0x30],2
        jne     .bad
        mov     al,INPUT_SC_LSHIFT or INPUT_SCANCODE_BREAK
        call    input_keyboard_irq.decode
        jmp     .done
.c:
        sub     rsp,40
        mov     al,INPUT_SCANCODE_E1
        call    input_keyboard_irq.decode
        mov     edx,0x2e
        call    input_keyboard_irq.usb
        cmp     qword [input_kbd_e1],2
        jne     .bad
        mov     al,0x1d
        call    input_keyboard_irq.decode
        mov     al,0x45
        call    input_keyboard_irq.decode
        jmp     .done
.d:
        sub     rsp,40
        mov     al,INPUT_SC_CTRL
        call    input_keyboard_irq.decode
        mov     edx,INPUT_RAW_E0_FLAG or INPUT_SC_CTRL
        call    input_keyboard_irq.usb
        mov     al,INPUT_SC_CTRL or INPUT_SCANCODE_BREAK
        call    input_keyboard_irq.decode
        test    byte [input_kbd_mods],INPUT_MOD_CTRL
        jz      .bad
        mov     edx,INPUT_RAW_E0_FLAG or INPUT_SC_CTRL or INPUT_SCANCODE_BREAK
        call    input_keyboard_irq.usb
        test    byte [input_kbd_mods],INPUT_MOD_CTRL
        jnz     .bad
        mov     edx,0x20
        call    input_keyboard_irq.usb
        lea     rcx,[test_dual_ok]
        jmp     .log
.bad:
        lea     rcx,[test_dual_error]
.log:
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
.done:
        add     rsp,40
        ret
test_dual_error db 'K64-TEST-DUAL-ERROR',13,10,0
test_dual_ok db 'K64-TEST-DUAL-OK',13,10,0"""),
    ])

    def exercise(vm, messages):
        exercise_coexistence(vm, messages)
        monitor = hardware['monitor']
        serial = vm / 'serial.log'
        for key in 'abcd':
            monitor(vm, f'sendkey {key} 35')
            time.sleep(.12)
        log = serial.read_text()
        if 'K64-TEST-DUAL-ERROR' in log or 'K64-TEST-DUAL-OK' not in log:
            raise ValueError('mixed keyboard source or prefix state was lost')
        hardware['text'](vm, 'combined', 206, 269, 'ABcd', 'e9edf2', '263b4c', rows=14)
        monitor(vm, 'device_del hidkbd')
        hardware['wait_frame'](vm, 'removed', lambda _: 'K64-USB-SLOT-RELEASED' in serial.read_text())
        monitor(vm, 'sendkey shift-e 40')
        hardware['text'](vm, 'ps2', 206, 269, 'ABcdE', 'e9edf2', '263b4c', rows=14)
        monitor(vm, 'device_add usb-kbd,id=second,bus=xhci.0,port=1,usb_version=1')
        hardware['wait_frame'](vm, 'reattached', lambda _: serial.read_text().count(USB_RECORDS[1]) == 2)
        monitor(vm, 'sendkey a 35')
        hardware['text'](vm, 'usb', 206, 269, 'ABcdEA', 'e9edf2', '263b4c', rows=14)
        print('PASS: interleaved USB and PS/2 keyboard input, prefix isolation and replug')

    messages = boot(case, fixture, ps2=True, exercise=exercise)
    expect(messages, 'K64-INPUT-OK', 'K64-XHCI-OK', records=USB_RECORDS)


def check_diagnostic_display(art, bin_dir):
    prefix = 'USB-DIAG 1B36:000D S=08 PP=08/08 C=04 OC=00 HID=03 PS2=03 RX='
    reset_power = ' P=008/008 F=008 R=00/0.00000'
    font = (REPO / 'kernel/desktop/assets/classic-font.raw').read_bytes()

    def pixel_text(label):
        return b''.join(
            b'\xff\xff\xff' if c < 5 and font[ord(ch) * 9 + r] & (1 << c)
            else bytes.fromhex('36455b')
            for r in range(9) for ch in label for c in range(6)
        )

    initial = tuple(pixel_text(prefix + seen + reset_power) for seen in '01')

    def crop_status(frame):
        return hardware['crop'](frame, 334, 48, (len(prefix) + 1 + len(reset_power)) * 6, 9)

    with hardware['machine'](art, bin_dir, RAMDISK, devices=DEVICES):
        def root_masks(frame, current):
            label = ('ROOT32 F=000000FF P=000000FF/000000FF PP=000000FF '
                     f'C=00000078/{current:08X} OC=00000000 W00000000')
            links = f'LINK32 RESET-C=00000078/00000078 EN={current:08X} U3=00000000 WAKE=00000000 OK=00000000 D=00000000'
            return (hardware['crop'](frame, 334, 62, len(label) * 6, 9) == pixel_text(label)
                    and hardware['crop'](frame, 334, 76, len(links) * 6, 9) == pixel_text(links))

        hardware['wait_frame'](art, 'diagnostic-initial',
                               lambda f: crop_status(f) in initial and root_masks(f, 0x78))
        select_mouse(art, r'(?:USB|HID) Mouse')
        open_tinypad_with_pointer(art)
        hardware['wait_frame'](art, 'diagnostic-status', lambda f: crop_status(f) == initial[1])
        hardware['monitor'](art, 'device_del hidmouse')
        hardware['wait_frame'](art, 'diagnostic-unplug', lambda f: root_masks(f, 0x58))
        hardware['monitor'](art, 'device_add usb-mouse,id=replug,bus=xhci.0,port=2')
        hardware['wait_frame'](art, 'diagnostic-replug', lambda f: root_masks(f, 0x78))
    print('PASS: USB-DIAG reports input and preserves firmware masks across mouse unplug/replug')
    check_dual_diagnostics(art / 'dual', bin_dir)


def diag_row(frame, y, label):
    font = (REPO / 'kernel/desktop/assets/classic-font.raw').read_bytes()

    pixels = b''.join(b'\xff\xff\xff' if col < 5 and font[ord(ch)*9+r] & (1 << col)
                          else bytes.fromhex('36455b')
                          for r in range(9) for ch in label for col in range(6))
    return hardware['crop'](frame, 334, y, len(label)*6, 9) == pixels

def check_dual_diagnostics(art, bin_dir):
    serial = art / 'serial.log'
    devices = (DEVICES[0], 'qemu-xhci,id=secondary,p2=4,p3=4', DEVICES[1],
               DEVICES[2].replace('bus=xhci.', 'bus=secondary.'))
    with hardware['machine'](art, bin_dir, RAMDISK, devices=devices, serial=f'file:{serial}'):
        hardware['wait_frame'](art, 'ready', lambda _: serial.exists() and
                               'K64-FOUNDATION-OK' in serial.read_text())
        hosts = re.findall(r'K64-USB-HOST bdf=([0-9A-F]{4})', serial.read_text())
        if len(hosts) != 2 or hosts[0] == hosts[1]:
            raise ValueError(f'expected two PCI addresses, got {hosts}')

        def visible(frame, connected):
            common = '1B36:000D S=08 PP=08/08 C='
            return (diag_row(frame, 48, f'USB {hosts[0]} {common}01 OC=00 HID=01')
                    and diag_row(frame, 90, f'USB {hosts[1]} {common}{connected:02X} OC=00 HID={2*connected:02X}'))

        hardware['wait_frame'](art, 'both', lambda f: visible(f, 1)
                               and diag_row(f,132,'HID1 K=00000010 M=00000000 RX=00000000 OC=00000000 EDGE=00000000')
                               and diag_row(f,146,'HID2 K=00000000 M=00000020'))
        select_mouse(art, r'(?:USB|HID) Mouse')
        hardware['monitor'](art, 'mouse_move 3 2')
        hardware['wait_frame'](art, 'pointer-rx', lambda f:
                               diag_row(f,146,'HID2 K=00000000 M=00000020 RX=00000020'))
        hardware['monitor'](art, 'device_del hidmouse')
        hardware['wait_frame'](art, 'keyboard', lambda f: visible(f, 0)
                               and diag_row(f,146,'HID2 K=00000000 M=00000000 RX=00000000'))
        for device in ('usb-hub,id=secondhub,bus=secondary.0,port=2',
                       'usb-mouse,id=secondmouse,bus=secondary.0,port=2.3,usb_version=1'):
            reply = hardware['monitor'](art, 'device_add '+device)
            if 'Error' in reply:
                raise ValueError(reply)
        def hubs(frame):
            return (visible(frame,1) and diag_row(frame,160,'HUB1 PP=0000000000000000 C=0000000000000000')
                    and diag_row(frame,174,'HUB2 PP=00000000000001FE C=0000000000000008'))
        hardware['wait_frame'](art, 'secondary-hub', hubs)
        hardware['monitor'](art, 'device_del secondmouse')
        hardware['wait_frame'](art, 'secondary-empty', lambda f:
                               diag_row(f,174,'HUB2 PP=00000000000001FE C=0000000000000000'))
    print('PASS: dual diagnostics distinguish PCI addresses, local HID and hotplugged downstream ports')


def check_dual_hosts(case, bin_dir):
    # Put the keyboard and pointer on independent rings. exercise_hid also
    # moves the mouse to the keyboard controller, then behind a live hub.
    devices = (DEVICES[0], 'qemu-xhci,id=secondary,p2=4,p3=4', DEVICES[1],
               *(device.replace('bus=xhci.', 'bus=secondary.') for device in DEVICES[2:4]))
    messages = boot(case, bin_dir, ps2=False, devices=devices, exercise=exercise_hid)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK', records=USB_RECORDS[1:])
    hosts = [line for line in messages if line.startswith('K64-USB-HOST ')]
    if len(hosts) != 2 or len({line.split()[1] for line in hosts if 'stage=08' in line}) != 2:
        raise ValueError(f'expected two ready xHCI controllers, got {hosts}')
    print('PASS: independent xHCI hosts deliver input and rebind across buses')

    failure = case / 'first-offline'
    fixture = hardware['fixture_kernel'](failure, bin_dir, [
        ('drivers/usb/xhci.asm', '        mov     r8d, XHCI_TRB_NOP shl 10',
         '''if XHCI_INSTANCE = 0
        mov     r8d, XHCI_TRB_DISABLE shl 10
else
        mov     r8d, XHCI_TRB_NOP shl 10
end if'''),
    ])
    devices = ('qemu-xhci,id=broken,p2=4,p3=4', *DEVICES[:4])
    messages = boot(failure, fixture, ps2=False, devices=devices, exercise=exercise_hid)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK', records=USB_RECORDS[1:])
    stages = [line.split('stage=')[1][:2] for line in messages if line.startswith('K64-USB-HOST ')]
    if stages != ['06', '08']:
        raise ValueError(f'expected failed and ready xHCI hosts, got {stages}')
    print('PASS: second controller works after first host command failure')


def check(art, bin_dir):
    check_dual_hosts(art / 'dual-hosts', bin_dir)
    messages = boot(art / 'xhci', bin_dir, ps2=False, exercise=exercise_hid)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK', records=USB_RECORDS)
    print('PASS: xHCI command round-trips and USB 2/3 device descriptor enumeration')
    check_legacy_handoff(art / 'legacy-handoff', bin_dir)
    check_root_power(art / 'root-power', bin_dir)
    check_root_busy(art / 'root-busy', bin_dir)
    check_root_edge(art / 'root-edge', bin_dir)
    check_root_reconcile(art / 'root-reconcile', bin_dir)
    check_root_disabled(art / 'root-disabled', bin_dir)
    check_root_resume(art / 'root-resume', bin_dir)
    check_hub_disabled(art / 'hub-disabled', bin_dir)
    check_hub_power(art / 'hub-power', bin_dir)
    check_hub_resume(art / 'hub-resume', bin_dir)
    check_root_retry(art / 'root-retry', bin_dir)
    check_setup_retry(art / 'setup-retry', bin_dir)
    check_multiple_pointers(art / 'pointers', bin_dir)
    check_multiple_keyboards(art / 'keyboards', bin_dir)
    check_keyboard_media(art / 'keyboard-media', bin_dir)
    check_report_keyboard(art / 'report-keyboard', bin_dir)
    check_nkro(art / 'nkro', bin_dir)
    check_shared_hid(art / 'shared-hid', bin_dir)
    check_pointer_receiver(art / 'pointer-receiver', bin_dir)
    check_receiver(art / 'receiver', bin_dir)
    check_hid_recovery(art / 'hid-recovery', bin_dir)

    messages = boot(art / 'tablet', bin_dir, ps2=False, exercise=exercise_tablet,
                    tablet_only=True)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK',
           records=[entry for entry in USB_RECORDS if 'port=06' not in entry])

    check_consumer(art / 'consumer', bin_dir)
    check_hid_descriptors(art / 'hid-descriptors', bin_dir)
    check_composite_pointer(art / 'composite-pointer', bin_dir)
    check_protocol_stall(art / 'protocol-stall', bin_dir)
    check_multi_tt(art / 'multi-tt', bin_dir)

    numbered = art / 'numbered-tablet'
    fixture = numbered_tablet_fixture(numbered, bin_dir)
    messages = boot(numbered, fixture, ps2=False, tablet_only=True,
                    exercise=lambda case, log: exercise_tablet(case, log, numbered=True))
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK',
           records=[entry for entry in USB_RECORDS if 'port=06' not in entry])

    check_digitizers(art, bin_dir)

    check_keyboard_coexistence(art / 'ps2', bin_dir)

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


def check_digitizers(art, bin_dir):
    for tool, touch in (('pen', False), ('touchscreen', True)):
        case = art / tool
        fixture = digitizer_fixture(case, bin_dir, touch=touch)
        messages = boot(case, fixture, ps2=False, tablet_only=True,
                        exercise=lambda path, log: exercise_tablet(path, log, digitizer=tool))
        expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK',
               records=[entry for entry in USB_RECORDS if 'port=06' not in entry])


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument('--coexistence-only', action='store_true')
    modes.add_argument('--hid-recovery-only', action='store_true')
    modes.add_argument('--receiver-only', action='store_true')
    modes.add_argument('--keyboard-media-only', action='store_true')
    modes.add_argument('--nkro-only', action='store_true')
    modes.add_argument('--report-keyboard-only', action='store_true')
    modes.add_argument('--shared-hid-only', action='store_true')
    modes.add_argument('--pointer-receiver-only', action='store_true')
    modes.add_argument('--keyboards-only', action='store_true')
    modes.add_argument('--pointers-only', action='store_true')
    modes.add_argument('--setup-retry-only', action='store_true')
    modes.add_argument('--root-busy-only', action='store_true')
    modes.add_argument('--root-retry-only', action='store_true')
    modes.add_argument('--root-edge-only', action='store_true')
    modes.add_argument('--root-reconcile-only', action='store_true')
    modes.add_argument('--hub-disabled-only', action='store_true')
    modes.add_argument('--hub-power-only', action='store_true')
    modes.add_argument('--hub-resume-only', action='store_true')
    modes.add_argument('--root-disabled-only', action='store_true')
    modes.add_argument('--dual-diagnostic-only', action='store_true')
    modes.add_argument('--dual-hosts-only', action='store_true')
    modes.add_argument('--root-resume-only', action='store_true')
    modes.add_argument('--root-power-only', action='store_true')
    modes.add_argument('--consumer-only', action='store_true')
    modes.add_argument('--hid-descriptors-only', action='store_true')
    modes.add_argument('--composite-only', action='store_true')
    modes.add_argument('--protocol-stall-only', action='store_true')
    modes.add_argument('--multi-tt-only', action='store_true')
    modes.add_argument('--diagnostic-only', action='store_true')
    modes.add_argument('--digitizer-only', action='store_true')
    modes.add_argument('--no-ps2-build', action='store_true',
                       help='test a K64_NO_PS2=1 build with an emulated i8042 present')
    options = parser.parse_args()
    test = check
    if options.dual_diagnostic_only:
        test = check_dual_diagnostics
    elif options.dual_hosts_only:
        test = check_dual_hosts
    elif options.root_busy_only:
        test = check_root_busy
    elif options.root_edge_only:
        test = check_root_edge
    elif options.root_reconcile_only:
        test = check_root_reconcile
    elif options.hub_disabled_only:
        test = check_hub_disabled
    elif options.hub_power_only:
        test = check_hub_power
    elif options.hub_resume_only:
        test = check_hub_resume
    elif options.root_disabled_only:
        test = check_root_disabled
    elif options.root_resume_only:
        test = check_root_resume
    elif options.root_power_only:
        test = check_root_power
    elif options.coexistence_only:
        test = check_keyboard_coexistence
    elif options.hid_recovery_only:
        test = check_hid_recovery
    elif options.receiver_only:
        test = check_receiver
    elif options.keyboard_media_only:
        test = check_keyboard_media
    elif options.nkro_only:
        test = check_nkro
    elif options.report_keyboard_only:
        test = check_report_keyboard
    elif options.shared_hid_only:
        test = check_shared_hid
    elif options.pointer_receiver_only:
        test = check_pointer_receiver
    elif options.keyboards_only:
        test = check_multiple_keyboards
    elif options.pointers_only:
        test = check_multiple_pointers
    elif options.setup_retry_only:
        test = check_setup_retry
    elif options.root_retry_only:
        test = check_root_retry
    elif options.consumer_only:
        test = check_consumer
    elif options.hid_descriptors_only:
        test = check_hid_descriptors
    elif options.composite_only:
        test = check_composite_pointer
    elif options.protocol_stall_only:
        test = check_protocol_stall
    elif options.multi_tt_only:
        test = check_multi_tt
    elif options.diagnostic_only:
        test = check_diagnostic_display
    elif options.digitizer_only:
        test = check_digitizers
    elif options.no_ps2_build:
        test = check_no_ps2
    test(options.art_dir.resolve(), options.bin_dir.resolve())
