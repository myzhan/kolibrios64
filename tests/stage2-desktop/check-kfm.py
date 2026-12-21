#!/usr/bin/env python3
"""Drive Classic KFM through both panes and verify the FAT32 operations."""
import argparse
from functools import partial
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

UI = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = UI['ROOT']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))
Fat32, Fat32Error = FAT['Fat32'], FAT['Fat32Error']
CLIENT_X, CLIENT_Y = 112, 156
LARGE = bytes(range(256)) * 145 + b'last block'
FIXTURES = {'/AAA/A.TXT': b'alpha', '/AAA/B.TXT': LARGE, '/AAA/FOLDER/DATA.DAT': b'nested',
            '/AAB/KEEP.DAT': b'keep', '/AAC/中文.TXT': b'wide'}


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        for index, (name, payload) in enumerate(FIXTURES.items()):
            path = Path(tmp) / str(index)
            path.write_bytes(payload)
            manifest[name] = path
        disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=FIXTURES)[0])


def launch_manager(ui, label):
    # Follow the same System > File Managers menu as Files. The panel grows
    # upwards as entries are added, so find the rendered row by its caption.
    for x, y in UI['runtime']['FILES_CLICKS'][:-1]:
        ui.click(x, y)
    width = len(label) * 24
    glyphs = UI['runtime']['glyph_line'](label, bytes.fromhex('101010'), bytes.fromhex('ddd7cf'))

    def row(frame):
        for y in range(740 - 16, 0, -1):
            start = (y * 1024 + 435) * 3
            if all(frame[start + n*3072:start + n*3072 + width] == glyphs[n*width:(n+1)*width]
                   for n in range(16)):
                return y + 8
        return None

    ui.click(500, ui.wait('File Managers > ' + label, row))


FONT = (ROOT/'kernel/desktop/assets/classic-font.raw').read_bytes()


def small_text(ui, value, x, y, bg, fg=0):
    points = [(CLIENT_X+x+n*6+i,CLIENT_Y+y+j) for n in range(len(value)) for j in range(9) for i in range(6)]
    expected = tuple(tuple((fg if i<5 and FONT[ord(c)*9+j]&(1<<i) else bg).to_bytes(3,'big'))
                     for c in value for j in range(9) for i in range(6))
    ui.wait(value,lambda frame:UI['pixels'](frame,points)==expected)

def check(art, disk):
    ui = UI['Desktop'](art)

    def text(value, x, y, color, background):
        native = UI['runtime']['glyph_line'](value, bytes.fromhex(color), bytes.fromhex(background))
        points = [(CLIENT_X + x + col, CLIENT_Y + y + row)
                  for row in range(16) for col in range(len(value) * 8)]
        expected = tuple(tuple(native[i:i + 3]) for i in range(0, len(native), 3))
        ui.wait(value, lambda frame: UI['pixels'](frame, points) == expected)

    small = partial(small_text, ui)

    def disk_wait(label, predicate, *, long_names=False):
        end = time.monotonic() + 15
        while time.monotonic() < end:
            try:
                volume = Fat32(disk.read_bytes(), long_names=long_names)
                if predicate(volume):
                    return
            except (Fat32Error, ValueError):
                pass  # A batch copy can publish its directory entries separately.
            time.sleep(.15)
        raise ValueError(label)

    def names(volume, path):
        return {entry.name for entry in volume.readdir(path)}

    launch_manager(ui, 'Classic KFM')
    ui.move(970, 714)
    small('0:/',8,5,0xbbddff)
    toolbar = (ROOT/'user/kfm/buttons.raw').read_bytes()
    points = [(CLIENT_X+15+x,CLIENT_Y+20+y) for y in range(16) for x in range(198)]
    expected = tuple(tuple(toolbar[i:i+3][::-1]) for i in range(0,len(toolbar),3))
    ui.wait('KFM toolbar',lambda frame:UI['pixels'](frame,points)==expected)
    small('0:/',408,5,0xffffff)
    ui.key('down')
    ui.key('ret')
    small('0:/AAA',8,5,0xbbddff)
    # Compare all pixels against the original 10x9 BGR strip, including
    # the parent tile, a folder and a case-insensitive .TXT association.
    icons = (ROOT / 'user/kfm/icons.raw').read_bytes()
    def row_icon(row, index):
        pixels = icons[270*index:270*(index+1)]
        expected = tuple(tuple(pixels[i:i+3][::-1]) for i in range(0,270,3))
        points = [(CLIENT_X+5+x, CLIENT_Y+71+row*10+y) for y in range(9) for x in range(10)]
        ui.wait(f'KFM icon {index}',lambda frame:UI['pixels'](frame,points)==expected)
    row_icon(0,1)
    row_icon(1,0)
    row_icon(2,3)
    ui.key('f4')
    ui.key('kp_2')
    small('FOLDER',17,81,0xbbddff)
    ui.key('home')
    ui.key('tab')
    ui.key('down')
    ui.key('down')
    ui.key('ret')
    small('0:/AAB',408,5,0xbbddff)
    ui.key('alt-f2')
    text('Right volume', 128, 138, 'ade8f4', '263b4c')
    ui.key('end')
    ui.key('pgup')
    text('0:/', 140, 168, 'e9edf2', '365672')
    ui.key('esc')

    ui.key('tab')
    ui.key('ctrl-f5')
    small('Size',277,58,0xccccff)
    ui.click(CLIENT_X+642,CLIENT_Y+61)
    ui.move(970,714)
    small('Type',639,58,0xccccff)
    small('0:/AAA',8,5,0xbbddff)
    # Under size sorting, the parent and folder precede both files.
    ui.key('down')
    ui.key('down')
    ui.key('insert')
    ui.key('insert')
    ui.click(CLIENT_X+15+3*26+8,CLIENT_Y+28)
    text('Copy to the other pane?', 128, 144, 'ade8f4', '263b4c')
    ui.key('ret')
    disk_wait('both marked files should be copied',
              lambda fs: fs.read('/AAB/A.TXT') == b'alpha' and fs.read('/AAB/B.TXT') == LARGE
              and fs.read('/AAA/A.TXT') == b'alpha' and fs.read('/AAA/B.TXT') == LARGE)

    fs = Fat32(disk.read_bytes())
    before, after = fs.resolve('/AAA/B.TXT'), fs.resolve('/AAB/B.TXT')
    for field in ('attr', 'created', 'accessed', 'modified'):
        assert getattr(before, field) == getattr(after, field), field
    text('Done. 2 of 2 completed.', 12, 390, 'ffd68c', '182532')
    # The leading directory is valid but both later files already exist.
    ui.key('ctrl-a')
    small('3', 68, 408, 0xcccccc)
    ui.key('f5')
    ui.key('ret')
    text('Destination already exists. 0 of 3 completed.', 12, 390, 'ffd68c', '182532')
    fs = Fat32(disk.read_bytes())
    assert 'FOLDER' not in names(fs, '/AAB') and fs.read('/AAA/FOLDER/DATA.DAT') == b'nested'
    ui.key('ctrl-r')
    small('0', 68, 408, 0xcccccc)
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
    ui.key('f9')
    text('Create file in the active pane', 128, 138, 'ade8f4', '263b4c')
    for key in (*'cancel', 'esc'):
        ui.key(key)
    assert 'CANCEL' not in names(Fat32(disk.read_bytes()), '/AAB')

    ui.click(CLIENT_X + 4 + 8 * 792 // 12 + 24, CLIENT_Y + 427)
    text('Create file in the active pane', 128, 138, 'ade8f4', '263b4c')
    for key in (*'empty', 'dot', *'txt', 'ret'):
        ui.key(key)
    text('File created.', 12, 390, 'ffd68c', '182532')
    disk_wait('F9 should publish an empty file in the active pane',
              lambda fs: fs.read('/AAB/EMPTY.TXT') == b'' and 'EMPTY.TXT' not in names(fs, '/AAA'))

    ui.key('f9')
    text('Create file in the active pane', 128, 138, 'ade8f4', '263b4c')
    for key in (*'keep', 'dot', *'dat', 'ret'):
        ui.key(key)
    text('File already exists.', 12, 390, 'ffd68c', '182532')
    assert Fat32(disk.read_bytes()).read('/AAB/KEEP.DAT') == b'keep'
    ui.key('ctrl-f3')
    ui.key('end')
    ui.key('shift-f6')
    text('Rename selected item',128,138,'ade8f4','263b4c')
    for key in (*'empty','dot',*'txt','ret'):
        ui.key(key)
    text('File already exists.',12,390,'ffd68c','182532')
    assert Fat32(disk.read_bytes()).read('/AAB/KEEP.DAT') == b'keep'
    ui.key('shift-f6')
    for key in (*'kept','dot',*'dat','ret'):
        ui.key(key)
    disk_wait('Shift+F6 should rename without overwriting',
              lambda fs: fs.read('/AAB/KEPT.DAT') == b'keep' and fs.read('/AAB/EMPTY.TXT') == b''
              and 'KEEP.DAT' not in names(fs,'/AAB'))
    ui.drag((CLIENT_X+796, CLIENT_Y+436), (CLIENT_X+876, CLIENT_Y+516))
    ui.move(1000, 710)
    small('0:/AAB', 448, 5, 0xbbddff)
    ui.key('shift-f6')
    text('Rename selected item', 168, 178, 'ade8f4', '263b4c')
    ui.key('esc')
    # At 880x520 the name dialog begins at (152,164) in the client.
    ui.key('f5')
    text('Copy to the other pane?', 168, 184, 'ade8f4', '263b4c')
    ui.key('z')
    ui.click(CLIENT_X+645, CLIENT_Y+310)
    ui.move(1000, 710)
    small('0:/AAB', 448, 5, 0xbbddff)
    assert 'Z' not in names(Fat32(disk.read_bytes()), '/AAA')
    ui.key('f5')
    text('Copy to the other pane?', 168, 184, 'ade8f4', '263b4c')
    # Position the caret before the original suffix and preserve it.
    ui.click(CLIENT_X+172+4*8, CLIENT_Y+217)
    ui.key('x')
    ui.click(CLIENT_X+532, CLIENT_Y+310)
    ui.move(1000, 710)
    disk_wait('F5 should copy under an edited name and preserve the original',
              lambda fs: fs.read('/AAA/KEPTX.DAT') == b'keep' and fs.read('/AAB/KEPT.DAT') == b'keep')
    text('Done. 1 of 1 completed.', 12, 470, 'ffd68c', '182532')
    ui.key('end')
    ui.key('f6')
    text('Move to the other pane?', 168, 184, 'ade8f4', '263b4c')
    for key in (*'moved','dot',*'dat','ret'):
        ui.key(key)
    disk_wait('F6 should move under a replacement name',
              lambda fs: fs.read('/AAA/MOVED.DAT') == b'keep' and 'KEPT.DAT' not in names(fs, '/AAB'))
    text('Done. 1 of 1 completed.', 12, 470, 'ffd68c', '182532')
    ui.key('f9')
    text('Create file in the active pane',168,178,'ade8f4','263b4c')
    for key in (*'clip','ctrl-x',*'temp','ctrl-a','ctrl-v','dot',*'txt','ret'):
        ui.key(key)
    disk_wait('The name editor should paste text without initiating a file transfer',
              lambda fs: fs.read('/AAB/CLIP.TXT') == b'' and 'TEMP.TXT' not in names(fs,'/AAB'))
    for key in ('backspace', 'down', 'ret', 'down'):
        ui.key(key)
    small('0:/AAC', 448, 5, 0xbbddff)
    # Shift can be released before KFM drains the F6 make. The queued
    # chord must still rename, while plain F6 above must still move.
    UI['runtime']['monitor'](art, 'sendkey shift-f6 5')
    text('Rename selected item',168,178,'ade8f4','263b4c')
    tiles = (ROOT / 'user/charsets/fonts/CJK16.RAW').read_bytes()
    points, expected = [], []
    for i, letter in enumerate('中文'):
        offset = (ord(letter) - 0x3000) * 32
        for y in range(16):
            row = int.from_bytes(tiles[offset + 2*y:offset + 2*y + 2], 'big')
            for x in range(16):
                points.append((CLIENT_X+172+i*16+x, CLIENT_Y+211+y))
                expected.append((233,237,242) if row & (0x8000 >> x) else (54,86,114))
    ui.wait('two adjacent full-width name glyphs',
            lambda frame: UI['pixels'](frame,points) == tuple(expected))
    ui.click(CLIENT_X+172+16, CLIENT_Y+217)
    ui.key('x')
    ui.key('ret')
    disk_wait('insert between full-width characters without corrupting UTF-8',
              lambda fs: fs.read('/AAC/中x文.TXT') == b'wide'
              and '中文.TXT' not in names(fs, '/AAC'), long_names=True)
    ui.key('f12')
    print('PASS Classic KFM wide names, resize, rename, editable copy and move names, menu, independent panes, volume dialog, size sorting, marked copies, tree move, folder and file creation, and delete confirmation')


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
