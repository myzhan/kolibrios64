#!/usr/bin/env python3
"""Drive a fresh --desktop QEMU session through its emulated USB HID devices."""

import argparse
import gzip
import os
from contextlib import contextmanager
import re
import runpy
import socket
import struct
import time
from pathlib import Path

# Classic Menu > System > File Managers > Files. Eolite has its own icon.
FILES_CLICKS = ((32, 754), (100, 493), (300, 467), (500, 727))

# The taskbar packs live windows from the left, including minimized ones.
# At 1024 logical pixels the first two buttons span x=78..151 and 156..229.
TASK_BUTTON_X = (100, 190)

REPO = Path(__file__).resolve().parents[2]
runner = runpy.run_path(str(REPO / 'tools' / 'run-qemu-debug.py'))
capture = runner['screendump']
monitor = runner['monitor_command']
parse_ppm = runner['parse_ppm']


def crop(frame, x, y, width, height):
    stride, _, rgb = parse_ppm(frame)
    return b''.join(rgb[(row * stride + x) * 3:(row * stride + x + width) * 3]
                    for row in range(y, y + height))


def logical_capture(art, name):
    width, height, rgb = parse_ppm(capture(art, name=name))
    if (width, height) != (2048, 1536):
        raise ValueError(f'{name}: expected 2048x1536, got {width}x{height}')
    stride = width * 3
    logical = bytearray(1024 * 768 * 3)
    for y in range(768):
        start = y * stride * 2
        top = rgb[start:start + stride]
        bottom = rgb[start + stride:start + 2 * stride]
        for channel in range(3):
            left = top[channel::6]
            if top != bottom or left != top[channel + 3::6]:
                raise ValueError(f'{name}: non-uniform 2x2 pixels on row {y}')
            offset = y * 1024 * 3 + channel
            logical[offset:offset + 1024 * 3:3] = left
    return b'P6\n1024 768\n255\n' + logical


def wait_classic_desktop(art, name, asset, *, verify=None):
    # The display reaches its final resolution before the first desktop repaint.
    deadline = time.monotonic() + 30
    while True:
        try:
            frame = logical_capture(art, name)
            for x, y in ((10, 200), (460, 300), (855, 30), (28, 34), (16, 747), (400, 752)):
                i = (1024 * y + x) * 4
                if crop(frame, x, y, 1, 1) != asset[i:i+3][::-1]:
                    raise ValueError(f'classic desktop asset differs at {x},{y}')
            if verify is not None:
                verify(frame)
            return frame
        except (OSError, ValueError):
            if time.monotonic() >= deadline:
                raise
            time.sleep(.2)


def glyph_line(text, fg, bg):
    font_source = (REPO / 'kernel/video/font.inc').read_text()
    font = bytes(int(value, 16) for line in font_source.splitlines()
                 if line.lstrip().startswith('db ')
                 for value in re.findall(r'0x([0-9A-Fa-f]{2})', line.split(';', 1)[0]))
    return b''.join(fg if font[(ch - 32) * 16 + y] & (1 << x) else bg
                    for y in range(16) for ch in text.encode('ascii') for x in range(8))


# Shkvorka's repeating center column, top to bottom, for both focus states.
TITLE_ACTIVE = bytes.fromhex('64 fb e7 e6 e5 e2 e2 e0 dd db d9 d7 d4 d4 d2 d0 ce cb c9 c7 c7 c5 c4 78')
TITLE_IDLE = bytes.fromhex('74 ee eb eb eb e9 e6 e5') + bytes([0xe1])*15 + bytes([0x8e])


def caption_line(text, active=True):
    mask = glyph_line(text, b'1', b'0')
    column = TITLE_ACTIVE if active else TITLE_IDLE
    return b''.join(b'3'*3 if bit == 49 else bytes([column[4+i//(len(text)*8)]])*3
                    for i, bit in enumerate(mask))


def caption_at(frame, text, x, y, active=True):
    expected = caption_line(text, active)
    width = len(text)*24
    return all(frame[i:i+width] == expected[r*width:(r+1)*width]
               for r in range(16) for i in [(1024*(y+r)+x)*3])


@contextmanager
def rfb_display(socket_path):
    def read_exact(stream, count):
        value = stream.read(count)
        if len(value) != count:
            raise ValueError('short RFB handshake')
        return value

    with socket.socket(socket.AF_UNIX, socket.SOCK_STREAM) as client:
        client.settimeout(5)
        client.connect(str(socket_path))
        with client.makefile('rb') as stream:
            version = read_exact(stream, 12)
            if version != b'RFB 003.008\n':
                raise ValueError(f'unexpected RFB version {version!r}')
            client.sendall(version)
            security_types = read_exact(stream, read_exact(stream, 1)[0])
            if 1 not in security_types:
                raise ValueError('the private QEMU test socket did not offer NoAuth')
            client.sendall(b'\x01')
            if read_exact(stream, 4) != bytes(4):
                raise ValueError('RFB security handshake failed')
            client.sendall(b'\x01')     # shared access
            header = read_exact(stream, 24)
            read_exact(stream, int.from_bytes(header[20:24], 'big'))
            client.sendall(struct.pack('!BBHi', 2, 0, 1, -308))  # ExtendedDesktopSize

        def resize(width, height):
            client.sendall(struct.pack('!BBHHBBIHHHHI',
                                       251, 0, width, height, 1, 0,
                                       0, 0, 0, width, height, 0))
        yield resize


def check_resize(art, socket_path, logical_frame):
    _, _, source = parse_ppm(logical_frame)
    with rfb_display(socket_path) as resize:
        sizes = ((1280, 800), (901, 677), (1600, 900), (4096, 3072), (2048, 1536))
        for width, height in sizes:
            resize(width, height)
            deadline = time.monotonic() + 10
            while time.monotonic() < deadline:
                frame = capture(art, name=f'runtime-resize-{width}x{height}.ppm')
                actual_width, actual_height, actual = parse_ppm(frame, qemu_row_padding=True)
                if (actual_width, actual_height) == (width, height):
                    break
                time.sleep(0.12)
            else:
                raise ValueError(f'requested {width}x{height}, got {actual_width}x{actual_height}')

            fit_w = min(width, height * 1024 // 768)
            fit_h = min(height, width * 768 // 1024)
            left = (width - fit_w) // 2
            top = (height - fit_h) // 2
            columns = [x * 1024 // fit_w * 3 for x in range(fit_w)]
            # The tray clock can advance a minute between frame captures.
            clock_left = (left + (987 * fit_w + 1023) // 1024) * 3
            clock_right = (left + (1017 * fit_w + 1023) // 1024) * 3
            # The CPU meter updates independently of the desktop. Each row
            # must still be solid red or green, with green filling from below.
            meter_left = (left + (973 * fit_w + 1023) // 1024) * 3
            meter_right = (left + (980 * fit_w + 1023) // 1024) * 3
            meter_width = (meter_right - meter_left) // 3
            red = bytes.fromhex('b02326') * meter_width
            green = bytes.fromhex('3cb05c') * meter_width
            green_start = None
            for y in range(height):
                expected = bytes(width * 3)
                observed = actual[y * width * 3:(y + 1) * width * 3]
                if top <= y < top + fit_h:
                    source_y = (y - top) * 768 // fit_h
                    row = source_y * 1024 * 3
                    pixels = b''.join(source[row + x:row + x + 3] for x in columns)
                    expected = bytes(left * 3) + pixels + bytes((width - left - fit_w) * 3)
                    if 743 <= source_y < 765:
                        meter = observed[meter_left:meter_right]
                        if meter == green and green_start is None:
                            green_start = source_y
                            if y > top and (y - top - 1) * 768 // fit_h == source_y:
                                raise ValueError(f'{width}x{height}: split CPU meter row {y}')
                        if meter != (green if green_start is not None else red):
                            raise ValueError(f'{width}x{height}: invalid CPU meter on row {y}')
                        expected = expected[:meter_left] + meter + expected[meter_right:]
                    if 750 <= source_y < 759:
                        observed = observed[:clock_left] + observed[clock_right:]
                        expected = expected[:clock_left] + expected[clock_right:]
                if observed != expected:
                    raise ValueError(f'{width}x{height}: altered or stale pixels on row {y}')
            print(f'PASS: QEMU resized the guest to {width}x{height}, static pixels match')


def wait_foundation(art):
    serial_path = art / 'serial.log'
    deadline = time.monotonic() + 30
    while time.monotonic() < deadline:
        if serial_path.exists() and 'K64-FOUNDATION-OK' in serial_path.read_text():
            break
        time.sleep(0.15)
    else:
        raise ValueError('normal boot did not reach K64-FOUNDATION-OK')
    print('PASS: normal boot without debugger or input injection')


def check_desktop(art, vnc_socket=None):
    wait_foundation(art)

    def send(command, delay=0.10):
        reply = monitor(art, command)
        if 'unknown command:' in reply.lower() or 'invalid parameter' in reply.lower():
            raise ValueError(f'QEMU rejected {command}')
        time.sleep(delay)

    def wait_frame(name, predicate):
        deadline = time.monotonic() + 12
        while time.monotonic() < deadline:
            frame = logical_capture(art, name)
            if predicate(frame):
                return frame
            time.sleep(0.15)
        raise ValueError(f'expected pixels did not appear in {name}')

    mouse_x, mouse_y = 517, 387

    def move(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            send(f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy

    def click(x, y, delay=0.25):
        move(x, y)
        send('mouse_button 1', delay=delay)
        send('mouse_button 0', delay=delay)

    def double_click(x, y):
        click(x, y, 0.10)
        click(x, y, 0.10)

    def drag(x, y, to_x, to_y):
        move(x, y)
        send('mouse_button 1', delay=0.20)
        move(to_x, to_y)
        send('mouse_button 0', delay=0.20)

    def launch_app():
        click(32, 754)
        click(100, 570)                # Other
        click(300, 727)                # CHIP-8

    def launch_files():
        for x, y in FILES_CLICKS:
            click(x, y)

    asset = (REPO / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    def idle_desktop(frame):
        # Docky briefly owns a normal window and the first task button
        # while setting up. Wait for both to clear before injecting keys.
        for x,y in ((TASK_BUTTON_X[0],744),(640,400)):
            i=(1024*y+x)*4
            if crop(frame,x,y,1,1)!=asset[i:i+3][::-1]:
                raise ValueError('startup window still visible')

    initial = wait_classic_desktop(art, 'runtime-initial.ppm', asset, verify=idle_desktop)
    print('PASS: initial 2048x1536 output with exact 2x2 logical pixels')
    send('sendkey ret 35')
    for _ in range(70):
        send('sendkey a 35', delay=0.08)
    idle = logical_capture(art, 'runtime-idle-keyboard.ppm')
    if crop(idle, 0, 0, 1024, 740) != crop(initial, 0, 0, 1024, 740):
        if failure_dir := os.environ.get('K64_TEST_FAILURE_DIR'):
            evidence = Path(failure_dir)
            evidence.mkdir(parents=True, exist_ok=True)
            for label, frame in (('initial', initial), ('keyboard', idle)):
                (evidence / f'{label}.ppm.gz').write_bytes(gzip.compress(frame))
        raise ValueError('keyboard input changed the unfocused desktop')
    print('PASS: idle desktop stays clean after 140 keyboard events')
    game_rect = tuple(runner[key] for key in
                      ('APP_FB_X', 'APP_FB_Y', 'APP_FB_W', 'APP_FB_H'))
    game_background = (*game_rect[:3], 16)

    launch_app()

    def task_visible(frame, index=0):
        # A click at y=754 now leaves the reflected arrow over y=744.
        # Sample inside the same button, beyond its 12-pixel footprint.
        x = TASK_BUTTON_X[index] + 20
        return crop(frame, x, 744, 1, 1) != crop(initial, x, 744, 1, 1)

    ibm_colors = b'\xad\xe8\xf4'
    ibm = wait_frame('runtime-ibm.ppm', lambda frame:
                     task_visible(frame)
                     and ibm_colors in crop(frame, *game_rect))
    send('sendkey ret 35')
    wait_frame('runtime-tetris.ppm', lambda frame:
               task_visible(frame)
               and crop(frame, *game_rect) != crop(ibm, *game_rect)
               and runner['app_frame_lit'](frame))
    print('PASS: menu launch and focused USB Enter into Tetris')

    normal_title = (193, 201, 1, 1)
    max_title = (1, 1, 1, 1)
    title_color = bytes([TITLE_ACTIVE[1]])*3
    wait_frame('runtime-window.ppm', lambda frame:
               crop(frame, *normal_title) == title_color)
    drag(300, 210, 420, 270)
    moved_title = (313, 261, 1, 1)
    wait_frame('runtime-dragged.ppm', lambda frame:
               crop(frame, *moved_title) == title_color
               and crop(frame, *normal_title) == crop(initial, *normal_title))
    drag(420, 270, 1010, 750)
    wait_frame('runtime-drag-clamped.ppm', lambda frame:
               crop(frame, 385, 397, 1, 1) == title_color)
    drag(500, 406, 428, 270)
    wait_frame('runtime-drag-repositioned.ppm', lambda frame:
               crop(frame, *moved_title) == title_color)
    click(915, 270)
    wait_frame('runtime-maximized.ppm', lambda frame:
               crop(frame, *max_title) == title_color)
    click(960, 10)
    wait_frame('runtime-minimized.ppm', lambda frame:
               crop(frame, *max_title) == crop(initial, *max_title)
               and crop(frame, *game_background) == crop(initial, *game_background)
               and task_visible(frame) and not task_visible(frame, 1))
    click(TASK_BUTTON_X[0], 754)
    wait_frame('runtime-restored.ppm', lambda frame:
               crop(frame, *max_title) == title_color)
    click(985, 10)
    wait_frame('runtime-unmaximized.ppm', lambda frame:
               crop(frame, *moved_title) == title_color
               and crop(frame, *normal_title) == crop(initial, *normal_title))
    print('PASS: title drag, screen-edge clamp and restore to the dragged position')

    send('sendkey esc 35')
    exited = wait_frame('runtime-exit.ppm', lambda frame:
                        not task_visible(frame)
                        and crop(frame, *game_background) == crop(initial, *game_background))
    send('sendkey z 35')
    idle = logical_capture(art, 'runtime-idle-after-exit.ppm')
    if crop(idle, 0, 0, 1024, 740) != crop(exited, 0, 0, 1024, 740):
        raise ValueError('desktop echoes input after the focused app closes')
    print('PASS: USB Esc closes the app and leaves a clean desktop')
    launch_app()
    wait_frame('runtime-relaunched.ppm', lambda frame:
               crop(frame, *normal_title) == title_color)
    click(820, 210)
    wait_frame('runtime-closed.ppm', lambda frame:
               crop(frame, *normal_title) == crop(initial, *normal_title)
               and not task_visible(frame))
    print('PASS: title-bar close exits the relaunched app')

    launch_files()
    title = caption_line('Files')
    wait_frame('runtime-files-root.ppm', lambda frame:
               crop(frame, 200, 204, 40, 16) == title)
    primary, background = b'\xad\xe8\xf4', b'\x18\x25\x32'

    def wait_path(name, path, client_x=264, client_y=264):
        expected = glyph_line(path + ' ', primary, background)
        return wait_frame(name, lambda frame:
                          crop(frame, client_x + 12, client_y + 8,
                               (len(path) + 1) * 8, 16) == expected)

    wait_path('runtime-files-root.ppm', '/', 192, 224)
    drag(328, 210, 400, 250)
    files_title = (265, 241, 1, 1)
    wait_path('runtime-files-moved.ppm', '/')
    click(460, 330)
    selected = glyph_line('PROGRAMS', b'\xe9\xed\xf2', b'\x30\x4b\x65')
    wait_frame('runtime-files-selected.ppm', lambda frame:
               crop(frame, 340, 325, 64, 16) == selected)
    time.sleep(0.65)
    click(460, 330)
    wait_path('runtime-files-slow-clicks.ppm', '/')
    time.sleep(0.65)
    double_click(460, 330)
    wait_path('runtime-files-programs.ppm', '/PROGRAMS')
    send('sendkey backspace 30', delay=0.25)
    click(867, 250)                    # maximize the moved window
    wait_frame('runtime-files-maximized.ppm', lambda frame:
               crop(frame, *max_title) == title_color)
    double_click(160, 198)              # client (100,45) in the scaled frame
    # The header glyphs are scaled too, so look at the logical client
    # after restoring the frame to its dragged position.
    click(985, 10)
    wait_path('runtime-files-roms.ppm', '/ROMS')
    send('sendkey backspace 30', delay=0.25)
    readme_name = 'README.TXT'
    readme_glyphs = tuple(glyph_line(readme_name, b'\xe9\xed\xf2', fill)
                          for fill in (background, b'\x30\x4b\x65'))

    def readme_rows(frame):
        return [y for y in range(305, 525, 20)
                if crop(frame, 340, y, len(readme_name) * 8, 16) in readme_glyphs]

    root = wait_path('runtime-files-parent.ppm', '/')
    if not readme_rows(root):
        send('sendkey right 30')
        root = wait_frame('runtime-files-readme-row.ppm', readme_rows)
    click(460, readme_rows(root)[0] + 5)
    send('sendkey f3 30', delay=0.25)
    wait_path('runtime-files-preview.ppm', '/README.TXT')
    readme = (REPO / 'README.md').read_bytes()
    last = (len(readme) - 1) // 160 * 160

    def wait_preview(name, offset):
        page = readme[offset:offset + 160]
        rows = [''.join(chr(ch) if 32 <= ch <= 126 else '.' for ch in page[i:i + 16])
                for i in range(0, len(page), 16)]
        ascii_rows = [glyph_line(row.ljust(16), b'\xe9\xed\xf2', background)
                      for row in rows]
        position = f'Offset 0x{offset:08X}'
        offset_pixels = glyph_line(position, primary, background)
        wait_frame(name, lambda frame:
                   crop(frame, 276, 527, len(position) * 8, 16) == offset_pixels
                   and all(crop(frame, 676, 300 + row * 21, 128, 16) == expected
                           for row, expected in enumerate(ascii_rows)))

    wait_preview('runtime-files-preview.ppm', 0)
    for key, offset in [('left', 0), ('right', 160), ('pgdn', 320),
                        ('pgup', 160), ('end', last), ('right', last),
                        ('home', 0), ('end', last)]:
        send(f'sendkey {key} 30', delay=0.20)
        wait_preview(f'runtime-files-preview-{key}.ppm', offset)
    click(844, 250)
    wait_frame('runtime-files-minimized.ppm', lambda frame:
               crop(frame, *files_title) == crop(initial, *files_title)
               and task_visible(frame) and not task_visible(frame, 1))
    click(TASK_BUTTON_X[0], 754)
    wait_preview('runtime-files-restored.ppm', last)
    send('sendkey esc 30', delay=0.25)
    wait_frame('runtime-files-exit.ppm', lambda frame:
               not task_visible(frame))
    print('PASS: Files selects by mouse, distinguishes slow clicks, opens in both window modes, pages through EOF and restores its last page')

    launch_app()
    exposed_game = (192, 224, 640, 96)
    first = wait_frame('runtime-dual-ibm.ppm', lambda frame:
                       ibm_colors in crop(frame, *exposed_game))
    chip_title = caption_line('CHIP-8')
    launch_files()
    dual = wait_frame('runtime-dual-open.ppm', lambda frame:
                      crop(frame, 200, 204, 48, 16) == caption_line('CHIP-8', active=False)
                      and crop(frame, 328, 324, 40, 16) == title)
    if vnc_socket:
        check_resize(art, vnc_socket, dual)

    # Enter opens the selected ROM directory in Files. The same key
    # would switch CHIP-8 out of its IBM screen if it leaked.
    send('sendkey ret 30', delay=0.25)
    pair = wait_path('runtime-dual-files-focus.ppm', '/ROMS', 320, 344)
    if crop(pair, *exposed_game) != crop(first, *exposed_game):
        raise ValueError('Files Enter also reached the background CHIP-8')

    click(300, 210)
    overlap = (321, 321, 1, 1)
    wait_frame('runtime-dual-raised.ppm', lambda frame:
               crop(frame, *overlap) == crop(first, *overlap))
    send('sendkey backspace 30', delay=0.25)
    send('sendkey ret 30', delay=0.25)
    wait_frame('runtime-dual-game-focus.ppm', lambda frame:
               crop(frame, *exposed_game) != crop(first, *exposed_game)
               and runner['app_frame_lit'](frame))

    # Grab the exposed right side of Files, raise it, and leave enough
    # of the game visible to observe it advancing in the background.
    drag(858, 330, 538, 42)
    before = wait_path('runtime-dual-background-start.ppm', '/ROMS', 0, 56)
    game_lower = (192, 376, 640, 168)
    wait_frame('runtime-dual-background-step.ppm', lambda frame:
               crop(frame, *game_lower) != crop(before, *game_lower))
    print('PASS: overlapping windows raise independently, keep their state and route Enter only to the focused app')
    print('PASS: Tetris keeps advancing while Files has focus')

    click(580, 42)
    moved_files_title = (8, 36, 40, 16)
    wait_frame('runtime-dual-minimized.ppm', lambda frame:
               crop(frame, *moved_files_title) != title
               and crop(frame, 200, 204, 48, 16) == chip_title
               and task_visible(frame) and task_visible(frame, 1))
    click(TASK_BUTTON_X[1], 754)
    wait_path('runtime-dual-restored.ppm', '/ROMS', 0, 56)
    send('sendkey esc 30', delay=0.25)
    wait_frame('runtime-dual-files-closed.ppm', lambda frame:
               crop(frame, *moved_files_title) != title
               and crop(frame, 200, 204, 48, 16) == chip_title
               and task_visible(frame))
    launch_files()
    wait_path('runtime-dual-relaunched.ppm', '/', 320, 344)
    click(820, 210)
    wait_frame('runtime-dual-game-closed.ppm', lambda frame:
               crop(frame, 200, 204, 48, 16) not in (chip_title, caption_line('CHIP-8', active=False))
               and crop(frame, 328, 324, 40, 16) == title
               and task_visible(frame) and not task_visible(frame, 1))
    send('sendkey ret 30', delay=0.25)
    wait_path('runtime-dual-survivor.ppm', '/ROMS', 320, 344)
    send('sendkey esc 30', delay=0.25)
    wait_frame('runtime-dual-last-closed.ppm', lambda frame:
               not task_visible(frame))
    print('PASS: per-window minimize, restore, relaunch and close leave the other task running')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path,
                        help='artifact directory of a fresh --desktop session with the default disk')
    parser.add_argument('--vnc-socket', type=Path,
                        help='private RFB socket for guest resize requests')
    args = parser.parse_args()
    try:
        check_desktop(args.art_dir.resolve(), args.vnc_socket)
    except (OSError, ValueError) as exc:
        parser.exit(1, f'FAIL: {exc}\n')
