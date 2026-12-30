#!/usr/bin/env python3
"""Exercise the original e80 menu, ROM, keyboard and 48K SNA I/O."""

import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ui_helpers = runpy.run_path(str(HERE / 'demo-session.py'))
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
runtime = ui_helpers['runtime']
ROOT = ui_helpers['ROOT']
X, Y = 244, 168


def prepare(work, *, original=False):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    if original:
        manifest.pop('/PROGRAMS/E80.BIN', None)
        manifest.pop('/PROGRAMS/FILES.BIN', None)
    header = bytearray(27)
    struct.pack_into('<HBB', header, 23, 0xfffc, 1, 6)
    ram = bytearray(49152)
    struct.pack_into('<H', ram, 0xfffc - 0x4000, 0x8000)
    # Red at rest, blue for A in row FD, green only when both Symbol
    # Shift and N in row 7F are held (the ZX mapping of a PC comma).
    program = bytes.fromhex('f3 3eff 320040 01fefd ed78 cb47 3e41 280c '
                            '067f ed78 e60a 3e42 2002 3e44 320058 18e4')
    ram[0x4000:0x4000 + len(program)] = program
    snap = work / 'keys.sna'
    snap.write_bytes(header + ram)
    malformed = work / 'bad.sna'
    struct.pack_into('<H', header, 23, 0xffff)
    malformed.write_bytes(header + ram)
    manifest = {'/ROMS/Keys ' + 'я' * 132 + '.SNA': snap, '/ROMS/BAD.SNA': malformed, **manifest}
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    return disk


def check(art, *, original=False):
    ui = ui_helpers['Desktop'](art)
    serial = art / 'serial.log'
    ui.wait('desktop ready', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
    if original:
        run_command = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
        run_command(ui, '/kolibrios/emul/e80/e80')
    else:
        for point in ((32, 754), (100, 570), (300, 518), (500, 596)):
            ui.click(*point)
    ui.move(960, 640)

    def text(label):
        expected = runtime['glyph_line'](label, bytes.fromhex('202020'), bytes.fromhex('b0b0b0'))
        width = len(label) * 24
        offset = 3 * ((Y + 410) * 1024 + X + 12)
        ui.wait(label, lambda pixels: all(
            pixels[offset + row * 3072:offset + row * 3072 + width] ==
            expected[row * width:(row + 1) * width] for row in range(16)
        ))

    point = (X + 13, Y + 13)

    def color(label, rgb):
        ui.wait(label, lambda pixels: ui_helpers['pixels'](pixels, [point]) == (rgb,))

    def pick(row):
        ui.key('f1')
        ui.wait('file picker', lambda p: ui_helpers['pixels'](p, [(900, 392)]) == ((48, 75, 101),))
        ui.key('ret')  # /ROMS is the first folder in the stock image.
        label = runtime['glyph_line']('/ROMS', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
        offset = 3 * (352 * 1024 + 332)
        ui.wait('/ROMS directory', lambda p: all(
            p[offset + i * 3072:offset + i * 3072 + 120] == label[i * 120:(i + 1) * 120]
            for i in range(16)
        ))
        for _ in range(row):
            ui.key('down')
        ui.key('ret')

    text('F1 Open SNA')
    color('48K ROM clears the screen', (176, 176, 176))
    pick(0)  # SNA filter skips the two CHIP-8 ROMs.
    text('48K SNA snapshot loaded')
    color('Z80 executes snapshot', (255, 0, 0))
    runtime['monitor'](art, 'sendkey a 1200')
    color('keyboard press reaches ULA', (0, 0, 255))
    color('keyboard release reaches ULA', (255, 0, 0))
    runtime['monitor'](art, 'sendkey comma 1200')
    color('comma presses Symbol Shift and N', (0, 255, 0))
    color('synthetic chord released', (255, 0, 0))
    pick(1)
    text('Unable to load 48K SNA snapshot')
    color('invalid SNA leaves running machine intact', (255, 0, 0))
    ui.key('f2')
    text('Save /BACKUP.SNA?')
    ui.key('ret')
    text('Saved /BACKUP.SNA')
    ui.key('f4')
    ui.key('ret')
    text('Saved /SCREEN.SCR')
    ui.key('f12')
    ui.key('ret')
    color('reset reboots ROM', (176, 176, 176))
    ui.key('f3')
    ui.key('ret')
    text('Loaded /BACKUP.SNA')
    color('backup restores saved Z80 program', (255, 0, 0))
    print('PASS: e80 launch, 48K ROM, Z80 snapshot, key press/release, invalid stack, backup, SCR and reset')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-e80.', dir='/tmp') as directory:
        work = Path(directory)
        art = work / 'qemu'
        with hardware['machine'](art, args.bin_dir.resolve(), prepare(work),
                                 serial=f'file:{art / "serial.log"}'):
            check(art)
