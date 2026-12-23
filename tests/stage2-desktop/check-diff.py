#!/usr/bin/env python3
"""Check Diff alignment, file selection, synchronized scrolling and coloring."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
SETUP = runpy.run_path(str(HERE / 'check-setup.py'))
ROOT = SETUP['ROOT']
MATCH = SETUP['MATCH']


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    for name, edit in [('a', b'X'), ('b', b'Y')]:
        path = work / (name + '.txt')
        path.write_bytes(b'p' * 32 + edit + b'\n' + b''.join(
            f'row{i}\n'.encode() for i in range(1, 9)))
        manifest['/' + path.name.upper()] = str(path)
    # A nearer one-line anchor on the wrong side must not split a run.
    # Use a path longer than the old 128-byte input buffer in the picker.
    long_name = 'Long comparison ' + 'p' * 132 + '.txt'
    prefix = b'prefix\n' * 18
    fixtures = {}
    for index, (name, data) in enumerate([
            (long_name, b'B\nZ\nA\nB\nC\nD\n'),
            ('C.TXT', b'A\r\nB\r\nC\r\nD\r\n'),
            ('D.TXT', b'B\nZ\nA\nB\nC\nD\n'),
            ('E.TXT', prefix + b'old\n' + b'after\n' * 12),
            ('F.TXT', prefix + b'new\n' + b'after\n' * 12)]):
        path = work / f'source-{index}'
        path.write_bytes(data)
        fixtures['/' + name] = str(path)
    manifest = fixtures | manifest
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])

    # Run can leave the newly launched window in the next desktop slot.
    origin = None

    def locate(frame):
        nonlocal origin
        for x, y in ((192, 224), (320, 344)):
            if MATCH(frame, x+20, y+14, 'Diff Tool', bytes.fromhex('ade8f4'), bytes.fromhex('182532')):
                origin = (x, y)
                return True
        return False

    def expect(x, y, label, ink='e9edf2', background='182532'):
        ui.wait(f'{label} at {x},{y}', lambda f: MATCH(
            f, origin[0]+x, origin[1]+y, label, bytes.fromhex(ink), bytes.fromhex(background)))

    def load(key, name):
        for k in (key, 'slash', name, 'dot', 't', 'x', 't', 'ret'):
            ui.key(k)

    def picker():
        ui.wait('Files picker', lambda f: any(SETUP['RUNTIME']['caption_at'](f, 'Open file', x, y)
                                               for x, y in ((200, 204), (328, 324), (328, 320))))

    with SETUP['machine'](work/'diff', bin_dir, disk) as ui:
        SETUP['AC97SND']['run_command'](ui, '/programs/diff.bin')
        ui.move(100, 450)
        ui.wait('Diff Tool', locate)
        load('f3', 'a')
        load('f4', 'b')
        expect(58, 96, 'pp', background='2e344a')
        ui.key('right')
        ui.key('right')
        expect(542, 14, '2', 'ade8f4')
        expect(58+31*8, 96, 'X', 'ffda68', '2e344a')
        expect(366+31*8, 96, 'Y', 'ffda68', '2e344a')
        ui.key('left')
        expect(542, 14, '1', 'ade8f4')
        ui.key('right')
        ui.key('f6')
        expect(542, 14, '1', 'ade8f4')
        expect(20+32*8, 96, 'X', 'ffda68', '2e344a')
        expect(328+32*8, 96, 'Y', 'ffda68', '2e344a')
        ui.key('f5')
        expect(20+32*8, 93, 'X', 'ffda68', '2e344a')
        expect(20+32*8, 192, 'Y', 'ffda68', '2e344a')
        ui.key('pgdn')
        ui.key('pgdn')
        expect(20, 93, 'row3')
        expect(20, 192+5*16, 'row8')
        expect(574, 35, '4', 'acbccd', '263b4c')
        ui.key('f6')
        expect(20, 93, '4', 'acbccd')
        expect(58, 192+5*16, 'row8')
        ui.key('f5')
        load('f4', 'a')
        expect(20, 299, 'Files are identical.', 'acbccd')
        # Correct a mistyped name in the middle, then switch fields.
        for key in ('f3', 'slash', 'x', 'dot', 't', 'x', 't', 'home',
                    'right', 'delete', 'c', 'tab'):
            ui.key(key)
        expect(112, 35, '/c.txt', background='263b4c')
        expect(24, 267, 'Second file', 'ade8f4', '263b4c')
        ui.key('slash')
        ui.key('insert')
        picker()
        ui.key('esc')
        expect(24, 289, '/', background='263b4c')
        ui.key('insert')
        picker()
        root = SETUP['FAT'](disk.read_bytes(), long_names=True).root()
        index = next(i for i, item in enumerate(root) if item.name == long_name)
        for _ in range(index // 11):
            ui.key('right')
        for _ in range(index % 11):
            ui.key('down')
        ui.key('ret')
        expect(366, 96, 'B', background='204c3e')
        expect(366, 112, 'Z', background='204c3e')
        expect(58, 128, 'A')
        expect(366, 128, 'A')
        # Reverse the pair and use the first field's mouse button.
        ui.click(origin[0]+602, origin[1]+43)
        picker()
        ui.key('esc')
        ui.move(100, 450)
        expect(366, 112, 'Z', background='204c3e')
        load('f3', 'd')
        load('f4', 'c')
        expect(58, 96, 'B', background='4a3037')
        expect(58, 112, 'Z', background='4a3037')
        expect(58, 128, 'A')
        expect(366, 128, 'A')
        load('f3', 'e')
        load('f4', 'f')
        expect(58, 96, 'old', background='2e344a')
        expect(366, 96, 'new', background='2e344a')
        ui.key('home')
        expect(58, 96, 'prefix')
        ui.key('f7')
        expect(58, 96+11*16, 'old', background='2e344a')
        ui.key('esc')
    print('PASS Diff picker, Tab, repeated-line alignment, first change, synchronized columns, intra-line highlights, stacked layout and line numbers')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-diff.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
