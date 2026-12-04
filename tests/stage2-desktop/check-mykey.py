#!/usr/bin/env python3
"""Configure, exercise and restore a native desktop launch shortcut."""

import argparse
import json
from pathlib import Path
import runpy
import struct
import subprocess
import sys
import tempfile
import time

HERE = Path(__file__).resolve().parent
runtime = runpy.run_path(str(HERE / 'check-runtime.py'))
fat = runpy.run_path(str(HERE.parent / 'stage2-fs/fat32_model.py'))
monitor = runtime['monitor']
BACK = bytes.fromhex('182532')
TITLE = bytes.fromhex('ade8f4')
PANEL = bytes.fromhex('263b4c')
PROGRAM = '/programs/tinypad.bin'
ARGUMENT = '/readme.txt'
LEFT_ARGUMENT = '0:/readme.txt'
RIGHT_ARGUMENT = '/README.TXT'
RECORD_BYTES = 264
LIMIT = 15
NAME_BYTES = 96
NAME_OFFSET = 8 + LIMIT * RECORD_BYTES
OLD_NAME_OFFSET = 8 + 12 * RECORD_BYTES
OEM_NAME = 'Заметки' * 4 + '№Я!'
LAST_NAME = 'Final shortcut'


def label_at(data, slot):
    offset = NAME_OFFSET + slot * NAME_BYTES
    return data[offset:offset + NAME_BYTES].split(b'\0', 1)[0]
SELECTED = bytes.fromhex('365672')
TEXT = bytes.fromhex('e9edf2')


def make_import_disk(disk):
    root = HERE.parents[1]
    manifest = json.loads((root / 'user/desktop-manifest.json').read_text())
    with tempfile.TemporaryDirectory() as temp:
        work = Path(temp)
        ini = work / 'mykey.ini'
        ini.write_bytes((
            '\ufeff; Original MyKey keys\n[HOTKEY4]\nkeycode=1061\npath=/PROGRAMS/TINYPAD.BIN\n'
            '[Main]\nKeyNum = 8\n'
            '[HotKey0]\nName = Quick notes\nKeyCode = 1061\nPath = /SYS/tinypad\nParam = /readme.txt\n'
            '[hotkey1]\nname=Old app\nkeycode=4143\npath=/sys/kpack\n'
            '[hotkey2]\nname=Files\nkeycode=4137\npath=file managers/eolite\nparam=/\n'
            '[hotkey3]\nkeycode=1062\npath=/README.TXT\n'
            '[hotkey5]\nname=Right notes\nkeycode=2085\npath=0:/PROGRAMS/TINYPAD.BIN\nparam=/README.TXT\n'
            '[hotkey6]\nkeycode=16777216\npath=/PROGRAMS/TINYPAD.BIN\n'
            '[hotkey7]\nname=Volume\nkeycode=4144\npath=/sys/@volume\nparam=m\n'
            '[hotkey8]\nkeycode=1063\npath=/PROGRAMS/TINYPAD.BIN'
        ).replace('\n', '\r\n').encode('utf-8'))
        invalid = work / 'empty.ini'
        invalid.write_text('[main]\nkeynum=1\n[hotkey0]\nkeycode=1074\npath=/hd0/2/fce\n')
        oem = work / 'oem.ini'
        scan_codes = [*range(0x10, 0x1d), 0x20, 0x21, 0x22]
        entries = ['[main]\nkeynum=16\n']
        for slot, scan in enumerate(scan_codes):
            name = {0: OEM_NAME, 14: LAST_NAME}.get(slot, f'OEM {slot + 1}')
            arg = 'Параметр №1' if slot == 0 else ''
            entries.append(f'[hotkey{slot}]\nname={name}\nkeycode={0x200 + scan}\n'
                           f'path=/PROGRAMS/TINYPAD.BIN\nparam={arg}\n')
        oem.write_bytes(''.join(entries).encode('cp866'))
        manifest.update({'/MYKEY.INI': str(ini), '/EMPTY.INI': str(invalid),
                         '/OEM.INI': str(oem)})
        layout = work / 'manifest.json'
        layout.write_text(json.dumps(manifest))
        subprocess.run([sys.executable, str(root / 'tools/build-fat32-image.py'),
                        '--manifest', str(layout), '--out', str(disk)], cwd=root, check=True)


def check(art, disk, restored, imported=False):
    mouse_x, mouse_y = 517, 387

    def wait(label, probe):
        stop = time.monotonic() + 20
        while time.monotonic() < stop:
            if probe():
                return
            time.sleep(.15)
        raise ValueError(f'missing {label}')

    def text_at(label, x, y, value, fg=TITLE, bg=BACK, height=16):
        expected = runtime['glyph_line'](value, fg, bg)[:len(value) * 8 * height * 3]

        def matches():
            try:
                frame = runtime['logical_capture'](art, f'mykey-{label}.ppm')
            except (OSError, ValueError):
                return False
            return runtime['crop'](frame, x, y, len(value) * 8, height) == expected

        wait(label, matches)

    def click(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx, dy = (max(-127, min(127, amount)) for amount in (x - mouse_x, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(.055)
        for button in (1, 0):
            monitor(art, f'mouse_button {button}')
            time.sleep(.12)

    def keys(*keys, hold=35):
        for key in keys:
            monitor(art, f'sendkey {key} {hold}')
            time.sleep(max(.11, hold / 1000 + .06))

    def enter(value):
        chars = {'/': 'slash', '.': 'dot', ':': 'shift-semicolon', ' ': 'spc'}
        keys(*(chars.get(char, f'shift-{char.lower()}' if char.isupper() else char)
               for char in value), 'ret')

    def menu():
        click(32, 754)
        click(100, 492)
        click(300, 518)
        text_at('editor', 204, 231, 'Hotkeys', bg=PANEL)

    def stored():
        volume = fat['Fat32'](disk.read_bytes())
        return volume.read('/MYKEY.DAT')

    serial = art / 'serial.log'
    wait('desktop', lambda: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
    if imported:
        menu()
        keys('f8', 'ret')
        text_at('imported', 204, 488, 'Imported 5. Skipped 3. F4 Save.')
        text_at('imported-name', 568, 264, 'Quick notes', TEXT, SELECTED)
        volume = fat['Fat32'](disk.read_bytes())
        assert not any(entry.name == 'MYKEY.DAT' for entry in volume.readdir('/'))
        keys('f4')
        text_at('import-saved', 204, 488, 'Shortcuts saved.')
        saved = stored()
        assert saved[:4] == b'KHK3'
        for slot, chord, path, arg, name in (
            (0, 0x200025, '/PROGRAMS/tinypad.BIN', ARGUMENT, 'Quick notes'),
            (1, 0x80002f, '/PROGRAMS/kpack.BIN', '', 'Old app'),
            (2, 0x800029, '/PROGRAMS/FILES.BIN', '/', 'Files'),
            (3, 0x400025, '0:/PROGRAMS/TINYPAD.BIN', RIGHT_ARGUMENT, 'Right notes'),
            (4, 0x800030, '/PROGRAMS/VOLUME.BIN', 'm', 'Volume'),
        ):
            start = 8 + slot * RECORD_BYTES
            assert struct.unpack_from('<I', saved, start)[0] == chord
            assert saved[start + 8:].split(b'\0', 1)[0] == path.encode()
            assert saved[start + 136:].split(b'\0', 1)[0] == arg.encode()
            assert label_at(saved, slot) == name.encode()
        keys('f8')
        enter('/empty.ini')
        text_at('empty-import', 204, 488, 'No usable shortcuts in the INI file.')
        text_at('unchanged-name', 568, 264, 'Quick notes', TEXT, SELECTED)
        keys('f4')
        text_at('empty-import-save', 204, 488, 'Shortcuts saved.')
        assert stored() == saved
        keys('esc', 'ctrl-k')
        text_at('imported-launched-left', 204, 234, ARGUMENT)
        keys('esc', 'ctrl_r-k')
        text_at('imported-launched-right', 204, 234, RIGHT_ARGUMENT)
        keys('esc', 'alt-b')
        def saved_volume():
            try:
                return fat['Fat32'](disk.read_bytes()).read('/SETTINGS/VOLUME.DAT') == struct.pack('<II', 5, 1)
            except fat['Fat32Error']:
                return False
        wait('imported Volume shortcut with mute argument', saved_volume)
        keys('esc')
        print('PASS: legacy INI discovery, native path aliases, valid and rejected rows, and imported shortcuts')
        menu()
        keys('f8')
        enter('/oem.ini')
        text_at('oem-import', 204, 488, 'Imported 15. Skipped 1. F4 Save.')
        keys('end')
        text_at('oem-last-label', 568, 440, LAST_NAME, TEXT, SELECTED)
        keys('home', 'f4')
        text_at('oem-saved', 204, 488, 'Shortcuts saved.')
        data = stored()
        assert struct.unpack_from('<4sI', data) == (b'KHK3', LIMIT)
        assert label_at(data, 0).decode() == OEM_NAME
        assert data[8 + 136:].split(b'\0', 1)[0].decode() == 'Параметр №1'
        assert label_at(data, 14).decode() == LAST_NAME
        assert struct.unpack_from('<I', data, 8 + 14 * RECORD_BYTES)[0] == 0x100021
        print('PASS: CP866 labels and arguments, full 15-row import, and keyboard scrolling')
        return
    if restored:
        before = stored()
        magic = before[:4]
        records_end = NAME_OFFSET if magic == b'KHK3' else OLD_NAME_OFFSET
        legacy = not any(before[8 + RECORD_BYTES:records_end])
        if legacy:
            keys('ctrl_r-alt-k')
            text_at('legacy-fallback', 204, 234, ARGUMENT)
            keys('esc')
            menu()
            keys('delete')
        else:
            keys('ctrl-alt-k')
            text_at('restored-left', 204, 234, LEFT_ARGUMENT)
            keys('esc')
            keys('ctrl_r-alt-k')
            text_at('restored-right', 204, 234, RIGHT_ARGUMENT)
            keys('esc')
            keys('ctrl-alt_r-k')
            text_at('restored-generic', 204, 234, ARGUMENT)
            keys('esc')
            if magic == b'KHK3':
                keys('ctrl-f12')
                text_at('restored-final-slot', 204, 234, ARGUMENT)
                keys('esc')
            menu()
            text_at('restored-name', 568, 264, 'Work notes', TEXT, SELECTED)
            keys('delete', 'down', 'delete', 'down', 'delete')
            if magic == b'KHK3':
                keys('end')
                text_at('restored-final-name', 568, 440, LAST_NAME, TEXT, SELECTED)
                keys('delete')
        keys('f4')
        text_at('cleared', 204, 488, 'Shortcuts saved.')
        assert not any(stored()[8:])
        keys('esc')
        keys('ctrl-alt-k')
        frame = runtime['logical_capture'](art, 'mykey-after-delete.ppm')
        expected = runtime['glyph_line'](ARGUMENT, TITLE, BACK)
        assert runtime['crop'](frame, 204, 234, 8 * len(ARGUMENT), 16) != expected
        print('PASS: cold-boot restoration, deleting a binding and immediate disable')
        return

    def bind(row, capture, combo, label, argument):
        keys(capture, combo)
        text_at('captured-' + str(row), 204, 264 + row * 16, label, TEXT, SELECTED)
        keys('f2')
        enter(PROGRAM)
        keys('f3')
        enter(argument)

    menu()
    bind(0, 'f6', 'ctrl-alt-k', 'Ctrl+Alt+K', ARGUMENT)
    keys('f7')
    enter('Work notes')
    text_at('custom-name', 568, 264, 'Work notes', TEXT, SELECTED)
    keys('down')
    bind(1, 'f1', 'ctrl-alt-k', 'LCtrl+LAlt+K', LEFT_ARGUMENT)
    keys('down')
    bind(2, 'f1', 'ctrl_r-alt-k', 'RCtrl+LAlt+K', RIGHT_ARGUMENT)
    keys('end')
    keys('f1', 'ctrl-f12')
    text_at('final-row', 204, 440, 'LCtrl+F12', TEXT, SELECTED)
    keys('f2')
    enter(PROGRAM)
    keys('f3')
    enter(ARGUMENT)
    keys('f7')
    enter(LAST_NAME)
    text_at('final-name', 568, 440, LAST_NAME, TEXT, SELECTED)
    keys('f4')
    text_at('saved', 204, 488, 'Shortcuts saved.')
    saved = stored()
    assert struct.unpack_from('<4sII', saved) == (b'KHK3', LIMIT, 0x30025)
    assert label_at(saved, 0) == b'Work notes'
    assert label_at(saved, 14) == LAST_NAME.encode()
    for slot, chord, argument in ((0, 0x30025, ARGUMENT), (1, 0xA00025, LEFT_ARGUMENT),
                                  (2, 0xC00025, RIGHT_ARGUMENT), (14, 0x200058, ARGUMENT)):
        offset = 8 + slot * RECORD_BYTES
        assert struct.unpack_from('<I', saved, offset)[0] == chord
        assert saved[offset + 8:].split(b'\0', 1)[0] == PROGRAM.encode()
        assert saved[offset + 136:].split(b'\0', 1)[0] == argument.encode()

    keys('home', 'down', 'down', 'down', 'f1', 'ctrl-alt-k', 'f2')
    enter(PROGRAM)
    keys('f4')
    text_at('duplicate', 204, 488, 'Could not apply shortcuts.')
    assert stored() == saved
    keys('f5', 'f1', 'ctrl-f8')
    text_at('function-key-label', 204, 312, 'LCtrl+F8', TEXT, SELECTED)
    keys('f5', 'esc')
    print('PASS: named keys, exact and either-side capture, persistence and duplicate rejection')

    click(34, 92)
    click(34, 92)
    text_at('editor-focus', 204, 234, 'Untitled')
    keys('q')
    keys('ctrl-alt-k', hold=750)
    text_at('global-launch', 332, 354, LEFT_ARGUMENT)
    keys('esc')
    text_at('no-second-launch', 204, 234, 'Untitled')
    text_at('no-leaked-key', 206, 269, 'q ', bytes.fromhex('e9edf2'), PANEL, height=14)
    keys('ctrl_r-alt-k')
    text_at('right-launch', 332, 354, RIGHT_ARGUMENT)
    keys('esc')
    print('PASS: left and right Ctrl launch distinct arguments over a generic fallback without leaking the key')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path, nargs='?')
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--restored', action='store_true')
    parser.add_argument('--imported', action='store_true')
    parser.add_argument('--make-import-disk', type=Path)
    args = parser.parse_args()
    if args.make_import_disk:
        make_import_disk(args.make_import_disk.resolve())
    elif args.art and args.disk:
        check(args.art.resolve(), args.disk.resolve(), args.restored, args.imported)
    else:
        parser.error('supply an artifact directory and disk, or --make-import-disk')
