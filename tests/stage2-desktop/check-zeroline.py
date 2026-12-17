#!/usr/bin/env python3
"""Check the native Zeroline modes and the original idle-saver path."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
image_test = runpy.run_path(str(Path(__file__).with_name('check-virtdisk.py')))
root = helpers['ROOT']


def prepare(disk):
    builder = image_test['builder']
    manifest = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as temp:
        config = Path(temp) / 'system.ini'
        config.write_text('[screensaver]\ntimeout=1\nprogram=/sys/demos/zeroline\n')
        manifest['/SETTINGS/SYSTEM.INI'] = config
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art):
    ui = image_test['ImageDesktop'](art)
    asset = (root / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    sample = [(450, 125), (55, 490), (80, 702)]
    base = tuple(tuple(asset[i:i+3][::-1]) for x, y in sample for i in [(1024*y+x)*4])
    desktop = lambda rgb: helpers['pixels'](rgb, sample) == base
    title = 'Open a program'
    glyphs = helpers['runtime']['glyph_line'](title, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
    row_bytes = len(title) * 24

    def run_dialog(frame):
        for x, y in ((214, 252), (342, 372)):
            offset = (y * 1024 + x) * 3
            if all(frame[offset + row * 3072:offset + row * 3072 + row_bytes] ==
                   glyphs[row * row_bytes:(row + 1) * row_bytes] for row in range(16)):
                return x, y
        return None

    def launch(path, mode=''):
        ui.key('meta_l-r')
        x, y = ui.wait('Run dialog', run_dialog)
        ui.type_line(path)
        if mode:
            ui.key('spc')
            ui.keys(*(f'shift-{ch.lower()}' for ch in mode))
        command = f'{path} {mode}' if mode else path
        ui.text('Run command', x + 2, y + 73, command, 'e9edf2', '263b4c')
        ui.key('ret')

    def colors(rgb):
        if not all(p == (0, 0, 0) for p in helpers['pixels'](rgb, sample)):
            return None
        ink = {bytes(rgb[i:i+3]) for i in range(0, 1024 * 200 * 3, 3)} - {bytes(3)}
        return ink if len(ink) > 4 else None

    ui.wait('desktop', desktop)
    launch('/demos/zeroline')
    first = ui.wait('Zeroline reaches full screen and draws colored lines', colors)
    ui.wait('line colors advance', lambda frame: (next_colors := colors(frame)) and next_colors - first)
    ui.key('a')
    ui.wait('keyboard returns to desktop', desktop)

    launch('zeroline', 'ZERO')
    ui.wait('black-screen mode', lambda frame: not any(frame))
    ui.key('esc')
    ui.wait('desktop after black screen', desktop)

    launch('zeroline', 'ASSM')
    ui.text('first source line', 8, 16, '@^ fix macro comment {', '4ba010', '000000')
    ui.key('esc')
    ui.wait('desktop after source display', desktop)

    ui.wait('Zeroline starts from the original screensaver INI path', colors, timeout=110, interval=1)
    ui.move(ui.cursor[0] + 1, ui.cursor[1])
    ui.wait('mouse motion dismisses the idle saver', desktop)
    print('PASS: Zeroline color lines, ZERO, ASSM, original idle launch and mouse wake')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    (prepare if args.prepare else check)(args.path.resolve())
