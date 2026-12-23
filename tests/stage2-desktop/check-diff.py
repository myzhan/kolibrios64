#!/usr/bin/env python3
"""Check Diff's synchronized columns, character colors and stacked panes."""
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
        ui.key('esc')
    print('PASS Diff synchronized columns, intra-line highlights, stacked layout and line numbers')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-diff.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
