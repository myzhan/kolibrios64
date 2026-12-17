#!/usr/bin/env python3
"""Save changes in KFar and inspect the native program image in MTDBG."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
UI = runpy.run_path(str(HERE / 'demo-session.py'))
run_command = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
ROOT = HW['REPO']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    source = art / 'sample.txt'
    source.write_bytes('hello\r\n世界\r\n'.encode())
    name = '/EDIT/SAMPLE.TXT'
    manifest[name] = source
    wide = art / 'wide.txt'
    wide.write_bytes(b'\xfe\xff'+'wide text\r\nnext'.encode('utf-16be'))
    manifest['/EDIT/WIDE.TXT'] = wide
    settings = '/SETTINGS/KFAR.INI'
    ini = art / 'kfar.ini'
    config = (Path(manifest[settings]).read_bytes()
              .replace(b'EOLStyle=Unix', b'EOLStyle=DOS')
              .replace(b'RightSortMode=0', b'RightSortMode=99')
              .replace(b'Shortcut0=/rd/1', b'Shortcut0=/rd/1\nShortcut1=/EDIT/\nShortcut9=/MISSING\n; preserve this line'))
    config = (config.replace(b'[Associations]', b'[Associations]\nbin=/PROGRAMS/MTDBG.BIN; Gone, Inspect')
              .replace(b'[Menu]', b'[Menu]\nInspect=&Inspect,/PROGRAMS/MTDBG.BIN')
              .replace(b'Shortcut1=/EDIT/', b'Shortcut1=/EDIT/\nShortcut2=/TARGET'))
    manifest['/TARGET/APP.BIN'] = manifest['/PROGRAMS/KFAR.BIN']
    ini.write_bytes(config)
    manifest[settings] = ini
    disk = art / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=[name, settings])[0])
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

        run_command(ui, 'kfar /edit')
        label('Name', 148, 174, 'ffff00', '000080')
        label('Name', 311, 174, 'ffff00', '000080')
        ui.key('ctrl_r-9')
        label('Shortcut folder is unavailable.', 120, 561, 'ffff00', '000000')
        ui.key('ctrl_r-0')
        label('/', 142, 157, '000000', '008080')
        ui.key('ctrl_r-1')
        label('/EDIT', 142, 157, '000000', '008080')
        ui.key('alt-f9')
        label('Name', 36, 42, 'ffff00', '000080')
        ui.key('alt-f9')
        label('Name', 148, 174, 'ffff00', '000080')
        ui.key('ctrl-1')
        label('Name', 248, 174, 'ffff00', '000080')
        label('Name', 372, 174, 'ffff00', '000080')
        ui.key('ctrl-2')
        label('Name', 311, 174, 'ffff00', '000080')
        ui.key('ctrl-4')
        label('Size', 428, 174, 'ffff00', '000080')
        ui.key('ctrl-3')
        label('Time', 436, 174, 'ffff00', '000080')
        label('Name', 148, 174, 'ffff00', '000080')
        ui.key('down')
        ui.key('f3')
        label('UTF-8', 824, 157, '000000', '008080')
        ui.key('f8')
        label('CP1251', 824, 157, '000000', '008080')
        ui.key('f8')
        label('CP866', 824, 157, '000000', '008080')
        ui.key('shift-f8')
        label('Encoding tables', 240, 290, 'ade8f4', '263b4c')
        ui.key('t')
        label('UTF-8', 824, 157, '000000', '008080')
        ui.key('f7')
        label('Find text', 240, 298, 'ade8f4', '263b4c')
        ui.key('l')
        ui.key('ret')
        label('l', 120, 178, '00ffff', '000080')
        label('lo', 128, 178, '00ffff', '000000')
        ui.key('shift-f7')
        label('o', 128, 178, '00ffff', '000000')
        ui.key('f4')
        label('6C', 264, 178, '00ffff', '000080')
        ui.key('shift-f7')
        label('Text not found.', 120, 576, 'ffff00', '000000')
        ui.key('esc')
        label('Name', 148, 174, 'ffff00', '000080')
        ui.key('f4')
        label('Insert', 816, 157, '000000', '008080')
        # Reuse the F3 viewer query, then find uppercase text in the gap buffer.
        ui.key('shift-f7')
        ui.wait('editor first l', lambda rgb: UI['pixels'](rgb, [(136, 178), (138, 178)]) ==
                ((255, 255, 0), (0, 0, 128)))
        ui.key('home')
        ui.key('f7')
        label('F2 [x] Case sensitive', 240, 360, 'e9edf2', '263b4c')
        ui.key('f2')
        label('F2 [ ] Case sensitive', 240, 360, 'e9edf2', '263b4c')
        for key in ('shift-e', 'shift-l', 'shift-l', 'ret'):
            ui.key(key)
        label('ll', 136, 178, '00ffff', '000080')
        ui.key('end')
        ui.key('x')
        ui.key('ret')
        ui.key('y')
        ui.key('home')
        ui.key('shift-end')
        label('y', 120, 194, '00ffff', '000080')
        ui.key('ctrl-x')
        ui.wait('selection removed', lambda rgb: UI['pixels'](rgb, [(120, 194), (124, 194)]) ==
                ((255, 255, 0), (0, 0, 0)))
        ui.key('ctrl-v')
        label('y', 120, 194, '00ffff', '000000')
        ui.key('f12')
        label('Screens', 240, 286, 'ade8f4', '263b4c')
        label('Editor *', 272, 326, '000000', '008080')
        ui.key('0')
        label('Name', 148, 174, 'ffff00', '000080')
        ui.click(900, 144)
        label('File modified. Save before closing?', 240, 310, 'ade8f4', '263b4c')
        ui.key('esc')
        ui.key('f12')
        ui.key('0')
        label('Name', 148, 174, 'ffff00', '000080')
        ui.key('down')
        ui.key('f3')
        label('UTF-16BE', 824, 157, '000000', '008080')
        ui.key('f12')
        label('Editor *', 272, 326, 'ade8f4', '263b4c')
        label('Viewer', 272, 344, '000000', '008080')
        ui.key('1')
        label('Insert', 816, 157, '000000', '008080')
        ui.key('f12')
        ui.key('end')
        ui.key('ret')
        label('wide text', 120, 178, '00ffff', '000000')
        ui.key('esc')
        label('Insert', 816, 157, '000000', '008080')
        ui.key('f2')
        label('Saved.', 120, 576, 'ffff00', '000000')
        # Verify the actual restored text, including both double-cell glyphs.
        tiles = (ROOT / 'user/charsets/fonts/CJK16.RAW').read_bytes()
        points, expected = [], []
        for i, letter in enumerate('世界'):
            offset = (ord(letter)-0x3000)*32
            for y in range(16):
                row = int.from_bytes(tiles[offset+2*y:offset+2*y+2], 'big')
                for x in range(16):
                    points.append((120+16*i+x, 210+y))
                    expected.append((0,255,255) if row & (0x8000>>x) else (0,0,0))
        ui.wait('F12 restored full-width editor glyphs',
                lambda rgb: UI['pixels'](rgb, points) == tuple(expected))
        ui.key('esc')
        label('Name', 148, 174, 'ffff00', '000080')
        ui.key('f3')
        label('UTF-16BE', 824, 157, '000000', '008080')
        label('wide text', 120, 178, '00ffff', '000000')
        ui.key('f7')
        for key in ('n', 'e', 'x', 't', 'ret'):
            ui.key(key)
        label('next', 120, 178, '00ffff', '000080')
        ui.key('esc')
        label('Name', 148, 174, 'ffff00', '000080')
        ui.key('shift-f5')
        label('Copy under a new name in this folder', 240, 300, 'ade8f4', '263b4c')
        ui.key('ret')
        label('Destination already exists.', 120, 561, 'ffff00', '000000')
        ui.key('shift-f5')
        for k in ('d', 'u', 'p', 'dot', 't', 'x', 't', 'ret'):
            ui.key(k)
        label('Done. 1 of 1 completed.', 120, 561, 'ffff00', '000000')
        ui.key('ctrl-f4')
        label('x', 124, 174, 'ffff00', '000080')
        ui.key('tab')
        ui.key('ctrl-4')
        ui.key('ctrl-f6')
        ui.key('f10')
        run_command(ui, 'kfar /edit')
        label('Time', 436, 174, 'ffff00', '000080')
        label('x', 124, 174, 'ffff00', '000080')
        label('Size', 828, 174, 'ffff00', '000080')
        label('s', 524, 174, 'ffff00', '000080')
        ui.key('ctrl_r-2')
        label('/TARGET', 142, 157, '000000', '008080')
        ui.key('down')
        # QEMU calls the PC application key (E0 5D) 'compose'.
        ui.key('compose')
        label('Inspect', 244, 310, '000000', '008080')
        ui.key('esc')
        ui.key('shift-f10')
        ui.key('i')
        label('CODE   BASE 0000000100400000', 64, 88, 'ec9300', '1d272f')
    assert Fat32(disk.read_bytes()).read(settings) == (config
        .replace(b'LeftViewMode=2', b'LeftViewMode=3')
        .replace(b'RightViewMode=2', b'RightViewMode=4')
        .replace(b'LeftSortMode=0', b'LeftSortMode=2')
        .replace(b'RightSortMode=99', b'RightSortMode=6'))
    assert Fat32(disk.read_bytes()).read('/EDIT/DUP.TXT') == wide.read_bytes()
    assert Fat32(disk.read_bytes()).read(name) == 'hellox\r\ny\r\n世界\r\n'.encode()
    print('PASS KFar INI actions and restart, right Ctrl shortcuts, four panel layouts, selection and clipboard, F12 screen switching, F8 encodings and UTF-16, F7 text/hex find and Shift+F7 next, F4 shared search and F2 persistent save with UTF-8 and CRLF, MTDBG native header')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    if args.art_dir:
        check(args.art_dir.resolve(), args.bin_dir.resolve())
    else:
        with tempfile.TemporaryDirectory(prefix='k64-kfar.') as tmp:
            check(Path(tmp), args.bin_dir.resolve())
