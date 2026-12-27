#!/usr/bin/env python3
"""Compile the KTCC clayer dialog sample and exercise both native pickers."""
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


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             '/SYS/File Managers/OPENDIAL', '/SYS/COLRDIAL', '/LIB/PROC_LIB.K64', '/LIB/SORT.K64')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in paths}
    manifest['/D.C'] = files['/KOLIBRIOS/DEVELOP/TCC/SAMPLES/CLAYER/DIALOG.C']
    manifest['/P.C'] = HERE / 'ktcc-dialog.c'
    manifest['/SYS/Z.TXT'] = manifest['/TEST/OTHER.BIN'] = manifest['/D.C']
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)

        def finish(*texts):
            for text in texts:
                line(text)
            line('[Program exited] Status 0')
            ui.key('esc')

        def picker(title):
            ui.wait(title, lambda frame: any(setup['RUNTIME']['caption_at'](frame, title, x, y)
                                             for x, y in ((200, 204), (328, 324), (328, 320))))

        def color():
            ui.wait('ColorDialog', lambda frame:
                    setup['DESKTOP']['pixels'](frame, [(215, 204)]) == ((255, 0, 0),))

        for stem in ('d', 'p'):
            run(f'tcc -Werror -o /{stem}.bin /{stem}.c')
            finish(f'TCC: /{stem}.bin')

        run('term --exec /d.bin')
        picker('Open file')
        ui.key('end')
        ui.key('kp_enter')
        color()
        ui.key('tab')
        for key in '12abff':
            ui.key(key)
        ui.key('ret')
        finish("File selected '/sys/Z.TXT'", 'Color selected: #12ABFF', 'Red:18 Green:171 Blue:255')

        run('term --exec /d.bin')
        picker('Open file')
        ui.key('esc')
        color()
        ui.key('esc')
        finish('No file selected!', 'No color selected!')
        print('PASS guest KTCC OpenDialog and ColorDialog, RGB channels and cancellation')

        run('term --exec /p.bin')
        picker('Save file')
        ui.key('ret')
        picker('Choose folder')
        ui.key('f4')
        picker('Open file')
        ui.key('esc')
        finish('Dialog reuse OK')
    volume = setup['FAT'](disk.read_bytes(), long_names=True)
    assert [e.name.upper() for e in volume.readdir('/TEST')] == ['OTHER.BIN']
    print('PASS KTCC Save As, extension, folder selection and record reuse without a file write')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktdialog.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
