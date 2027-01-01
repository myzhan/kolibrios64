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
    mouse = 'ab🙂cd\r\nёлка лес!\r\nZ'
    scroll = '\n'.join(f'line {i:02d} '+('abcdef0123456789'*8)[:120] for i in range(1,66)).encode()
    untrimmed = BOM + '\tПример \tстроки\t \r\n \t\r\n🙂\u00a0 \t'.encode()
    fixtures = {'/TRIM.TXT': untrimmed, '/DEMO.TXT': BOM + '\r\n'.join(lines).encode(), '/FULL.TXT': full,
                '/SCROLL.TXT': scroll, '/DRAG.TXT': scroll, '/MOUSE.TXT': BOM + mouse.encode(),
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

        open_file('trim')
        keys('ctrl-end')
        position(3,5)
        save('/TRIM.TXT', BOM + '\tПример \tстроки\r\n\r\n🙂\u00a0'.encode())
        # Saving must leave the in-memory trailing tab, selection and
        # cursor alone. Disable the option and save the same bytes again.
        position(3,5)
        ui.click(616,98)
        ui.wait('trim enabled', lambda f: matches(f,597,153,'[x] Trim at save',ink,back))
        ui.click(620,158)
        ui.click(616,98)
        ui.wait('trim disabled', lambda f: matches(f,597,153,'[ ] Trim at save',ink,back))
        keys('esc','left')
        position(3,4)
        save('/TRIM.TXT',untrimmed)
        keys('ctrl-w')
        print('PASS CEdit stock trim setting and exact Save after disabling it')

        def top(number):
            ui.wait(f'first visible line {number}', lambda f:
                    matches(f,151,171,str(number)+' ',bytes.fromhex('4b4d51'),bytes.fromhex('e6e6e6')))

        def thumb(offset):
            x=150+15+offset
            ui.wait(f'horizontal slider at {offset}', lambda f:
                    desktop['pixels'](f,[(x-1,634),(x,634),(x+24,634)])==
                    ((216,216,216) if offset else (190,190,190),(144,144,144),(144,144,144)))

        monitor=desktop['runtime']['monitor']

        def point(row, col):
            return 199 + 8*(col-1), 177 + 18*(row-1)

        def replace_selection(key, expected):
            keys(key)
            save('/MOUSE.TXT', BOM + expected.encode())
            keys('ctrl-z')

        def popup(row, keyboard=False):
            ui.move(440,310)
            if keyboard:
                keys('shift-f10')
            else:
                monitor(ui.art,'mouse_button 2')
                time.sleep(.1)
                monitor(ui.art,'mouse_button 0')
            ui.wait('context menu', lambda f:
                    matches(f,456,444,'select all   ctrl-A',ink,bytes.fromhex('f0f0f0')))
            ui.click(465,320+row*22)

        open_file('mouse')
        popup(6,keyboard=True)
        position(3,2)
        popup(3)                         # Copy preserves the span.
        popup(5)                         # Delete the same span.
        position(1,1)
        popup(4)                         # Use the real clipboard.
        position(3,2)
        save('/MOUSE.TXT',BOM + mouse.encode())
        popup(0)
        position(1,1)
        popup(1)
        position(3,2)
        save('/MOUSE.TXT',BOM + mouse.encode())
        print('PASS CEdit Shift+F10 and pointer context commands with clipboard and history')
        ui.drag(point(2,3),point(1,4))  # Immediately after a four-byte scalar.
        position(1,4)
        ui.wait('selection count', lambda f: matches(f,374,648,'sel: 6 | 2',ink,back))
        ui.click(616,98)
        ui.wait('brackets off', lambda f: matches(f,597,133,'[ ] Auto brackets',ink,back))
        ui.click(620,138)
        keys('shift-9')
        position(1,5)
        save('/MOUSE.TXT', BOM + mouse.replace('cd\r\nёл','()').encode())
        keys('ctrl-z')
        position(1,4)
        keys('ctrl-y')
        position(1,5)
        keys('ctrl-z')
        ui.click(616,98)
        ui.wait('brackets on', lambda f: matches(f,597,133,'[x] Auto brackets',ink,back))
        ui.click(620,138)
        replace_selection('x',mouse.replace('cd\r\nёл','x'))
        ui.move(*point(2,2))
        for state in (1,0,1,0):
            monitor(ui.art,f'mouse_button {state}')
            time.sleep(.075)
        position(2,5)
        replace_selection('y',mouse.replace('ёлка','y'))
        ui.click(*point(2,6))
        position(2,6)
        monitor(ui.art,'sendkey shift 600')
        time.sleep(.1)
        ui.click(*point(2,9))
        position(2,9)
        time.sleep(.3)
        replace_selection('z',mouse.replace('лес','z'))
        save('/MOUSE.TXT',BOM + mouse.encode())
        keys('ctrl-w')
        print('PASS CEdit reverse multiline drag, UTF-8 boundaries, double-click, Shift-click and undo')

        def hold_outside(x, y, row, col):
            ui.move(*point(1,1))
            monitor(ui.art,'mouse_button 1')
            try:
                time.sleep(.15)
                ui.move(x,y)
                position(row,col)
            finally:
                monitor(ui.art,'mouse_button 0')
            time.sleep(.15)

        # The first replacement temporarily increases the widest row.
        # Use its own tab to preserve the next test's original thumb range.
        open_file('drag')
        hold_outside(199,702,65,1)
        keys('x')
        save('/DRAG.TXT',b'x'+scroll.splitlines()[-1])
        keys('ctrl-z','ctrl-home')
        hold_outside(876,177,1,129)
        keys('y')
        save('/DRAG.TXT',b'y'+scroll[scroll.index(b'\n'):])
        keys('ctrl-z','ctrl-home')
        save('/DRAG.TXT',scroll)
        print('PASS CEdit held outside the window scrolls to the last line and last column')
        keys('ctrl-w')

        open_file('scroll')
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
