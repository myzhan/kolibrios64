#!/usr/bin/env python3
"""Exercise all seven user-mode diagnostics and check the debug board export."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
fat = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))


def launch(ui, name):
    ui.click(32, 754)
    ui.click(100, 699)
    for ch in name:
        ui.key('slash' if ch == '/' else ch)
    ui.key('ret')


def buttons(frame):
    row = bytes.fromhex('6888b8') * 15
    pos = frame.find(row)
    if pos < 0 or pos % 3:
        return None
    if all(frame.startswith(row, pos + 3072 * 26 * i) for i in range(7)):
        return (pos // 3 % 1024, pos // 3072)


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/BOARD.BIN',
                                      '/PROGRAMS/TEST.BIN', '/SYS/TEST')}
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256, cpus=4,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = Desktop(work)
        ui.wait('desktop', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        for i in range(7):
            launch(ui, '/sys/test' if not i else 'test')
            x, y = ui.wait('protection buttons', buttons)
            ui.click(x+7, y+7+26*i)
            ui.wait('window closed', lambda frame: not buttons(frame))
        launch(ui, 'board')

        def saved(_):
            try:
                log = fat['Fat32'](disk.read_bytes()).read('/BOARDLOG.TXT')
            except fat['Fat32Error']:
                return None
            return log if log.count(b'TEST: ') >= 7 else None

        log = ui.wait('debug board log', saved)
    lines = [line for line in log.splitlines() if line.startswith(b'TEST: ')]
    assert lines == [b'TEST: CLI #13', b'TEST: STI #13', b'TEST: MOV [0x10000],BYTE 1 #14',
                     b'TEST: JMP 0x10000 #14', b'TEST: MOV RSP,0 & PUSH RAX #14',
                     b'TEST: IN AL,0x60 #13', b'TEST: OUT 0x60,AL #13'], lines
    print('PASS protection test: seven exceptions, alternate stack and BOARD log')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-protection-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
