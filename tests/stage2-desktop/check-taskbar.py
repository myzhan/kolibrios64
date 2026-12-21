#!/usr/bin/env python3
"""Move the taskbar through its panel and exercise the shared work area."""

import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))


def text(frame, x, y, label, ink='121212', paper='f0f0f0'):
    glyphs = HW['glyph_line'](label, bytes.fromhex(ink), bytes.fromhex(paper))
    return HW['crop'](frame, x, y, len(label)*8, 16) == glyphs


def top_bar(frame):
    return HW['crop'](frame, 520, 0, 1, 1) == bytes.fromhex('586786')


def check(root, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk = root / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'

    def boot(guest):
        return HW['machine'](guest, bin_dir, serial=f'file:{guest / "serial.log"}', drives=(drive,),
                             devices=('virtio-blk-pci,drive=desktop',))

    def wait(guest, label, predicate):
        HW['wait_frame'](guest, label, predicate)

    def wait_boot(guest):
        serial = guest / 'serial.log'
        wait(guest, 'boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())

    def open_panels(guest, ui, offset):
        shortcut_y = 192+offset if offset else 161
        ui.click(990, shortcut_y)
        ui.click(990, shortcut_y)
        wait(guest, 'system-panel', lambda f: text(f, 424, 229, 'KolibriOS System Panel', paper='dce0e7'))
        ui.click(210, 389)
        wait(guest, 'docky-page', lambda f: text(f, 167, 153, 'Dock position'))
        ui.key('f6')
        wait(guest, 'taskbar-page', lambda f: text(f, 203, 160, 'Show taskbar', paper='daeefa'))

    def apply(guest, ui):
        ui.key('f2')
        wait(guest, 'applied', lambda f: text(f, 167, 543, 'Settings applied.', '326684'))

    guest = root / 'configure'
    with boot(guest):
        wait_boot(guest)
        ui = DESKTOP(guest)
        open_panels(guest, ui, 0)
        ui.click(202, 200)              # Attach at top
        ui.click(442, 356)              # Panel height 29
        ui.click(442, 356)              # Panel height 30
        ui.click(202, 274)              # Hide clock
        apply(guest, ui)
        wait(guest, 'top-and-thirty', lambda f: top_bar(f) and
             HW['crop'](f, 520, 29, 1, 1) == bytes.fromhex('586786'))
        ui.key('esc')
        ui.key('esc')

        ui.click(32, 15)
        wait(guest, 'menu-below-taskbar', lambda f: text(f, 35, 35, 'Welcome', '101010', 'ddd7cf'))
        ui.click(80, 405)               # Run from the downward-opening menu
        wait(guest, 'run-from-top', lambda f: any(
            text(f, x, y, 'Open a program', 'ade8f4', '182532')
            for x, y in ((214, 252), (342, 372))))
        ui.key('esc')

        open_panels(guest, ui, 30)       # The top-anchored shortcut also moved.
        ui.click(811, 123)
        wait(guest, 'maximized-work-area', lambda f: top_bar(f) and
             HW['crop'](f, 8, 34, 48, 16) == HW['runtime']['caption_line']('Panels'))

    saved = FAT['Fat32'](disk.read_bytes(), long_names=True).read('/SETTINGS/TASKBAR64.CFG')
    assert struct.unpack('<4sIIIII', saved) == (b'KTB1', 471 | 512, 30, 4, 3, 0)

    guest = root / 'reboot'
    with boot(guest):
        wait_boot(guest)
        ui = DESKTOP(guest)
        wait(guest, 'taskbar-restored', top_bar)
        open_panels(guest, ui, 30)
        ui.key('f5')
        wait(guest, 'reload-ini', lambda f: not top_bar(f) and
             text(f, 167, 543, 'INI reloaded.', '326684'))
        assert FAT['Fat32'](disk.read_bytes(), long_names=True).read('/SETTINGS/TASKBAR64.CFG') == saved
        ui.click(202, 162)              # Disable the taskbar.
        apply(guest, ui)
        ui.key('esc')
        ui.key('esc')
        ui.key('ctrl-esc')
        wait(guest, 'menu-without-taskbar', lambda f: not top_bar(f) and
             text(f, 35, 356, 'Welcome', '101010', 'ddd7cf'))
    print('PASS: persistent taskbar edge and height, menu routing, maximized work area and Ctrl+Esc')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-taskbar.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
