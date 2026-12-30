#!/usr/bin/env python3
"""Exercise the installed HEED's search, navigation and block editing on a real FAT32 disk."""

import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

runner = runpy.run_path(str(Path(__file__).with_name('check-runod.py')))
ROOT = runner['ROOT']
text = runner['text']
TITLE = 'ade8f4'
SELECTED = '365672'
EDITOR = '/SYS/DEVELOP/HEED'


def editor_text(label, x, y, ink='e9edf2', background='182532'):
    # Run may release the first window slot before or after HEED opens.
    return lambda frame: any(text(label, left + x, top + y, ink, background)(frame)
                             for left, top in ((192, 224), (320, 344)))


def check(art, bin_dir, tools):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    files.pop('/PROGRAMS/HEED.BIN', None)  # Exercise the original installation path.
    if tools:
        files[EDITOR] = tools / 'heed.bin'
    source = bytearray(b'\xee' * 512)
    source[:2] = b'\x00\xff'
    source[5:8] = b'k k'
    source[15:18] = source[255:258] = b'K K'
    source[270:274] = b'\xab\xc0Z\x00'
    data = art / 'source.bin'
    data.write_bytes(source)
    files['/SOURCE.BIN'] = data
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=files)[0])
    serial = art / 'serial.log'
    expected = source.copy()

    def verify():
        volume = runner['FAT'](disk.read_bytes(), long_names=True)
        if volume.read('/SOURCE.BIN') != source:
            raise ValueError('HEED changed the source during Save As')
        actual = volume.read('/OUT.BIN')
        if actual != expected:
            offset = next((i for i, (a, b) in enumerate(zip(actual, expected)) if a != b),
                          min(len(actual), len(expected)))
            raise ValueError(f'HEED output differs at {offset:#x}, lengths {len(actual)}/{len(expected)}')

    def keys(*names):
        for key in names:
            ui.key(key)

    def status(message):
        ui.wait(message, editor_text(message, 18, 279, TITLE))

    def prompt(label):
        ui.wait(label, editor_text(label, 18, 277, TITLE))

    with runner['HW']['machine'](art, bin_dir, serial=f'file:{serial}',
                                 drives=(f'if=none,id=heed,file={disk},format=raw',),
                                 devices=('virtio-blk-pci-transitional,drive=heed',)):
        ui = runner['DESKTOP']['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        runner['AC97SND']['run_command'](ui, EDITOR.lower() + ' /source.bin')
        status('Opened.')

        keys('ctrl-f', 'tab')
        prompt('Find ASCII text.')
        keys('shift-k', 'spc', 'shift-k', 'ret')
        ui.wait('case-sensitive cross-row match', editor_text('4', 464, 79, background=SELECTED))
        keys('f6', 'g', 'ret')
        status('Invalid hexadecimal input.')
        keys('f7')
        ui.wait('F7 retains the last valid search across pages',
                editor_text('4', 464, 255, background=SELECTED))
        keys('f7')
        status('Pattern not found.')

        # Relative offsets use the current cursor, including after a failed search.
        keys('ctrl-g', 'tab')
        prompt('Go forward')
        keys(*'102', 'ret')
        status('Offset outside file.')
        keys('f5', 'tab', '3', 'ret', 'a', 'a')
        expected[258] = 0xaa
        keys('ctrl-g', 'tab', 'tab')
        prompt('Go back')
        keys(*'104', 'ret')
        status('Offset outside file.')
        keys('ctrl-g', 'tab', 'tab', '4', 'ret', 'b', 'b')
        expected[255] = 0xbb
        # As in the original editor, a trailing high nibble is zero-padded.
        keys('f6', 'a', 'b', 'spc', 'c', 'ret', 'c', 'c')
        expected[270] = 0xcc

        keys('ctrl-b', *'111', 'tab')
        prompt('Block end')
        keys(*'0x10e', 'tab', 'ret', 'ctrl-c')
        status('Copied selection.')
        keys('esc', 'ctrl-end', 'ctrl-v')
        expected.extend(expected[270:274])
        keys('ctrl-b', *'203', 'tab', *'204', 'ret')
        status('Offset outside file.')
        keys('ctrl-b', *'203', 'ret', *'203', 'ret', 'ctrl-x')
        del expected[-1]

        # Keep the existing quick selection from a caret as well.
        keys('ctrl-home', 'ctrl-b', 'right', 'right', 'ctrl-c', 'ctrl-b', 'ctrl-end', 'ctrl-v')
        expected.extend(source[:2])
        keys('f4')
        runner['type_line'](ui, '/out.bin')
        keys('ret')
        status('Saved.')
        verify()

        # Reopen what was actually saved, cancel a partially entered block and save in place.
        keys('ctrl-o')
        runner['type_line'](ui, '/out.bin')
        keys('ret')
        status('Opened.')
        keys('ctrl-g', *'0x200', 'ret', 'ctrl-b', '0', 'tab', '1', 'esc', '4', '1', 'ctrl-s')
        expected[512] = 0x41
        status('Saved.')
        keys('esc')
    verify()
    print('PASS /SYS/DEVELOP/HEED ASCII and hex search, F7, offsets, inclusive blocks and FAT32 saves')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory containing an isolated heed.bin')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-heed.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve(), args.tools)
