#!/usr/bin/env python3
"""Import original shortcuts and verify native persistence after a grid move."""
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
    files = FIX['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    source = Path(files['/SETTINGS/ICON.INI']).read_bytes().replace(b'\r\n', b'\n')
    assert source.count(b'x=204\ny=0\n') == 1
    ini = work / 'icon.ini'
    ini.write_bytes(b'\xef\xbb\xbf; long file\r\n' + b';comment\r' * 500 +
                    source.replace(b'x=204\ny=0\n', b'x=223\ny=11\n')
                    .replace(b'path=SHELL\nparam=', b'path=shell\nparam=hello world') +
                    b'\n[3F]\nname=EXTRA\npath=extra.bin\nico=7\nx=-342\ny=-274')
    disk.write_bytes(builder['build_image'](manifest={'/SETTINGS/ICON.INI': ini})[0])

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

    def extra(f):
        return FIX['lettering'](f, 681+19, 465+53, 'EXTRA', b'\xff'*3)

    guest = work / 'import'
    with boot(guest):
        ui = desktop(guest)
        ui.wait('import pixel coordinates', lambda f: at(f, 223, 11) and extra(f))
        ui.drag((257, 38), (306, 295))
        ui.wait('snap imported icon', lambda f: at(f, 272, 272))
    volume = FIX['Fat32'](disk.read_bytes())
    assert volume.read('/SETTINGS/ICON.INI') == ini.read_bytes()
    layout = volume.read(CFG)
    assert struct.unpack_from('<4sI', layout) == (b'KIC1', 37)
    for label, path, arg in ((b'SHELL', b'/PROGRAMS/TERM.BIN', b'hello world'),
                             (b'KFM2', b'/PROGRAMS/KFM2.BIN', b''),
                             (b'EXTRA', b'/PROGRAMS/extra.bin', b'')):
        pos = layout.index(label + b'\0') - 16
        assert layout[pos+32:].split(b'\0', 1)[0] == path
        assert layout[pos+160:].split(b'\0', 1)[0] == arg
    assert struct.unpack_from('<ii', layout, 8+36*288) == (-5, -4)
    assert struct.unpack_from('<bb2s', layout, 8+36*288+12) == (-3, -3, b'PX')
    guest = work / 'restore'
    with boot(guest):
        ui = desktop(guest)
        ui.wait('saved layout takes priority', lambda f: at(f, 272, 272) and extra(f))
        FIX['popup'](ui, 540, 310)
        # Original four launchers, Redraw, Snap to grid.
        ui.click(570, 310+22+18*5+9)
        ui.wait('snap all icons', lambda f: not extra(f) and
                FIX['lettering'](f, 684+19, 468+53, 'EXTRA', b'\xff'*3))
    expected = bytearray(layout)
    expected[8+36*288+12:8+36*288+16] = bytes(4)
    assert FIX['Fat32'](disk.read_bytes()).read(CFG) == expected
    print('PASS stock ICON.INI import, launch aliases, arguments, pixel offsets and saved override')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-iconini-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
