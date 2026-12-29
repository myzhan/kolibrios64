#!/usr/bin/env python3
"""Guest KTCC console callback keys, wrapped input and line replacement."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
SDK = '/KOLIBRIOS/DEVELOP/TCC/'


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             SDK + 'LIB/LIBCONSOLE.A')
    manifest = {p: f for p, f in files.items() if p.startswith(SDK + 'INCLUDE/') or p in paths}
    probe = HERE / 'ktcc-con-gets2.c'
    manifest['/I.C'] = probe
    manifest['/A.C'] = work / 'archive.c'
    manifest['/A.C'].write_bytes(b'#define K64_CONSOLE_EXTERNAL\n' + probe.read_bytes())
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)

        def fragment(col, row, text):
            pixels = setup['RUNTIME']['glyph_line'](
                text, bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))
            width = len(text)*24

            def visible(frame):
                for x, y in ((204, 234), (332, 354), (332, 350)):
                    start = ((y+row*16)*1024+x+col*8)*3
                    if all(frame[start+r*3072:start+r*3072+width] == pixels[r*width:(r+1)*width]
                           for r in range(16)):
                        return True
                return False
            ui.wait(text, visible, timeout=20)

        def keys(*sequence):
            for key in sequence:
                ui.key(key)

        for stem, flags in (('i', ''), ('a', ' -lconsole')):
            run(f'tcc -Werror -o /{stem}.bin /{stem}.c' + flags)
            line(f'TCC: /{stem}.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            run(f'term --exec /{stem}.bin')
            fragment(65, 0, 'Input> ')
            keys('a', 'b', 'x', 'y', 'home', 'right', 'tab')
            fragment(65, 0, 'Input> a[')
            fragment(0, 1, 'autocomplete]bxy')
            ui.key('f1')
            fragment(0, 2, 'F1 help')
            fragment(0, 3, 'Again> a[autocomplete]bxy')
            keys('f2', 'up')
            fragment(0, 3, 'Again> previous string   ')
            ui.key('down')
            fragment(0, 3, 'Again> next              ')
            keys('home', 'delete', 'right', 'backspace', 'home', 't', 'ret')
            fragment(0, 3, 'Again> txt ')
            fragment(66, 6, 'Full> ')
            keys('a', 'b', 'c', 'home', 'x')
            fragment(66, 6, 'Full> xa')
            fragment(0, 7, 'bc')
            fragment(65, 9, 'Clear> ')
            keys('q', 'w', 'e', 'r', 'left', 'esc', 'o', 'k', 'ret')
            fragment(65, 9, 'Clear> ok')
            fragment(0, 10, 'Stop> ')
            keys('a', 'z', 'left', 'f3')
            line('PASS con_gets2')
            line('[Program exited] Status 0')
            ui.key('esc')
            print('PASS KTCC con_gets2', flags.strip() or 'inline', 'scan codes, callbacks and wrapped edits')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='ktcc-con-gets2-') as folder:
        check(Path(folder), args.bin_dir.resolve())
