#!/usr/bin/env python3
"""Exercise the original KSF glyph data through FontsLib and BoxLib."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE/'check-setup.py'))
root = setup['ROOT']
run = setup['AC97SND']['run_command']
palette = (bytes.fromhex('1e1eff'), bytes.fromhex('ffffff'))


def area(frame, x, y, width, height):
    start = ((y+54)*1024+x+50)*3
    return b''.join(frame[i:i+width*3] for i in range(start, start+3072*height, 3072))


def check(work, bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root/'user/desktop-manifest.json')
    names = ['/PROGRAMS/RUN.BIN', '/PROGRAMS/FONT_EX.BIN', '/LIB/FONTS_LIB.K64', '/LIB/BOXLIB.K64']
    manifest = {name: files[name] for name in names}
    font = Path(files['/SYS/FONTS/FONT01.KSF'])
    data = font.read_bytes()
    magic, size, offset, sentinel = struct.unpack_from('<4sIII', data)
    assert (magic, size, offset, sentinel) == (b'kf01', (8<<16)+16, 40, 0xffffffff)
    raw = (root/'user/fontslib/font_8x16.fon').read_bytes()
    assert data[offset:] == raw and len(raw) == 4096
    # Skip a truncated sheet, a bogus offset and an incompatible size.
    for i, test in enumerate((data[:-1], data[:8]+b'\xff'*4+data[12:],
                              data[:4]+bytes(4)+data[8:])):
        bad = work/f'bad{i}'
        bad.write_bytes(test)
        manifest[f'/SYS/FONTS/{i}.KSF'] = bad
    manifest['/SYS/FONTS/RENAMED FONT.KsF'] = font
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])

    def pixels(text):
        return b''.join(palette[(raw[ch*16+y]>>x)&1]
                        for y in range(16) for ch in text for x in reversed(range(8)))

    with setup['machine'](work/'guest', bin_dir, disk) as ui:
        run(ui, 'font_ex')
        ui.move(940, 700)
        def preview(s):
            expected = pixels(s)
            ui.wait('KSF '+repr(s), lambda f: area(f,20,40,len(s)*8,16) == expected)
        preview('Пример использования библиотеки шрифтов fonts_lib.obj'.encode('cp866'))
        ui.key('ctrl-a')
        ui.key('a')
        ui.key('b')
        preview(b'ab ')
        ui.click(50+177,54+10)
        ui.move(940, 700)
        ui.key('c')
        preview(b'cab')
        ui.key('f2')
        for half in range(2):
            expected = b''.join(pixels(range(i,i+16)) for i in range(128*half,128*half+128,16))
            ui.wait('glyph atlas '+str(half), lambda f:
                    area(f,20+144*half,40,128,128) == expected)
        ui.key('f2')
        preview(b'cab')
        ui.key('esc')
    print('PASS KSF validation, CP866 preview, BoxLib editing, all 256 glyphs')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fontslib.') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
