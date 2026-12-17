#!/usr/bin/env python3
"""Run just the Shell memory checks on a minimal QEMU desktop."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
CONSOLE = runpy.run_path(str(HERE / 'check-console.py'))


def check(work, bin_dir):
    builder = CONSOLE['builder']
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    programs = {}
    for name in ('SHELL.BIN', 'TERM.BIN'):
        path = '/PROGRAMS/' + name
        local = bin_dir / name
        programs[path] = local if local.is_file() else files[path]
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=programs)[0])
    serial = work / 'serial.log'
    with HW['machine'](work, bin_dir, disk, memory=256, serial=f'file:{serial}'):
        HW['wait_frame'](work, 'boot', lambda _:
                         serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        ui = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop'](work)
        ui.click(854, 160)
        ui.click(854, 160)

        def command(value):
            for ch in value:
                ui.key({' ': 'spc', '-': 'minus'}.get(ch, ch))
            ui.key('ret')

        def wait_frame(name, predicate):
            until = time.monotonic() + 15
            while time.monotonic() < until:
                image = CONSOLE['runtime']['logical_capture'](work, 'terminal.ppm')
                if predicate(image):
                    return image
                time.sleep(.15)
            raise ValueError(f'Missing console output for {name}')

        prompt = CONSOLE['runtime']['glyph_line']('0:/> ', CONSOLE['TEXT'], CONSOLE['CONSOLE_BG'])
        wait_frame('prompt', lambda frame: any(
            CONSOLE['crop'](frame, 204, 234+16*row, 40, 16) == prompt for row in range(17)))
        CONSOLE['check_free'](command, wait_frame)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-free.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
