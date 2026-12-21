#!/usr/bin/env python3
"""Configure Hot Angles in QEMU and verify all three activation modes."""

import argparse
import json
from pathlib import Path
import runpy
import socket
import struct
import tempfile
import time

from fixture_manifest import fixture_manifest


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))


def text(frame, x, y, label, ink='121212', paper='f0f0f0'):
    glyphs = HW['glyph_line'](label, bytes.fromhex(ink), bytes.fromhex(paper))
    return HW['crop'](frame, x, y, len(label)*8, 16) == glyphs


def mode(frame, label):
    return text(frame, 215, 152, label, paper='e2e4e8')


def qmp(stream, name, **arguments):
    stream.write(json.dumps({'execute': name, 'arguments': arguments}).encode() + b'\n')
    stream.flush()
    for line in stream:
        reply = json.loads(line)
        if 'error' in reply:
            raise ValueError(f'{name}: {reply["error"]}')
        if 'return' in reply:
            return
    raise ValueError(f'missing QMP reply for {name}')


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    sample = work / 'gesture.txt'
    sample.write_text('Native hot-angle gesture\n')
    target = '/Oversize ' + 'я' * 130 + 'a' * 74 + '.BIN'
    manifest = {target: manifest['/PROGRAMS/TINYPAD.BIN'], **manifest}
    manifest['/GESTURE.TXT'] = sample
    # Import the original text format on first boot. Keep it on disk across
    # reboot so the second launch must prefer the new native settings.
    autorun = work / 'autorun.dat'
    autorun.write_text('/SYS/@HA "boot" -1\n')
    source = work / 'HA.CFG'
    source.write_bytes(b'n\r\n/sys/HACONFIG\r\n-\r\n/sys/HACONFIG\r\n'
                       b'/Program With Spaces  \t|arg one|two\r\nSpace\r\n57\r\n10\r\ns')
    manifest['/SETTINGS/AUTORUN.DAT'] = autorun
    manifest['/SYS/SETTINGS/HA.CFG'] = source
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    device = 'virtio-blk-pci,drive=desktop'

    def boot(guest, *, enable_qmp=False):
        serial = guest / 'serial.log'
        return HW['machine'](guest, bin_dir, serial=f'file:{serial}', drives=(drive,), devices=(device,),
                             qmp=enable_qmp)

    def wait_boot(guest):
        serial = guest / 'serial.log'
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())

    guest = work / 'configure'
    with boot(guest):
        wait_boot(guest)
        ui = DESKTOP(guest)

        def expect(label, matcher):
            HW['wait_frame'](guest, label, matcher)

        def apply():
            ui.key('f2')
            expect('applied', lambda f: text(f, 150, 479, 'Settings applied.', '326684'))

        def not_open(label):
            time.sleep(.30)
            frame = HW['capture'](guest, name=f'{label}.ppm')
            assert not any(mode(frame, item) for item in ('Disabled', 'Classic mode', 'Hot key mode', 'Gesture mode')), label

        def imported(_):
            try:
                record = FAT['Fat32'](disk.read_bytes()).read('/SETTINGS/HA64.CFG')
            except FAT['Fat32Error']:
                return False
            return record[:16] == struct.pack('<4sIII', b'KHA1', 0, 57, 10)

        expect('first-boot-HA-import', imported)
        ui.click(990, 161)
        ui.click(990, 161)
        expect('system-panel', lambda f: text(f, 424, 229, 'KolibriOS System Panel', paper='dce0e7'))
        ui.click(294, 398)
        expect('initially-disabled', lambda f: mode(f, 'Disabled'))
        ui.key('f1')
        apply()
        ui.key('esc')
        ui.key('esc')

        ui.move(0, 0)
        expect('classic-corner', lambda f: mode(f, 'Classic mode'))
        ui.key('esc')
        not_open('classic-corner-latched')
        ui.move(70, 80)
        ui.move(0, 0)
        expect('classic-rearmed', lambda f: mode(f, 'Classic mode'))

        ui.move(420, 390)
        ui.key('f1')
        ui.key('f4')
        ui.key('shift')
        expect('captured-shift', lambda f: text(f, 449, 152, 'Left Shift', paper='e2e4e8'))
        apply()
        ui.key('esc')
        ui.move(0, 0)
        not_open('held-mode-requires-key')
        HW['monitor'](guest, 'sendkey shift 2500')
        expect('held-corner', lambda f: mode(f, 'Hot key mode'))
        ui.move(420, 390)
        time.sleep(2.5)

        ui.key('f1')
        special = {'/': 'slash', '.': 'dot'}
        ui.key('f7')
        ui.key('minus')
        for _ in range(4):
            ui.key('tab')
        ui.key('f3')
        expect('long-path-picker', lambda f: text(f, 396, 425, 'Oversize', 'e9edf2', '182532'))
        ui.click(426, 432)
        ui.key('ret')
        expect('long-action', lambda f: text(f, 253, 328, 'aaaaaaaa', paper='daeefa'))
        ui.key('tab')
        ui.key('f7')
        for key in '/gesture.txt':
            ui.key(special.get(key, key))
        ui.key('tab')
        expect('edited-command', lambda f: text(f, 253, 328, '/Oversize', paper='ffffff') or
               text(f, 253, 328, '0:/Oversize', paper='ffffff'))
        apply()
        ui.key('esc')

    saved = FAT['Fat32'](disk.read_bytes()).read('/SETTINGS/HA64.CFG')
    assert len(saved) == 32784 and struct.unpack_from('<4sIII', saved) == (b'KHA2', 3, 42, 10)
    assert saved[16:18] == b'-\0'
    action = 16 + 2*8192
    assert saved[action:action+4096].split(b'\0')[0].removeprefix(b'0:') == target.encode()
    assert saved[action+4096:action+8192].split(b'\0')[0] == b'/gesture.txt'

    last = 16 + 3*8192
    assert saved[last:last+4096].split(b'\0')[0] == b'/Program With Spaces'
    assert saved[last+4096:].split(b'\0')[0] == b'arg one|two'
    guest = work / 'reboot'
    with boot(guest, enable_qmp=True), socket.socket(socket.AF_UNIX) as connection:
        wait_boot(guest)
        ui = DESKTOP(guest)
        ui.click(990, 161)
        ui.click(990, 161)
        HW['wait_frame'](guest, 'panel-after-reboot', lambda f:
                         text(f, 424, 229, 'KolibriOS System Panel', paper='dce0e7'))
        ui.click(294, 398)
        HW['wait_frame'](guest, 'restored-mode', lambda f: mode(f, 'Gesture mode'))
        ui.key('esc')
        ui.key('esc')

        connection.settimeout(10)
        connection.connect(str(guest / 'qmp.sock'))
        with connection.makefile('rwb') as stream:
            assert 'QMP' in json.loads(stream.readline())
            qmp(stream, 'qmp_capabilities')

            def shift(down):
                qmp(stream, 'input-send-event', events=[{'type': 'key', 'data': {
                    'key': {'type': 'qcode', 'data': 'shift'}, 'down': down}}])
                time.sleep(.2)

            ui.move(470, 340)
            shift(True)
            ui.move(370, 250)
            time.sleep(.35)
            frame = HW['capture'](guest, name='disabled-corner.ppm')
            assert not mode(frame, 'Gesture mode')
            shift(False)
            ui.move(470, 340)
            shift(True)
            ui.move(482, 332)
            ui.move(520, 300)
            ui.move(590, 250)
            HW['wait_frame'](guest, 'gesture-launch-after-reboot', lambda f: any(
                text(f, x, y, '/gesture.txt', 'ade8f4', '182532')
                for x, y in ((204, 234), (332, 354), (268, 294), (396, 414))))
            shift(False)
    print('PASS: Hot Angles panel, classic latch, held activation, and persisted gesture path and arguments')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-angles.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
