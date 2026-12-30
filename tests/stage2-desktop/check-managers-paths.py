#!/usr/bin/env python3
"""Exercise Classic KFM and KFar path entry and transfer via their installed names."""

import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
runner = runpy.run_path(str(HERE / 'check-runod.py'))
small = runpy.run_path(str(HERE / 'check-kfm.py'))['small_text']
ROOT, HW = runner['ROOT'], runner['HW']
text = runner['text']
KFM = '/KOLIBRIOS/UTILS/KFM/KFM'
KFAR = '/SYS/FILE MANAGERS/KFAR'
LARGE = bytes(range(256)) * 148 + b'final partial block'
FIXTURES = {
    '/CLASSIC/A.TXT': b'classic',
    '/TO/SUB/KEEP.TXT': b'keep',
    '/KF/SAVED/KEEP.TXT': b'keep',
    '/KF/A.TXT': b'alpha',
    '/KF/B.TXT': LARGE,
    '/BLOCKED/B.TXT': b'existing',
    '/MOVED/KEEP.TXT': b'keep',
    '/SINGLE/KEEP.TXT': b'keep',
}


def launch(ui, path, folder):
    ui.open_run()
    runner['type_line'](ui, (f'"{path}" {folder}' if ' ' in path else f'{path} {folder}').lower())
    ui.key('ret')
    ui.move(974, 715)


def transfer(ui, key, title, target, *, far=False, result='Done. 1 of 1 completed.'):
    ui.key(key)
    ui.wait(title, text(title, 240, 300, 'ade8f4', '263b4c'))
    runner['type_line'](ui, target)
    ui.key('ret')
    match = text(result, 120, 561, 'ffff00', '000000') if far else (
        text(result, 124, 546, 'ffd68c', '182532'))
    ui.wait(f'{key} to {target} -> {result}', match)


def classic(ui):
    launch(ui, KFM, '/classic')
    small(ui, '/classic', 8, 5, 0xbbddff)
    ui.key('end')
    title = 'Copy to the other pane?'
    transfer(ui, 'f5', title, 'to/../bad.txt', result='Invalid name.')
    transfer(ui, 'f5', title, 'missing/item', result='Destination folder not found.')
    transfer(ui, 'f5', title, 'to/sub/keep.txt', result='Destination already exists. 0 of 1 completed.')
    # The opposite panel starts at the volume root. A relative path
    # therefore addresses /TO/SUB even though the cursor is in /CLASSIC.
    ui.key('f5')
    runner['type_line'](ui, 'to/sub/one.txt')
    for key in ('ctrl-c', 'esc', 'shift-f6', 'ctrl-v'):
        ui.key(key)
    ui.wait('Rename rejects a path', text('Enter a single name without separators.',
                                           240, 386, 'ffd68c', '263b4c'))
    for key in ('esc', 'f5', 'ctrl-v', 'ret'):
        ui.key(key)
    ui.wait('Copy accepts a pasted path', text('Done. 1 of 1 completed.', 124, 546, 'ffd68c'))
    ui.key('end')
    transfer(ui, 'f6', 'Move to the other pane?', '/to/')
    ui.key('esc')


def kfar(ui, disk):
    launch(ui, KFAR, '/kf')
    ui.wait('KFar active folder', text('/kf', 142, 157, '000000', '008080'))

    def mark():
        for key in ('end', 'up', 'insert', 'insert'):
            ui.key(key)
        ui.wait('two marked files', text('2 selected', 138, 544, 'ffff00', '000080'))

    ui.key('end')
    transfer(ui, 'f5', 'Copy to file or folder', '/single', far=True)
    title = 'Copy marked items to folder'
    mark()
    transfer(ui, 'f5', title, '/blocked/', far=True,
             result='Destination already exists. 0 of 2 completed.')
    # The first item has no collision. The second must prevent publishing either.
    volume = runner['FAT'](disk.read_bytes(), long_names=True)
    assert {entry.name.upper() for entry in volume.readdir('/BLOCKED')} == {'B.TXT'}
    assert volume.read('/BLOCKED/B.TXT') == b'existing'
    transfer(ui, 'f5', title, '/to/sub/', far=True, result='Done. 2 of 2 completed.')
    mark()
    transfer(ui, 'shift-f5', title, 'saved', far=True, result='Done. 2 of 2 completed.')
    mark()
    transfer(ui, 'f6', 'Move marked items to folder', '/moved', far=True,
             result='Done. 2 of 2 completed.')
    ui.key('f10')


def check(work, bin_dir, tools):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    # Keep the real installed paths and settings without either /PROGRAMS/*.BIN alias.
    manifest = {name: value for name, value in files.items()
                if name.upper() in (KFM, KFAR, KFM+'.INI', '/SETTINGS/KFAR.INI', '/PROGRAMS/RUN.BIN')}
    assert {KFM, KFAR} <= {name.upper() for name in manifest}
    if tools:
        for name in manifest:
            if name.upper() in (KFM, KFAR):
                manifest[name] = tools / (Path(name).name.lower()+'.bin')
    for index, (name, data) in enumerate(FIXTURES.items()):
        fixture = work / str(index)
        fixture.write_bytes(data)
        manifest[name] = fixture
    disk, serial = work / 'managers.img', work / 'serial.log'
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=FIXTURES)[0])
    with HW['machine'](work, bin_dir, memory=256, serial=f'file:{serial}',
                       drives=[f'if=virtio,format=raw,file={disk}']):
        ui = runner['DESKTOP']['Desktop'](work)
        ui.wait('desktop', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        classic(ui)
        kfar(ui, disk)
    volume = runner['FAT'](disk.read_bytes(), long_names=True)
    assert not volume.readdir('/CLASSIC')
    assert volume.read('/TO/SUB/ONE.TXT') == volume.read('/TO/A.TXT') == b'classic'
    assert volume.read('/TO/SUB/KEEP.TXT') == b'keep'
    assert volume.read('/SINGLE/B.TXT') == LARGE
    assert {entry.name.upper() for entry in volume.readdir('/KF')} == {'SAVED'}
    for directory in ('/KF/SAVED', '/TO/SUB', '/MOVED'):
        assert volume.read(directory+'/A.TXT') == b'alpha'
        assert volume.read(directory+'/B.TXT') == LARGE
    print('PASS Classic KFM and KFar original paths, nested targets, marked copy/move, '
          'conflict preflight and streamed bytes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory containing isolated kfm.bin and kfar.bin')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-managers.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve(), args.tools)
