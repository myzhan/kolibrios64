#!/usr/bin/env python3
"""Run a synthetic Uxn ROM through the native desktop and Varvara devices."""

import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ui = runpy.run_path(str(HERE / 'demo-session.py'))
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = ui['ROOT']


def lit(value):
    return bytes((0x80, value))


def lit2(value):
    return bytes((0xa0, value >> 8, value & 255))


def deo(port, value, short=False):
    return (lit2(value) if short else lit(value)) + lit(port) + bytes((0x37 if short else 0x17,))


def xy(x, y):
    return deo(0x28, x, True) + deo(0x2a, y, True)


def rom_image():
    rom = bytearray(0x340)

    def write(address, code):
        offset = address - 0x100
        rom[offset:offset + len(code)] = code

    reset = (deo(0x22, 128, True) + deo(0x24, 64, True)
             + deo(8, 0x0f00, True) + deo(10, 0x00f0, True) + deo(12, 0x000f, True)
             + xy(0, 0) + deo(0x2e, 0x82)
             + deo(0x20, 0x180, True) + deo(0x80, 0x1a0, True) + deo(0x90, 0x1c0, True)
             + deo(0xa8, 0x220, True) + deo(0xaa, 1, True) + deo(0xac, 0x240, True)
             + xy(20, 20) + lit2(0x240) + b'\x14' + lit(0x2e) + b'\x17')
    relative = 0x300 - (0x100 + len(reset) + 3)
    reset += bytes((0x60, relative >> 8, relative & 255, 0))
    assert len(reset) <= 0x80
    write(0x100, reset)
    write(0x180, xy(4, 4) + deo(0x2c, 0x200, True) + deo(0x2f, 0x43) + b'\x00')
    # Controller and mouse vectors update fixed pixels with real button levels.
    write(0x1a0, xy(40, 30) + lit(0x82) + b'\x16' + lit(7) + b'\x1f' + lit(0x2e) + b'\x17\x00')
    write(0x1c0, xy(60, 30) + lit(0x96) + b'\x16' + lit(1) + b'\x1c' + lit(0x2e) + b'\x17\x00')
    write(0x200, b'\xff' * 8)
    write(0x220, b'/UXN.DAT\x00')
    # Four audio devices start independent short notes and invoke end vectors.
    audio = bytearray()
    for voice in range(4):
        port = 0x30 + voice * 16
        audio += (deo(port, 0x390 + voice * 0x18, True) + deo(port + 5, 80, True)
                  + deo(port + 10, 8, True) + deo(port + 12, 0x200, True)
                  + deo(port + 14, 0x44) + deo(port + 15, 0xbc))
        write(0x390 + voice * 0x18, xy(22 + voice * 3, 22) + deo(0x2e, 3) + b'\x00')
    write(0x300, audio + b'\x6c')
    return rom


def prepare(work):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    rom = work / 'probe.rom'
    rom.write_bytes(rom_image())
    data = work / 'uxn.dat'
    data.write_bytes(b'\x01')
    manifest['/PROBE.ROM'] = rom
    manifest['/UXN.DAT'] = data
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    return disk


def check(art):
    desktop = ui['Desktop'](art)
    runtime = ui['runtime']
    serial = art / 'serial.log'
    desktop.wait('desktop', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
    desktop.click(32, 754)
    desktop.click(100, 700)
    for key in (*'uxn', 'spc', 'slash', *'probe', 'dot', *'rom', 'ret'):
        desktop.key(key)
    desktop.move(960, 640)

    def verify(label, points, expected):
        desktop.wait(label, lambda p: ui['pixels'](p, points) == expected)

    green, red, blue, black = (0,255,0), (255,0,0), (0,0,255), (0,0,0)
    x, y = 448, 350
    verify('palette, fill, foreground sprite and file device', [(x+1,y+1), (x+4,y+4), (x+20,y+20)],
           (green, blue, red))
    verify('four audio end vectors', [(x + 22 + voice * 3, y + 22) for voice in range(4)],
           (blue,) * 4)
    runtime['monitor'](art, 'sendkey right 1400')
    verify('controller key down', [(x+40, y+30)], (red,))
    verify('controller key up', [(x+40, y+30)], (black,))
    desktop.move(x + 80, y + 40)
    runtime['monitor'](art, 'mouse_button 1')
    verify('mouse button down', [(x+60, y+30)], (red,))
    runtime['monitor'](art, 'mouse_button 0')
    verify('mouse button up', [(x+60, y+30)], (black,))
    desktop.key('f1')
    x, y = 384, 318
    verify('2x scale redraws the sprite and file pixel', [(x+9,y+9), (x+41,y+41)], (blue, red))
    print('PASS: Uxn ROM, screen/frame vector, sprites, file read, controller and mouse levels, scaling, four audio end vectors')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-uxn.', dir='/tmp') as directory:
        work = Path(directory)
        art = work / 'qemu'
        with hardware['machine'](art, args.bin_dir.resolve(), prepare(work), serial=f'file:{art / "serial.log"}'):
            check(art)
