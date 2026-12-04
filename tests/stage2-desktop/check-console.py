#!/usr/bin/env python3
"""Run the native interactive shell and check both console directions."""

import argparse
from pathlib import Path
import runpy
import tempfile
import time

REPO = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(REPO / 'tests/stage2-desktop/check-runtime.py'))
native = runpy.run_path(str(REPO / 'tests/stage2-desktop/check-native.py'))
builder = runpy.run_path(str(REPO / 'tools/build-fat32-image.py'))
monitor = runtime['monitor']
crop = runtime['crop']
CONSOLE_BG = b'\x10\x17\x1f'
TEXT = b'\xe9\xed\xf2'


def prepare(disk):
    manifest = builder['load_manifest'](REPO / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as directory:
        large = Path(directory) / 'large.txt'
        lines = ['BEGIN OF LARGE FILE\n']
        lines.extend(f'LINE {index:02} ' + '0123456789' * 5 + '\n' for index in range(1, 37))
        lines.append('END OF LARGE FILE\n')
        large.write_text(''.join(lines), encoding='ascii')
        manifest['/LARGE.TXT'] = str(large)
        image, _ = builder['build_image'](manifest=manifest)
    disk.write_bytes(image)


def check(art, disk):
    deadline = time.monotonic() + 30
    while time.monotonic() < deadline:
        try:
            runtime['logical_capture'](art, 'console-boot.ppm')
            break
        except (OSError, ValueError):
            time.sleep(.2)
    else:
        raise ValueError('desktop did not reach the expected output size')

    mouse_x, mouse_y = 517, 387

    def click(x, y, wait=.12):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(.05)
        for state in (1, 0):
            monitor(art, f'mouse_button {state}')
            time.sleep(wait)

    def key(name):
        reply = monitor(art, f'sendkey {name} 25')
        if 'invalid parameter' in reply.lower():
            raise ValueError(f'QEMU rejected {name}')
        time.sleep(.10)

    def command(line):
        for ch in line:
            key({' ': 'spc', '/': 'slash', '.': 'dot', ':': 'shift-semicolon',
                 '"': 'shift-apostrophe'}.get(ch, ch))
        key('ret')

    def wait_frame(name, check_frame):
        deadline = time.monotonic() + 12
        while time.monotonic() < deadline:
            frame = runtime['logical_capture'](art, f'console-{name}.ppm')
            if check_frame(frame):
                return frame
            time.sleep(.15)
        raise ValueError(f'console output did not appear in {name}')

    def text_at(frame, text, x, y, fg=TEXT, bg=CONSOLE_BG):
        return crop(frame, x, y, len(text) * 8, 16) == runtime['glyph_line'](text, fg, bg)

    def terminal_text(name, text):
        return wait_frame(name, lambda frame: any(text_at(frame, text, 204, 234 + 16 * row)
                                                    for row in range(17)))

    def processes():
        click(32, 754)
        click(100, 492)
        click(300, 622)

    click(854, 160)
    click(854, 160)
    terminal_text('prompt', '0:/> ')
    command('mkdir box')
    command('cd box')
    command('pwd')
    terminal_text('cwd', '0:/box')
    command('cp /readme.txt copy.txt')
    command('mv copy.txt kept.txt')
    command('ls')
    terminal_text('listing', 'KEPT.TXT')
    command('cd ..')
    terminal_text('parent', '0:/> ')
    volume = native['Fat32'](disk.read_bytes())
    if volume.read('/BOX/KEPT.TXT') != volume.read('/README.TXT'):
        raise ValueError('Shell copy or rename modified file contents')
    print('PASS: working-directory resolution, mkdir, listing, copy and rename')

    command('clear')
    command('cat /large.txt')
    terminal_text('end', 'END OF LARGE FILE')
    key('pgup')
    terminal_text('earlier-output', 'LINE 14 ')
    key('pgup')
    terminal_text('start', 'BEGIN OF LARGE FILE')
    key('pgdn')
    key('pgdn')
    terminal_text('tail-again', 'END OF LARGE FILE')
    print('PASS: output larger than the console channel, Page Up and Page Down')

    command('clear')
    command('run /programs/calendar.bin')
    wait_frame('child-window', lambda frame: text_at(frame, 'calendar.bin', 328, 324,
                                                      b'\xff\xff\xff', b'\x34\x46\x5a'))
    key('esc')
    terminal_text('child-exit', 'Exit status: 0')
    command('exit 7')
    terminal_text('shell-exit', '[Shell exited] Status 7')
    key('ret')
    terminal_text('restart', '0:/> ')
    processes()
    wait_frame('console-task', lambda frame: text_at(frame, 'Console', 855, 439,
                                                      TEXT, b'\x18\x25\x32'))
    key('esc')
    key('esc')                         # close while Shell is blocked in read
    processes()
    wait_frame('closed', lambda image: text_at(image, 'Processes', 372, 283,
                                                         TEXT, b'\x36\x56\x72')
                       and crop(image, 372, 301, 220, 16) == b'\x18\x25\x32' * (220 * 16))
    print('PASS: blocking child wait, exit status, session restart and cleanup of a blocked shell')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('disk', type=Path)
    action = parser.add_mutually_exclusive_group(required=True)
    action.add_argument('--prepare', action='store_true')
    action.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    try:
        if args.prepare:
            prepare(args.disk)
        else:
            check(args.art_dir.resolve(), args.disk.resolve())
    except (OSError, ValueError, native['Fat32Error']) as error:
        parser.exit(1, f'FAIL: {error}\n')
