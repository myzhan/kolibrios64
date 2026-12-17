#!/usr/bin/env python3
"""Run the original driver selection and add-IOCTL demonstration under CMD."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
cmd = runpy.run_path(str(HERE / 'check-cmd.py'))
setup = cmd['setup']
INK, BG = bytes.fromhex('e9edf2'), bytes.fromhex('10171f')


def check(work, binary):
    work.mkdir(parents=True, exist_ok=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    source = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/CMD.BIN', '/AUTOEXEC.CMD',
             '/PROGRAMS/DRV_TEST.BIN', '/SYS/DRIVERS/asm_drv.sys', '/SYS/DRIVERS/c_drv.dll')
    source = {key.upper(): value for key, value in source.items()}
    files = {key: source[key.upper()] for key in paths}
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=files, include_roms=False)[0])
    with setup['machine'](work / 'guest', binary, disk) as ui:
        def lines(*labels):
            def matches(frame):
                return any(all(setup['MATCH'](frame, x, y+16*(row+i), text, INK, BG)
                               for i, text in enumerate(labels))
                           for x, y in ((204, 234), (332, 354))
                           for row in range(18-len(labels)))
            ui.wait(' / '.join(labels), matches, timeout=12)

        def command(line):
            for char in line:
                ui.key('shift-minus' if char == '_' else char)
            ui.key('ret')

        cmd['run'](ui, 'cmd')
        ui.move(850, 400)
        lines('CMD>>')
        for choice, driver in (('0', None), ('1', 'asm_drv'), ('2', '/sys/drivers/c_drv.dll'),
                               ('1', 'asm_drv')):
            command('cls')
            command('drv_test')
            lines('Which driver?', '1 - asm_drv.sys', '2 - c_drv.dll')
            ui.key(choice)
            if driver is None:
                lines('No driver selected!', 'CMD>>')
            else:
                lines(f"'{driver}' driver is load!", '43 + 532  = 575', 'True!', 'CMD>>')
        command('exit')
    print('PASS DRV_TEST selection, named SYS and explicit DLL loads, add IOCTL and repeated load')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    if args.art_dir:
        check(args.art_dir.resolve(), args.bin_dir.resolve())
    else:
        with tempfile.TemporaryDirectory(prefix='k64-drv-test.', dir='/tmp') as tmp:
            check(Path(tmp), args.bin_dir.resolve())
