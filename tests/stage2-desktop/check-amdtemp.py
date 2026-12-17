#!/usr/bin/env python3
"""Check the packaged AMD Temperature viewer against emulated PCI sensors."""

import argparse
from decimal import Decimal
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))


def check(art, bin_dir):
    registers = {
        0x8000C300: 0x12031022,
        0x8000C3A4: 337 << 21, 0x8000C3E8: 1 << 10, 0x8000C364: 0x073C0001,
        0x8000CB00: 0x12031022, 0x8000CBA4: 376 << 21, 0x8000CBE8: 0,
    }
    overrides = ''.join(f'        mov eax,{value}\n        cmp ecx,{address:#x}\n'
                        '        je .fixture_result\n'
                        for address, value in registers.items())
    fixture = HW['fixture_kernel'](art / 'fixture', bin_dir, [
        ('drivers/bus/pci-config.inc', 'pci_cfg_read:\n',
         'pci_cfg_read:\n' + overrides + '        jmp .hardware\n'
         '.fixture_result:\n        ret\n.hardware:\n'),
    ])
    guest = art / 'guest'
    serial = guest / 'serial.log'
    # Keep the production one-minute interval. Only this packaged test app
    # samples every 0.8 seconds so the test can cover multiple periods.
    app = art / 'amdtemp.bin'
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", '-iAMD_TEMP_TEST_LOG_INTERVAL = 80',
                    ROOT / 'user/amdtemp/amdtemp.asm', app],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    fixtures = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    fixtures = {path.upper(): payload for path, payload in fixtures.items()}
    manifest = {path: fixtures[path.upper()] for path in (
        '/PROGRAMS/RUN.BIN', '/PROGRAMS/GRAPH.BIN',
        '/KOLIBRIOS/DRIVERS/SENSORS/k10temp.sys')}
    manifest['/PROGRAMS/AMDTEMP.BIN'] = app
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with HW['machine'](guest, fixture, serial=f'file:{serial}',
                       drives=(f'if=none,id=desktop,file={disk},format=raw',),
                       devices=('virtio-blk-pci,drive=desktop',)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = Desktop(guest)
        def type_text(value):
            special = {' ': 'spc', '/': 'slash', '.': 'dot', '-': 'minus', '"': 'shift-apostrophe'}
            for char in value:
                ui.key(special.get(char, char))

        def run(command):
            ui.click(32, 754)
            ui.click(100, 699)
            type_text(command)
            ui.key('ret')

        run('amdtemp')

        def shows(name, label, x, y, ink):
            expected = HW['glyph_line'](label, bytes.fromhex(ink), bytes.fromhex('182532'))
            HW['wait_frame'](guest, name, lambda frame: any(
                HW['crop'](frame, left+x, top+y, len(label)*8, 16) == expected
                for left, top in ((192, 224), (320, 344))))

        shows('node-0', 'Node 0', 20, 48, 'acbccd')
        shows('control-temperature', '42.125 C', 180, 80, 'ade8f4')
        shows('missing-die', '-', 180, 104, 'acbccd')
        shows('missing-ccd', '-', 420, 64, 'acbccd')
        shows('maximum-temperature', '70.000 C', 180, 128, 'ade8f4')
        shows('critical-temperature', '82.000 C', 180, 152, 'ade8f4')
        shows('absolute-hysteresis', '78.500 C', 180, 176, 'ade8f4')
        ui.key('tab')
        shows('compact-view', '    ', 20, 104, 'e9edf2')
        ui.key('tab')
        ui.key('1')
        shows('node-1', 'Node 1', 20, 48, 'acbccd')
        shows('second-node', '47.000 C', 180, 80, 'ade8f4')
        shows('unsupported-limit', '-', 180, 152, 'acbccd')
        ui.key('2')
        shows('no-device', 'Temperature sensor unavailable.', 20, 80, 'e9edf2')

        def recorded(path):
            try:
                data = FAT['Fat32'](disk.read_bytes(), long_names=True).read(path)
            except FAT['Fat32Error']:
                return False
            bounds, *points = data.decode('ascii').splitlines()
            xmin, xmax, ymin, ymax = map(Decimal, bounds.split())
            xy = [tuple(map(Decimal, point.split())) for point in points]
            assert xmin == ymin == 0 and xy and xy[0][0] == 0
            assert all(y == Decimal('42.125') for _, y in xy)
            assert all(left[0] < right[0] for left, right in zip(xy, xy[1:]))
            assert xmax > xy[-1][0] and ymax > xy[0][1]
            return xy

        ui.key('s')
        shows('empty-log', 'Start logging before saving.', 20, 248, 'e9edf2')
        ui.key('0')
        ui.key('l')
        shows('recording', 'Recording node', 20, 224, 'ade8f4')
        ui.key('1')
        shows('viewing-other-node', '47.000 C', 180, 80, 'ade8f4')
        ui.key('s')
        shows('save-dialog', 'Save temperature log', 20, 16, 'ade8f4')
        type_text('/manual.grf')
        ui.key('ret')
        shows('manual-saved', 'Graph log saved.', 20, 248, 'e9edf2')
        manual = recorded('/MANUAL.GRF')
        assert manual and len(manual) >= 2
        ui.key('l')
        ui.key('esc')

        run('graph /manual.grf')
        # Graph renders sampled curves in pure red at the fixed plot origin.
        def graph_has_curve(frame):
            plot = HW['crop'](frame, 110, 124, 562, 350)
            return any(plot[i:i+3] == b'\xff\0\0' for i in range(0, len(plot), 3))

        HW['wait_frame'](guest, 'graph-loads-log', graph_has_curve)
        ui.key('esc')
        run('amdtemp -s"/auto log.grf"')
        shows('autosave-status', 'Graph log saved.', 20, 248, 'e9edf2')
        HW['wait_frame'](guest, 'autosave-updated',
                         lambda _: len(recorded('/AUTO LOG.GRF') or []) >= 2)
    print('PASS: AMD temperatures, manual Graph export, Graph rendering and quoted automatic path')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-amdtemp.', dir='/tmp') as directory:
        check(Path(directory), args.bin_dir.resolve())
