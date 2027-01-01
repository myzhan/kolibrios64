#!/usr/bin/env python3
"""Exercise the original CEdit path, Oberon block operations and FAT32 saves."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
desktop = runpy.run_path(str(HERE / 'demo-session.py'))
matches = runpy.run_path(str(HERE / 'check-mp3info.py'))['matches']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']
CEDIT = '/SYS/DEVELOP/CEDIT'
BOM = b'\xef\xbb\xbf'


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    # No /PROGRAMS/CEDIT.BIN alias, editor association or alternate editor.
    manifest = {p: files[p] for p in (CEDIT, '/PROGRAMS/RUN.BIN')}
    lines = ['one', 'строка', '  three', '\tfour', 'last']
    full = b'a\n' * (160*1024)
    scroll = '\n'.join(f'line {i:02d} '+('abcdef0123456789'*8)[:120] for i in range(1,66)).encode()
    fixtures = {'/DEMO.TXT': BOM + '\r\n'.join(lines).encode(), '/FULL.TXT': full,
                '/SCROLL.TXT': scroll,
                '/OEM.TXT': '  \tЯ\r\nб\r'.encode('cp866').replace(b'\r\n', b'\r')}
    for path, data in fixtures.items():
        source = work / path[1:]
        source.write_bytes(data)
        manifest[path] = source
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=fixtures)[0])
    with setup['machine'](work/'vm', bin_dir, disk, pcie=True, memory=256):
        ui = desktop['Desktop'](work/'vm')
        ink, back = bytes(3), bytes.fromhex('eaeaea')

        def keys(*seq):
            for key in seq:
                ui.key(key)

        def open_file(stem):
            ui.open_run()
            for c in f'{CEDIT.lower()} /{stem}.txt':
                ui.key({' ': 'spc', '/': 'slash', '.': 'dot'}.get(c, c))
            ui.key('ret')
            ui.move(930, 710)
            ui.wait(stem, lambda f: matches(f, 158, 150, stem+'.txt', ink, b'\xff'*3))

        def position(row, col):
            ui.wait(f'line {row} column {col}', lambda f:
                    matches(f, 199, 648, str(row)+' ', ink, back)
                    and matches(f, 325, 648, str(col)+' ', ink, back))

        def save(name, expected):
            ui.key('ctrl-s')
            ui.wait('Saved', lambda f: matches(f, 374, 648, 'Saved', ink, back))
            data = Fat32(disk.read_bytes()).read(name)
            assert data == expected, (name, data[:80], expected[:80])

        def verify(*rows):
            save('/DEMO.TXT', BOM + '\r\n'.join(rows).encode())

        open_file('demo')
        position(1, 1)
        # The selected end at column zero includes that row in Text.ob07.
        keys('down', 'right', 'ctrl-f2', 'home', 'shift-down', 'ctrl-up')
        position(1, 1)
        verify('строка', '  three', 'one', '\tfour', 'last')
        keys('ctrl-z')
        position(3, 1)
        verify(*lines)
        keys('ctrl-y', 'tab')
        position(2, 12)
        verify('\tстрока', '\t  three', 'one', '\tfour', 'last')
        keys('shift-backspace', 'shift-tab', 'ctrl-down')
        position(3, 6)
        verify('one', 'строка', 'three', '\tfour', 'last')
        keys('f2')
        position(2, 2)
        keys('ctrl-z', 'f2')
        position(1, 2)
        keys('ctrl-y', 'f2')
        position(2, 2)
        # Add a second label to a different line. Both directions wrap
        # and retain each stored column, including after a moved block.
        keys('ctrl-end', 'ctrl-f2', 'f2')
        position(2, 2)
        keys('shift-f2')
        position(5, 5)
        keys('ctrl-up', 'f2')
        position(2, 2)
        keys('f2')
        position(4, 5)
        keys('ctrl-z', 'ctrl-home', 'shift-f2')
        position(5, 5)
        # Toggling another column on a marked line removes its label.
        keys('home', 'ctrl-f2', 'f2')
        position(2, 2)
        keys('f2')
        position(2, 2)
        print('PASS /SYS/DEVELOP/CEDIT inclusive move, grouped indent, undo/redo, UTF-8 and bookmark')

        keys('ctrl-end', 'ctrl-down')
        position(5, 5)
        keys('ctrl-up')
        position(4, 5)
        verify('one', 'строка', 'three', 'last', '\tfour')
        keys('ctrl-down', 'ctrl-end', 'shift-up', 'shift-up', 'ctrl-up')
        position(2, 1)
        verify('one', 'three', '\tfour', 'last', 'строка')
        keys('ctrl-down', 'ctrl-home', 'ctrl-up', 'shift-backspace')
        position(1, 1)
        verify('one', 'строка', 'three', '\tfour', 'last')

        # Run the same operations via the tools menu.
        ui.click(558, 98)
        ui.wait('menu shortcut', lambda f: matches(f, 548, 213, 'Indent    Tab', ink, back))
        ui.click(565, 218)
        position(1, 8)
        verify('\tone', 'строка', 'three', '\tfour', 'last')
        keys('home', 'shift-tab')
        position(1, 4)
        verify('one', 'строка', 'three', '\tfour', 'last')
        keys('ctrl-w')
        print('PASS CEdit reverse selection, final line without LF, menu actions and boundaries')

        open_file('oem')
        keys('shift-tab', 'ctrl-end', 'ctrl-up')
        position(2, 1)
        save('/OEM.TXT', 'Я\r\rб'.encode('cp866'))
        keys('ctrl-w')

        def top(number):
            ui.wait(f'first visible line {number}', lambda f:
                    matches(f,151,171,str(number)+' ',bytes.fromhex('4b4d51'),bytes.fromhex('e6e6e6')))

        def thumb(offset):
            x=150+15+offset
            ui.wait(f'horizontal slider at {offset}', lambda f:
                    desktop['pixels'](f,[(x-1,634),(x,634),(x+24,634)])==
                    ((216,216,216) if offset else (190,190,190),(144,144,144),(144,144,144)))

        open_file('scroll')
        monitor=desktop['runtime']['monitor']
        ui.move(400,300)
        monitor(ui.art,'mouse_move 0 0 -1')
        top(4)
        position(1,1)
        keys('ctrl-n','ctrl-w')         # Per-tab viewport survives a switch.
        top(4)
        monitor(ui.art,'mouse_move 0 0 1')
        top(1)
        ui.click(798,624)
        top(2)
        ui.click(798,178)
        top(1)
        ui.click(798,401)              # Vertical track, nearest of 64 intervals.
        top(31)
        position(1,1)
        keys('ctrl-home')
        top(1)
        ui.drag((798,198),(798,610))
        top(65)
        position(1,1)
        ui.click(199,175)
        position(65,1)
        keys('ctrl-home')
        ui.move(400,300)
        monitor(ui.art,'sendkey shift 500')
        time.sleep(.1)
        monitor(ui.art,'mouse_move 0 0 -1')
        thumb(15)
        top(1)
        time.sleep(.5)
        ui.click(470,640)
        thumb(290)
        ui.click(199,175)
        position(1,59)
        keys('ctrl-home')
        thumb(0)
        ui.drag((177,640),(766,640))
        ui.move(400,300)
        thumb(585)
        position(1,1)
        keys('right')
        position(1,2)
        save('/SCROLL.TXT',scroll)
        keys('ctrl-w')
        print('PASS CEdit wheel, Shift-wheel, arrow, track, thumb drag, off-screen caret and unchanged bytes')

        open_file('full')
        keys('shift-down', 'tab')
        ui.wait('full', lambda f: matches(f, 374, 648, 'Document is full.', ink, back))
        keys('ctrl-z')
        position(2, 1)
        save('/FULL.TXT', full)
        print('PASS CEdit mixed whitespace, CP866, CR, empty last line and atomic 320 KiB rejection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-cedit-path-', dir='/tmp') as tmp:
        check(Path(tmp), parser.parse_args().bin_dir.resolve())
