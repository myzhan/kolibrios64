#!/usr/bin/env python3
"""Exercise the desktop popup, native Icon Manager and persistent launch grid."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
calculator = runpy.run_path(str(HERE / 'check-numcalc.py'))['calculator']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']
FONT = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()


def lettering(frame, x, y, text, ink):
    for i, ch in enumerate(text.encode('ascii')):
        for row in range(9):
            mask = FONT[ch*9+row]
            for col in range(5):
                pos = ((y+row)*1024+x+i*6+col)*3
                if (frame[pos:pos+3] == ink) != bool(mask & (1 << col)):
                    return False
    return True


def status(text):
    return lambda frame: lettering(frame, 230, 391, text, bytes(3))


def popup(ui, x, y):
    ui.move(x, y)
    for state in (2, 0):
        HW['runtime']['monitor'](ui.art, f'mouse_button {state}')
        time.sleep(.15)


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk = work / 'test.img'
    paths = ('/PROGRAMS/ICON.BIN', '/PROGRAMS/CALC.BIN', '/PROGRAMS/CALCPLUS.BIN',
             '/PROGRAMS/MTDBG.BIN', '/PROGRAMS/KOLDBG.BIN', '/SETTINGS/SYSTEM.INI')
    disk.write_bytes(builder['build_image'](manifest={p: files[p] for p in paths})[0])

    def boot(folder):
        return HW['machine'](folder, bin_dir, serial=f'file:{folder / "boot.log"}',
                             drives=(f'if=none,id=desktop,format=raw,file={disk}',),
                             devices=('virtio-blk-pci,drive=desktop',))

    def desktop(folder):
        ui = Desktop(folder)
        log = folder / 'boot.log'
        ui.wait('boot', lambda _: log.is_file() and b'K64-FOUNDATION-OK' in log.read_bytes())
        return ui

    def manager(ui):
        popup(ui, 540, 310)
        for key in ('up', 'down', 'down', 'down', 'ret'):
            ui.key(key)
        ui.wait('Icon Manager', status('CLICK BUTTON'))

    def shortcut(frame):
        return lettering(frame, 297, 325, 'abc', b'\xff'*3)

    guest = work / 'configure'
    with boot(guest):
        ui = desktop(guest)
        # Opening near the lower right corner clamps both axes. Escape
        # must return the next click to the ordinary desktop.
        popup(ui, 1000, 710)
        ui.key('esc')
        ui.click(238, 28)
        ui.click(238, 28)
        title = HW['glyph_line']('Calculator+', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
        ui.wait('stock shortcut', lambda f: all(
            f[((238+y)*1024+212)*3:((238+y)*1024+300)*3] == title[y*264:(y+1)*264]
            for y in range(16)))
        ui.key('esc')
        ui.click(852, 26)
        ui.click(852, 26)
        caption = HW['runtime']['caption_at']
        ui.wait('absolute /SYS debug shortcut', lambda f: caption(f, 'MTDBG', 64, 62))
        ui.key('esc')
        ui.wait('MTDBG closed', lambda f: not caption(f, 'MTDBG', 64, 62))
        ui.click(32, 754)
        ui.click(100, 467)
        ui.click(300, 545)
        ui.wait('Development menu', lambda f: caption(f, 'KolDbg', 64, 62))
        ui.key('alt-f4')
        ui.wait('KolDbg closed', lambda f: not caption(f, 'KolDbg', 64, 62))
        manager(ui)
        ui.click(290, 380)
        ui.click(320, 154)
        ui.wait('add', status('APPLY CHANGES'))
        ui.click(346, 154)
        ui.click(270, 325)
        for key in ('a', 'b', 'c', 'ret'):
            ui.key(key)
        ui.click(360, 366)
        ui.wait('persist', status('CHANGES SAVED'))
        ui.key('esc')
        ui.wait('redraw', shortcut)

    data = Fat32(disk.read_bytes()).read('/SETTINGS/ICONS64.CFG')
    assert struct.unpack_from('<4sI', data) == (b'KIC1', 37)
    record = data[8+36*288:]
    assert struct.unpack_from('<iiI', record) == (4, 4, 4)
    assert record[16:20] == b'abc\0'
    assert record[32:160].split(b'\0')[0] == b'/PROGRAMS/CALC.BIN'

    guest = work / 'restore'
    with boot(guest):
        ui = desktop(guest)
        ui.wait('reload', shortcut)
        ui.click(306, 295)
        ui.click(306, 295)
        ui.wait('custom shortcut', calculator)
        ui.key('esc')
        popup(ui, 1000, 710)
        ui.click(934, 658)  # Icon manager on the clamped MINE shortcut menu
        ui.wait('edge menu', status('CLICK BUTTON'))
        ui.click(425, 380)
        ui.click(346, 154)
        ui.wait('remove', status('APPLY CHANGES'))
        ui.key('f2')
        ui.wait('save removal', status('CHANGES SAVED'))
        ui.key('esc')
        ui.wait('removed', lambda f: not shortcut(f) and not status('CHANGES SAVED')(f))

    assert struct.unpack_from('<4sI', Fat32(disk.read_bytes()).read('/SETTINGS/ICONS64.CFG')) == (b'KIC1', 36)
    print('PASS desktop popup, Icon Manager, redraw, FAT32 persistence, launch and removal')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-icons-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
