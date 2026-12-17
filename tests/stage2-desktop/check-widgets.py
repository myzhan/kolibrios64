#!/usr/bin/env python3
"""Exercise both native selection examples in QEMU."""
import argparse
import os
import subprocess
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
ROOT = HW['REPO']
INK = bytes.fromhex('222222')
DEFAULT = tuple(map(bytes.fromhex, ('ddd7cf', '7e7e7e', '000000')))
CUSTOM = tuple(map(bytes.fromhex, ('143263', 'f5ab22', 'd5ffee')))
FONT = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()


def matches(frame, kind, mask, colors=DEFAULT):
    paper, graph, text = colors
    for index, top in enumerate((15, 30, 45, 80, 95, 110)[:len(mask)]):
        label = f'{kind}_Box #{index % 3 + 1}'
        for y in range(12):
            for x in range(11):
                border = y < 11 and (x in (0, 10) or y in (0, 10))
                marked = mask[index] and 3 <= x <= 7 and 3 <= y <= 7
                if pixel(frame, 60+x, 54+top+y) != (graph if border or marked else paper):
                    return False
        for i, ch in enumerate(label):
            for y in range(9):
                bits = FONT[ord(ch)*9+y]
                for x in range(5):
                    if pixel(frame, 75+i*6+x, 57+top+y) != (text if bits & (1 << x) else paper):
                        return False
    return True


def pixel(frame, x, y):
    start = (y * 1024 + x) * 3
    return frame[start:start+3]


def narrow_maximize(frame):
    # AreaSq has no border padding around the minimize glyph. No fragments
    # of that glyph should appear next to the native maximize outline.
    for row in range(24):
        background = pixel(frame, 155, 30+row)  # blank gap after the caption
        for x in range(24):
            outline = (7 <= x <= 15 and 6 <= row <= 13
                       and (x in (7, 15) or row in (6, 7, 13)))
            if pixel(frame, 182+x, 30+row) != (bytes.fromhex('f3f3f3') if outline else background):
                return False
    return True


def notice(frame, expected):
    for i, ch in enumerate(expected):
        for y in range(9):
            bits = FONT[ord(ch)*9+y]
            for x in range(5):
                color = bytes.fromhex('d0d0d0') if bits & (1 << x) else INK
                if pixel(frame, 850+i*6+x, 27+y) != color:
                    return False
    return True


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = art / 'colors.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'colors-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/PROGRAMS/COLORS.BIN'] = str(probe)
    broken = art / 'broken.skn'
    broken.write_bytes((ROOT / 'kernel/desktop/assets/default.skn').read_bytes()[:-1])
    manifest['/BROKEN.SKN'] = str(broken)
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}'):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        launch = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
        for app, kind, initial, steps in (
            ('checkbox', 'Check', (1,0,0), [
                (99,89,(1,1,0)), (65,104,(1,1,1)), (65,74,(0,1,1)), (155,89,(0,1,1))]),
            ('optionbox', 'Option', (1,0,0,1,0,0), [
                (99,104,(0,0,1,1,0,0)), (65,154,(0,0,1,0,1,0)),
                (65,154,(0,0,1,0,1,0)), (65,74,(1,0,0,0,1,0))])):
            launch(ui, '/kolibrios/develop/examples/' + app)
            ui.wait(app, lambda frame: matches(frame, kind, initial))
            for x, y, mask in steps:
                ui.click(x, y)
                ui.move(255, 200)
                ui.wait(f'{app} {mask}', lambda frame: matches(frame, kind, mask))
            palette = DEFAULT
            if app == 'optionbox':
                launch(ui, '/programs/colors.bin')
                palette = CUSTOM
                ui.wait('refresh preserves both selections',
                        lambda frame: matches(frame, kind, mask, palette))
                launch(ui, '/programs/skin.bin /kolibrios/res/skins/areasq.skn')
                palette = tuple(map(bytes.fromhex, ('e4e4e4', '808079', '000000')))
                ui.wait('AreaSq live install', lambda frame:
                        matches(frame, kind, mask, palette) and narrow_maximize(frame)
                        and pixel(frame, 95, 30) == bytes.fromhex('3e3635'))
                launch(ui, '/programs/skin.bin /broken.skn')
                ui.wait('truncated skin rejected', lambda frame:
                        matches(frame, kind, mask, palette) and notice(frame, 'Cannot load skin')
                        and pixel(frame, 95, 30) == bytes.fromhex('3e3635'))
                ui.click(990, 24)
                launch(ui, '/programs/skin.bin')
                palette = DEFAULT
                ui.wait('restore Shkvorka', lambda frame: matches(frame, kind, mask)
                        and HW['runtime']['caption_at'](frame, 'Optionbox', 58, 34))
            ui.click(218, 42)
            ui.wait(app + ' closed', lambda frame: pixel(frame, 60, 69) != palette[1])
        for digits, expected in [('18', 'VALID'), ('19', 'NOT VALID'),
                                 ('109', 'NOT VALID'), ('1a', 'NOT VALID')]:
            launch(ui, '/programs/luhna.bin ' + digits)
            ui.wait('Luhna ' + digits, lambda frame: notice(frame, expected))
            ui.click(990, 24)
            ui.move(970, 701)
            ui.wait('dismiss notice', lambda frame: not notice(frame, expected))
    print('PASS live AreaSq install, truncated SKN rejection and Shkvorka restore')
    print('PASS Luhna valid, invalid, odd-length and malformed input')
    print('PASS Checkbox and Optionbox system colors, live redraw, glyphs, selections, groups and close buttons')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-widgets.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
