#!/usr/bin/env python3
"""Exercise Tinypad scrolling, zoom and editing shortcuts in QEMU."""

import argparse
from pathlib import Path
import runpy
import socket
import tempfile

from fixture_manifest import fixture_manifest


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
QMP = runpy.run_path(str(HERE / 'check-hot-angles.py'))['qmp']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    lines = ['0123456789abcdefghijklmnopqrstuvwxyz'*4] + [
        f'row{row:02d}-the remaining text' for row in range(1, 30)]
    sample = art / 'scroll.txt'
    sample.write_text('\n'.join(lines) + '\n', encoding='ascii')
    manifest['/SCROLL.TXT'] = sample
    asm = art / 'syntax.asm'
    asm.write_text('mov eax,$FF ; 9\ndb "a;4",123abc\ndb ' + "'" + 'x'*102 + ";end'", encoding='ascii')
    for ext in ('ASM', 'INC', 'MAC'):
        manifest['/SYNTAX.'+ext] = asm
    palette = art / 'tinypad.ini'
    palette.write_bytes(b'[colors]\r\nnumber=12, 210,45\r\ncomment=300,0,0\r\n')
    manifest['/SETTINGS/TINYPAD.INI'] = palette
    words = art / 'words.txt'
    words.write_bytes(b'alpha,beta gamma\nremove this line\ntail\n')
    manifest['/WORDS.TXT'] = words
    original = 'Hello, Привет Ёж!\n'
    for name, value in (('RUS', original), ('BOX', original + '│')):
        fixture = art / (name + '.TXT')
        fixture.write_bytes(value.encode('cp866'))
        manifest['/' + fixture.name] = fixture
    extra = art / 'extra.txt'
    extra.write_bytes('ЂҐІЉ'.encode('cp1251'))
    manifest['/EXTRA.TXT'] = extra
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    # QEMU's USB mouse has one wheel. Use the same report-ID fixture
    # as the pointer driver test for Wheel and Consumer AC Pan.
    pointer = runpy.run_path(str(HERE / 'check-usb-pointer-reports.py'))
    bin_dir = pointer['usb_report_fixture'](art / 'fixture', bin_dir)
    guest = art / 'guest'
    serial = guest / 'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', qmp=True, cpus=2, memory=256,
                       machine='pc,i8042=off', devices=('virtio-blk-pci,drive=desktop',
                           'qemu-xhci,id=xhci,p2=4,p3=4', 'usb-kbd,bus=xhci.0,port=1',
                           'usb-mouse,bus=xhci.0,port=2'), drives=(drive,)):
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
        def token(label, row, col, value, ink, background='263b4c'):
            HW['text'](guest, label, 206 + 8*col, 269 + 16*row, value, ink, background, rows=14)

        for ext in ('asm', 'inc', 'mac'):
            ui.key('f3')
            path('/syntax.'+ext)
            token(ext+'-identifier', 0, 0, 'mov', 'e9edf2')
            token(ext+'-number-custom', 0, 8, '$FF', '0cd22d')
            if ext=='asm':
                token('asm-symbol', 0, 7, ',', '8bc8ff')
                token('asm-comment-invalid-override', 0, 12, '; 9', '9faeb9')
                token('asm-quote-hides-semicolon', 1, 3, '"a;4"', 'ffb184')
                token('asm-numeric-suffix', 1, 9, '123abc', '0cd22d')
                ui.key('shift-end')
                token('asm-selected', 0, 0, 'mov eax,$FF ; 9', 'e9edf2', '365672')
                ui.key('ctrl-end')
                token('asm-horizontal-string', 2, 0, 'xxxx', 'ffb184')
                ui.key('ctrl-home')
                ui.key('ctrl-equal')
                glyph = HW['glyph_line']('$FF', bytes.fromhex('0cd22d'), bytes.fromhex('263b4c'))
                pixels = b''.join(glyph[i:i+3]*2 for row in range(14) for _ in range(2)
                                  for i in range(72*row, 72*(row+1), 3))
                HW['wait_frame'](guest, 'asm-zoom', lambda frame:
                                 HW['crop'](frame, 206+8*16, 269, 48, 28) == pixels)
                ui.key('ctrl-minus')
            ui.key('ctrl-f4')
            body('plain-tab-after-'+ext, lines[0][:12])
        print('PASS: Tinypad assembly syntax, numeric RGB settings, selection, horizontal clipping and zoom')
        ui.move(410, 320)
        with socket.socket(socket.AF_UNIX) as sock:
            sock.settimeout(10)
            sock.connect(str(guest / 'qmp.sock'))
            with sock.makefile('rwb') as stream:
                stream.readline()
                QMP(stream, 'qmp_capabilities')

                def scroll(button):
                    # Holding both side buttons selects the vertical axis
                    # in the fixture. The other reports carry AC Pan.
                    vertical = button != 'wheel-right'
                    wheel = button if vertical else 'wheel-down'
                    def buttons(names, down):
                        QMP(stream, 'input-send-event', events=[
                            {'type': 'btn', 'data': {'button': name, 'down': down}}
                            for name in names])
                    if vertical:
                        buttons(('side', 'extra'), True)
                    buttons((wheel,), True)
                    buttons((wheel,), False)
                    if vertical:
                        buttons(('side', 'extra'), False)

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
        ui.key('f3')
        path('/rus.txt')
        body('encoding-source', 'Hello, ')
        # Each saved output becomes the source of the next conversion.
        for key, codec in [('1','cp1251'), ('5','koi8-r'), ('4','cp866'),
                           ('3','koi8-r'), ('6','cp1251'), ('2','cp866')]:
            if key == '5':
                ui.click(655, 530)  # F7 Encoding, then the middle lower button
                ui.click(462, 528)
                ui.move(410, 320)
            else:
                ui.key('f7')
                ui.key(key)
            HW['text'](guest, 'converted-' + key, 204, 499, 'Document converted.',
                       'ade8f4', '182532')
            HW['text'](guest, 'encoding-' + key, 760, 499, codec.upper(),
                       'acbccd', '182532')
            ui.key('f4')
            path('/out' + key + '.txt')
            HW['text'](guest, 'saved-' + key, 204, 499, 'Saved.', 'ade8f4', '182532')
            assert Fat32(disk.read_bytes()).read('/OUT' + key + '.TXT') == original.encode(codec)
            if key == '5':
                ui.key('ctrl-a')
                ui.key('ctrl-c')
                ui.key('ctrl-n')
                ui.key('ctrl-v')
                ui.key('f4')
                path('/pasted.txt')
                HW['text'](guest, 'paste-saved', 204, 499, 'Saved.', 'ade8f4', '182532')
                assert Fat32(disk.read_bytes()).read('/PASTED.TXT') == original.encode('cp866')
                ui.key('ctrl-f4')
                HW['text'](guest, 'codec-restored', 760, 499, 'KOI8-R', 'acbccd', '182532')
        ui.key('f3')
        ui.key('f7')
        ui.key('f7')
        path('/out5.txt')
        HW['text'](guest, 'open-koi8r', 760, 499, 'KOI8-R', 'acbccd', '182532')
        ui.key('ctrl-a')
        ui.key('ctrl-c')
        ui.key('ctrl-f4')
        ui.key('ctrl-a')
        ui.key('ctrl-v')
        ui.key('f4')
        path('/imported.txt')
        HW['text'](guest, 'imported-saved', 204, 499, 'Saved.', 'ade8f4', '182532')
        assert Fat32(disk.read_bytes()).read('/IMPORTED.TXT') == original.encode('cp866')
        ui.key('f3')
        path('/box.txt')
        ui.key('f7')
        ui.key('1')
        HW['text'](guest, 'encoding-rejected', 204, 499, 'Cannot represent all characters.',
                   'ade8f4', '182532')
        ui.key('f4')
        path('/preserve.txt')
        HW['text'](guest, 'unchanged-saved', 204, 499, 'Saved.', 'ade8f4', '182532')
        assert Fat32(disk.read_bytes()).read('/PRESERVE.TXT') == (original + '│').encode('cp866')
        ui.key('f3')
        ui.key('f7')
        path('/extra.txt')
        font = (ROOT / 'user/charsets/fonts/Unicode-8x16.raw').read_bytes()
        for scale in (1, 2):
            if scale == 2:
                ui.key('ctrl-equal')
            pixels = b''.join(bytes.fromhex('e9edf2' if font[ord(ch)*16+y//scale] &
                                            (1 << (x//scale)) else '263b4c')
                              for y in range(14*scale) for ch in 'ЂҐІЉ' for x in range(8*scale))
            HW['wait_frame'](guest, 'cp1251-glyphs-' + str(scale), lambda frame:
                             HW['crop'](frame, 206, 269, 32*scale, 14*scale) == pixels)
        print('PASS: Tinypad six conversions, KOI8-R tab and clipboard, atomic rejection, CP1251 glyphs')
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
