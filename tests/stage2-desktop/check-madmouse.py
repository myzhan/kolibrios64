#!/usr/bin/env python3
"""Check the stock Mad Mouse paths, edge jumps and restoration on exit."""
import argparse
import json
from pathlib import Path
import re
import runpy
import socket
import tempfile

from fixture_manifest import fixture_manifest

image_test = runpy.run_path(str(Path(__file__).with_name('check-virtdisk.py')))
root = image_test['ROOT']
runtime = image_test['desktop']['runtime']


def prepare(disk):
    builder = image_test['builder']
    manifest = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as temp:
        config = Path(temp) / 'system.ini'
        config.write_text('[mouse]\nwrap_edges=1\nspeed=4\nacceleration=3\nemulation=1\n')
        script = Path(temp) / 'madstop.shs'
        script.write_text('#SHS\npkill madmouse\ntouch 0:/STOPPED.OK\n')
        manifest.update({'/SETTINGS/SYSTEM.INI': config, '/MADSTOP.SHS': script})
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art, disk):
    ui = image_test['ImageDesktop'](art)
    title = 'Open a program'
    glyphs = runtime['glyph_line'](title, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
    width = len(title) * 24

    def run_dialog(frame):
        for x, y in ((214, 252), (342, 372)):
            offset = (y * 1024 + x) * 3
            if all(frame[offset + row * 3072:offset + row * 3072 + width] ==
                   glyphs[row * width:(row + 1) * width] for row in range(16)):
                return x, y
        return None

    def launch(command):
        ui.key('meta_l-r')
        x, y = ui.wait('Run dialog', run_dialog)
        ui.type_line(command)
        ui.text('Run command', x + 2, y + 73, command, 'e9edf2', '263b4c')
        ui.key('ret')

    def monitor(command):
        return runtime['monitor'](art, command)

    def select_mouse(name):
        mice = monitor('info mice')
        found = re.search(rf'Mouse #(\d+): [^\r\n]*{name}', mice, re.I)
        assert found, mice
        monitor(f'mouse_set {found[1]}')

    def position(x=None, y=None):
        # Compare trailing blanks as well, so a readout of 1022 cannot match 1.
        for column, actual, row in (('x', x, 137), ('y', y, 161)):
            if actual is not None:
                ui.text(f'{column} coordinate {actual}', 220, row, f'{actual:<5}', 'ade8f4', '182532')

    select_mouse(r'(?:USB|HID) Mouse')
    launch('mousepos')
    ui.text('Mousepos opened', 113, 137, 'Screen X:', 'e9edf2', '182532')
    ui.move(1, 350)
    position(1, 350)
    monitor('mouse_move -2 0')
    position(1023, 350)              # the persisted MouseCfg mode wraps modulo width
    ui.cursor[:] = 1023, 350
    ui.key('esc')

    launch('/sys/madmouse')
    launch('mousepos')
    ui.text('Mousepos reopened', 113, 137, 'Screen X:', 'e9edf2', '182532')
    ui.move(1, 350)
    monitor('mouse_move -1 0')
    position(1022, 350)
    monitor('mouse_move 1 0')
    position(1, 350)
    ui.cursor[:] = 1, 350
    ui.move(508, 1)
    monitor('mouse_move 0 -1')
    position(508, 766)
    monitor('mouse_move 0 1')
    position(508, 1)
    ui.cursor[:] = 508, 1
    ui.move(1, 350)
    ui.key('num_lock')
    ui.key('kp_4')
    position(1022, 350)
    ui.key('kp_6')
    position(1, 350)

    with socket.socket(socket.AF_UNIX) as qmp:
        qmp.settimeout(10)
        qmp.connect(str(art / 'qmp.sock'))
        with qmp.makefile('rwb') as stream:
            assert 'QMP' in json.loads(stream.readline())

            def command(name, **arguments):
                stream.write(json.dumps({'execute': name, 'arguments': arguments}).encode() + b'\n')
                stream.flush()
                for line in stream:
                    reply = json.loads(line)
                    if 'error' in reply:
                        raise ValueError(f'{name}: {reply["error"]}')
                    if 'return' in reply:
                        return
                raise ValueError(f'no reply to {name}')

            def absolute(x, y):
                command('input-send-event', events=[
                    {'type': 'abs', 'data': {'axis': 'x', 'value': x}},
                    {'type': 'abs', 'data': {'axis': 'y', 'value': y}},
                ])

            command('qmp_capabilities')
            select_mouse('Tablet')
            absolute(0, 0)
            position(1022, 0)        # an actual corner gives the horizontal edge priority
            absolute(16384, 0)
            position(y=766)
            absolute(32767, 16384)
            position(x=1)

    ui.key('esc')
    launch('term /madstop.shs')
    Fat32, Fat32Error = image_test['Fat32'], image_test['Fat32Error']

    def stopped(_):
        try:
            return Fat32(disk.read_bytes()).read('/STOPPED.OK') == b''
        except Fat32Error:
            return False

    ui.wait('termination script completed', stopped)
    launch('mousepos')
    ui.text('Mousepos after termination', 113, 137, 'Screen X:', 'e9edf2', '182532')
    select_mouse(r'(?:USB|HID) Mouse')
    # The most recent tablet report left x=1. One negative step wraps to
    # zero in normal modulo mode, and the next step wraps to 1023.
    monitor('mouse_move -1 0')
    position(x=0)
    monitor('mouse_move -1 0')
    position(x=1023)
    print('PASS Mad Mouse USB relative, keypad and tablet jumps, corner priority and restored MouseCfg mode')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.path.resolve())
    else:
        check(args.path.resolve(), args.disk.resolve())
