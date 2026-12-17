#!/usr/bin/env python3
"""Open a ZIP in KFar, extract a folder into the opposite panel, verify after shutdown."""
import argparse
from pathlib import Path
import runpy
import tempfile
import zipfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
editor = runpy.run_path(str(HERE / 'check-kfar-editor.py'))
ROOT, HW, UI = editor['ROOT'], editor['HW'], editor['UI']
Fat32 = editor['Fat32']


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    archive = art / 'SAMPLE.ZIP'
    text = 'KFar ZIP panel\r\n文件内容\r\n'.encode()
    data = bytes(range(256)) * 47
    with zipfile.ZipFile(archive, 'w') as z:
        # Omit explicit directory records to exercise the virtual folder list.
        z.writestr('DOCS/README.TXT', text)
        z.writestr('DOCS/SUB/DATA.BIN', data, compress_type=zipfile.ZIP_DEFLATED)
        z.writestr('DOCSET/SKIP.TXT', b'not selected')
    keep = art / 'keep.txt'
    keep.write_bytes(b'unchanged')
    manifest['/ZIPTEST/SAMPLE.ZIP'] = archive
    manifest['/ZIPTEST/SECOND.ZIP'] = archive
    protected = HERE / 'fixtures/unz-password.zip'
    manifest['/ZIPTEST/THIRD.ZIP'] = protected
    manifest['/000KFOUT/KEEP.TXT'] = keep
    nested = art / 'find.txt'
    nested.write_bytes(b'x' * 4095 + b' Needle!\r\n')
    manifest['/000KFOUT/NEST/FIND.TXT'] = nested
    disk = art / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, memory=256, serial=f'file:{serial}',
                       drives=[f'if=virtio,format=raw,file={disk}']):
        ui = UI['Desktop'](art)
        ui.wait('desktop', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def label(value, x, y, ink, background):
            glyph = HW['glyph_line'](value, bytes.fromhex(ink), bytes.fromhex(background))
            width = len(value)*8*3

            def matches(rgb):
                return all(rgb[start:start+width] == glyph[row*width:(row+1)*width]
                           for row in range(16) for start in [3*((y+row)*1024+x)])
            ui.wait(value, matches)

        editor['run_command'](ui, 'kfar /ziptest')
        label('Name', 148, 174, 'ffff00', '000080')
        ui.key('tab')
        ui.key('home')
        label('000KFOUT', 524, 196, '000000', '008080')
        ui.key('ret')
        label('0:/000KFOUT', 542, 157, '000000', '008080')
        ui.key('tab')
        ui.key('end')
        label('THIRD.ZIP', 124, 244, '000000', '008080')
        ui.key('ret')
        label('ZIP', 120, 158, '000000', '008080')
        ui.key('ctrl-a')
        ui.key('f5')
        label('Password', 240, 340, 'ade8f4', '263b4c')
        ui.key('x')
        label('*', 320, 340, 'ade8f4', '263b4c')
        ui.key('esc')
        ui.key('f5')
        ui.key('x')
        ui.key('ret')
        label('Wrong password', 240, 360, 'ade8f4', '263b4c')
        assert {e.name.upper() for e in Fat32(disk.read_bytes()).readdir('/000KFOUT')} == {'KEEP.TXT', 'NEST'}
        for key in 'pass':
            ui.key(key)
        label('****', 320, 340, 'ade8f4', '263b4c')
        ui.key('ret')
        label('Extracted to other panel.', 120, 561, 'ffff00', '000000')
        ui.key('esc')
        label('Name', 148, 174, 'ffff00', '000080')
        ui.key('tab')
        ui.key('alt-f7')
        label('File masks', 240, 286, 'ade8f4', '263b4c')
        ui.key('tab')
        for key in 'needle':
            ui.key(key)
        ui.key('f2')
        ui.key('f3')
        ui.key('ret')
        label('Found 1', 124, 160, 'ffff00', '000080')
        label('0:/000KFOUT/NEST/FIND.TXT', 124, 182, '000000', '008080')
        ui.key('f3')
        ui.key('esc')
        label('Found 1', 124, 160, 'ffff00', '000080')
        ui.key('ret')
        label('FIND.TXT', 524, 212, '000000', '008080')
        ui.key('backspace')
        label('0:/000KFOUT', 542, 157, '000000', '008080')
        ui.key('tab')
        ui.key('home')
        ui.key('alt-s')
        label('Search', 252, 528, 'ffff00', '008080')
        label('SAMPLE.ZIP', 124, 212, '000000', '008080')
        # Ctrl+Shift also cycles desktop layouts, so test Latin text first.
        ui.key('a')
        ui.key('z')  # no match, preserve the last valid prefix
        label('sa', 204, 544, '00ffff', '000000')
        ui.key('backspace')
        label('s', 204, 544, '00ffff', '000000')
        ui.key('ctrl-ret')
        label('SECOND.ZIP', 124, 228, '000000', '008080')
        ui.key('ctrl-shift-ret')
        label('SAMPLE.ZIP', 124, 212, '000000', '008080')
        ui.key('ret')
        label('ZIP', 120, 158, '000000', '008080')
        label('DOCS', 124, 196, '000000', '008080')
        ui.key('alt-d')
        label('Search', 252, 528, 'ffff00', '008080')
        ui.key('esc')
        ui.key('ret')
        label('SUB', 124, 196, '000000', '008080')
        ui.key('backspace')
        label('DOCS', 124, 196, '000000', '008080')
        ui.key('f5')
        label('Extract selected paths', 240, 300, 'ade8f4', '263b4c')
        ui.key('ret')
        label('Extracted to other panel.', 120, 561, 'ffff00', '000000')
        ui.key('esc')
        label('Name', 148, 174, 'ffff00', '000080')
        ui.key('f10')

    fs = Fat32(disk.read_bytes(), long_names=True)
    with zipfile.ZipFile(protected) as z:
        for info in z.infolist():
            path = '/000KFOUT/' + info.filename
            assert fs.read(path) == z.read(info, pwd=b'pass')
            year, month, day, hour, minute, sec = info.date_time
            modified = (year-1980) << 25 | month << 21 | day << 16 | hour << 11 | minute << 5 | sec//2
            assert fs.resolve(path).modified == modified
    assert fs.read('/000KFOUT/DOCS/README.TXT') == text
    assert fs.read('/000KFOUT/DOCS/SUB/DATA.BIN') == data
    assert fs.read('/000KFOUT/KEEP.TXT') == keep.read_bytes()
    assert fs.read('/ZIPTEST/SAMPLE.ZIP') == archive.read_bytes()
    assert not any(e.name.upper() == 'DOCSET' for e in fs.readdir('/000KFOUT'))
    print('PASS KFar quick find, Alt+F7 recursive text search and preview, ZIP dual-panel navigation, masked ZIP password, retry, timestamps, F5 stored and Deflate extraction, persisted FAT32 bytes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    if args.art_dir:
        check(args.art_dir.resolve(), args.bin_dir.resolve())
    else:
        with tempfile.TemporaryDirectory(prefix='k64-kfar-zip.') as tmp:
            check(Path(tmp), args.bin_dir.resolve())
