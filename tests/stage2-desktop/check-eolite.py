#!/usr/bin/env python3
"""Eolite background file operations and persistent F10 settings."""
import argparse
import configparser
from pathlib import Path
import runpy
import struct
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
editor = runpy.run_path(str(HERE / 'check-kfar-editor.py'))
ROOT, HW, UI = editor['ROOT'], editor['HW'], editor['UI']


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    config = art / 'app.ini'
    original = b'[WebView]\r\nRelay=keep\r\n; comment\r\n'
    tail = b'[Other]\r\nWinX=99\r\n'
    config.write_bytes(original + b'[Eolite]\r\nWinX=64\r\nWinY=30\r\nUnknown=yes\r\n' + tail)
    manifest['/SETTINGS/APP.INI'] = config
    contents = {
        '/OTHER/ONE.TXT': b'outside the current search root',
        '/WATCH/SET/ONE.TXT': b'gesture target',
        '/WATCH/C.TXT': b'keep selected',
        '/PROPS/SET/DEEP/FILE.TXT': b'apply to children',
        '/PROPS/A.TXT': b'read-only',
        '/PROPS/B.TXT': b'writable',
        '/EBG/A.TXT': b'copy me!\n' * 3000,
        '/EBG/B.TXT': b'move me!\n',
        '/EBG/C.TXT': b'delete me!\n',
        '/ECONF/A.TXT': b'skip this target',
        '/ECONF/B.TXT': b'replace this target',
        '/ECONF/C.TXT': b'also replace this target',
        '/ECOPY/KEEP.TXT': b'unchanged',
        '/EMOVE/KEEP.TXT': b'unchanged',
        '/EMOVE/B.TXT': b'old move target',
        '/MFROM/SET/A/SAME.TXT': b'source conflict',
        '/MFROM/SET/B/BIG.TXT': b'nested stream' * 2200,
        '/MFROM/SET/C/LOCK.TXT': b'must remain at source',
        '/MFROM/SET/D/NEW.TXT': b'whole subtree',
        '/MFROM/SET/E/RO.TXT': b'read-only source',
        '/MCP/SET/A/SAME.TXT': b'old copied target',
        '/MCP/SET/B/KEEP.TXT': b'keep during copy',
        '/MTO/SET/A/SAME.TXT': b'skip move',
        '/MTO/SET/B/KEEP.TXT': b'keep during move',
        '/MTO/SET/C/LOCK.TXT': b'protected target',
        '/MTO/SET/E/KEEP.TXT': b'other file',
    }
    for target, data in contents.items():
        payload = art / target[1:].replace('/', '-')
        payload.write_bytes(data)
        manifest[target] = payload
    disk = art / 'disk.img'
    protected = {'/PROPS/A.TXT', '/MTO/SET/C/LOCK.TXT', '/MFROM/SET/E/RO.TXT'}
    writable = ['/SETTINGS/APP.INI', *(p for p in contents if p not in protected)]
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=writable)[0])
    before = editor['Fat32'](disk.read_bytes(), long_names=True)
    # Give B.TXT distinct FAT timestamps. The odd creation second is
    # encoded in the hundredths byte, and access has no time-of-day.
    start = before.cluster_off(before.resolve('/PROPS').cluster)
    entry = next(i for i in range(start, start+before.cluster_bytes, 32)
                 if before.data[i:i+11] == b'B       TXT')
    with disk.open('r+b') as out:
        out.seek(entry+13)
        out.write(struct.pack('<BHHH', 137, (9<<11)|(8<<5)|3, (44<<9)|(2<<5)|29, (45<<9)|(3<<5)|1))
        out.seek(entry+22)
        out.write(struct.pack('<HH', (20<<11)|(31<<5)|29, (46<<9)|(6<<5)|24))
    before = editor['Fat32'](disk.read_bytes(), long_names=True)
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, memory=256, serial=f'file:{serial}',
                       drives=[f'if=virtio,format=raw,file={disk}']):
        ui = UI['Desktop'](art)
        ui.wait('desktop', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def label(value, x, y, ink='ffd68c', background='365672'):
            glyph = HW['glyph_line'](value, bytes.fromhex(ink), bytes.fromhex(background))
            width = len(value)*8*3

            def matches(rgb):
                return all(rgb[start:start+width] == glyph[row*width:(row+1)*width]
                           for row in range(16) for start in [3*((y+row)*1024+x)])
            ui.wait(value, matches)

        def selected(row):
            start = 3*((112 + 19*row)*1024+310)
            ui.wait(f'Eolite selected row {row}', lambda rgb:
                    rgb[start:start+800].count(bytes.fromhex('92b1d9')) > 190)

        def wait_for_parent():
            # The conflict answer starts more work. Sending navigation keys
            # before the child closes delivers them to the worker instead.
            start = 3*(386*1024+350)
            ui.wait('Eolite file list visible after transfer',
                    lambda rgb: rgb[start:start+60] == b'\xff'*60)

        def enter_paste(folder, message):
            ui.key('ctrl-l')
            label('Open path', 83, 232, 'ade8f4', '263b4c')
            ui.key('slash')
            for char in folder:
                ui.key(char)
            ui.key('ret')
            selected(0)
            if folder == 'ecopy':
                # Blank list area has only the Paste action.
                ui.move(380, 216)
                UI['runtime']['monitor'](art, 'mouse_button 2')
                ui.wait('Paste menu', lambda rgb:
                        UI['pixels'](rgb, [(552, 218)])[0] == (1, 105, 156))
                UI['runtime']['monitor'](art, 'mouse_button 0')
                ui.key('ret')
            else:
                ui.key('ctrl-v')
            label(message, 83, 236, 'ade8f4', '263b4c')
            ui.key('ret')

        def paste(folder, operation):
            enter_paste(folder, operation+' 1 clipboard item here?')
            if operation == 'Move':
                label('/emove/B.TXT', 250, 306, 'e9edf2', '263b4c')
                ui.click(303, 420)  # Replace
                wait_for_parent()
            else:
                # Initially only .. and KEEP.TXT exist. The browser should
                # reload after its background worker exits and show a third row.
                start = 3*(159*1024+257)
                ui.wait('worker result', lambda rgb: rgb[start:start+54] != b'\xff'*54)
            ui.key('end')
            selected(2)
            ui.key('alt-left')

        def middle_drag(start, end):
            ui.move(*start)
            UI['runtime']['monitor'](art, 'mouse_button 4')
            try:
                time.sleep(.15)
                ui.move(*end)
                time.sleep(.15)
            finally:
                UI['runtime']['monitor'](art, 'mouse_button 0')
            time.sleep(.15)

        editor['run_command'](ui, 'open /watch')
        selected(0)
        ui.key('ctrl-f')
        label('Search', 216, 238, 'ade8f4', '182532')
        for key in ('o', 'n', 'e', 'dot', 't', 'x', 't', 'ret'):
            ui.key(key)
        label('F9 opens the result in Files.', 361, 518, 'acbccd', '182532')
        label('1', 216, 518, 'ade8f4', '182532')
        label('/watch/SET/ONE.TXT', 222, 327, 'e9edf2', '365672')
        ui.key('esc')
        selected(0)
        ui.key('down')
        selected(1)
        ui.key('ctrl-ret')
        selected(0)
        ui.key('down')
        selected(1)
        ui.key('f1')
        label('/watch/SET/ONE.TXT', 83, 255, 'e9edf2', '263b4c')
        ui.key('esc')
        ui.key('esc')
        selected(1)
        ui.key('ret')
        selected(0)
        middle_drag((540, 260), (290, 250))
        selected(1)  # History back to SET's parent.
        middle_drag((290, 250), (540, 260))
        selected(0)  # Forward to SET.
        middle_drag((410, 390), (420, 185))
        selected(1)  # Up to WATCH.
        ui.key('end')
        selected(2)
        # A different instance creates and removes a folder ahead of C.TXT.
        # No manual refresh key or worker belongs to the original window.
        ui.key('ctrl-n')
        selected(0)
        ui.key('f7')
        for char in 'aaa':
            ui.key(char)
        ui.key('ret')
        selected(0)
        ui.key('esc')
        selected(3)
        # A same-count rename in another window shifts SET from row 2 to 1.
        ui.key('up')
        selected(2)
        ui.key('ctrl-n')
        selected(0)
        ui.key('down')
        selected(1)
        ui.key('f2')
        for char in 'zzz':
            ui.key(char)
        ui.key('ret')
        selected(2)
        ui.key('esc')
        selected(1)
        ui.key('end')
        selected(3)
        ui.key('ctrl-n')
        selected(0)
        ui.key('down')
        ui.key('down')
        selected(2)
        ui.key('f8')
        label('Delete the selected entries?', 83, 236, 'ade8f4', '263b4c')
        ui.key('ret')
        ui.wait('second instance removed temporary folder', lambda rgb:
                {e.name.upper() for e in editor['Fat32'](disk.read_bytes()).readdir('/WATCH')} == {'SET', 'C.TXT'})
        ui.key('esc')
        selected(2)
        ui.key('f1')
        label('/watch/C.TXT', 83, 255, 'e9edf2', '263b4c')
        label('Copy path (C)',393,230,'e9edf2','365672')
        ui.key('c')
        label('Copied',275,230,'acbccd','263b4c')
        ui.key('esc')
        ui.key('esc')

        editor['run_command'](ui, 'eolite /props')
        selected(0)
        ui.key('end')
        selected(3)
        ui.key('f1')
        label('Read only  (R)', 419, 277, 'e9edf2', '263b4c')
        label('2024-02-29 09:08:07.37', 183, 392, 'e9edf2', '263b4c')
        label('2025-03-01', 183, 410, 'e9edf2', '263b4c')
        label('2026-06-24 20:31:58', 183, 428, 'e9edf2', '263b4c')
        ui.click(410, 399)
        ui.move(810, 650)
        label('Copied', 275, 230, 'acbccd', '263b4c')
        ui.key('r')
        label('[x]', 387, 277, 'ffd68c', '263b4c')
        ui.key('esc')
        ui.key('f1')
        label('[ ]', 387, 277, 'ade8f4', '263b4c')
        ui.click(430, 300)  # Hidden
        label('[x]', 387, 295, 'ffd68c', '263b4c')
        ui.click(419, 363)  # Apply
        ui.key('ctrl-a')
        ui.key('f1')
        label('[-]', 387, 277, 'ade8f4', '263b4c')
        label('[-]', 387, 295, 'ade8f4', '263b4c')
        label('Copy folder path (C)',393,230,'e9edf2','365672')
        ui.click(407,236)
        ui.move(810,650)
        label('Copied',275,230,'acbccd','263b4c')
        ui.key('s')
        ui.key('ret')  # System on top-level entries only.
        ui.key('home')
        ui.key('down')
        selected(1)
        ui.key('f1')
        label('[x]', 387, 313, 'ade8f4', '263b4c')
        ui.key('i')
        label('[x]', 387, 331, 'ade8f4', '263b4c')
        ui.key('r')
        ui.key('ret')
        ui.key('f1')
        label('[x]', 387, 277, 'ade8f4', '263b4c')
        ui.key('ret')
        ui.key('esc')

        editor['run_command'](ui, 'eolite /ebg')
        selected(0)
        # Select A and C, then toggle B by moving back one row.
        ui.key('down')
        selected(1)
        ui.move(400, 176)
        UI['runtime']['monitor'](art, 'sendkey ctrl 600')
        time.sleep(.12)
        ui.click(400, 176)
        time.sleep(.35)
        selected(3)
        ui.key('shift-up')
        selected(2)
        ui.key('home')
        selected(0)
        ui.key('ctrl-c')
        enter_paste('econf', 'Copy 3 clipboard items here?')
        label('Destination already exists', 250, 277, 'ade8f4', '263b4c')
        label('/econf/A.TXT', 250, 306, 'e9edf2', '263b4c')
        ui.key('s')
        label('/econf/B.TXT', 250, 306, 'e9edf2', '263b4c')
        ui.key('spc')
        label('[x] Remember choice', 250, 368, 'e9edf2', '263b4c')
        ui.key('r')
        wait_for_parent()
        ui.key('end')
        selected(3)
        ui.key('alt-left')
        selected(0)
        ui.key('down')
        selected(1)
        ui.key('ctrl-c')
        paste('ecopy', 'Copy')
        selected(1)
        ui.key('down')
        selected(2)
        ui.key('ctrl-x')
        paste('emove', 'Move')
        # B disappeared, so the fallback cursor should land on C.
        selected(2)
        ui.key('f8')
        label('Delete the selected entries?', 83, 236, 'ade8f4', '263b4c')
        ui.key('ret')
        selected(1)
        ui.key('esc')

        editor['run_command'](ui, 'eolite /mfrom')
        selected(0)
        ui.key('down')
        selected(1)
        ui.key('ctrl-c')
        enter_paste('mcp', 'Copy 1 clipboard item here?')
        label('/mcp/SET/A/SAME.TXT', 250, 306, 'e9edf2', '263b4c')
        ui.key('r')
        wait_for_parent()
        ui.key('alt-left')
        selected(1)
        ui.key('ctrl-x')
        enter_paste('mto', 'Move 1 clipboard item here?')
        label('/mto/SET/A/SAME.TXT', 250, 306, 'e9edf2', '263b4c')
        ui.key('s')
        label('The destination is read-only.', 250, 337, 'ffd68c', '263b4c')
        ui.key('r')  # Disabled, including keyboard activation
        label('/mto/SET/C/LOCK.TXT', 250, 306, 'e9edf2', '263b4c')
        ui.key('s')
        wait_for_parent()
        ui.key('alt-left')
        selected(1)
        ui.key('esc')

        for iteration in range(2):
            editor['run_command'](ui, 'eolite')
            # Original Eolite blue wave panel starts at client (2,41).
            ui.wait('Eolite', lambda rgb: rgb[3*(100*1024+72):3*(100*1024+73)] == bytes.fromhex('00699c'))
            ui.key('f10')
            label('[x]' if iteration else '[ ]', 487, 210)
            if iteration:
                ui.key('esc')
                ui.key('esc')
                break
            ui.key('spc')
            label('[x]', 487, 210)
            for _ in range(4):
                ui.key('down')
            ui.key('right')
            label('14', 487, 298, 'ade8f4')
            ui.key('ret')
            ui.wait('settings closed', lambda rgb: rgb[3*(210*1024+487):3*(210*1024+488)] != bytes.fromhex('365672'))
            ui.key('esc')
    fs = editor['Fat32'](disk.read_bytes(), long_names=True)
    for path, mask in {'/PROPS': 0, '/PROPS/SET': 5, '/PROPS/SET/DEEP': 1,
                       '/PROPS/SET/DEEP/FILE.TXT': 1, '/PROPS/A.TXT': 4, '/PROPS/B.TXT': 6}.items():
        old, new = before.resolve(path), fs.resolve(path)
        assert new.attr == old.attr | mask, (path, old.attr, new.attr)
        assert (new.created, new.modified, new.accessed) == (old.created, old.modified, old.accessed)
        if path in contents:
            assert fs.read(path) == contents[path]
    for name in ('/WATCH/SET/ONE.TXT', '/WATCH/C.TXT'):
        assert fs.read(name) == contents[name]
    assert fs.read('/ECONF/A.TXT') == contents['/ECONF/A.TXT']
    for name in ('B.TXT', 'C.TXT'):
        assert fs.read('/ECONF/'+name) == contents['/EBG/'+name]
    assert fs.read('/ECOPY/A.TXT') == fs.read('/EBG/A.TXT') == contents['/EBG/A.TXT']
    assert fs.read('/EMOVE/B.TXT') == contents['/EBG/B.TXT']
    assert not {'B.TXT', 'C.TXT'} & {e.name.upper() for e in fs.readdir('/EBG')}
    for path in ('/ECOPY/KEEP.TXT', '/EMOVE/KEEP.TXT'):
        assert fs.read(path) == contents[path]
    for path, data in contents.items():
        if path.startswith('/MFROM/'):
            assert fs.read(path.replace('/MFROM/', '/MCP/')) == data, path
            if path.startswith(('/MFROM/SET/B/', '/MFROM/SET/D/')):
                assert fs.read(path.replace('/MFROM/', '/MTO/')) == data, path
            else:
                assert fs.read(path) == data, path
        if path.startswith('/MTO/') or path == '/MCP/SET/B/KEEP.TXT':
            assert fs.read(path) == data, path
    assert {e.name.upper() for e in fs.readdir('/MFROM/SET')} == {'A', 'C', 'E'}
    content = fs.read('/SETTINGS/APP.INI')
    assert content.startswith(original) and content.endswith(tail)
    parsed = configparser.ConfigParser()
    parsed.read_string(content.decode())
    values = parsed['Eolite']
    for key, expected in dict(BigIcons=1, FontSize=14, LineHeight=35, ShowDeviceName=1,
                              DefaultPath='/sys', WinX=64, WinY=30, Unknown='yes').items():
        assert values[key] == str(expected), (key, dict(values))
    print('PASS Eolite Ctrl+Enter folder launch, property dates and name copy, middle-button navigation, idle directory refresh with same-count rename, attributes, mixed selection, recursive apply, Ctrl-click, Shift range, blank-area paste, background copy, move, delete, skip/replace, nested directory merges, F10 settings, APP.INI section preservation and relaunch')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    if args.art_dir:
        check(args.art_dir.resolve(), args.bin_dir.resolve())
    else:
        with tempfile.TemporaryDirectory(prefix='k64-eolite.') as tmp:
            check(Path(tmp), args.bin_dir.resolve())
