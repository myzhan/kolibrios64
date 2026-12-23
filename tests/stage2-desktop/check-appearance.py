#!/usr/bin/env python3
"""Exercise all three Appearance pages through the System Panel."""
import argparse
import runpy
import struct
import tempfile
from pathlib import Path

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
SETUP = runpy.run_path(str(HERE / 'check-setup.py'))
ROOT = SETUP['ROOT']
FAT = SETUP['FAT']
MATCH = SETUP['MATCH']

def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk = work / 'desktop.img'
    # Add a writable copy only to the disposable guest image. Prefer the
    # suite's captured payload when the manifest is a flattened snapshot.
    folder = '/KOLIBRIOS/RES/WALLPAPERS'
    fixture = folder+'/ZZREMOVE.PNG'
    manifest[fixture] = next((v for k,v in manifest.items() if k.upper()==folder+'/DAWN.PNG'),
                             'user/appearance/wallpapers/Dawn.png')
    disk.write_bytes(builder['build_image'](manifest=manifest,
                                           writable_paths=('/SETTINGS/SYSTEM.INI',fixture))[0])

    def expect(x, y, label):
        ui.wait(label, lambda f: MATCH(f, x, y, label, bytes.fromhex('121212'), bytes.fromhex('f0f0f0')))

    def preview(x, y, label, ink='121212'):
        ui.wait('preview '+label, lambda f: MATCH(f, x, y, label, bytes.fromhex(ink), bytes.fromhex('ffffff')))

    def selected(row, name):
        ui.wait('selected '+name, lambda f: MATCH(f, 248, 158+22*row, name,
                                                 bytes.fromhex('ffffff'), bytes.fromhex('326684')))

    with SETUP['machine'](work/'configure', bin_dir, disk) as ui:
        ui.click(990, 161)
        ui.click(990, 161)
        ui.wait('panel', lambda f: MATCH(f, 424, 229, 'KolibriOS System Panel',
                                         bytes.fromhex('121212'), bytes.fromhex('dce0e7')))
        ui.click(546, 303)
        ui.move(900, 400)
        expect(524, 160, 'Components Preview')
        preview(558, 201, '23', '333333')
        ui.click(591, 209)
        preview(558, 201, '24', '333333')
        ui.click(613, 209)
        preview(558, 201, '23', '333333')
        ui.click(558, 262)
        ui.move(900, 400)
        for key in ('a','c','left','b','end'):
            ui.key(key)
        preview(549, 255, 'abc')
        ui.click(558, 316)
        ui.move(900, 400)
        for key in ('x','y','backspace'):
            ui.key(key)
        preview(549, 308, 'x')
        preview(549, 255, 'abc')
        ui.click(300, 188)
        expect(244, 520, 'Settings saved.')
        ui.key('delete')
        expect(244, 520, 'File is read-only or unavailable.')
        ui.key('f2')
        expect(524, 346, 'Picture Mode')
        ui.key('end')
        selected(13, 'ZZREMOVE')
        ui.key('delete')
        expect(244, 520, 'Delete selected file?')
        ui.key('home')
        selected(13, 'ZZREMOVE')
        ui.click(690, 526)
        ui.move(900, 400)
        expect(244, 520, 'Settings saved.')
        assert FAT(disk.read_bytes(), long_names=True).read(fixture)
        ui.key('delete')
        expect(244, 520, 'Delete selected file?')
        ui.key('ret')
        expect(244, 520, 'File deleted.')
        selected(0, '[Default]')
        ui.key('delete')
        expect(244, 520, 'This file is protected.')
        ui.click(300, 188)
        expect(244, 520, 'Settings saved.')
        ui.key('f3')
        expect(524, 160, 'Wait in minutes')
        for row,name in ((6,'newfract'),(7,'cubetext')):
            ui.wait(name,lambda f: MATCH(f,248,158+22*row,name,
                                        bytes.fromhex('121212'),bytes.fromhex('ffffff')))
        ui.key('pgup')
        selected(0, '[Disable]')
        ui.key('n')
        selected(6, 'newfract')
        ui.key('pgdn')
        selected(7, 'cubetext')
        ui.click(300, 210)
        ui.key('delete')
        expect(244, 520, 'Screensaver programs are protected.')
        ui.drag((524, 199), (763, 199))
        ui.move(900, 400)
        expect(718, 160, '90')
        ui.drag((763, 199), (524, 199))
        ui.move(900, 400)
        expect(718, 160, '01')
        ui.click(690, 244)
        expect(244, 520, 'Settings saved.')
        ui.key('esc')
    volume = FAT(disk.read_bytes(), long_names=True)
    assert 'ZZREMOVE.PNG' not in {entry.name.upper() for entry in volume.readdir(folder)}
    ini = volume.read('/SETTINGS/SYSTEM.INI').lower().splitlines()
    for line in (b'skin=/kolibrios/res/skins/areasq.skn', b'program=/sys/demos/spiral',
                 b'timeout=1', b'speed=4'):
        assert line in ini, ini
    cache = volume.read('/K64BG.BIN')
    assert cache[:12] == struct.pack('<4sHHI', b'KBG1', 10, 19, 3), cache[:12]
    with SETUP['machine'](work/'restore', bin_dir, disk) as ui:
        for x, y in [(250, 310), (620, 460)]:
            offset = 1024*y+x
            source = 10*(19*y//768) + 10*x//1024
            color = cache[12+4*source:15+4*source][::-1]
            ui.wait('restored wallpaper', lambda f: f[3*offset:3*offset+3] == color)
        SETUP['AC97SND']['run_command'](ui, '/programs/appear.bin')
        expect(524, 160, 'Components Preview')
        ui.key('f3')
        expect(718, 160, '01')
        ui.click(300, 166)
        ui.click(690, 244)
        expect(244, 520, 'Settings saved.')
    assert b'program=' in FAT(disk.read_bytes(), long_names=True).read('/SETTINGS/SYSTEM.INI').splitlines()
    print('PASS Appearance preview controls, list navigation, skin, wallpaper deletion, screensaver slider and preserved mouse settings')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-appearance.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
