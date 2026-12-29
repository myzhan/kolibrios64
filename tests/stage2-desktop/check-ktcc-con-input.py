#!/usr/bin/env python3
"""Test console_coff application cursor mode with actual guest key events."""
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

# Keep the writer and reader in separate C translation units. The mode has
# to survive fragmentation across both conio and stdio output calls.
WRITER = r'''
#include <conio.h>
void cursor_mode(int enable)
{
    if(enable) {
        con_write_string("\033[?",3);
        con_printf("%dh",1);
    } else {
        fwrite("\033[?1",1,4,stdout);
        con_write_asciiz("l");
    }
}
'''


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             SDK + 'LIB/LIBCONSOLE.A', SDK + 'LIB/LIBC.A')
    manifest = {p: f for p, f in files.items() if p.startswith(SDK + 'INCLUDE/') or p in paths}
    manifest['/K.C'] = HERE / 'ktcc-con-input.c'
    manifest['/W.C'] = work / 'writer.c'
    manifest['/W.C'].write_text(WRITER)
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        for stem, defines, libs in [('i', '', ''), ('a', '-DK64_CONSOLE_EXTERNAL ', ' -lconsole -lc')]:
            run(f'tcc -Werror {defines}-o /{stem}.bin /k.c /w.c{libs}')
            line(f'TCC: /{stem}.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            run(f'term --exec /{stem}.bin')
            for prompt, keys in (
                    ('Normal arrows', ('up', 'end')),
                    ('Application arrows', ('up', 'down', 'right', 'left', 'home', 'end')),
                    ('Other keys', ('f1', 'f5', 'f12', 'pgup', 'delete', 'q', 'left', 'right')),
                    ('Still application', ('left',)), ('Normal again', ('left',)), ('Boundary', ('right',))):
                line(prompt)
                for key in keys:
                    ui.key(key)
            line('PASS console input')
            line('[Program exited] Status 0')
            ui.key('esc')
            fs = setup['FAT'](disk.read_bytes(), long_names=True)
            assert fs.read('/PRIVATE.TXT') == b'\033[?1l'
            print('PASS KTCC', libs.strip() or 'inline', 'CSI/SS3, editing keys and fragmented mode changes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='ktcc-con-input-') as folder:
        check(Path(folder), args.bin_dir.resolve())
