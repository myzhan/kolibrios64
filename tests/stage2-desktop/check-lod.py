#!/usr/bin/env python3
"""Check native LOD filtering, mixed directory pages and argument forwarding."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

image_test = runpy.run_path(str(Path(__file__).with_name('check-virtdisk.py')))
root = image_test['ROOT']
runtime = image_test['desktop']['runtime']
TARGET = 'selected report.TxT'
CONTENT = 'LOD passed a path containing a space'


def prepare(disk):
    builder = image_test['builder']
    manifest = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    for alias in ('/PROGRAMS/LOD.BIN', '/PROGRAMS/FILES.BIN', '/PROGRAMS/TINYPAD.BIN'):
        manifest.pop(alias, None)
    with tempfile.TemporaryDirectory() as temp:
        content = Path(temp) / 'body'
        content.write_text(CONTENT + '\n')
        manifest['/PICK/SUBDIR/KEEP.LOG'] = content
        for index in range(10):
            for noise in range(3):
                manifest[f'/PICK/SK{index:02}{noise}.BIN'] = content
            extension = 'TXT' if index % 2 == 0 else 'LOG'
            manifest[f'/PICK/KEEP{index:02}.{extension}'] = content
        manifest['/PICK/NOEXT'] = content
        manifest[f'/PICK/{TARGET}'] = content
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art, disk):
    ui = image_test['ImageDesktop'](art)

    def at(value, x, y, fg, bg, rows=16):
        glyphs = runtime['glyph_line'](value, bytes.fromhex(fg), bytes.fromhex(bg))
        width = len(value) * 24
        offset = (y * 1024 + x) * 3
        return lambda frame: all(
            frame[offset + row * 3072:offset + row * 3072 + width] ==
            glyphs[row * width:(row + 1) * width] for row in range(rows))

    starts = ((192, 224), (320, 344))

    def dialog(frame):
        for x, y in starts:
            if at('Open a program', x + 22, y + 28, 'ade8f4', '182532')(frame):
                return x, y
        return None

    def launch(command):
        ui.key('meta_l-r')
        x, y = ui.wait('Run dialog', dialog)
        keys = {'/': 'slash', '*': 'shift-8', ',': 'comma', '.': 'dot', ' ': 'spc'}
        ui.keys(*(keys.get(char, char) for char in command))
        ui.text('Run command', x + 24, y + 101, command, 'e9edf2', '263b4c')
        ui.key('ret')

    def files_row(label, name, row, selected):
        bg = '304b65' if selected else '182532'
        predicates = [at(name, x + 76, y + 41 + row * 20, 'e9edf2', bg) for x, y in starts]
        ui.wait(label, lambda frame: any(match(frame) for match in predicates))

    fat = image_test['Fat32'](disk.read_bytes())
    entries = fat.root()
    ui.move(1000, 700)                  # Keep the cursor off the file rows.
    original = next(i for i, entry in enumerate(entries) if entry.name == 'PICK')
    launch('/sys/lod /sys/tinypad')
    ui.keys(*(['right'] * (original // 11)), *(['down'] * (original % 11)))
    files_row('unfiltered chooser', 'PICK', original % 11, True)
    ui.key('ret')
    files_row('directory entered', 'SUBDIR', 0, True)
    ui.key('backspace')
    files_row('parent restores original page and row', 'PICK', original % 11, True)
    ui.key('esc')

    filtered = [entry for entry in entries if entry.is_dir or entry.name.lower().endswith(('.txt', '.log'))]
    index = next(i for i, entry in enumerate(filtered) if entry.name == 'PICK')
    launch('/sys/lod *txt,log*/sys/tinypad')
    ui.keys(*(['right'] * (index // 11)), *(['down'] * (index % 11)))
    files_row('filtered chooser retains directories', 'PICK', index % 11, True)
    ui.key('ret')
    files_row('nested directory retained', 'SUBDIR', 0, True)
    files_row('second extension on the first page', 'KEEP09.LOG', 10, False)
    ui.keys('alt-f3', 'up', 'ret')
    files_row('temporarily show unsupported files', 'SK000.BIN', 1, False)
    ui.keys('alt-f3', 'down', 'ret')
    files_row('restore caller filter', 'KEEP00.TXT', 1, False)
    ui.keys('alt-f2', 'down', 'ret')
    files_row('sort directories first', 'SUBDIR', 0, True)
    files_row('sort filtered results by type', 'KEEP01.LOG', 1, False)
    ui.key('backspace')
    by_name = sorted((e.name for e in filtered if e.is_dir), key=str.lower)
    files_row('parent follows sorted and filtered view', 'PICK', by_name.index('PICK') % 11, True)
    ui.key('ret')
    files_row('sorted directory reentered', 'SUBDIR', 0, True)
    ui.key('right')
    files_row('filtered second page', TARGET, 0, True)
    ui.key('home')
    files_row('filtered home', 'SUBDIR', 0, True)
    ui.key('end')
    files_row('filtered end', TARGET, 0, True)
    ui.key('up')
    files_row('filtered previous page last row', 'KEEP08.TXT', 10, True)
    ui.key('down')
    files_row('filtered next page first row', TARGET, 0, True)
    ui.key('left')
    files_row('filtered previous page', 'SUBDIR', 0, True)
    ui.keys('right', 'ret')

    text = [at(CONTENT, x + 14, y + 45, 'e9edf2', '263b4c', rows=14) for x, y in starts]
    ui.wait('Tinypad receives the full selected path', lambda frame: any(match(frame) for match in text))
    print('PASS: native LOD cancellation, mixed extension filtering, filtered pagination and full path delivery')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('path', type=Path, nargs='?')
    mode.add_argument('--bin-dir', type=Path)
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.bin_dir:
        setup = runpy.run_path(str(Path(__file__).with_name('check-setup.py')))
        with tempfile.TemporaryDirectory(prefix='k64-lod.', dir='/tmp') as temp:
            work = Path(temp)
            disk = work / 'desktop.img'
            prepare(disk)
            with setup['machine'](work / 'guest', args.bin_dir.resolve(), disk, memory=256):
                check(work / 'guest', disk)
    elif args.prepare:
        prepare(args.path.resolve())
    else:
        check(args.path.resolve(), args.disk.resolve())
