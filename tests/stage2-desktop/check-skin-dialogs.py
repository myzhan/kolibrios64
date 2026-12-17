#!/usr/bin/env python3
"""Drive SkinCfg through Files and ColorDialog using a writable FAT32 volume."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
SKIN = runpy.run_path(str(HERE / 'check-skincfg.py'))
SETUP = SKIN['SETUP']
ROOT = SKIN['ROOT']
pixel = SKIN['pixel']
status = SKIN['status']


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    colors = work/'palette.dtp'
    colors.write_bytes(struct.pack('<10I', *[0x101010*i for i in range(10)]))
    bad = work/'bad.dtp'
    bad.write_bytes(colors.read_bytes()[:-1])
    manifest['/External theme.SKN'] = manifest[SKIN['AREA']]
    manifest['/New colors.dtp'] = colors
    manifest['/TRUNC.DTP'] = bad
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    entries = SKIN['FAT'](disk.read_bytes(), long_names=True).root()

    def picker(ui, label='Open file'):
        ui.move(880, 670)
        ui.wait(label, lambda f: any(SKIN['HW']['runtime']['caption_at'](f, label, x, y)
                                    for x, y in ((200, 204), (328, 324))))

    def select(ui, name):
        picker(ui)
        suffix = name.lower().split('.')[-1]
        keep = [e for e in entries if e.is_dir or e.name.lower().endswith('.'+suffix)]
        index = next(i for i,e in enumerate(keep) if e.name.lower() == name.lower())
        for key in ['right']*(index//11) + ['down']*(index%11):
            ui.key(key)
        ui.key('ret')

    with SETUP['machine'](work/'dialogs', bin_dir, disk) as ui:
        SKIN['open_config'](ui)
        ui.click(665, 192)
        select(ui, 'External theme.SKN')
        ui.wait('preview selected skin', lambda f: pixel(f, 728, 330) == bytes.fromhex('e4e4e4'))
        ui.click(600, 434)
        select(ui, 'New colors.dtp')
        status(ui, 'Colors loaded. Press Enter to apply.')
        ui.wait('DTP preview', lambda f: pixel(f, 728, 330) == bytes.fromhex('505050'))
        ui.key('f5')
        select(ui, 'TRUNC.DTP')
        status(ui, 'Expected a 40-byte DTP color table.')
        ui.click(285, 367)
        ui.move(900, 600)
        ui.wait('ColorDialog starts with previous color', lambda f:
                pixel(f, 215, 204) == bytes.fromhex('ff0000') and pixel(f, 513, 209) == bytes.fromhex('505050'))
        ui.click(215, 204)
        ui.key('esc')
        ui.move(880, 670)
        ui.wait('cancel keeps preview', lambda f: pixel(f, 728, 330) == bytes.fromhex('505050')
                and pixel(f, 215, 204) != bytes.fromhex('ff0000'))
        ui.key('f7')
        ui.wait('reopen color picker', lambda f: pixel(f, 215, 204) == bytes.fromhex('ff0000')
                and pixel(f, 513, 209) == bytes.fromhex('505050'))
        ui.click(215, 204)
        ui.key('ret')
        ui.wait('RGB returned to selected swatch', lambda f: pixel(f, 728, 330) == bytes.fromhex('ff0000'))
        ui.key('f4')
        picker(ui)
        ui.key('esc')
        ui.wait('cancel skin picker keeps preview', lambda f: pixel(f, 728, 330) == bytes.fromhex('ff0000'))
        ui.click(702, 435)
        picker(ui, 'Save file')
        ui.key('f4')
        for ch in 'saved colors.dtp':
            ui.key({' ': 'spc', '.': 'dot'}.get(ch, ch))
        ui.key('ret')
        status(ui, 'Colors saved.')
    volume = SKIN['FAT'](disk.read_bytes(), long_names=True)
    expected = bytearray(colors.read_bytes())
    struct.pack_into('<I', expected, 20, 0xff0000)
    assert volume.read('/saved colors.dtp') == expected
    assert volume.read('/New colors.dtp') == colors.read_bytes()
    print('PASS SkinCfg filtered SKN/DTP imports, short DTP rejection, ColorDialog and Save As')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-dialogs.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
