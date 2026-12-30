#!/usr/bin/env python3
"""Exercise @TASKBAR, @MENU and @OPEN together without flat program aliases."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
tray = runpy.run_path(str(HERE / 'check-taskbar-tray.py'))
HW, ROOT, FAT, Desktop = (tray[k] for k in ('HW', 'ROOT', 'FAT', 'DESKTOP'))
PROGRAM = 'Tools/Local tool'
DOCUMENT = 'Documents/Документ 01.xyz'
HANDLER = '/SYS/Tools/Reader'


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'taskbar-path-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/SYS/@TASKBAR', '/SYS/@MENU', '/SYS/@OPEN', '/SYS/LAUNCHER')}
    manifest['/SYS/' + PROGRAM] = manifest[HANDLER] = probe

    def put(path, data):
        manifest[path] = work / path.replace('/', '-')
        manifest[path].write_bytes(data if isinstance(data, bytes) else data.encode())

    put('/SYS/SETTINGS/AUTORUN.DAT', '/SYS/@TASKBAR "" -1\n')
    # If @TASKBAR did not run, KTB1 would leave the bar hidden.
    override = struct.pack('<4sIIIII', b'KTB1', 0, 28, 4, 3, 0)
    put('/SETTINGS/TASKBAR64.CFG', override)
    put('/SYS/SETTINGS/MENU.DAT', '#0\r\n00 Tools |@20\r\n01 Missing |nowhere\r\n'
        f'#20\r\n02 Launch |{PROGRAM}\r\n03 Read |{DOCUMENT}\r\n##\r\n')
    put('/SETTINGS/MENU.DAT', '#0\n01 Wrong menu |wrong\n##\n')
    put('/SYS/SETTINGS/ASSOC.INI', f'[Assoc]\r\nxyz={HANDLER}\r\n')
    put('/SYS/' + DOCUMENT, 'K64 document\n')
    disk = work / 'panel.img'
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    glyphs = (ROOT / 'user/charsets/fonts/cp866-8x16.raw').read_bytes()

    def label(frame, x, y, text, active=True):
        bg = bytes.fromhex('f7f1e9' if active else 'ddd7cf')
        ink = bytes.fromhex('151515')
        expected = b''.join(ink if glyphs[ch*16+row] & (128 >> col) else bg
                            for row in range(16) for ch in text.encode() for col in range(8))
        return HW['crop'](frame, x+22, y+5, len(text)*8, 16) == expected

    def volume():
        return FAT['Fat32'](disk.read_bytes(), long_names=True)

    for bottom, height in ((0, 35), (1, 28)):
        put('/SYS/SETTINGS/TASKBAR.INI', f'[Variables]\nPanelHeight={height}\n'
            f'[Flags]\nAttachment={bottom}\n[ApplicationsPaths]\nMenu=/sys/@menu\n')
        disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
        guest = work / ('bottom' if bottom else 'top')
        serial = guest / 'serial.log'
        root = 768-height-52 if bottom else height+24
        bar = 767-height//2 if bottom else height//2

        def wait(name, check):
            return HW['wait_frame'](guest, name, check)

        def action(exe, args=''):
            vertical = 767-height if bottom else (height << 16) | 767
            expected = struct.pack('<III', 1023, vertical, 24) + f'{exe}|{args}'.encode()

            def recorded(_):
                try:
                    return volume().read('/ACTION.TXT') == expected
                except FAT['Fat32Error']:
                    return False
            wait('handler' if args else 'executable', recorded)

        with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2, drives=(drive,),
                           devices=('virtio-blk-pci,drive=desktop',)):
            wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
            wait('reloaded', lambda f: HW['crop'](f, 520, 768-height if bottom else height-1, 1, 1)
                 == bytes.fromhex('505f7e' if bottom else '586786'))
            ui = Desktop(guest)
            ui.key('meta_l')
            wait('open', lambda f: label(f, 5, root, 'Tools'))
            ui.key('meta_l')
            wait('toggle', lambda f: not label(f, 5, root, 'Tools'))
            ui.click(32, bar)
            wait('button', lambda f: label(f, 5, root, 'Tools'))
            ui.key('down')
            ui.key('ret')
            wait('unavailable', lambda f: label(f, 5, root+26, 'Cannot start program'))
            ui.key('up')
            ui.key('right')
            wait('submenu', lambda f: label(f, 203, root, 'Launch'))
            ui.key('ret')
            action('/SYS/' + PROGRAM)
            wait('dismissed', lambda f: not label(f, 5, root, 'Tools'))
            ui.key('ctrl-esc')
            wait('ctrl-esc', lambda f: label(f, 5, root, 'Tools'))
            ui.click(100, root+12)
            wait('child', lambda f: label(f, 203, root+26, 'Read', False))
            ui.click(305, root+36)
            action(HANDLER, '/SYS/' + DOCUMENT)
        assert volume().read('/SETTINGS/TASKBAR64.CFG') == override
        print('PASS', guest.name, '@TASKBAR reload, @MENU geometry/toggle, missing target, program and @OPEN')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-panel-menu.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
