#!/usr/bin/env python3
"""Exercise the Debug Board's observable kernel, GUI, and FAT32 paths."""

import argparse
from fixture_manifest import fixture_manifest
from pathlib import Path
import runpy
import tempfile
import time

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
runtime = runpy.run_path(str(HERE / 'check-runtime.py'))
fat = runpy.run_path(str(HERE.parent / 'stage2-fs/fat32_model.py'))
monitor = runtime['monitor']
TITLE = bytes.fromhex('ade8f4')
TEXT = bytes(3)
MUTED = bytes.fromhex('4b5563')
PAPER = bytes.fromhex('ffffff')
SELECTED = bytes.fromhex('365672')
BACK = bytes.fromhex('182532')
MARKER = 'BOARD PROBE COMPLETE'
OEM_LINE = 'Привет│№'
EXPECTED = (b''.join((bytes((ord('0') + index,)) * 63 + b'\n') * 16 for index in range(9))
            + b'.' * 80 + b'abcd\n' + OEM_LINE.encode('cp866') + b'\r\n'
            + MARKER.encode() + b'\r\n')[-8192:]


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest['/PROGRAMS/LOGPROBE.BIN'] = str(ROOT / 'build/native-test/logprobe.bin')
    with tempfile.TemporaryDirectory() as tmp:
        sample = Path(tmp) / 'oem.txt'
        sample.write_bytes(OEM_LINE.encode('cp866') + b'\n')
        manifest['/OEM.TXT'] = str(sample)
        image, _ = builder['build_image'](manifest=manifest)
    disk.write_bytes(image)


def check(art, disk, no_serial=False):
    mouse_x, mouse_y = 517, 387

    def wait(label, probe):
        end = time.monotonic() + 20
        while time.monotonic() < end:
            try:
                if probe():
                    return
            except (OSError, ValueError, fat['Fat32Error']):
                pass
            time.sleep(.12)
        raise ValueError(f'missing {label}')

    def click(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx, dy = (max(-127, min(127, n)) for n in (x - mouse_x, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(.05)
        for button in (1, 0):
            monitor(art, f'mouse_button {button}')
            time.sleep(.13)

    def key(*keys):
        for name in keys:
            monitor(art, f'sendkey {name} 35')
            time.sleep(.12)

    def text(label, xs, ys, value, ink=TITLE, background=BACK):
        expected = runtime['glyph_line'](value, ink, background)

        def frame():
            image = runtime['logical_capture'](art, f'board-{label}.ppm')
            return any(runtime['crop'](image, x, y, len(value) * 8, 16) == expected
                       for x in xs for y in ys)

        wait(label, frame)

    def log_line(label, ys, value):
        font = (ROOT / 'user/charsets/fonts/cp866-6x9.raw').read_bytes()
        expected = b''.join(TEXT if font[glyph * 9 + row] & (1 << bit) else PAPER
                            for row in range(9) for glyph in value.encode('cp866') for bit in range(6))

        def matches():
            image = runtime['logical_capture'](art, f'board-{label}.ppm')
            return any(runtime['crop'](image, 640, y, len(value) * 6, 9) == expected for y in ys)

        wait(label, matches)

    def log():
        return fat['Fat32'](disk.read_bytes()).read('/BOARDLOG.TXT')

    serial = art / 'serial.log'
    if no_serial:
        desktop = (ROOT / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()

        def desktop_visible():
            image = runtime['logical_capture'](art, 'board-scanout.ppm')
            xy = (460, 300)
            offset = (1024 * xy[1] + xy[0]) * 4
            return runtime['crop'](image, *xy, 1, 1) == desktop[offset:offset + 3][::-1]

        wait('desktop scanout', desktop_visible)
    else:
        wait('desktop boot', lambda: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
    click(32, 754)
    click(100, 466)
    click(300, 570)
    text('selected-applications', [925], [60], 'User', TITLE, SELECTED)
    wait('saved kernel messages', lambda: b'K64-FOUNDATION-OK' in log())
    key('tab')
    text('selected-kernel', [925], [60], 'Kernel', TITLE, SELECTED)
    rows = list(range(86, 536, 10))
    log_line('boot-marker', rows, 'K64-FOUNDATION-OK')
    key('esc')

    click(32, 754)
    click(100, 466)
    click(300, 570)
    text('reopen', [925], [60], 'User', TITLE, SELECTED)
    click(32, 754)
    click(100, 699)
    key(*'logprobe', 'ret')
    log_line('received', rows, MARKER)
    log_line('oem', rows, OEM_LINE)
    key('right')
    log_line('last-column', rows, '.' * 61 + 'd')
    key('left')
    wait('chronological rollover on disk', lambda: log() == EXPECTED)
    key(*(['pgup'] * 8))
    log_line('previous-page', [96], '1' * 24)
    key('end', 'f4')
    text('saved', [637], [535], 'Log saved.', MUTED, PAPER)
    key('f2')
    text('tinypad', [204, 332], [234, 354], '/BOARDLOG.TXT')
    key('f3', 'slash', 'o', 'e', 'm', 'dot', 't', 'x', 't', 'ret')
    text('tinypad-oem-tab', [362, 490], [234, 354], 'oem.txt', bytes.fromhex('e9edf2'), SELECTED)
    font = (ROOT / 'user/charsets/fonts/cp866-8x16.raw').read_bytes()
    glyphs = b''.join(bytes.fromhex('e9edf2') if font[ch * 16 + row] & (128 >> bit)
                      else bytes.fromhex('263b4c')
                      for row in range(14) for ch in OEM_LINE.encode('cp866') for bit in range(8))

    def tinypad_glyphs():
        image = runtime['logical_capture'](art, 'board-tinypad-oem-glyphs.ppm')
        return any(runtime['crop'](image, x, y, len(OEM_LINE) * 8, 14) == glyphs
                   for x, y in ((206, 269), (334, 389)))

    wait('Tinypad CP866 glyphs', tinypad_glyphs)
    key('end', 'x', 'f4', 'slash', *'edited', 'dot', *'txt', 'ret')
    wait('Tinypad CP866 save', lambda: fat['Fat32'](disk.read_bytes()).read('/EDITED.TXT')
         == OEM_LINE.encode('cp866') + b'x\n')
    print('PASS: portrait Board, CP866 glyphs, final column, paging, raw log and Tinypad edit/save')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('disk', type=Path)
    parser.add_argument('--prepare', action='store_true')
    parser.add_argument('--art-dir', type=Path)
    parser.add_argument('--no-serial', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.disk.resolve())
    elif args.art_dir:
        check(args.art_dir.resolve(), args.disk.resolve(), args.no_serial)
    else:
        parser.error('supply --art-dir for a running desktop or use --prepare')
