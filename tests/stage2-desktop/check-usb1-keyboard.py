#!/usr/bin/env python3
"""Exercise standalone USB 1.x HID and storage on UHCI or OHCI."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

USB = runpy.run_path(str(Path(__file__).with_name('check-usb-storage.py')))
HW = USB['hardware']
ROOT = HW['REPO']


def reports_fixture(art, bin_dir):
    # Keep QEMU's real control and interrupt transfers. First advertise
    # a report-only keyboard. On the hub, replace its report descriptor
    # with a numbered bitmap and convert packets after DMA. Finally reject
    # SET_PROTOCOL(Boot) and verify fallback to QEMU's report layout.
    keyboard = 'drivers/usb/usb1-keyboard.inc'
    protocol = 'drivers/usb/usb1-hid.inc'
    return HW['fixture_kernel'](art, bin_dir, [
        (keyboard, 'usb1_keyboard_add:\n        input_enter',
         '''test_kbd_count db 0
test_drop_release db 0
test_hold_hub db 0
test_held db 'K64-OHCI-HUB-WAIT',13,10,0
test_pending db 'K64-OHCI-IN-WHILE-BUSY',13,10,0
test_media db 0
test_lost db 'K64-USB1-LOST',13,10,0
test_media_marker db 'K64-USB1-MEDIA',13,10,0
test_led_marker db 'K64-USB1-LED',13,10,0
test_bitmap:
        db 5,1,9,6,0xa1,1,0x85,3,5,7,0x15,0,0x25,1,0x75,1
        db 0x19,0xe0,0x29,0xe7,0x95,8,0x81,2
        db 0x19,4,0x29,29,0x19,30,0x29,59,0x95,56,0x81,2
        db 5,8,9,1,0x95,1,0x91,2
        db 0x85,9,9,2,9,3,0x95,2,0x91,2,0xc0
        db 5,12,9,1,0xa1,1,0x85,4,0x15,0,0x25,1,0x75,1,0x95,1
        db 9,0xb5,0x81,2,0xc0
test_bitmap_end:
usb1_keyboard_add:
        input_enter
        cmp     word [rbx+6],0x0201
        jne     .kbd_fixture
        xor     r13d,r13d                ; mouse must use Boot protocol
        jmp     .fixture_done
.kbd_fixture:
        inc     byte [test_kbd_count]
        cmp     byte [test_kbd_count],1
        jne     .wide
        mov     word [rbx+6],0
.wide:
        inc     r13d                     ; descriptor ends one byte short
        mov     edx,64
.fixture_done:'''),
        (protocol, '        call    xhci_mouse_report_layout',
         '''        cmp     byte [test_kbd_count],2
        jne     .parse
        lea     rsi,[test_bitmap]
        mov     ecx,test_bitmap_end-test_bitmap
.parse:
        call    xhci_mouse_report_layout'''),
        (protocol, '        or      rcx,USB_SET_BOOT\n        call    usb12_control',
         '''        or      rcx,USB_SET_BOOT
        cmp     byte [test_kbd_count],3
        jne     .request
        bts     rcx,15
.request:
        call    usb12_control'''),
        (keyboard, '        mov     [r13+XHCI_HID_LAYOUT],eax',
         '''        mov     [r13+XHCI_HID_LAYOUT],eax
        test    eax,4
        jz      .unmarked
        lea     rcx,[.report_marker]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     eax,[r13+XHCI_HID_LAYOUT]
        jmp     .unmarked
.report_marker db 'K64-USB1-REPORT',13,10,0
.unmarked:'''),
        (keyboard, '.decode:\n        test    dword [r12+XHCI_HID_LAYOUT],2',
         '''.decode:
        cmp     edx,8                    ; actual bytes, not the advertised 64
        jne     .arm
        cmp     byte [test_kbd_count],1
        jne     .child
        cmp     byte [rcx+2],20          ; Q arms one hub request timeout
        jne     .original
        mov     byte [test_hold_hub],1
        jmp     .original
.child:
        cmp     byte [test_kbd_count],2
        jne     .original
        movzx   eax,byte [rcx+2]
        cmp     eax,16                   ; M sends Consumer Next Track
        jne     .not_media
        mov     byte [test_media],1
        mov     word [rcx],0x0104
        mov     edx,2
        jmp     .original
.not_media:
        cmp     byte [test_media],1
        jne     .not_release
        mov     word [rcx],4
        mov     edx,2
        mov     byte [test_media],2
        jmp     .original
.not_release:
        cmp     eax,8                    ; drop release after Shift-E
        jne     .check_release
        mov     byte [test_drop_release],1
        jmp     .bitmap
.check_release:
        cmp     byte [test_drop_release],1
        jne     .bitmap
        mov     byte [test_drop_release],2
        lea     rcx,[test_lost]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        xor     eax,eax
        jmp     .retry
.bitmap:
        mov     dl,[rcx]
        mov     qword [rcx+1],0
        mov     byte [rcx],3
        mov     [rcx+1],dl
        mov     edx,9
        cmp     eax,14                   ; K simulates A..H pressed together
        jne     .single
        mov     byte [rcx+2],0xff
        jmp     .original
.single:
        sub     eax,4
        cmp     eax,55
        ja      .original
        bts     qword [rcx+2],rax
.original:
        test    dword [r12+XHCI_HID_LAYOUT],2'''),
        (keyboard, '        call    usb_consumer_report',
         '''        call    usb_consumer_report
        cmp     byte [rcx],4
        jne     .keys
        movzx   eax,byte [rcx+1]
        cmp     [r12+XHCI_MEDIA_KEYS],eax
        jne     .arm
        lea     rcx,[test_media_marker]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        jmp     .arm'''),
        (protocol, '        or      rcx,rax\n        call    usb12_control\n        jmp     .out',
         '''        or      rcx,rax
        cmp     byte [test_kbd_count],2
        jne     .send
        mov     rax,0x0002000002030921
        cmp     byte [r12+KBD_LED_NEXT],9
        je      .request_id
        mov     rax,0x0002000002090921
.request_id:
        cmp     rcx,rax
        jne     .unsupported
        mov     rax,[rbp+usb12_host]
        cmp     byte [rbp+usb_bot_transport],USB12_OHCI
        je      .ohci
        add     rax,uhci_buffer
        jmp     .data
.ohci:
        add     rax,ohci_buffer
.data:
        mov     dl,[r12+KBD_LED_DATA]
        cmp     byte [r12+KBD_LED_NEXT],9
        jne     .second
        cmp     byte [rax],3
        jne     .unsupported
        and     dl,1
        jmp     .payload
.second:
        cmp     byte [rax],9
        jne     .unsupported
        shr     dl,1
.payload:
        cmp     [rax+1],dl
        jne     .unsupported
.send:
        call    usb12_control
        test    eax,eax
        jnz     .out
        cmp     byte [test_kbd_count],2
        jne     .out
        cmp     byte [r12+KBD_LED_NEXT],0
        jne     .out
        lea     rcx,[test_led_marker]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        xor     eax,eax
        jmp     .out'''),
        # Hold just the requested hub ED at SKIP for one timeout. QEMU
        # still fetches the real periodic TDs and writes the HCCA list.
        ('drivers/usb/ohci-transfer.inc', '        mov     [rdi],r8d',
         '''        cmp     byte [test_hold_hub],1
        jne     .normal_request
        cmp     byte [rbp+usb1_hub_ports],0
        je      .normal_request
        mov     byte [test_hold_hub],2
        mov     dword [rdi],0x4000
        lea     rcx,[test_held]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        jmp     .start_request
.normal_request:
        mov     [rdi],r8d
.start_request:'''),
        (keyboard, '        call    ohci_keyboard_arm\n        jmp     .repeat',
         '''        call    ohci_keyboard_arm
        test    r13,r13
        jz      .repeat
        cmp     byte [test_hold_hub],2
        jne     .repeat
        lea     rcx,[test_pending]
        mov     edx,CPU_PUTS_MAX
        call    cpu_com1_puts
        jmp     .repeat'''),
        ('drivers/usb/ohci-transfer.inc', '        cmp     rax,rbx\n        jb      .wait',
         '''        cmp     rax,rbx
        jb      .wait
        mov     byte [test_hold_hub],0'''),
    ])


def check(art, bin_dir, ohci, reports):
    controller = "pci-ohci" if ohci else "piix3-usb-uhci"
    art.mkdir(parents=True, exist_ok=True)
    marker = art / 'marker'
    marker.write_text('USB keyboard and disk', encoding='ascii')
    disk = art / 'disk.raw'
    disk.write_bytes(USB['builder']['build_image'](manifest={'/USBTEST.TXT': marker})[0])
    drives = (f'if=none,id=data,format=raw,file={disk}',)
    serial = art / 'serial.log'
    desktop = ROOT / 'build/fs-v1/disk-desktop.img'
    devices = (controller+',id=u', 'usb-kbd,bus=u.0,port=1,id=direct,usb_version=1',
               'usb-hub,bus=u.0,port=2,id=hub,ports=3,port-power=on',
               'usb-storage,bus=u.0,port=2.2,id=disk,drive=data',
               'usb-mouse,bus=u.0,port=2.3,usb_version=1')
    with HW['machine'](art, bin_dir, desktop, machine='pc,i8042=off',
                       serial=f'file:{serial}', devices=devices, drives=drives):
        HW['wait_frame'](art, 'desktop', lambda _: serial.is_file() and
                         b'K64-FOUNDATION-OK' in serial.read_bytes())
        USB['require_usb_input'](serial)

        def change(action):
            reply = HW['monitor'](art, action)
            if 'Error:' in reply:
                raise ValueError(reply.split('Error:')[-1])

        USB['open_tinypad'](art)
        USB['keys'](art, 'f3', '1', 'shift-semicolon', 'slash', *'usbtest', 'dot', *'txt', 'ret')
        USB['contents'](art, 'storage', 'USB keyboard and disk')
        USB['keys'](art, 'home', 'shift-u', 's', 'b', 'left', 'x', 'right')
        USB['contents'](art, 'direct', 'Usxb')
        USB['keys'](art, 'caps_lock', 'a', 'caps_lock')
        USB['contents'](art, 'caps', 'UsxbA')
        prefix = 'UsxbA'
        if ohci and reports:
            USB['keys'](art, 'q')
            deadline = time.monotonic() + 5
            while b'K64-OHCI-HUB-WAIT' not in serial.read_bytes():
                if time.monotonic() >= deadline:
                    raise ValueError('hub ED was never held')
                time.sleep(.01)
            USB['keys'](art, 'j', 'v', 'w')
            prefix += 'qjvw'
            USB['contents'](art, 'pending-input', prefix)
            assert serial.read_bytes().splitlines().count(b'K64-OHCI-IN-WHILE-BUSY') >= 6
            print('PASS three key presses and releases during an outstanding OHCI hub request')
        change('sendkey shift 1500')
        time.sleep(.15)
        change('device_del direct')
        time.sleep(1.6)
        change('device_add usb-kbd,bus=u.0,port=2.1,id=child,usb_version=1')
        time.sleep(1.2)
        if reports:
            USB['keys'](art, 'caps_lock', 'caps_lock', 'm')
        USB['keys'](art, 'k', 'shift-e', 'y')
        expected = prefix + ('abcdefgh' if reports else 'k') + 'Ey'
        USB['contents'](art, 'downstream', expected)
        change('sendkey z 850')
        time.sleep(1)
        USB['contents'](art, 'repeat', expected+'zzz')
        change('device_del hub')
        time.sleep(.6)
        change('device_add usb-kbd,bus=u.0,port=1,id=back,usb_version=1')
        time.sleep(1)
        USB['keys'](art, 'home', 'shift-r')
        USB['contents'](art, 'reattach', 'R'+expected+'zzz')
        if reports:
            markers = serial.read_bytes().splitlines()
            assert markers.count(b'K64-USB1-REPORT') == 3
            assert markers.count(b'K64-USB1-MEDIA') == 2
            assert b'K64-USB1-LOST' in markers
            assert markers.count(b'K64-USB1-LED') == 3, markers
    print(f'PASS {controller} reports={reports}, pointer, keyboard, modifiers, arrows, Caps Lock, repeat, hub hotplug and reattach')


def tablet(art, bin_dir, ohci, reports):
    # Reuse the xHCI scanout test against a tablet attached after boot.
    hid = runpy.run_path(str(Path(__file__).with_name('check-xhci.py')))
    controller = "pci-ohci" if ohci else "piix3-usb-uhci"
    serial = art / 'serial.log'
    devices = (controller+',id=u', 'usb-kbd,bus=u.0,port=1,usb_version=1',
               'usb-hub,bus=u.0,port=2,id=hub,ports=2,port-power=on',
               f"virtio-vga,xres={hid['TABLET_WIDTH']},yres={hid['TABLET_HEIGHT']}")
    with HW['machine'](art, bin_dir, hid['RAMDISK'], machine='pc,i8042=off',
                       serial=f'file:{serial}', devices=devices, qmp=True, vga='none'):
        HW['wait_frame'](art, 'desktop', lambda _: serial.is_file() and
                         b'K64-FOUNDATION-OK' in serial.read_bytes())
        USB['require_usb_input'](serial)

        def attach(command):
            # Keep guest hotplug, but quiesce UHCI/OHCI while QEMU changes
            # the live hub topology. Use one acknowledged QMP session from
            # stop through the actual absolute input and never replay an add.
            for operation, arguments in (
                ('stop', {}),
                ('device_add', dict(driver='usb-tablet', id='tablet', bus='u.0',
                                    port='2.1', usb_version=1)),
                ('cont', {}),
            ):
                try:
                    command(operation, **arguments)
                except TimeoutError as error:
                    raise TimeoutError(f'{controller} tablet: QMP {operation} timed out') from error
            time.sleep(1.2)
            hid['select_mouse'](art, 'Tablet')

        hid['exercise_tablet'](art, serial.read_text().splitlines(), before_click=attach)
    print(f'PASS {controller} tablet hotplug behind hub')


def run(art, args):
    exercise = tablet if args.tablet else check
    bin_dir = args.bin_dir.resolve()
    if args.reports:
        bin_dir = reports_fixture(art, bin_dir)
    if args.both:
        # The same instrumented kernel covers both controller models.
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(max_workers=2) as pool:
            results = [pool.submit(exercise, art/name, bin_dir, name == 'ohci', args.reports)
                       for name in ('uhci', 'ohci')]
            for result in results:
                result.result()
    else:
        exercise(art, bin_dir, args.ohci, args.reports)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--art-dir', type=Path)
    hosts = parser.add_mutually_exclusive_group()
    hosts.add_argument('--ohci', action='store_true')
    hosts.add_argument('--both', action='store_true')
    profile = parser.add_mutually_exclusive_group()
    profile.add_argument('--tablet', action='store_true')
    profile.add_argument('--reports', action='store_true')
    args = parser.parse_args()
    if args.art_dir:
        run(args.art_dir.resolve(), args)
    else:
        with tempfile.TemporaryDirectory(prefix='k64-key.') as tmp:
            run(Path(tmp), args)
