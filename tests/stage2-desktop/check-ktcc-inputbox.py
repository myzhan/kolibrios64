#!/usr/bin/env python3
"""Compile and run the seven-argument InputBox C interface in a dual-core VM."""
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
caption = setup['RUNTIME']['caption_at']
pixels = setup['DESKTOP']['pixels']


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', '/LIB/INPUTBOX.K64')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in paths}
    manifest['/I.C'] = HERE / 'ktcc-inputbox.c'
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        run('tcc -Werror -o /i.bin /i.c')
        line('TCC: /i.bin')
        line('[Program exited] Status 0')
        ui.key('esc')

        def dialog(title, x=384, y=327):
            ui.wait(title, lambda f: caption(f, title, x + 8, y + 4) and
                    pixels(f, [(x + 114, y + 86), (x + 185, y + 86)]) ==
                    ((159, 186, 210), (185, 201, 216)))

        run('/i.bin')
        dialog('Edit', 129, 113)
        ui.wait('modal redraw callback', lambda f: pixels(f, [(108, 102)]) == ((226, 151, 15),))
        for key in ('a', 'b', 'left', 'x', 'ret'):
            ui.key(key)
        dialog('Cancel')
        ui.key('q')
        ui.key('esc')
        dialog('Maximum')
        ui.click(525, 423)
        ui.move(900, 610)
        dialog('Overflow')
        ui.key('ret')
        dialog('Byte')
        ui.key('ret')
        ui.wait('all InputBox values checked', lambda f: caption(f, 'InputBox OK', 108, 74))
        ui.click(403, 80)
        ui.wait('parent closed', lambda f: not caption(f, 'InputBox OK', 108, 74))
    print('PASS KTCC InputBox redraw, edit, UTF-8 cancel, 64-bit maximum, overflow and short buffer')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktinput.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
