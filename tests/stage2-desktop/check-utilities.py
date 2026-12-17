#!/usr/bin/env python3
"""Exercise the Calendar and CPU ports with a fixed RTC in QEMU."""

import argparse
import gzip
import os
from pathlib import Path
import runpy
import time

REPO = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(REPO / 'tests/stage2-desktop/check-runtime.py'))
monitor = runtime['monitor']
crop = runtime['crop']
glyph_line = runtime['glyph_line']

BACK = b'\x18\x25\x32'
TITLE = b'\xad\xe8\xf4'
TEXT = b'\xe9\xed\xf2'
SELECTED = b'\x36\x56\x72'


def check(art,russian=False):
    serial = art / 'serial.log'
    deadline = time.monotonic() + 30
    while time.monotonic() < deadline:
        if serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text():
            break
        time.sleep(0.15)
    else:
        raise ValueError('desktop did not boot')

    mouse_x, mouse_y = 517, 387

    def click(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(0.06)
        for button in (1, 0):
            monitor(art, f'mouse_button {button}')
            time.sleep(0.20)

    def key(name):
        reply = monitor(art, f'sendkey {name} 30')
        if 'invalid parameter' in reply.lower():
            raise ValueError(f'QEMU rejected {name}')
        time.sleep(0.16)

    def has_text(frame, x, y, value, fg=TITLE, bg=BACK):
        return crop(frame, x, y, len(value) * 8, 16) == glyph_line(value, fg, bg)

    def wait_frame(name, predicate):
        deadline = time.monotonic() + 10
        while time.monotonic() < deadline:
            frame = runtime['logical_capture'](art, f'utilities-{name}.ppm')
            if predicate(frame):
                return frame
            time.sleep(0.15)
        if output := os.environ.get('K64_TEST_FAILURE_DIR'):
            directory = Path(output) / ('calendar-ru' if russian else 'utilities')
            directory.mkdir(parents=True, exist_ok=True)
            (directory / f'{name}.ppm.gz').write_bytes(gzip.compress(frame))
        raise ValueError(f'missing expected pixels in {name}')

    def calendar(name, month, year):
        return wait_frame(name, lambda frame: has_text(frame, 216, 242, month)
                          and has_text(frame, 304, 242, year))

    # Foundation publishes its marker before the desktop switches to VirtIO scanout.
    deadline = time.monotonic() + 10
    while time.monotonic() < deadline:
        raw = runtime['capture'](art, name='utilities-startup.ppm')
        if runtime['parse_ppm'](raw)[:2] == (2048, 1536):
            break
        time.sleep(0.15)
    else:
        raise ValueError('desktop never reached 2048x1536')
    # Scanout can reach its final size before the first desktop repaint.
    # Wait for the exact wallpaper region the Calendar title will obscure.
    desktop = (REPO / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    background = b''.join(desktop[i:i+3][::-1] for y in range(204, 220)
                          for i in range((1024*y+200)*4, (1024*y+264)*4, 4))
    initial = wait_frame('initial', lambda f: crop(f, 200, 204, 64, 16) == background)
    click(1000, 754)
    if russian:
        font = (REPO/'user/charsets/fonts/Unicode-8x16.raw').read_bytes()

        def label(frame,x,y,text,ink):
            glyph = b''.join(ink if font[ord(ch)*16+row] & (1<<bit) else BACK
                              for row in range(16) for ch in text for bit in range(8))
            return crop(frame,x,y,8*len(text),16)==glyph

        wait_frame('russian',lambda f: label(f,216,242,'Февраль',TITLE)
                   and label(f,228,273,'Пн',bytes.fromhex('acbccd'))
                   and has_text(f,480,419,'29',TITLE,SELECTED))
        key('ctrl-f12')
        wait_frame('december-ru',lambda f: label(f,216,242,'Декабрь',TITLE))
        print('PASS: Russian Calendar loads localized dates and starts the week on Monday')
        return
    today = calendar('february', 'February', '2024')
    if not has_text(today, 564, 419, '29', TITLE, SELECTED):
        raise ValueError('29 February is not highlighted in its Thursday cell')
    key('pgup')
    calendar('january', 'January', '2024')
    key('pgup')
    calendar('december', 'December', '2023')
    key('home')
    calendar('home', 'February', '2024')
    key('bracket_right')
    shortened = calendar('next-year', 'February', '2025')
    if not has_text(shortened, 648, 419, '28', TEXT, SELECTED):
        raise ValueError('the selected day was not clamped to 28 in a non-leap year')
    key('home')
    calendar('home-after-year', 'February', '2024')
    click(412, 500)
    calendar('next-button', 'March', '2024')
    click(492, 500)
    calendar('today-button', 'February', '2024')
    # Keyboard focus, month selection and the editable year spinner.
    key('tab')
    key('down')
    key('up')
    key('ret')
    calendar('dropdown-key', 'January', '2024')
    key('tab')
    for ch in '2101':
        key(ch)
    key('backspace')
    key('0')
    key('ret')
    calendar('century','January','2100')
    key('ctrl-f2')
    calendar('month-shortcut','February','2100')
    click(338,247)
    key('delete')
    for ch in '2000':
        key(ch)
    key('right')
    calendar('spinner','February','2001')
    key('left')
    key('ret')
    calendar('leap-century','February','2000')
    click(228,246)
    click(248,224+40+11*18+8)
    calendar('dropdown-click','December','2000')
    click(695,500)
    # Buttons inherit the current system gradient. Compare their glyph mask.
    def flat_style(frame):
        pixels = crop(frame,610,490,80,16)
        mask = bytes(pixels[i:i+3]==TEXT for i in range(0,len(pixels),3))
        return mask==glyph_line('Flat style',bytes([1]),bytes([0]))
    wait_frame('style',flat_style)
    click(695,500)
    key('home')

    def clock(name, value):
        wait_frame(name, lambda f: has_text(f,428,242,value))

    def status(name, value):
        wait_frame(name, lambda f: has_text(f,216,524,value,bytes.fromhex('acbccd')))

    # A cancelled edit must not touch the RTC. The date-only write must
    # leave the current hour and minute intact across a Home re-read.
    clock('initial-time','12:34:')
    key('pgdn')
    click(744,500)
    key('esc')
    key('home')
    calendar('date-cancel','February','2024')
    key('pgdn')
    click(744,500)
    click(682,500)
    status('applied-date','System clock updated.')
    key('home')
    calendar('date-reread','March','2024')
    clock('date-keeps-time','12:34:')
    click(338,245)
    for ch in '2200':
        key(ch)
    key('ret')
    click(744,500)
    key('ret')
    status('range-error','The system clock accepts years 1900 to 2199.')
    key('home')
    calendar('date-preserved','March','2024')
    click(544,247)
    click(236+3*48,500)
    clock('preview','22:34:')
    click(760,500)
    clock('cancelled-time','12:34:')
    click(544,247)
    for slot in (3,3,2,4,5,8):
        click(236+slot*48,500)
    clock('adjusted','09:23:00')
    key('ret')
    status('applied-time','System clock updated.')
    clock('time-reread','09:23:')
    key('home')
    calendar('time-keeps-date','March','2024')
    print('PASS: Calendar navigation, focus, date-only and time-only RTC changes, cancellation and bounds')


    click(32, 754)
    click(100, 492)
    click(300, 622)
    wait_frame('processes', lambda frame: has_text(frame, 332, 356, 'Process manager')
               and has_text(frame, 500, 403, 'CALENDAR', TEXT, SELECTED)
               and has_text(frame, 500, 421, 'Processes', TEXT))
    key('delete')
    wait_frame('confirm', lambda frame: has_text(frame, 332, 606, 'Terminate PID'))
    key('esc')
    wait_frame('cancelled', lambda frame: has_text(frame, 500, 403, 'CALENDAR', TEXT, SELECTED)
               and not has_text(frame, 332, 606, 'Terminate PID'))
    key('delete')
    wait_frame('confirm-again', lambda frame: has_text(frame, 332, 606, 'Terminate PID')
               and has_text(frame, 500, 403, 'CALENDAR', TEXT, SELECTED))
    key('ret')
    wait_frame('termination-requested',
               lambda frame: has_text(frame, 332, 606, 'Termination requested.'))

    def process_only(frame):
        return (has_text(frame, 500, 403, 'Processes', TEXT, SELECTED)
                and crop(frame, 500, 421, 72, 16) == BACK * (72 * 16))

    wait_frame('process-removed', process_only)
    wait_frame('terminated', lambda frame: process_only(frame)
               and crop(frame, 200, 204, 64, 16) == crop(initial, 200, 204, 64, 16))
    key('delete')
    wait_frame('self-protected', lambda frame: has_text(frame, 500, 403, 'Processes', TEXT, SELECTED)
               and not has_text(frame, 332, 606, 'Terminate PID'))
    print('PASS: process snapshot, stop cancellation, termination cleanup and self protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--russian',action='store_true')
    args = parser.parse_args()
    try:
        check(args.art_dir.resolve(),args.russian)
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')
