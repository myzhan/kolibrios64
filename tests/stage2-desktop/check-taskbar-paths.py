#!/usr/bin/env python3
"""Verify original taskbar program overrides and menu/PrintScreen arguments."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
TOOLS = runpy.run_path(str(HERE / 'check-taskbar-tray.py'))
HW, ROOT, FAT, Desktop = (TOOLS[k] for k in ('HW', 'ROOT', 'FAT', 'DESKTOP'))


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'taskbar-path-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    paths = dict(Menu='/CUSTOM/M.BIN', Run='/CUSTOM/R.BIN', End='/CUSTOM/E.BIN',
                 PrnScr='/CUSTOM/P.BIN', MouseEmul='/CUSTOM/N.BIN')
    manifest = {path: probe for path in paths.values()}
    ini = work / 'taskbar.ini'
    manifest['/SETTINGS/TASKBAR.INI'] = ini
    disk = work / 'desktop.img'
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    defaults = dict(Run='/PROGRAMS/RUN.BIN', End='/PROGRAMS/END.BIN',
                    PrnScr='/PROGRAMS/EASYSHOT.BIN', MouseEmul='/PROGRAMS/MOUSEMUL.BIN')
    manifest.update({path: probe for path in defaults.values()})
    cases = (('bottom', 1, 28, paths), ('top', 0, 35, paths),
             ('fallback', 1, 28, dict(Menu='/SYS/@Menu', Run='/CUSTOM/R.BIN\x00extra',
                                      End='/sys/end', PrnScr='/SYS/SCRSHOOT',
                                      MouseEmul='/SYS/MOUSEMUL')))
    for label, bottom, height, config in cases:
        fallback = label == 'fallback'
        targets = defaults if fallback else paths
        guest = work / label
        serial = guest / 'serial.log'
        ini.write_text(f'[Variables]\nPanelHeight={height}\n[Flags]\nAttachment={bottom}\n'
                       '[ApplicationsPaths]\n' +
                       ''.join(f'{k.lower()} = {path} \n' for k, path in config.items()))
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])
        menu = f'000a002d0000{height:04x}{height:04x}{bottom:04x}'

        def expect(name, argument=''):
            vertical = 767-height if bottom else (height << 16) | 767
            expected = struct.pack('<III', 1023, vertical, 24) + f'{targets[name]}|{argument}'.encode()

            def recorded(_):
                try:
                    return FAT['Fat32'](disk.read_bytes()).read('/ACTION.TXT') == expected
                except FAT['Fat32Error']:
                    return False

            HW['wait_frame'](guest, name, recorded)

        with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2, drives=(drive,),
                           devices=('virtio-blk-pci,drive=desktop',)):
            HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                             'K64-FOUNDATION-OK' in serial.read_text())
            ui = Desktop(guest)
            ui.key('meta_l')
            if fallback:
                match = runpy.run_path(str(HERE / 'check-hot-angles.py'))['text']
                HW['wait_frame'](guest, 'builtin', lambda f:
                                 match(f, 35, 328, 'Welcome', '101010', 'ddd7cf'))
                ui.key('esc')
            else:
                expect('Menu', menu)
            ui.key('meta_l-r')
            expect('Run')
            if not fallback:
                ui.click(35, 754 if bottom else 14)
                expect('Menu', menu)
            ui.key('ctrl-alt-f12')
            expect('End')
            if not fallback:
                ui.key('ctrl-esc')
                expect('Menu', menu)
            ui.key('ctrl-print')
            expect('PrnScr', 'DIRECT')
            ui.key('alt-shift-num_lock')
            expect('MouseEmul')
    print('PASS: five taskbar program paths, menu geometry, direct capture, stock aliases and NUL rejection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-bar-paths.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
