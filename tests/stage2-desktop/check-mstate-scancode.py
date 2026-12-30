#!/usr/bin/env python3
"""Check the original MouseState and SCANCODE paths with USB mouse and keyboard input."""

import argparse
from pathlib import Path
import runpy
import socket
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
runner = runpy.run_path(str(HERE / 'check-runod.py'))
ROOT, HW = runner['ROOT'], runner['HW']
text = runner['text']
launch = runner['AC97SND']['run_command']
qmp = runpy.run_path(str(HERE / 'check-hot-angles.py'))['qmp']
MSTATE = '/SYS/DEVELOP/MSTATE'
SCANCODE = '/SYS/DEVELOP/SCANCODE'
TITLE = 'ade8f4'


def check_mouse(ui):
    launch(ui, MSTATE.lower())
    # The 188x248 client plus its caption is centered on the 1024x768 desktop.
    x, y = (1024-188)//2, (768-248-24)//2 + 24

    def body(value, left, top):
        return text(value, x+left, y+top, 'efefef', '7c7c96')

    def state(held, down, up):
        colors = tuple(tuple(bytes.fromhex(on if held & mask else off))
                       for mask, off, on in ((1, '8293a4', '568ec7'), (2, '8293a4', '568ec7'),
                                             (4, 'a48293', 'c7568e')))
        ui.wait(f'mouse held {held:#x}, pressed {down:#x}, released {up:#x}', lambda frame:
                body(f'{down:08X}', 94, 144)(frame) and body(f'{up:08X}', 94, 160)(frame)
                and body(f'{held:010b}', 78, 176)(frame) and body(f'{held:08X}', 94, 192)(frame)
                and runner['DESKTOP']['pixels'](frame, ((x+16, y+8), (x+163, y+8), (x+87, y+53))) == colors)

    ui.wait('centered MouseState', body('Buttons state:', 38, 128))
    ui.move(x+32, y+42)
    state(0, 0, 0)
    with socket.socket(socket.AF_UNIX) as sock:
        sock.settimeout(10)
        sock.connect(str(ui.art / 'qmp.sock'))
        with sock.makefile('rwb') as stream:
            stream.readline()
            qmp(stream, 'qmp_capabilities')

            def button(name, down):
                event = {'type': 'btn', 'data': {'button': name, 'down': down}}
                qmp(stream, 'input-send-event', events=[event])

            # Side and extra button edges are beyond the packed 37.3 press/release bits.
            buttons = ('left', 'right', 'middle', 'side', 'extra')
            held = 0
            for i, name in enumerate(buttons):
                button(name, True)
                held |= 1 << i
                state(held, 1 << i, 0)
            for i, name in enumerate(buttons):
                button(name, False)
                held ^= 1 << i
                state(held, 0, 1 << i)
    ui.move(975, 450)
    state(0, 0, 0)
    for steps, packed in ((1, '0000FFFF'), (-1, '00000001')):
        HW['monitor'](ui.art, f'mouse_move 0 0 {steps}')
        ui.wait('global wheel ' + packed, body(packed, 94, 224))
    ui.click(x+173, y-13)
    ui.wait('closed MouseState', lambda f: not body('Buttons state:', 38, 128)(f))
    print('PASS /SYS/DEVELOP/MSTATE five USB buttons, chord edges, colors and both wheel directions')


def check_keyboard(ui):
    launch(ui, SCANCODE.lower())
    x, y = ui.wait('SCANCODE original byte mode', lambda f: next(
        ((a, b) for a, b in ((192, 224), (320, 344))
         if text('Bytes  /  Esc is recorded', a+160, b+12, 'acbccd')(f)), None))

    def row(frame, index, raw, name, character=None, grouped=False):
        top = y+55+16*index
        state = {0xe0: 'Ext', 0xe1: 'Ext2'}.get(raw, 'Up' if raw & 0x80 else 'Down')
        digits = ('E0 ' if grouped else '') + f'{raw:02X}'
        if name == 'Pause':
            digits = 'E1 9D C5' if raw & 0x80 else 'E1 1D 45'
        return (text(digits, x+24, top)(frame) and text(state, x+160, top)(frame)
                and text(f'{raw:06d}', x+520, top)(frame)
                and (not name or text(name, x+384, top)(frame))
                and (not character or text(character, x+264, top)(frame)))

    # Fill the complete ring so any launch-key release has rolled out.
    for key in ('a', 'esc', 'shift-a', 'left', 'ctrl_r'):
        ui.key(key)
    rows = [(0x1e, 'a', 'a'), (0x9e, 'a'), (1, 'Esc'), (0x81, 'Esc'),
            (0x2a, 'L-Shift'), (0x1e, 'a', 'A'), (0x9e, 'a'), (0xaa, 'L-Shift'),
            (0xe0, None), (0x4b, 'Left-A'), (0xe0, None), (0xcb, 'Left-A'),
            (0xe0, None), (0x1d, 'R-Ctrl'), (0xe0, None), (0x9d, 'R-Ctrl')]

    def history(expected):
        return lambda f: all(row(f, i, *item) for i, item in enumerate(expected))

    ui.wait('base layout, Shift, Esc, extended arrow and right Ctrl', history(rows))
    for key in ('kp_4', 'f11', 'kp_enter'):
        ui.key(key)
    ui.wait('raw byte rollover, keypad and function key names', history(rows[8:] + [
        (0x4b, 'Num 4'), (0xcb, 'Num 4'), (0x57, 'F11'), (0xd7, 'F11'),
        (0xe0, None), (0x1c, 'Num Ent'), (0xe0, None), (0x9c, 'Num Ent')]))
    ui.click(x+534, y+17)
    ui.move(970, 680)
    ui.wait('event view retains the latest 16 grouped keys', lambda f:
            row(f, 0, 1, 'Esc') and row(f, 6, 0x4b, 'Left-A', grouped=True)
            and row(f, 10, 0x4b, 'Num 4') and row(f, 15, 0x9c, 'Num Ent', grouped=True))

    def modifiers(frame, ctrl=False, num=False):
        return (text('Ctrl', x+376, y+12, TITLE if ctrl else 'acbccd')(frame)
                and text('Num', x+424, y+12, TITLE if num else 'acbccd')(frame))

    with socket.socket(socket.AF_UNIX) as sock:
        sock.settimeout(10)
        sock.connect(str(ui.art / 'qmp.sock'))
        with sock.makefile('rwb') as stream:
            stream.readline()
            qmp(stream, 'qmp_capabilities')

            def key(name, down):
                event = {'type': 'key', 'data': {'down': down, 'key': {'type': 'qcode', 'data': name}}}
                qmp(stream, 'input-send-event', events=[event])

            key('pause', True)
            ui.wait('Pause make without a modifier change', lambda f:
                    row(f, 15, 0x45, 'Pause') and modifiers(f))
            time.sleep(.75)  # Past the USB repeat delay of 40 ticks.
            key('pause', False)
            ui.wait('one Pause make and break without repeats', lambda f:
                    row(f, 13, 0x9c, 'Num Ent', grouped=True) and row(f, 14, 0x45, 'Pause')
                    and row(f, 15, 0xc5, 'Pause') and modifiers(f))
            ui.click(x+534, y+17)
            ui.move(970, 680)
            pause = [(0xe1, None), (0x1d, 'Break'), (0x45, '--------'),
                     (0xe1, None), (0x9d, 'Break'), (0xc5, '--------')]
            ui.wait('original Ext2 bytes and names', lambda f:
                    all(row(f, 10+i, *item) for i, item in enumerate(pause)))
            ui.key('num_lock')
            ui.wait('actual Num Lock toggles', lambda f: modifiers(f, num=True))
            key('ctrl', True)
            ui.wait('actual Ctrl held', lambda f: modifiers(f, ctrl=True, num=True))
            key('pause', True)
            ui.wait('Ctrl+Pause', lambda f: row(f, 15, 0x45, '--------')
                    and modifiers(f, ctrl=True, num=True))
            key('pause', False)
            ui.wait('Pause release does not release Ctrl or Num Lock', lambda f:
                    row(f, 15, 0xc5, '--------') and modifiers(f, ctrl=True, num=True))
            key('ctrl', False)
            ui.wait('real Ctrl released', lambda f: modifiers(f, num=True))
            ui.key('num_lock')
            ui.wait('Num Lock restored', lambda f: modifiers(f))
    ui.click(x+534, y+17)
    ui.move(970, 680)
    ui.wait('back to grouped events', text('Events  /  Esc closes', x+160, y+12, 'acbccd'))
    ui.key('esc')
    ui.wait('event mode closes on Esc', lambda f: not text('Key SCAN-codes', x+24, y+12, TITLE)(f))
    print('PASS /SYS/DEVELOP/SCANCODE histories, E0, Esc, key names, E1 Pause, no repeat and Ctrl/Num Lock')


def check(work, bin_dir, tools, report):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    # Omit both /PROGRAMS aliases. Run must resolve the original paths directly.
    manifest = {k: files[k] for k in ('/PROGRAMS/RUN.BIN', MSTATE, SCANCODE)}
    if tools:
        for path in (MSTATE, SCANCODE):
            manifest[path] = tools / (Path(path).name.lower() + '.bin')
    disk, serial = work / 'input.img', work / 'serial.log'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    if report:
        # QEMU offers both protocols. Select its validated report layout and
        # suppress the Boot packet fallback so a pass requires the HID decoder.
        driver = 'drivers/usb/xhci-hid.inc'
        bin_dir = HW['fixture_kernel'](work, bin_dir, [
            (driver, '        call    hid_keyboard_extended', '        mov     eax,1'),
            (driver, '        call    xhci_boot_keyboard\n        jmp     .resubmit',
             '        jmp     .resubmit'),
        ])
    with HW['machine'](work, bin_dir, disk, serial=f'file:{serial}', qmp=True):
        ui = runner['DESKTOP']['Desktop'](work)
        ui.wait('USB keyboard and pointer ready', lambda _: serial.is_file()
                and 'K64-USB-HID-OK' in serial.read_text() and 'K64-FOUNDATION-OK' in serial.read_text())
        check_mouse(ui)
        check_keyboard(ui)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory containing isolated mstate.bin and scancode.bin')
    parser.add_argument('--report', action='store_true', help='exercise the Report protocol in a private kernel')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-input-tools.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve(), args.tools, args.report)
