#!/usr/bin/env python3
"""Exercise SkinCfg from the original System Panel tile across cold boots."""
import argparse
import runpy
import struct
import tempfile
from pathlib import Path

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
SETUP = runpy.run_path(str(HERE / 'check-setup.py'))
ROOT = SETUP['ROOT']
FAT = SETUP['FAT']
MATCH = SETUP['MATCH']
AREA = '/KOLIBRIOS/RES/SKINS/AREASQ.SKN'
CUSTOM = '/SETTINGS/CUSTOM.SKN'


def pixel(frame, x, y):
    i = (1024*y+x)*3
    return frame[i:i+3]


def open_config(ui):
    ui.click(990, 161)
    ui.click(990, 161)
    ui.wait('System Panel', lambda f: MATCH(f, 424, 229, 'KolibriOS System Panel',
                                            bytes.fromhex('121212'), bytes.fromhex('dce0e7')))
    ui.click(714, 300)
    ui.move(860, 400)
    ui.wait('Skin Config', lambda f: MATCH(f, 272, 184, 'Choose a skin',
                                           bytes.fromhex('ade8f4'), bytes.fromhex('182532')))


def status(ui, label):
    ui.wait(label, lambda f: MATCH(f, 270, 522, label,
                                   bytes.fromhex('acbccd'), bytes.fromhex('182532')))


def button_style(ui, gradient):
    # Left edge of the stock selector, clear of the text. For height 26,
    # the original button.inc gives a step of 2 in each channel.
    top = bytes.fromhex('3c5162' if gradient else '263b4c')
    bottom = bytes.fromhex('122738' if gradient else '263b4c')
    ui.wait('gradient' if gradient else 'flat', lambda f:
            pixel(f, 402, 182) == top and pixel(f, 402, 203) == bottom)


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    ini = work / 'system.ini'
    original = b'[mouse]\r\nspeed=4\r\n[style]\r\nbuttons_gradient=0\r\nskin=/SYS/DEFAULT.SKN\r\n; keep\r\n[other]\r\nx=42\r\n'
    ini.write_bytes(original)
    manifest['/SETTINGS/SYSTEM.INI'] = ini
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    stock = FAT(disk.read_bytes(), long_names=True).read(AREA)
    offset = struct.unpack_from('<I', stock, 8)[0]+40
    edited = bytearray(stock)
    struct.pack_into('<I', edited, offset+20, 0x12ABEF)
    with SETUP['machine'](work/'configure', bin_dir, disk) as ui:
        SETUP['AC97SND']['run_command'](ui, 'deskcfg')
        ui.wait('DeskCfg initially flat', lambda f: pixel(f, 156, 233) == bytes.fromhex('365672'))
        SETUP['AC97SND']['run_command'](ui, 'skincfg')
        button_style(ui, False)
        ui.click(571, 191)
        ui.wait('AreaSq preview', lambda f: pixel(f, 728, 330) == bytes.fromhex('e4e4e4')
                and pixel(f, 390, 148) == bytes.fromhex('646464')
                and pixel(f, 728, 262) == bytes.fromhex('231f1e'))
        ui.click(310, 494)
        status(ui, 'Applied for this session.')
        ui.wait('new title', lambda f: pixel(f, 390, 148) == bytes.fromhex('3e3635'))
        ui.click(345, 367)
        for ch in '12abef':
            ui.key(ch)
        ui.wait('edited preview', lambda f: pixel(f, 728, 330) == bytes.fromhex('12abef'))
        for gradient in (True, False, True):
            ui.click(600 if gradient else 690, 394)
            button_style(ui, gradient)
            status(ui, 'Button style saved.')
            shade = bytes.fromhex('51718d' if gradient else '365672')
            ui.wait('background DeskCfg repainted', lambda f: pixel(f, 156, 233) == shade)
        ui.key('f3')
        status(ui, 'Colors exported to /SETTINGS/COLORS.DTP')
        ui.key('f2')
        status(ui, 'Skin saved for next boot.')
    volume = FAT(disk.read_bytes(), long_names=True)
    assert volume.read(AREA) == stock
    assert volume.read(CUSTOM) == edited
    assert volume.read('/SETTINGS/COLORS.DTP') == edited[offset:offset+40]
    assert volume.read('/SETTINGS/SYSTEM.INI') == original.replace(b'/SYS/DEFAULT.SKN', CUSTOM.encode()).replace(
        b'buttons_gradient=0', b'buttons_gradient=1')
    with SETUP['machine'](work/'reboot', bin_dir, disk) as ui:
        open_config(ui)
        button_style(ui, True)
        ui.key('esc')
        SETUP['AC97SND']['run_command'](ui, '/programs/checkbox.bin')
        ui.wait('boot restored both SKN and edited DTP', lambda f:
                pixel(f, 95, 30) == bytes.fromhex('3e3635') and pixel(f, 180, 80) == bytes.fromhex('12abef'))
    # A truncated configured skin must not damage the embedded fallback.
    broken = work/'broken.skn'
    broken.write_bytes(stock[:-1])
    manifest[CUSTOM] = broken
    ini.write_bytes(original.replace(b'/SYS/DEFAULT.SKN', CUSTOM.encode()))
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    art = work/'ram'
    serial = art/'serial.log'
    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}'):
        ui = SETUP['DESKTOP']['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        open_config(ui)
        ui.wait('default survives bad boot skin', lambda f: pixel(f, 390, 148) == bytes.fromhex('646464'))
        ui.click(440, 191)
        ui.key('f2')
        status(ui, 'Saved to RAM disk only. Changes are lost at shutdown.')
    print('PASS invalid boot skin fallback and RAM disk warning')
    print('PASS SkinCfg panel, preview, apply, DTP export, preserved INI and cold restore')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-skincfg.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
