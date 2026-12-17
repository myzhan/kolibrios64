#!/usr/bin/env python3
"""Exercise directory paging and refresh while another program changes the volume."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
DIALOG = runpy.run_path(str(HERE / 'check-runod.py'))
ROOT = HW['REPO']
FAT = DIALOG['FAT']


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    body = art / 'data'
    body.write_bytes(b'x')
    for index in range(22):
        manifest[f'/NAV/ENTRY{index:02}.TXT'] = body
    largest = art / 'largest'
    largest.write_bytes(b'xx')
    manifest['/NAV/ENTRY21.TXT'] = largest
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    serial = art / 'serial.log'

    def added():
        volume = FAT(disk.read_bytes(), long_names=True)
        return any(entry.name.upper() == 'ADDED.TXT' for entry in volume.readdir('/NAV'))

    def row(label, filename, index, ink="e9edf2", bg="304b65"):
        matches = [DIALOG['text'](filename, x + 76, y + 41 + index * 20, ink, bg)
                   for x, y in ((192, 224), (320, 344))]
        ui.wait(label, lambda frame: any(match(frame) for match in matches))

    def menu(label, index):
        matches = [DIALOG['text'](label, x + 200, y + 70 + index * 20, 'e9edf2', '304b65')
                   for x, y in ((192, 224), (320, 344))]
        ui.wait(label, lambda frame: any(match(frame) for match in matches))

    def change_directory(command, present):
        launch(ui, 'shell')
        for line in (command, 'exit'):
            DIALOG['type_line'](ui, line)
            ui.key('ret')
        ui.wait('directory change committed', lambda _: added() == present)
        ui.key('esc')                   # Close Terminal after the Shell has exited.

    launch = DIALOG['AC97SND']['run_command']
    with HW['machine'](art, bin_dir, serial=f'file:{serial}',
                       drives=(f'if=none,id=nav,file={disk},format=raw',),
                       devices=('virtio-blk-pci-transitional,drive=nav',)):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        launch(ui, 'files /nav')
        row('first entry', 'ENTRY00.TXT', 0)
        for key, name, index in [
            ('down', 'ENTRY01.TXT', 1),
            ('pgdn', 'ENTRY12.TXT', 1),
            ('pgup', 'ENTRY01.TXT', 1),
            ('end', 'ENTRY21.TXT', 10),
            ('home', 'ENTRY00.TXT', 0),
            ('right', 'ENTRY11.TXT', 0),
            ('up', 'ENTRY10.TXT', 10),
            ('down', 'ENTRY11.TXT', 0),
        ]:
            ui.key(key)
            row(key, name, index)
        change_directory('touch /nav/added.txt', True)
        ui.key('ctrl-r')
        row('refresh keeps the selected row', 'ENTRY11.TXT', 0)
        ui.key('pgdn')
        row('new third page detected by refresh', 'ADDED.TXT', 0)
        change_directory('rm /nav/added.txt', False)
        ui.key('ctrl-r')
        row('refresh clamps an obsolete page', 'ENTRY11.TXT', 0)
        ui.key('end')
        row('end on an exact page multiple', 'ENTRY21.TXT', 10)
        ui.key('insert')
        row('mark last row', 'ENTRY21.TXT', 10, 'ff6060')
        ui.key('home')
        ui.key('insert')
        row('mark and advance', 'ENTRY00.TXT', 0, 'ff6060', '182532')
        row('next after Insert', 'ENTRY01.TXT', 1)
        ui.key('end')
        row('mark survived paging', 'ENTRY21.TXT', 10, 'ff6060')
        ui.key('ctrl-kp_multiply')
        row('inverted mark', 'ENTRY21.TXT', 10)
        ui.key('up')
        row('inverted unmarked file', 'ENTRY20.TXT', 9, 'ff6060')
        ui.key('ctrl-kp_subtract')
        row('clear marks', 'ENTRY20.TXT', 9)
        ui.key('ctrl-a')
        ui.key('home')
        row('select all includes first page', 'ENTRY00.TXT', 0, 'ff6060')
        ui.key('alt-f1')
        menu('0:/', 0)
        ui.key('right')
        menu('Name', 0)
        ui.key('right')
        menu('Only supported', 1)
        ui.key('esc')
        row('cancel menu preserves marks', 'ENTRY00.TXT', 0, 'ff6060')
        ui.key('alt-f2')
        for key in ('down', 'down', 'down'):
            ui.key(key)
        menu('Size', 3)
        ui.key('ret')
        row('largest moved from last page', 'ENTRY21.TXT', 0)
        ui.key('end')
        row('size ties sorted by name', 'ENTRY20.TXT', 10)
        ui.key('alt-f2')
        for key in ('down','down','down','down'):
            ui.key(key)
        menu('Reverse order',7)
        ui.key('ret')
        row('reversed size ties use reversed names','ENTRY20.TXT',0)
        ui.key('end')
        row('largest file last in reverse mode','ENTRY21.TXT',10)
        ui.key('alt-f2')
        ui.key('up')
        menu('Date', 2)
        ui.key('ret')
        row('date ties sorted by name', 'ENTRY00.TXT', 0)
        ui.key('alt-f2')
        ui.key('up')
        ui.key('up')
        ui.key('ret')
        row('name order', 'ENTRY00.TXT', 0)
        def locate(frame):
            for x,y in ((192,224),(320,344)):
                if DIALOG['text']('Alt+F2 Sort',x+156,y+263,'ade8f4')(frame):
                    return x,y
        x,y = ui.wait('menu links', locate)
        ui.click(x+185,y+268)
        menu('Name',0)
        ui.click(x+224,y+138)
        ui.move(980,710)
        row('mouse size sort', 'ENTRY21.TXT', 0)
        ui.click(x+185,y+268)
        menu('Size',3)
        ui.click(x+220,y+158)
        ui.move(980,710)
        row('original on-disk order', 'ENTRY00.TXT', 0)
        ui.key('alt-f1')
        ui.key('ret')
        ui.wait('disk selection opens root', DIALOG['text']('0:/',x+12,y+8,'ade8f4'))
    print('PASS OpenDialog menus, whole-directory sort and cross-page marks')
    print('PASS Files page keys, cross-page arrows, exact EOF and refresh after external changes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-files-nav.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
