#!/usr/bin/env python3
"""Test the original Magnify and MouseMul paths on a USB-only desktop."""

import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
runner = runpy.run_path(str(HERE / 'check-runod.py'))
ROOT, HW = runner['ROOT'], runner['HW']
launch = runner['AC97SND']['run_command']
keyboard = runpy.run_path(str(HERE / 'check-classic-hotkeys.py'))['keyboard']
pixels = runner['DESKTOP']['pixels']
font = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()
MAGNIFY, MOUSEMUL = '/SYS/MAGNIFY', '/SYS/MOUSEMUL'


def rect(frame, x, y, width, height):
    return b''.join(frame[i:i + width*3] for row in range(height)
                    for i in (3*(1024*(y+row)+x),))


def magnify(ui):
    launch(ui, MAGNIFY.lower())
    # A child launched while Run is closing can occupy the next cascade slot.
    left, top = ui.wait('magnifier window', lambda f: next(
        ((a, b) for a, b in ((192, 224), (320, 344))
         if runner['text']('Screen magnifier', a+24, b+18, 'ade8f4')(f)), None))
    heading = runner['text']('Screen magnifier', left+24, top+18, 'ade8f4')
    grid_x, grid_y = left+160, top+54
    ui.move(910, 570)
    desktop = ui.wait('unobstructed source pixels', lambda frame: frame)

    def grid(left, top):
        # Reference comes from before moving the pointer. Test every cell,
        # including its gutters and the pixels hidden by the USB cursor.
        source = rect(desktop, left, top, 40, 30)
        gap = bytes.fromhex('182532')
        target = bytearray()
        for y in range(30):
            row = b''.join(source[i:i+3] * 7 + gap
                           for x in range(40) for i in (3*(40*y+x),))
            target.extend(row * 7 + gap * 320)
        assert len(set(source)) > 3
        return lambda frame: rect(frame, grid_x, grid_y, 320, 240) == target

    upper = grid(0, 0)
    right = grid(984, 684)
    ui.move(4, 8)
    ui.wait('clean sample at the top left', upper)
    HW['monitor'](ui.art, 'mouse_button 1')
    time.sleep(.15)
    ui.move(1015, 699)
    ui.wait('frozen while dragging', upper)
    HW['monitor'](ui.art, 'mouse_button 0')
    ui.wait('resampled on release at right edge', right)
    ui.click(left+556, top-14)
    ui.wait('shaded client', lambda frame: not heading(frame))
    ui.click(left+556, top-14)
    ui.wait('restored client', heading)
    ui.move(40, 90)
    ui.wait('sampling resumed under pointer', grid(20, 75))
    # A timeout redraw should never use its own output as fresh input.
    ui.move(grid_x+158, grid_y+112)
    time.sleep(.25)
    inside = ui.wait('cursor on the grid', lambda frame: rect(frame, grid_x, grid_y, 320, 240))
    time.sleep(.35)
    assert ui.wait('stationary view', lambda frame: rect(frame, grid_x, grid_y, 320, 240)) == inside
    ui.click(left+624, top-14)
    ui.wait('closed magnifier', lambda frame: not heading(frame))
    print('PASS /SYS/MAGNIFY all 1,200 clean pixels, freeze, clamping, shade and retained self-view')


def card(frame, enabled, step):
    lines = ('Mouse emulation   NumLock ' + ('On ' if enabled else 'Off'),
             'NumLock toggles keypad movement.', 'Hold keypad 5 for the left button.',
             f'1 px, then {step} px within 30 ms.')
    x = 1000 - max(map(len, lines))*6
    for n, line in enumerate(lines):
        for i, char in enumerate(line):
            for row in range(9):
                mask = font[ord(char)*9 + row]
                start = 3*(1024*(27+n*12+row)+x+i*6)
                for col in range(5):
                    color = (255 if n == 0 else 208) if mask & (1 << col) else 34
                    if frame[start+col*3:start+col*3+3] != bytes([color])*3:
                        return False
    return True


def mousemul(ui):
    launch(ui, MOUSEMUL.lower())
    ui.wait('NumLock off, default repeat speed', lambda f: card(f, False, 16))
    ui.click(990, 24)
    ui.wait('dismissed help', lambda f: not card(f, False, 16))
    ui.key('num_lock')
    launch(ui, MOUSEMUL.lower())
    ui.wait('relaunch asks the resident for current settings', lambda f: card(f, True, 16))
    launch(ui, '/sys/mousecfg')
    status = (454, 437)
    button = (499, 210)
    ui.wait('temporary MouseMul service checked in MouseCfg',
            lambda f: pixels(f, [status]) == ((88, 103, 134),))
    # Use the flat area in MouseCfg as a calibrated cursor background.
    ui.move(630, 285)
    cursor = ui.wait('USB arrow', lambda f: rect(f, 630, 285, 12, 18)
                     if rect(f, 630, 285, 2, 1) == bytes(6) else None)

    def at(x, y):
        return lambda frame: rect(frame, x, y, 12, 18) == cursor

    with keyboard(ui.art) as key:
        key('kp_5', True)
        ui.wait('left held by keypad', lambda f: pixels(f, [button]) == ((255, 0, 0),))
        ui.key('num_lock')
        ui.wait('disabled while held', lambda f: card(f, False, 16))
        key('kp_5', False)
        ui.wait('release after NumLock off', lambda f: pixels(f, [button]) == ((255, 255, 255),))
    ui.key('kp_6')
    ui.wait('disabled keypad did not move', at(630, 285))
    ui.key('num_lock')
    ui.wait('enabled keypad', lambda f: card(f, True, 16))
    x, y = 630, 285
    for digit, dx, dy in ((1,-1,1), (2,0,1), (3,1,1), (4,-1,0), (6,1,0),
                          (7,-1,-1), (8,0,-1), (9,1,-1)):
        ui.key(f'kp_{digit}')
        x, y = x + dx, y + dy
        ui.wait(f'keypad {digit} one-pixel step', at(x, y))
    assert (x, y) == (630, 285)

    # MouseCfg changes the live divider from 4 to 5. USB movement is halved,
    # while two fast opposite keypad makes move 1 then 5*4 logical pixels.
    ui.click(490, 345)
    ui.key('num_lock')
    ui.wait('new repeat step from MouseCfg', lambda f: card(f, False, 20))
    for dx, dy in ((100, -60), (100, -60), (80, 0)):
        HW['monitor'](ui.art, f'mouse_move {dx} {dy}')
        time.sleep(.1)
    ui.wait('divider 5 USB movement', at(x, y))
    ui.key('num_lock')
    ui.key('kp_4-kp_6')
    # HID reports can enumerate the two simultaneously held usages either way.
    landing = ui.wait('1 and 20 px opposite keypad steps', lambda f: next(
        (xx for xx in (x+19, x-19) if at(xx, y)(f)), None))
    ui.key('f1')
    ui.wait('MouseCfg stopped the temporary owner',
            lambda f: pixels(f, [status]) == ((255, 255, 255),))
    time.sleep(.55)  # Let the next MouseCfg refresh re-read the owner PID.
    ui.key('kp_6')
    ui.wait('no movement after stop', lambda f: at(landing, y)(f)
            and pixels(f, [status]) == ((255, 255, 255),))
    print('PASS /SYS/MOUSEMUL relaunch, NumLock, KP5, eight directions, live 5x4 step and stop')


def check(work, bin_dir, tools):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    # Leave out both /PROGRAMS aliases so resolution must use the original names.
    manifest = {k: files[k] for k in ('/PROGRAMS/RUN.BIN', '/SYS/MOUSECFG',
                                      '/SETTINGS/SYSTEM.INI', MAGNIFY, MOUSEMUL)}
    if tools:
        for name in (MAGNIFY, MOUSEMUL, '/SYS/MOUSECFG'):
            manifest[name] = tools / (Path(name).name.lower() + '.bin')
    disk, serial = work / 'pointer.img', work / 'serial.log'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with HW['machine'](work, bin_dir, disk, serial=f'file:{serial}', qmp=True):
        ui = runner['DESKTOP']['Desktop'](work)
        ui.wait('USB desktop ready', lambda _: serial.is_file()
                and 'K64-USB-HID-OK' in serial.read_text() and 'K64-FOUNDATION-OK' in serial.read_text())
        magnify(ui)
        mousemul(ui)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--tools', type=Path, help='isolated magnify.bin, mousemul.bin and mousecfg.bin')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-pointer-tools.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve(), args.tools)
