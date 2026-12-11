#!/usr/bin/env python3
"""Exercise Tinypad scrolling, zoom and editing shortcuts in QEMU."""

import argparse
from pathlib import Path
import runpy
import socket
import tempfile


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
QMP = runpy.run_path(str(HERE / 'check-hot-angles.py'))['qmp']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = builder['load_manifest'](ROOT / 'user/desktop-manifest.json')
    lines = ['0123456789abcdefghijklmnopqrstuvwxyz'*4] + [
        f'row{row:02d}-the remaining text' for row in range(1, 30)]
    sample = art / 'scroll.txt'
    sample.write_text('\n'.join(lines) + '\n', encoding='ascii')
    manifest['/SCROLL.TXT'] = sample
    words = art / 'words.txt'
    words.write_bytes(b'alpha,beta gamma\nremove this line\ntail\n')
    manifest['/WORDS.TXT'] = words
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = art / 'guest'
    serial = guest / 'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', qmp=True, cpus=2, memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = DESKTOP(guest)
        ui.click(34, 92)
        ui.click(34, 92)

        def path(value):
            ui.key('alt-1')
            for char in value:
                ui.key({'/': 'slash', '.': 'dot'}.get(char, char))
            ui.key('ret')

        def body(label, value):
            HW['text'](guest, label, 206, 269, value, 'e9edf2', '263b4c', rows=14)

        ui.key('f3')
        path('/scroll.txt')
        body('physical-first-line', lines[0][:12])
        HW['text'](guest, 'physical-second-line', 206, 285, 'row01-', 'e9edf2', '263b4c', rows=14)
        ui.move(410, 320)
        with socket.socket(socket.AF_UNIX) as sock:
            sock.settimeout(10)
            sock.connect(str(guest / 'qmp.sock'))
            with sock.makefile('rwb') as stream:
                stream.readline()
                QMP(stream, 'qmp_capabilities')

                def scroll(button):
                    QMP(stream, 'input-send-event', events=[
                        {'type': 'btn', 'data': {'button': button, 'down': down}}
                        for down in (True, False)])

                scroll('wheel-right')
                body('right-three-columns', lines[0][3:15])
                scroll('wheel-down')
                body('down-three-lines', lines[3][3:15])
                ui.key('ctrl-n')
                ui.click(242, 244)
                ui.move(410, 320)
                body('tab-restores-both-offsets', lines[3][3:15])
                scroll('wheel-up')
                body('left-offset-held', lines[0][3:15])

                def control(down):
                    QMP(stream, 'input-send-event', events=[{'type': 'key', 'data': {
                        'key': {'type': 'qcode', 'data': 'ctrl_r'}, 'down': down}}])

                def doubled(label, text, y):
                    original = HW['glyph_line'](text, bytes.fromhex('e9edf2'), bytes.fromhex('263b4c'))
                    width = len(text)*8
                    rows = [b''.join(original[i:i+3]*2 for i in range(row*width*3, (row+1)*width*3, 3))
                            for row in range(14)]
                    expected = b''.join(row*2 for row in rows)
                    HW['wait_frame'](guest, label, lambda frame:
                                     HW['crop'](frame, 206, y, width*2, 28) == expected)

                control(True)
                scroll('wheel-down')
                doubled('zoom-right-control', lines[0][:6], 269)
                doubled('zoom-row-height', 'row01-', 302)
                scroll('wheel-right')
                doubled('ctrl-horizontal-keeps-view', lines[0][:6], 269)
                control(False)
                ui.click(206+16*4, 276)
                ui.move(410, 350)
                HW['wait_frame'](guest, 'zoom-hit-tested-caret', lambda frame:
                                 HW['crop'](frame, 206+16*4, 297, 15, 1) == bytes.fromhex('ade8f4')*15)
                control(True)
                scroll('wheel-up')
                body('zoom-restores-normal-pitch', lines[0][:12])
                control(False)
                ui.key('ctrl-equal')
                doubled('zoom-keyboard-plus', lines[0][:6], 269)
                ui.key('ctrl-minus')
                body('zoom-keyboard-minus', lines[0][:12])

        ui.key('ctrl-home')
        body('caret-reveals-first-cell', lines[0][:12])
        ui.key('end')
        last_col = len(lines[0]) - 75
        body('end-reveals-last-column', lines[0][last_col:last_col+12])
        ui.click(207, 495)
        body('scrollbar-left', lines[0][:12])
        ui.move(208, 495)
        HW['monitor'](guest, 'mouse_button 1')
        ui.move(804, 495)
        body('scrollbar-drag-right', lines[0][last_col:last_col+12])
        HW['monitor'](guest, 'mouse_button 0')
        ui.click(206 + 8*5, 274)
        ui.key('alt-1')
        ui.key('x')
        ui.move(410, 320)
        index = last_col + 5
        lines[0] = lines[0][:index] + 'x' + lines[0][index:]
        body('edit-position-under-horizontal-offset', lines[0][last_col:last_col+12])
        ui.key('f4')
        path('/edited.txt')
        HW['wait_frame'](guest, 'saved', lambda _:
                         '/EDITED.TXT' in {f'/{item.name}' for item in Fat32(disk.read_bytes()).root()})
        ui.key('f3')
        path('/words.txt')
        body('word-document', 'alpha,beta gamma')
        ui.key('ctrl-right')
        ui.key('ctrl-shift-right')
        ui.key('alt-1')
        ui.key('x')
        body('word-selection', 'alpha,xgamma')
        ui.key('ctrl-left')
        ui.key('insert')
        ui.key('q')
        ui.key('end')
        ui.key('z')
        body('overwrite-stops-at-newline', 'alpha,qgammaz')
        ui.key('down')
        ui.key('ctrl-y')
        HW['text'](guest, 'line-deleted', 206, 285, 'tail', 'e9edf2', '263b4c', rows=14)
        ui.key('ctrl-d')
        HW['text'](guest, 'separator-inserted', 206, 285, ';--------', 'e9edf2', '263b4c', rows=14)
        ui.key('f4')
        path('/words2.txt')
        HW['wait_frame'](guest, 'word-edits-saved', lambda _:
                         '/WORDS2.TXT' in {f'/{item.name}' for item in Fat32(disk.read_bytes()).root()})
    assert Fat32(disk.read_bytes()).read('/EDITED.TXT') == ('\n'.join(lines) + '\n').encode('ascii')
    expected = b'alpha,qgammaz\n;' + b'-'*79 + b' '*10 + b'\ntail\n'
    assert Fat32(disk.read_bytes()).read('/WORDS2.TXT') == expected
    print('PASS: physical lines, both wheels, zoom, per-tab viewport, caret, scrollbar and scrolled edit')
    print('PASS: word selection, overwrite, line deletion and source separator')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tps.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
