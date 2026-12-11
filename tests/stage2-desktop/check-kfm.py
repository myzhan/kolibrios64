#!/usr/bin/env python3
"""Drive Classic KFM through both panes and verify the FAT32 operations."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

UI = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = UI['ROOT']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']
CLIENT_X, CLIENT_Y = 112, 156
FIXTURES = {'/AAA/A.TXT': b'alpha', '/AAA/B.TXT': b'bee', '/AAA/FOLDER/DATA.DAT': b'nested',
            '/AAB/KEEP.DAT': b'keep'}


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        for index, (name, payload) in enumerate(FIXTURES.items()):
            path = Path(tmp) / str(index)
            path.write_bytes(payload)
            manifest[name] = path
        disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=FIXTURES)[0])


def check(art, disk):
    ui = UI['Desktop'](art)

    def text(value, x, y, color, background):
        native = UI['runtime']['glyph_line'](value, bytes.fromhex(color), bytes.fromhex(background))
        points = [(CLIENT_X + x + col, CLIENT_Y + y + row)
                  for row in range(16) for col in range(len(value) * 8)]
        expected = tuple(tuple(native[i:i + 3]) for i in range(0, len(native), 3))
        ui.wait(value, lambda frame: UI['pixels'](frame, points) == expected)

    def disk_wait(label, predicate):
        end = time.monotonic() + 15
        while time.monotonic() < end:
            volume = Fat32(disk.read_bytes())
            try:
                if predicate(volume):
                    return
            except ValueError:
                pass
            time.sleep(.15)
        raise ValueError(label)

    def names(volume, path):
        return {entry.name for entry in volume.readdir(path)}

    ui.click(32, 754)
    ui.click(100, 492)
    ui.click(300, 467)
    ui.click(500, 727)
    ui.move(970, 714)
    text('0:/', 12, 12, 'ade8f4', '365672')
    text('0:/', 412, 12, 'ade8f4', '263b4c')
    ui.key('down')
    ui.key('ret')
    text('0:/AAA', 12, 12, 'ade8f4', '365672')
    ui.key('tab')
    ui.key('down')
    ui.key('down')
    ui.key('ret')
    text('0:/AAB', 412, 12, 'ade8f4', '365672')
    ui.key('alt-f2')
    text('Right volume', 128, 138, 'ade8f4', '263b4c')
    ui.key('esc')

    ui.key('tab')
    ui.key('ctrl-f5')
    text('Size', 28, 34, 'acbccd', '263b4c')
    # Under size sorting, the parent and folder precede both files.
    ui.key('down')
    ui.key('down')
    ui.key('insert')
    ui.key('insert')
    ui.key('f5')
    text('Copy to the other pane?', 128, 144, 'ade8f4', '263b4c')
    ui.key('ret')
    disk_wait('both marked files should be copied',
              lambda fs: fs.read('/AAB/A.TXT') == b'alpha' and fs.read('/AAB/B.TXT') == b'bee'
              and fs.read('/AAA/A.TXT') == b'alpha' and fs.read('/AAA/B.TXT') == b'bee')

    ui.key('down')
    ui.key('alt-ret')
    text('File information', 128, 138, 'ade8f4', '263b4c')
    text('1', 260, 191, 'e9edf2', '263b4c')
    text('1', 260, 213, 'e9edf2', '263b4c')
    text('6', 260, 235, 'e9edf2', '263b4c')
    ui.key('esc')
    ui.key('f6')
    text('Move to the other pane?', 128, 144, 'ade8f4', '263b4c')
    ui.key('ret')
    disk_wait('moving the selected folder should preserve its contents',
              lambda fs: 'FOLDER' not in names(fs, '/AAA')
              and fs.read('/AAB/FOLDER/DATA.DAT') == b'nested')

    ui.key('tab')
    ui.key('f7')
    text('Create folder in the active pane', 128, 138, 'ade8f4', '263b4c')
    for key in (*'new', 'ret'):
        ui.key(key)
    disk_wait('F7 should create a folder in the active pane', lambda fs: 'NEW' in names(fs, '/AAB'))
    ui.key('down')
    ui.key('f8')
    text('Delete the selected entries?', 128, 144, 'ade8f4', '263b4c')
    ui.key('esc')
    assert Fat32(disk.read_bytes()).read('/AAB/FOLDER/DATA.DAT') == b'nested'
    ui.key('f8')
    ui.key('ret')
    disk_wait('F8 should remove the confirmed folder and preserve other entries',
              lambda fs: 'FOLDER' not in names(fs, '/AAB') and 'NEW' in names(fs, '/AAB')
              and fs.read('/AAB/KEEP.DAT') == b'keep')
    ui.key('f12')
    print('PASS Classic KFM menu, independent panes, volume dialog, size sorting, marked copies, tree move, folder creation and delete confirmation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.path)
    elif args.disk is None:
        parser.error('disk is required when checking a running guest')
    else:
        check(args.path, args.disk)
