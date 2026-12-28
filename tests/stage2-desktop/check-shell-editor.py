#!/usr/bin/env python3
"""Edit Shell commands through Terminal, including a soft-wrapped line."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import sys
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
runtime = setup['RUNTIME']
FG, BG = bytes.fromhex('e9edf2'), bytes.fromhex('10171f')


def check(work, binary):
    linker = '-Wl,-dead_strip' if sys.platform == 'darwin' else '-Wl,--gc-sections'
    model = work / 'editor'
    subprocess.run([os.getenv('CC', 'cc'), '-std=c11', '-Wall', '-Wextra', '-Werror',
                    '-O2', '-ffunction-sections', '-fdata-sections', linker,
                    HERE / 'shell-editor.c', '-o', model], check=True)
    subprocess.run([model], check=True)

    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest={
        path: files[path] for path in ('/PROGRAMS/TERM.BIN', '/PROGRAMS/SHELL.BIN')
    })[0])
    with setup['machine'](work / 'vm', binary, disk) as ui:
        def keys(*names):
            for name in names:
                runtime['monitor'](ui.art, 'sendkey ' + ('spc' if name == ' ' else name) + ' 28')
                time.sleep(.085)

        def expect(label, column=0, inverse=False):
            ui.wait(label, lambda f: any(
                setup['MATCH'](f, 204 + 8 * column, 234 + 16 * row, label,
                               BG if inverse else FG, FG if inverse else BG)
                for row in range(17)), timeout=15)

        ui.click(854, 160)
        ui.click(854, 160)
        ui.move(850, 390)
        expect('0:/> ')
        keys(*'xxcho ace', 'home', 'delete', 'e', 'right', 'backspace', 'end',
             'left', 'left', 'b', 'right', 'd')
        expect('e', 14, inverse=True)
        keys('ret')
        expect('abcde')
        keys('up', 'left', 'delete', 'backspace', 'z', 'ret')
        expect('abcz')
        keys(*'exit 1', 'esc', *'echo cleared', 'ret')
        expect('cleared')
        # The first line has 64 free columns after the prompt and "echo ".
        keys(*'echo ', *('a' * 63), *'bcd', 'left', 'left', 'left')
        expect('b', 73, inverse=True)
        keys('delete', 'x', 'home')
        expect('e', 5, inverse=True)
        keys('end', 'ret')
        expect('a' * 63 + 'xcd')
        print('PASS Shell navigation, history, cursor, Esc, wrapped editing and execution')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-line-editor.') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
