#!/usr/bin/env python3
"""Exercise the shortcut popup and verify lock, selection and removal on disk."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
FIX = runpy.run_path(str(HERE / 'check-desktop-icons.py'))
ROOT, HW = FIX['ROOT'], FIX['HW']
LOCK = '/SETTINGS/ICONLOCK.CFG'
CFG = '/SETTINGS/ICONS64.CFG'
APP = '/PROGRAMS/CALCPLUS.BIN'


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = FIX['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    disk = work / 'test.img'
    paths = (APP, '/PROGRAMS/ICON.BIN', '/SETTINGS/SYSTEM.INI')
    menu = work / 'icon.ini'
    menu.write_bytes(b'\xef\xbb\xbf[other]\nfoo=no\n' +
                     Path(files['/SETTINGS/ICON.INI']).read_bytes().split(b'[00]')[0].replace(b'rbmenu', b'RBMenu') +
                     b' ;ignored=no\r\nempty=  \n' + b'x' * 64 + b'=no\r'
                     b' Calculator via custom menu = calcplus \r\n'
                     b'Properties tool=/PROGRAMS/ICON.BIN\n[00]\nname=bad\n')
    manifest = {p: files[p] for p in paths}
    manifest['/SETTINGS/ICON.INI'] = menu
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])

    def boot(guest):
        return HW['machine'](guest, bin_dir, cpus=2, serial=f'file:{guest / "boot.log"}',
                             drives=(f'if=none,id=desktop,format=raw,file={disk}',),
                             devices=('virtio-blk-pci,drive=desktop',))

    def desktop(guest):
        ui = FIX['Desktop'](guest)
        log = guest / 'boot.log'
        ui.wait('boot', lambda _: log.is_file() and b'K64-FOUNDATION-OK' in log.read_bytes())
        return ui

    def command(ui, row):
        FIX['popup'](ui, 238, 27)
        ui.click(265, 27+22+18*row+9)

    def calc(frame):
        return FIX['lettering'](frame, 223, 53, 'CALC+', b'\xff'*3)

    guest = work / 'first'
    with boot(guest):
        ui = desktop(guest)
        FIX['popup'](ui, 540, 310)
        # Click beyond the fixed 134 px width on the fifth configured entry.
        ui.click(686, 310+22+18*4+9)
        title = HW['glyph_line']('Calculator+', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
        def calculator(f):
            return all(
                f[((238+y)*1024+212)*3:((238+y)*1024+300)*3] == title[y*264:(y+1)*264]
                for y in range(16))
        ui.wait('custom menu program', calculator)
        ui.key('esc')
        FIX['popup'](ui, 540, 310)
        ui.click(580, 310+22+18*5+9)
        ui.wait('absolute program path', FIX['status']('CLICK BUTTON'))
        ui.key('esc')
        command(ui, 0)
        ui.wait('open shortcut', calculator)
        ui.key('esc')
        command(ui, 1)
        ui.wait('shortcut properties', FIX['status']('SHORTCUT PROPERTIES'))
        ui.wait('correct record', lambda f: FIX['lettering'](f, 306, 322, 'CALC+', bytes(3)))
        ui.key('esc')
        FIX['popup'](ui, 540, 310)
        ui.key('up')
        ui.key('ret')
        ui.wait('add shortcut', FIX['status']('CLICK ON A NOT USED POSITION'))
        ui.key('esc')
        ui.key('esc')
        command(ui, 4)
        ui.move(500, 330)
    assert FIX['Fat32'](disk.read_bytes()).read(LOCK) == b'\1'

    guest = work / 'second'
    with boot(guest):
        ui = desktop(guest)
        ui.drag((238, 27), (306, 295))
        ui.wait('pinned after restart', calc)
        command(ui, 4)
        command(ui, 5)
        ui.key('esc')
        ui.wait('cancelled removal', calc)
        command(ui, 5)
        ui.key('down')
        ui.key('ret')
        ui.wait('removed', lambda f: not calc(f))
    volume = FIX['Fat32'](disk.read_bytes())
    assert volume.read(LOCK) == b'\0'
    layout = volume.read(CFG)
    assert struct.unpack_from('<4sI', layout) == (b'KIC1', 35)
    assert b'CALC+\0' not in layout and b'KFM2\0' in layout
    assert volume.read(APP) == Path(files[APP]).read_bytes()
    print('PASS shortcut popup open, edit, add, lock, cancel, removal and executable preservation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-popup-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
