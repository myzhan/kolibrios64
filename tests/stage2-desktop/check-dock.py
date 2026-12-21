#!/usr/bin/env python3
"""Exercise the native Docky panel and persistent shortcuts in QEMU."""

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
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))
BORDER = bytes.fromhex('8499ad')


def text(frame, x, y, label, ink='121212', paper='f0f0f0'):
    glyphs = HW['glyph_line'](label, bytes.fromhex(ink), bytes.fromhex(paper))
    return HW['crop'](frame, x, y, len(label)*8, 16) == glyphs


def border(frame, x, y):
    return HW['crop'](frame, x, y, 1, 1) == BORDER


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    sample = work / 'dock.txt'
    sample.write_text('Pinned document\n')
    target = '/Oversize ' + 'я' * 130 + 'a' * 74 + '.BIN'
    manifest = {target: manifest['/PROGRAMS/TINYPAD.BIN'], **manifest}
    manifest['/DOCK.TXT'] = sample
    assert '/SYS/SETTINGS/DOCKY.INI' in manifest
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'

    def boot(guest):
        return HW['machine'](guest, bin_dir, serial=f'file:{guest / "serial.log"}', drives=(drive,),
                             devices=('virtio-blk-pci,drive=desktop',))

    def wait_boot(guest):
        serial = guest / 'serial.log'
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())

    guest = work / 'configure'
    with boot(guest):
        wait_boot(guest)
        ui = DESKTOP(guest)

        def wait(label, predicate):
            HW['wait_frame'](guest, label, predicate)

        def edge(pos):
            ui.click(321+105*pos, 160)
            ui.key('f2')
            wait('applied', lambda f: text(f, 167, 543, 'Settings applied.', '326684'))

        def imported(_):
            try:
                record = FAT['Fat32'](disk.read_bytes()).read('/SETTINGS/DOCKY64.CFG')
            except FAT['Fat32Error']:
                return False
            return (record[:16] == struct.pack('<4sIII', b'KDK1', 0, 0, 9) and
                    record[56:184].split(b'\0')[0] == b'/SYS/network/ircc')

        wait('import-docky', imported)
        ui.click(990, 161)
        ui.click(990, 161)
        wait('system-panel', lambda f: text(f, 424, 229, 'KolibriOS System Panel', paper='dce0e7'))
        ui.click(210, 389)
        wait('panels', lambda f: text(f, 167, 153, 'Dock position'))
        ui.key('f4')  # Add a divider after IRC, preserving the two imported ones.
        for pos, point, sample_point in ((2, (0, 260), (0, 190)),
                                         (4, (1023, 260), (1023, 190)),
                                         (3, (360, 739), (350, 696))):
            edge(pos)
            ui.move(*point)
            wait(f'edge-{pos}-shown', lambda f: border(f, *sample_point))
            if pos == 2:
                wait('left-dividers', lambda f: all(border(f, 20, y) for y in (216, 392, 480)))
            ui.move(498, 595)
            wait(f'edge-{pos}-hidden', lambda f: not border(f, *sample_point))

        ui.key('f5')
        special = {'/': 'slash', '.': 'dot'}
        ui.key('f3')
        wait('browse', lambda f: text(f, 396, 425, 'Oversize', 'e9edf2', '182532'))
        ui.click(426, 432)
        ui.key('ret')
        wait('long-shortcut', lambda f: text(f, 425, 312, 'aaaaaaaa', paper='daeefa'))
        ui.key('tab')
        for key in '/dock.txt':
            ui.key(special.get(key, key))
        ui.key('tab')
        ui.click(215, 195)
        ui.click(365, 195)
        edge(1)
        wait('full-top-dock', lambda f: border(f, 25, 0) and border(f, 990, 0) and not border(f, 525, 44))
        ui.key('esc')
        ui.key('esc')

    saved = FAT['Fat32'](disk.read_bytes()).read('/SETTINGS/DOCKY64.CFG')
    assert len(saved) == 131728 and struct.unpack_from('<4sIII', saved) == (b'KDK2', 1, 3, 10)
    assert [i for i in range(10) if struct.unpack_from('<I', saved, 20+i*8232)[0]] == [0, 4, 6]
    last = 16+9*8232
    assert saved[last+40:last+4136].split(b'\0')[0].removeprefix(b'0:') == target.encode()
    assert saved[last+4136:last+8232].split(b'\0')[0] == b'/dock.txt'

    guest = work / 'reboot'
    with boot(guest):
        wait_boot(guest)
        ui = DESKTOP(guest)
        HW['wait_frame'](guest, 'dock-restored', lambda f: border(f, 25, 0) and border(f, 990, 0))
        HW['wait_frame'](guest, 'top-dividers', lambda f: all(
            border(f, x, 20) and border(f, x-1, 20) for x in (336, 512, 600)))
        ui.click(534, 22)
        ui.move(990, 675)
        HW['wait_frame'](guest, 'kgb-benchmark', lambda f:
                         text(f, 545, 401, 'current test', 'ffff00', '000000'))
        ui.key('esc')
        ui.move(711, 22)
        HW['wait_frame'](guest, 'hover-label', lambda f:
                         HW['crop'](f, 681, 48, 1, 1) == bytes.fromhex('34465a'))
        ui.click(711, 22)
        HW['wait_frame'](guest, 'pinned-document', lambda f: any(
            text(f, x, y, '/dock.txt', 'ade8f4', '182532')
            for x, y in ((204, 234), (332, 354), (268, 294), (396, 414))))
        ui.move(512, 615)
        time.sleep(.2)
        assert border(HW['capture'](guest, name='always-visible.ppm'), 25, 0)
    print('PASS: Docky four edges, auto-hide, full size, tooltip and persistent custom shortcut')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-dock.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
