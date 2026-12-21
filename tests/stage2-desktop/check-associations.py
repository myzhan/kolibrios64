#!/usr/bin/env python3
"""Check original-format associations, Open with, and default persistence."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
desktop = runpy.run_path(str(HERE / 'demo-session.py'))
runtime = desktop['runtime']
ROOT = desktop['ROOT']
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']
INI_PATH = '/SYS/SETTINGS/ASSOC.INI'
ROM = '/Test ROM ' + 'я'*80 + '.CH8'
EDITOR = '/Long editor ' + 'я'*130 + '.BIN'


def prepare(disk):
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory(prefix='k64-assoc-input-') as directory:
        path = Path(directory)
        ini = path / 'assoc.ini'
        ini.write_bytes(b'; preserve this comment\r\n[Assoc]\r\ntxt=$Missing\r\n'
                        b'bbb=$Loop\r\n[Missing]\r\nexec=/PROGRAMS/NOFILE.BIN\r\nnext=$Editor\r\n'
                        b'[Editor]\r\nexec=/sys/tinypad\r\n[Loop]\r\nnext=$Loop\r\n'
                        b'[Other]\r\nkeep=1\r\n'
                        b'[Zulu]\r\nexec=/sys/tinypad\r\nicon=9\r\n'
                        b'[alpha]\r\nexec=/sys/tinypad\r\nicon=9\r\n'
                        b'[ALPHA]\r\nexec=/sys/tinypad\r\n'
                        b'[A directory]\r\nexec=/PROGRAMS\r\n'
                        + b''.join(f'[Tool{i:02}]\r\nexec=/sys/tinypad\r\nicon=999\r\n'.encode()
                                   for i in reversed(range(12))))
        text = path / 'sample.txt'
        text.write_bytes(b'Association test line\n')
        rom = path / 'rom.ch8'
        # Draw bits 0 and 7 using the last available RAM byte, then loop.
        rom.write_bytes(bytes.fromhex('6000 6100 afff d011 1208').ljust(3583, b'\0') + b'\x81')
        manifest = {ROM: rom, EDITOR: manifest['/PROGRAMS/TINYPAD.BIN'], **manifest}
        manifest.update({INI_PATH: ini, '/NAMED.QQQ': text, '/BROWSE.XYZ': text, '/ASSOC.TXT': text, '/MANUAL.BBB': text})
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art, disk):
    ui = desktop['Desktop'](art)

    def keys(*values):
        for key in values:
            ui.key(key)

    def see(label, x, y, value, fg='ade8f4', bg='182532', height=16):
        glyphs = runtime['glyph_line'](value, bytes.fromhex(fg), bytes.fromhex(bg))
        width = len(value) * 8 * 3
        start = 3 * (y * 1024 + x)
        ui.wait(label, lambda rgb: all(rgb[start + i * 3072:start + i * 3072 + width] ==
                                       glyphs[i * width:(i + 1) * width] for i in range(height)))

    def select(name):
        # The media has no extra mounted volume, so Files lists FAT root entries in place.
        index = next(i for i, item in enumerate(Fat32(disk.read_bytes(), long_names=True).root()) if item.name == name)
        for _ in range(index // 11):
            ui.key('right')
        for _ in range(index % 11):
            ui.key('down')

    def reopen_files(name):
        ui.launch_files()
        see('Files root', 204, 232, '/')
        select(name)

    def tinypad():
        see('Tinypad opens associated text', 334, 389, 'Association test line',
            'e9edf2', '263b4c', height=14)

    def expect_ini(key, value):
        content = Fat32(disk.read_bytes()).read(INI_PATH)
        assert key + b'=' + value + b'\r\n' in content
        assert b'; preserve this comment\r\n' in content
        assert b'[Other]\r\nkeep=1\r\n' in content

    reopen_files('ASSOC.TXT')
    keys('ret')
    tinypad()
    keys('esc', 'f8')
    see('chooser', 216, 236, 'Open with')
    see('INI alias entry', 216, 294, '/PROGRAMS/TINYPAD.BIN', 'e9edf2')
    keys('down', 'down', 'spc')
    see('always selected', 216, 480, '[x] Always use this program', 'e9edf2')
    keys('ret')
    # This tab is rendered by CEdit. Tinypad uses a different frame and colors.
    see('CEdit chosen for TXT', 158, 150, 'ASSOC.TXT', '000000', 'ffffff')
    expect_ini(b'txt', b'/PROGRAMS/CEDIT.BIN')
    keys('esc', 'ret')
    see('saved association used after reopening', 158, 150, 'ASSOC.TXT', '000000', 'ffffff')
    keys('esc', 'esc')

    reopen_files('MANUAL.BBB')
    keys('ret')
    see('cycle falls back to byte preview', 204, 232, '/MANUAL.BBB')
    keys('backspace', 'f8', 'f4')
    see('manual path field', 204, 268, 'Native program path')
    command = '/programs/tinypad.bin'
    keys(*({'/': 'slash', '.': 'dot'}.get(ch, ch) for ch in command), 'ret', 'spc', 'ret')
    tinypad()
    expect_ini(b'bbb', b'/PROGRAMS/TINYPAD.BIN')
    keys('esc', 'esc')
    reopen_files('BROWSE.XYZ')
    keys('f8', 'spc')
    for cancel in (True, False):
        if cancel:
            ui.key('f3')
        else:
            ui.click(640, 488)
        ui.wait('Open file', lambda f: any(runtime['caption_at'](f, 'Open file', x, y)
                                         for x, y in ((200, 204), (328, 324), (328, 320))))
        if cancel:
            ui.key('esc')
            see('remember survives cancel', 216, 480, '[x] Always use this program', 'e9edf2')
        else:
            select(EDITOR[1:])
            ui.key('ret')
    tinypad()
    expect_ini(b'xyz', EDITOR.encode())
    keys('esc', 'ret')
    tinypad()
    keys('esc', 'esc')
    reopen_files('NAMED.QQQ')
    ui.key('f8')
    see('sorted named programs', 240, 326, 'alpha', 'e9edf2')
    see('unique names', 240, 342, 'Editor', 'e9edf2')
    see('missing executable omitted', 240, 358, 'Tool00', 'e9edf2')

    strip = (ROOT / 'kernel/desktop/assets/dock-icons.bgra').read_bytes()
    def icon_matches(rgb):
        for y in range(16):
            for x in range(16):
                pos = 9*4096 + y*256 + x*8
                b, g, r, a = strip[pos:pos+4]
                pixel = bytes((r, g, b)) if a >= 128 else bytes.fromhex('182532')
                offset = 3*((326+y)*1024+216+x)
                if rgb[offset:offset+3] != pixel:
                    return False
        return True
    ui.wait('TinyPad icon from original strip', icon_matches)
    ui.move(510, 374)
    runtime['monitor'](art, 'mouse_move 0 0 -1')
    see('wheel moves down', 216, 294, '/PROGRAMS/TINYPAD.BIN', 'e9edf2', '304b65')
    runtime['monitor'](art, 'mouse_move 0 0 1')
    see('wheel moves up', 216, 294, '/PROGRAMS/TINYPAD.BIN', 'e9edf2')
    keys('pgdn', 'end')
    see('last handler', 240, 454, 'Zulu', 'e9edf2', '304b65')
    ui.key('home')
    see('back at top', 240, 326, 'alpha', 'e9edf2')
    ui.click(815, 468)
    see('scrollbar selects last row', 240, 454, 'Zulu', 'e9edf2', '304b65')
    ui.key('spc')
    ui.click(500, 442)
    see('click on scrolled list', 240, 438, 'Tool11', 'e9edf2', '304b65')
    ui.key('ret')
    tinypad()
    expect_ini(b'qqq', b'$Tool11')
    keys('esc', 'ret')
    tinypad()
    keys('esc', 'esc')
    reopen_files(ROM[1:])
    ui.key('ret')
    def chip8_frame(rgb):
        for x, y in ((192, 224), (320, 344)):
            start = 3*((y+4)*1024+x)
            if rgb[start:start+240] == (bytes.fromhex('ade8f4')*10 + bytes(180) +
                                         bytes.fromhex('ade8f4')*10):
                return True
        return False
    ui.wait('CHIP-8 runs a full-size ROM with a long UTF-8 path', chip8_frame)
    ui.key('esc')
    see('return from CHIP-8', 204, 232, '/')
    print('PASS: ASSOC.INI aliases, missing-handler fallback, cycles, chooser, native program path and persisted defaults')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.path)
    else:
        check(args.path, args.disk)
