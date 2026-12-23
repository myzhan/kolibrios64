#!/usr/bin/env python3
"""Check MFAR's two panel states and real FAT32 operations."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
tools = runpy.run_path(str(HERE/'check-cmm-tools.py'))
icons = runpy.run_path(str(HERE/'check-desktop-icons.py'))
setup = tools['setup']
ROOT = setup['ROOT']


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in (
        '/PROGRAMS/RUN.BIN', '/PROGRAMS/MFAR.BIN', '/PROGRAMS/CALCPLUS.BIN')}
    data = work/'source'
    data.write_bytes(bytes(range(256))*19+b'FAR')
    manifest.update({'/SYS/A.TXT': data, '/SYS/Z.ASM': data})
    disk = work/'test.img'
    manifest.update({f'/PROGRAMS/P{i:02}.TXT': data for i in range(16)})
    disk.write_bytes(builder['build_image'](
        40, manifest, include_roms=False, writable_paths=('/SYS/A.TXT', '/SYS/Z.ASM'))[0])
    with setup['machine'](work/'guest', bin_dir, disk) as ui:
        def text(x, y, title, color='c0c0c0'):
            ui.wait(title, lambda f: icons['lettering'](f, 90+x, 69+y, title, bytes.fromhex(color)))

        def keys(*codes):
            for code in codes:
                ui.key(code)

        def confirm(label):
            text(61, 80, label, '000000')
            keys('ret')
            text(6, 210, 'Done')

        tools['launch'](ui, 'mfar')
        text(6, 210, '/SYS')
        text(12, 12, 'x', 'ffff00')
        text(12, 30, 'Z.ASM', 'ff0000')
        text(12, 39, 'A.TXT', '00ffff')
        keys('ctrl-f3')
        text(12, 12, 'n', 'ffff00')
        text(12, 30, 'A.TXT', '00ffff')
        keys('down', 'f5')
        text(62, 111, '/A.TXT', 'ffffff')
        keys('esc', 'ctrl-f4')
        text(12, 12, 'x', 'ffff00')
        text(12, 192, 'A.TXT', '00ffff')
        keys('f5')
        confirm('Copy')
        keys('f5', 'ret')
        text(6, 210, 'Already exists')
        keys('tab', 'end')
        text(252, 192, 'A.TXT', '00ffff')
        keys('f7', 'd', 's', 't')
        confirm('MkFold')
        keys('end', 'f6', 'ctrl-a', 'slash', 'd', 's', 't', 'slash', 'b', 'dot', 't', 'x', 't')
        confirm('RenMov')
        keys('home', 'ret')
        text(6, 210, '/DST')
        keys('end', 'f8', 'esc')
        text(252, 192, 'B.TXT', '00ffff')
        keys('tab', 'home', 'down', 'f5')
        confirm('Copy')
        keys('tab', 'home', 'down')
        text(252, 192, 'Z.ASM', '00ffff')
        keys('f8')
        confirm('Delete')
        keys('backspace', 'home', 'down', 'ret')
        text(6, 210, '/PROGRAMS')
        keys('right')
        text(330, 21, 'P14.TXT', '00ffff')
        text(252, 192, 'P14.TXT', '00ffff')
        keys('left', 'down')
        text(252, 192, 'CALCPLUS.BIN', '00ffff')
        keys('ret')
        tools['label'](ui, 'Calculator+', 340, 358, 'ade8f4', '182532')
        keys('esc', 'f10')
        ui.wait('MFAR closed', lambda f: not icons['lettering'](f, 102, 81, 'x', bytes.fromhex('ffff00')))
    volume = setup['FAT'](disk.read_bytes())
    assert volume.read('/DST/B.TXT') == data.read_bytes()
    assert volume.read('/SYS/A.TXT') == volume.read('/SYS/Z.ASM') == data.read_bytes()
    assert 'A.TXT' not in {entry.name for entry in volume.readdir('/')}
    assert 'Z.ASM' not in {entry.name for entry in volume.readdir('/DST')}
    print('PASS MFAR panels, sorting, copy, collision, mkdir, move, delete, column navigation and native launch')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-mfar-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
