#!/usr/bin/env python3
"""Exercise the original ESkin and SkinCfg paths on a writable USB-input desktop."""

import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
eskin = runpy.run_path(str(HERE / 'check-eskin.py'))
packed = eskin['PACKED']
skin = packed['SC']
setup = skin['SETUP']
ROOT = skin['ROOT']
launch, pixel = packed['launch'], packed['pixel']
status, buttons = skin['status'], skin['button_style']
ESKIN, SKINCFG = '/SYS/ESKIN', '/SYS/SKINCFG'
INI = '/SYS/SETTINGS/SYSTEM.INI'
FALLBACK = '/SETTINGS/SYSTEM.INI'
CUSTOM = '/SYS/SETTINGS/CUSTOM.SKN'
COLORS = '/SYS/SETTINGS/COLORS.DTP'
CHECKBOX = '/KOLIBRIOS/DEVELOP/EXAMPLES/CHECKBOX'


def check(work, bin_dir, tools):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    # No short aliases. Launch ESkin both through AUTORUN and directly via Run.
    required = (ESKIN, SKINCFG, '/SYS/LAUNCHER', '/SYS/MEDIA/KIV', '/SYS/DEFAULT.SKN',
                '/SYS/COLRDIAL', '/PROGRAMS/RUN.BIN', CHECKBOX)
    manifest = {name: files[name] for name in required}
    if tools:
        for name in ESKIN, SKINCFG:
            manifest[name] = tools / (Path(name).name.lower() + '.bin')

    def add(name, data):
        host = work / f'input-{len(manifest)}'
        host.write_bytes(data)
        manifest[name] = host

    def dtp_offset(data):
        return struct.unpack_from('<I', data, 8)[0] + 40

    area = (ROOT / files[skin['AREA']]).read_bytes()
    default = (ROOT / files['/SYS/DEFAULT.SKN']).read_bytes()
    offset = dtp_offset(area)
    table = default[dtp_offset(default):dtp_offset(default)+40]
    theme = packed['pack'](area, 1)[0]
    add('/SYS/THEME.SKN', theme)
    add('/SYS/HOME.PNG', eskin['png']())
    add('/PALETTE.DTP', table)
    add('/SHORT.DTP', table[:-1])
    add('/SYS/SETTINGS/AUTORUN.DAT', b'/SYS/ESKIN "" -1\r\n')
    # The primary INI extends beyond the legacy 4 KiB buffer. Leave out
    # buttons_gradient to exercise the original default of flat buttons.
    original = (b'\xef\xbb\xbf' + b'; Keep this comment.\r\n'*210 + b'[style]\r\n'
                b'skin=/SYS/THEME.SKN\r\nbg_program=/sys/media/kiv\r\n'
                b'bg_param=\\T__/sys/home.png\r\n[other]\r\ncustom=unchanged\r\n')
    other = b'[style]\r\nskin=/SYS/DEFAULT.SKN\r\nbuttons_gradient=1\r\n'
    add(INI, original)
    add(FALLBACK, other)
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])

    def volume():
        return skin['FAT'](disk.read_bytes(), long_names=True)

    def wallpaper(ui):
        ui.wait('ESkin launched KIV in tile mode', lambda f:
                tuple(pixel(f, x, 600) for x in (300, 301, 700)) ==
                (eskin['red'], eskin['green'], eskin['red']))

    def checkbox(ui, rgb):
        launch(ui, CHECKBOX.lower())
        ui.wait('live AreaSq and work color ' + rgb, lambda f:
                pixel(f, 95, 30) == bytes.fromhex('3e3635') and
                pixel(f, 180, 80) == bytes.fromhex(rgb))

    with setup['machine'](work/'edit', bin_dir, disk) as ui:
        wallpaper(ui)
        checkbox(ui, 'e4e4e4')
        launch(ui, '/sys/skincfg /sys/default.skn')
        buttons(ui, False)
        ui.wait('Shkvorka preview, AreaSq still installed', lambda f:
                pixel(f, 728, 330) == bytes.fromhex('ddd7cf') and
                pixel(f, 390, 148) == bytes.fromhex('3e3635'))
        ui.key('f8')
        status(ui, 'Colors applied. Window skin unchanged.')
        ui.wait('48.2 changes a running client without replacing the title', lambda f:
                pixel(f, 180, 80) == bytes.fromhex('ddd7cf') and
                pixel(f, 390, 148) == bytes.fromhex('3e3635'))
        ui.key('esc')
        launch(ui, ESKIN.lower())
        ui.wait('ESkin restored the stored palette', lambda f:
                pixel(f, 180, 80) == bytes.fromhex('e4e4e4'))
        launch(ui, '/sys/skincfg /short.dtp')
        status(ui, 'Expected a 40-byte DTP color table.')
        ui.wait('short DTP leaves preview untouched', lambda f:
                pixel(f, 728, 330) == bytes.fromhex('e4e4e4'))
        ui.key('esc')
        launch(ui, '/sys/skincfg /palette.dtp')
        status(ui, 'Colors loaded. Press Enter to apply.')
        ui.wait('DTP on configured KPCK skin', lambda f:
                pixel(f, 728, 262) == bytes.fromhex('231f1e') and
                pixel(f, 728, 330) == bytes.fromhex('ddd7cf'))
        ui.click(285, 367)
        ui.wait('real ColorDialog initialized from DTP', lambda f:
                pixel(f, 215, 204) == bytes.fromhex('ff0000') and
                pixel(f, 513, 209) == bytes.fromhex('ddd7cf'))
        ui.key('tab')
        for key in '18afce':
            ui.key(key)
        ui.key('ret')
        ui.wait('ColorDialog returned to preview', lambda f:
                pixel(f, 728, 330) == bytes.fromhex('18afce'))
        ui.click(602, 464)
        status(ui, 'Colors applied. Window skin unchanged.')
        ui.wait('edited RGB reached running client', lambda f:
                pixel(f, 180, 80) == bytes.fromhex('18afce'))
        ui.click(601, 394)
        buttons(ui, True)
        status(ui, 'Button style saved.')
        ui.key('f3')
        status(ui, 'Colors exported to ' + COLORS)
        ui.key('f2')
        status(ui, 'Skin saved for next boot.')

    expected_table = bytearray(table)
    struct.pack_into('<I', expected_table, 20, 0x18afce)
    expected_skin = bytearray(area)
    expected_skin[offset:offset+40] = expected_table
    expected_ini = original.replace(b'/SYS/THEME.SKN', CUSTOM.encode()).replace(
        b'[other]', b'buttons_gradient=1\r\n[other]')
    fs = volume()
    assert fs.read(INI) == expected_ini
    assert fs.read(FALLBACK) == other
    assert fs.read(COLORS) == expected_table
    assert fs.read(CUSTOM) == expected_skin
    assert fs.read('/SYS/THEME.SKN') == theme and fs.read('/PALETTE.DTP') == table
    print('PASS stock paths, KPCK, KIV, short/valid DTP, independent Apply, RGB, exact INI and output')

    with setup['machine'](work/'reboot', bin_dir, disk) as ui:
        wallpaper(ui)
        checkbox(ui, '18afce')
        launch(ui, SKINCFG.lower())
        buttons(ui, True)
        ui.wait('saved custom document restored', lambda f:
                pixel(f, 728, 330) == bytes.fromhex('18afce'))
    assert volume().read(INI) == expected_ini
    print('PASS cold boot through /SYS/LAUNCHER and /SYS/ESKIN restored edited window colors and style')

    # On a volume without any SKN, a DTP is still an independent document.
    bare = {name: manifest[name] for name in (SKINCFG, '/PROGRAMS/RUN.BIN', '/PALETTE.DTP', FALLBACK)}
    disk.write_bytes(builder['build_image'](manifest=bare)[0])
    with setup['machine'](work/'bare', bin_dir, disk) as ui:
        launch(ui, '/sys/skincfg /palette.dtp')
        status(ui, 'Colors loaded. Press Enter to apply.')
        ui.key('ret')
        status(ui, 'Colors applied. Window skin unchanged.')
        ui.key('f2')
        status(ui, 'Open a skin before saving boot settings.')
        ui.key('f3')
        status(ui, 'Colors exported to /SETTINGS/COLORS.DTP')
    fs = volume()
    assert fs.read(FALLBACK) == other and fs.read('/SETTINGS/COLORS.DTP') == table
    print('PASS standalone DTP without a skin, original data and fallback boot settings preserved')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--tools', type=Path, help='isolated eskin.bin and skincfg.bin')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-skin-tools.', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve(), args.tools)
