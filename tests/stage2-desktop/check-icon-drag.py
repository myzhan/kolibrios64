#!/usr/bin/env python3
"""Drag a stock shortcut across anchors, then verify the saved layout on reboot."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
FIX = runpy.run_path(str(HERE / 'check-desktop-icons.py'))
ROOT, HW = FIX['ROOT'], FIX['HW']
CFG = '/SETTINGS/ICONS64.CFG'


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk = work / 'test.img'
    dummy = work / 'empty'
    dummy.write_bytes(b'')
    files = FIX['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    disk.write_bytes(builder['build_image'](manifest={
        '/SETTINGS/EMPTY': dummy, '/PROGRAMS/ICON.BIN': files['/PROGRAMS/ICON.BIN']})[0])

    def boot(guest):
        return HW['machine'](guest, bin_dir, cpus=2, serial=f'file:{guest / "boot.log"}',
                             drives=(f'if=none,id=desktop,format=raw,file={disk}',),
                             devices=('virtio-blk-pci,drive=desktop',))

    def desktop(guest):
        ui = FIX['Desktop'](guest)
        log = guest / 'boot.log'
        ui.wait('boot', lambda _: log.is_file() and b'K64-FOUNDATION-OK' in log.read_bytes())
        return ui

    def at(frame, x, y):
        return FIX['lettering'](frame, x+19, y+53, 'CALC+', b'\xff'*3)

    guest = work / 'move'
    with boot(guest):
        ui = desktop(guest)
        ui.move(238, 27)
        HW['runtime']['monitor'](guest, 'mouse_button 1')
        try:
            ui.move(306, 295)
            ui.wait('snap preview', lambda f: at(f, 272, 272))
            assert CFG not in ['/SETTINGS/' + e.name for e in FIX['Fat32'](disk.read_bytes()).readdir('/SETTINGS')]
        finally:
            HW['runtime']['monitor'](guest, 'mouse_button 0')
        ui.wait('drop', lambda f: at(f, 272, 272))
        ui.drag((306, 295), (34, 27))
        ui.wait('occupied cell refused', lambda f: at(f, 272, 272))
        ui.drag((306, 295), (786, 496))
        ui.wait('right/bottom anchor', lambda f: at(f, 752, 468))
        ui.move(500, 340)
    record = FIX['Fat32'](disk.read_bytes()).read(CFG)
    start = record.index(b'CALC+\0') - 16
    assert struct.unpack_from('<iiI', record, start) == (-4, -4, 4)
    guest = work / 'restore'
    with boot(guest):
        ui = desktop(guest)
        ui.wait('persisted anchor', lambda f: at(f, 752, 468) and not at(f, 272, 272))
        FIX['popup'](ui, 540, 310)
        for key in ('up', 'down', 'down', 'down', 'ret'):
            ui.key(key)
        status = FIX['status']
        ui.wait('Icon Manager', status('CLICK BUTTON'))
        ui.drag((102, 27), (650, 295))
        ui.wait('clean editor reloaded', status('DESKTOP ICONS RELOADED'))
        ui.click(290, 380)
        ui.click(320, 154)
        ui.wait('unsaved addition', status('APPLY CHANGES'))
        ui.drag((34, 27), (650, 365))
        ui.wait('unsaved edit protected', status('LAYOUT CHANGED'))
        ui.key('f2')
        ui.wait('stale save rejected', status('LAYOUT CHANGED'))
        ui.key('f5')
        ui.wait('explicit reload', status('DESKTOP ICONS RELOADED'))
        ui.key('f2')
        ui.wait('save current revision', status('CHANGES SAVED'))
    updated = FIX['Fat32'](disk.read_bytes()).read(CFG)
    assert updated[:8] == record[:8]
    for name, point in ((b'EOLITE', (-6, 4)), (b'KFM2', (-6, 5))):
        assert struct.unpack_from('<ii', updated, updated.index(name+b'\0')-16) == point
    print('PASS stock icon drag, preview, collision, negative anchors and persistent restore')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-icondrag-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
