#!/usr/bin/env python3
"""Verify live panel controls and original indexed position images in BarsCfg."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
SETUP = runpy.run_path(str(HERE / 'check-setup.py'))
ROOT = SETUP['ROOT']
MATCH = SETUP['MATCH']
PALETTE = [bytes.fromhex(c) for c in (
    '405d74 84fc84 fafafa 00b400 e4e4e4 8c9b9c 0212fd d8dedf '
    '585c5d 85b7e0 9ec6e7 94c0e5 cb8800 ce3d9e d20404 485966').split()]


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    pixels = (ROOT / 'user/barscfg/bars_8b.raw').read_bytes()

    def expect(x, y, text, fg='121212', bg='f0f0f0'):
        ui.wait(text, lambda f: MATCH(f, 150+x, 135+y, text, bytes.fromhex(fg), bytes.fromhex(bg)))

    def picture(index, combined=False):
        x, y = (792, 337) if combined else (796, 214) if index >= 2 else (468, 463)
        tile = pixels[index*999:(index+1)*999]
        expected = b''.join(PALETTE[i] for i in tile)
        ui.wait(f'panel image {index}', lambda f: all(
            f[p:p+111] == expected[r*111:r*111+111]
            for r in range(27) for p in [3*((y+r)*1024+x)]))

    def click(x, y):
        ui.click(150+x, 135+y)
        ui.move(900, 510)

    with SETUP['machine'](work/'panels', bin_dir, disk) as ui:
        ui.click(990, 161)
        ui.click(990, 161)
        ui.wait('panel', lambda f: MATCH(f, 424, 229, 'KolibriOS System Panel',
                                         bytes.fromhex('121212'), bytes.fromhex('dce0e7')))
        ui.click(210, 389)
        expect(17, 18, 'Dock position')
        picture(3)
        click(45, 60)
        expect(23, 53, '[ ] Full size', '777e86', 'e2e4e8')
        ui.key('f5')  # Leave an incomplete shortcut in the editor.
        expect(275, 117, 'Shortcut', bg='ffffff')
        click(605, 60)
        expect(596, 53, '[x] Docky', bg='daeefa')
        for index in (4, 5, 2, 3, 4):
            click(655, 90)
            picture(index)
        click(45, 60)
        expect(23, 53, '[x] Full size', bg='e2e4e8')
        click(605, 60)
        expect(596, 53, '[ ] Docky', bg='e2e4e8')
        click(655, 90)
        click(605, 60)
        expect(596, 53, '[x] Docky', bg='daeefa')
        picture(4)
        ui.key('f6')
        picture(1)
        picture(4, combined=True)
        expect(518, 231, 'Bottom')
        expect(518, 256, '[x] Full size', bg='e2e4e8')
        click(525, 211)  # Stop Docky only.
        expect(518, 231, 'Bottom', '777e86')
        click(525, 305)
        expect(518, 296, '[ ] Always show', '777e86', 'e2e4e8')
        click(328, 338)
        picture(0)
        click(30, 32)
        expect(53, 61, 'Attach at top', '777e86', 'e2e4e8')
        # The original page has both groups. Restart Docky and change
        # its position and flags even with the taskbar switched off.
        click(525, 211)
        expect(518, 231, 'Bottom')
        click(655, 215)
        picture(5, combined=True)
        expect(518, 231, 'Right')
        click(525, 305)
        expect(518, 296, '[x] Always show', bg='e2e4e8')
        expect(17, 408, 'Docky updated.', '326684')
        click(328, 338)
        click(30, 32)
        expect(53, 61, 'Attach at top', bg='daeefa')
        picture(0)
        click(292, 223)
        expect(244, 216, '29')
        ui.key('f1')
        picture(2, combined=True)
        click(548, 381)
        picture(2)
        expect(275, 117, 'Shortcut', bg='ffffff')
        expect(171, 53, '[x] Always show', bg='e2e4e8')
        ui.key('esc')
    volume = SETUP['FAT'](disk.read_bytes(), long_names=True)
    dock = volume.read('/SETTINGS/DOCKY64.CFG')
    magic, edge, flags, count = struct.unpack_from('<4sIII', dock)
    assert magic in (b'KDK1', b'KDK2') and (edge, flags, count) == (1, 3, 9)
    taskbar = volume.read('/SETTINGS/TASKBAR64.CFG')
    assert struct.unpack_from('<4sII', taskbar) == (b'KTB1', 991, 29)
    print('PASS BarsCfg six original previews, combined panel controls, independent switching and unsaved pin isolation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-barscfg.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
