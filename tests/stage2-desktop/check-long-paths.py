#!/usr/bin/env python3
"""Verify the native path budget and Files' full-length VFAT names in QEMU."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
fat_model = runpy.run_path(str(HERE.parent / 'stage2-fs/fat32_model.py'))
Fat32 = fat_model['Fat32']
Fat32Error = fat_model['Fat32Error']
volume_tools = runpy.run_path(str(HERE / 'check-volume.py'))
glyphs = volume_tools['desktop']['runtime']['glyph_line']


def check(work, bin_dir):
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest['/LONGPATH.BIN'] = ROOT / 'build/native-test/longpath.bin'
    parent = '/' + '/'.join(['A'+'a'*253]*16)
    moved = parent + '/QAYLOAD123.TXT'
    executable = parent + '/QAYLOAD123.BIN'
    qualified = '0:' + parent + '/QUALIFYY.TXT'
    deepest = parent + '/LASTDIRECTORYX'
    assert len(moved) == len(executable) == len(qualified) == len(deepest) == 4095
    script = work / 'long.shs'
    script.write_text(
        f'#SHS\ncp {moved} /SHABS.TXT\ncp {moved} {qualified}\n'
        f'cd {parent}\ncp QAYLOAD123.TXT /SHREL.TXT\n'
        f'cp QUALIFYY.TXT /SHVOL.TXT\nrun ./QAYLOAD123.BIN S\n'
        f'cp QAYLOAD123.TXT {moved}X\nmkdir {deepest}\ncd {deepest}\n'
        'cp ../QAYLOAD123.TXT /SHPAR.TXT\ncd /\n'
        'echo done > /SHDONE.OK\n', encoding='ascii')
    manifest['/LONG.SHS'] = script
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])

    def text(frame, value, x, y, fg, bg):
        expected = glyphs(value, bytes.fromhex(fg), bytes.fromhex(bg))
        width = len(value)*24
        start = 3*(y*1024+x)
        return all(frame[start+row*3072:start+row*3072+width] ==
                   expected[row*width:(row+1)*width] for row in range(16))

    def find_marker(wanted):
        try:
            volume = Fat32(disk.read_bytes())
            for entry in volume.root():
                if entry.name in (wanted, 'PATHLONG.ERR'):
                    return entry.name, volume.read('/'+entry.name)
        except Fat32Error:
            return None

    with volume_tools['machine'](work / 'guest', bin_dir, disk) as ui:
        def files_open():
            ui.click(34, 28)
            ui.click(34, 28)
            ui.wait('Files root', lambda frame: any(
                text(frame, '/', x, y, 'ade8f4', '182532')
                for x, y in ((204, 232), (332, 352), (332, 348))))

        def select(name):
            names = [entry.name for entry in Fat32(disk.read_bytes()).root()]
            index = names.index(name)
            for _ in range(index//11):
                ui.key('right')
            for _ in range(index%11):
                ui.key('down')

        files_open()
        select('LONGPATH.BIN')
        ui.key('f9')
        ui.key('ret')
        marker, result = ui.wait('long-path probe result',
                                 lambda _: find_marker('PATHLONG.OK'), timeout=70)
        if (marker, result) != ('PATHLONG.OK', b'Y'):
            raise ValueError(f'long-path probe stage {result!r} failed')
        marker, result = ui.wait('Run launches a 4095-byte executable path',
                                 lambda _: find_marker('RANLONG.OK'))
        if (marker, result) != ('RANLONG.OK', b'Y'):
            raise ValueError(f'long-path launch stage {result!r} failed')
        ui.key('esc')
        files_open()
        volume = Fat32(disk.read_bytes(), long_names=True)
        name = volume.resolve('/Z'+'雪'*250+'.TXT').alias
        assert volume.read(moved) == b'Long UTF-8 payload'
        select(name)
        ui.key('f3')
        ui.wait('Files previews a full-length UTF-8 name', lambda frame: any(
            text(frame, 'Long UTF-8 payload'[:16], x, y, 'e9edf2', '182532')
            for x, y in ((604, 260), (732, 380), (732, 376))))
        ui.key('esc')
        ui.key('esc')
        files_open()
        select('LONGPATH.BIN')
        ui.key('f9')
        ui.key('p')
        ui.key('ret')
        ui.wait('long-path file picker', lambda frame: any(
            text(frame, 'Open file', x, y, 'ffffff', '34465a')
            for x, y in ((200, 204), (328, 324), (328, 320))))
        select(name)
        ui.key('ret')
        marker, result = ui.wait('picker returns the complete UTF-8 path',
                                 lambda _: find_marker('PICKLONG.OK'))
        if (marker, result) != ('PICKLONG.OK', b'Y'):
            raise ValueError(f'long-path picker stage {result!r} failed')

        ui.key('esc')
        ui.click(854, 160)
        ui.click(854, 160)
        ui.wait('Shell prompt', lambda frame: any(
            text(frame, '0:/> ', x, y+16*row, 'e9edf2', '10171f')
            for x, y in ((204, 234), (332, 354), (332, 350)) for row in range(3)))
        for key in ('slash', *'long', 'dot', *'shs', 'ret'):
            ui.key(key)
        marker, _ = ui.wait('Shell runs the long-path script',
                            lambda _: find_marker('SHDONE.OK'))
        if marker != 'SHDONE.OK':
            raise ValueError('Shell long-path script failed')
        volume = Fat32(disk.read_bytes(), long_names=True)
        for name in ('/SHABS.TXT', '/SHREL.TXT', '/SHVOL.TXT', '/SHPAR.TXT'):
            if volume.read(name) != b'Long UTF-8 payload':
                raise ValueError(f'Shell returned the wrong contents in {name}')
        if volume.read('/SHRUN.OK') != b'Y':
            raise ValueError('Shell did not launch the long-path executable')
        if (moved + 'X').rsplit('/', 1)[1] in {entry.name for entry in volume.readdir(parent)}:
            raise ValueError('Shell accepted an overlong destination')
    print('PASS: 4095-byte paths, overlong rejection, file operations, Run, Shell, file picker and both directory formats')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-longpath.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
