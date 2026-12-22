#!/usr/bin/env python3
"""Exercise native Timer and Base Converter using QEMU keyboard and mouse input."""

import argparse
from pathlib import Path
import runpy
import time

runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
monitor = runtime['monitor']
crop = runtime['crop']
glyph_line = runtime['glyph_line']

BACK = bytes.fromhex('182532')
PANEL = bytes.fromhex('263b4c')
TEXT = bytes.fromhex('e9edf2')
TITLE = bytes.fromhex('ade8f4')
ERROR = bytes.fromhex('ffab9b')


def check(art):
    def wait(name, probe):
        deadline = time.monotonic() + 15
        while time.monotonic() < deadline:
            result = probe()
            if result:
                return result
            time.sleep(0.1)
        raise ValueError(f'missing expected output in {name}')

    serial = art / 'serial.log'
    wait('boot', lambda: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
    wait('scanout', lambda: runtime['parse_ppm'](
        runtime['capture'](art, name='event-apps-scanout.ppm'))[:2] == (2048, 1536))

    ui = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))['Desktop'](art)
    run = runpy.run_path(str(Path(__file__).with_name('check-ac97snd.py')))['run_command']
    click, key = ui.click, ui.key

    def keys(*names):
        for name in names:
            key(name)

    def has_text(frame, x, y, value, fg=TEXT, bg=BACK):
        return crop(frame, x, y, 8 * len(value), 16) == glyph_line(value, fg, bg)

    def read_frame(name, predicate):
        return wait(name, lambda: predicate(runtime['logical_capture'](art, f'event-apps-{name}.ppm')))

    # Timer draws each digit pair twice, shifted one pixel to the right.
    def pair(value):
        pixels = glyph_line(f'{value:02}', bytes(3), b'\xea'*3)
        return b''.join(bytes(a & b for a,b in zip(b'\xea'*3+row,row+b'\xea'*3))
                        for i in range(16) for row in [pixels[48*i:48*i+48]])

    pairs = {pair(value):value for value in range(60)}
    def seconds(frame):
        digits = [pairs.get(crop(frame, 480+i*24, 378, 17, 16)) for i in range(3)]
        if None in digits:
            return -1
        return digits[0]*3600+digits[1]*60+digits[2]

    run(ui, '/sys/timer')
    read_frame('timer-zero', lambda f: seconds(f)==0 and all(
        crop(f, x, 395, 1, 1)==bytes.fromhex(c) for x,c in
        [(450,'880000'),(493,'008800'),(536,'000088')]))
    click(510,404)  # pause before start
    click(467,404)
    read_frame('timer-running', lambda f: seconds(f)>=1)
    click(510,404)
    paused = read_frame('timer-paused', lambda f: max(seconds(f),0))
    time.sleep(1.2)
    assert seconds(runtime['logical_capture'](art,'paused.ppm'))==paused
    click(467,404)
    read_frame('timer-resumed', lambda f: seconds(f)>paused)
    click(553,404)
    read_frame('timer-reset', lambda f: seconds(f)==0)
    time.sleep(1.2)
    assert seconds(runtime['logical_capture'](art,'reset.ppm'))==0
    key('esc')
    read_frame('timer-exits', lambda f: seconds(f)<0)
    print('PASS Timer original path, start, pause, resume, reset and Escape')

    # The Run dialog can still own the first window slot at creation time.
    def locate(name, title, top):
        return read_frame(name, lambda f: next(((x,y) for x,y in ((192,224),(320,344))
                    if has_text(f,x+24,y+top,title,TITLE)), None))

    def read_uptime(frame):
        if not has_text(frame, x+24, y+20, 'System uptime', TITLE):
            return None
        digits = {
            glyph_line(ch, TEXT, PANEL): ch for ch in '0123456789:'
        }
        chars = [digits.get(crop(frame, x+42 + 8 * i, y+69, 8, 16)) for i in range(8)]
        if None in chars or chars[2] != ':' or chars[5] != ':':
            return None
        hours, minutes, seconds = map(int, ''.join(chars).split(':'))
        return 1 + hours * 3600 + minutes * 60 + seconds

    run(ui,'uptime')
    x,y = locate('uptime-window','System uptime',20)
    first = read_frame('uptime', read_uptime)
    read_frame('uptime-advances', lambda frame: (read_uptime(frame) or 0) > first)
    key('esc')
    read_frame('uptime-exits', lambda frame: read_uptime(frame) is None)
    print('PASS Uptime timed wakeups and Escape')

    run(ui,'/sys/develop/h2d2b')
    x,y = locate('converter','Base Converter',18)

    def value(name, binary, unsigned, signed, hex_value):
        read_frame(name, lambda frame: has_text(frame, x+96, y+54, binary)
                   and has_text(frame, x+96, y+78, unsigned)
                   and has_text(frame, x+96, y+102, signed)
                   and has_text(frame, x+96, y+126, hex_value))

    keys('f', 'e', 'backspace', 'f', 'h', 'ret')
    value('hexadecimal', '0' * 56 + '1' * 8, '255', '255', '0' * 14 + 'FF')
    click(x+47, y+223)
    value('left-shift', '0' * 55 + '1' * 8 + '0', '510', '510', '0' * 13 + '1FE')
    keys('ctrl-a', 'delete', 'minus', '2', 'd')
    click(x+408, y+223)
    value('signed', '1' * 63 + '0', '18446744073709551614', '-2', 'F' * 15 + 'E')
    click(x+288, y+223)
    value('arithmetic-right', '1' * 64, '18446744073709551615', '-1', 'F' * 16)
    click(x+168, y+223)
    value('logical-right', '0' + '1' * 63, '9223372036854775807', '9223372036854775807', '7' + 'F' * 15)
    click(x+528, y+223)
    keys('1', '0', '2', 'b', 'ret')
    read_frame('invalid-digit', lambda frame: has_text(
        frame, x+24, y+257, 'Invalid digits or number out of 64-bit range', ERROR)
        and has_text(frame, x+96, y+126, '7' + 'F' * 15))
    keys('ctrl-a', 'delete', *'18446744073709551616', 'ret')
    read_frame('overflow', lambda frame: has_text(
        frame, x+24, y+257, 'Invalid digits or number out of 64-bit range', ERROR)
        and has_text(frame, x+96, y+126, '7' + 'F' * 15))
    keys('ctrl-a', 'delete', '1', '0', '1', '0', 'b', 'ret')
    value('binary', '0' * 60 + '1010', '10', '10', '0' * 15 + 'A')
    click(x+624, y-16)
    read_frame('converter-exits', lambda frame: not has_text(frame, x+24, y+18, 'Base Converter', TITLE))
    print('PASS: Base Converter keyboard and mouse wakeups, signed values, shifts and overflow')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    args = parser.parse_args()
    try:
        check(args.art_dir.resolve())
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')
