#!/usr/bin/env python3
"""Compare original Screenshooter and EasyShot paths with their actual BMP, PNG and clipboard output."""
import argparse
from io import BytesIO
from pathlib import Path
import runpy
import tempfile

from PIL import Image
from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE/'check-setup.py'))
root = setup['ROOT']
builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
fat = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))
easy = runpy.run_path(str(HERE/'check-easyshot.py'))


def check(work, bin_dir):
    files = fixture_manifest(builder, root/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/SYS/SCRSHOOT', '/SYS/EASYSHOT', '/SYS/DEVELOP/CLIPVIEW',
                                       '/PROGRAMS/RUN.BIN', '/LIB/BOXLIB.K64', '/LIB/PROC_LIB.K64',
                                       '/LIB/UNICODE.K64', '/FONTS/CJK16.RAW')}
    marker = work/'keep'
    marker.write_bytes(b'original')
    manifest['/SHOT0001.BMP'] = marker
    disk = work/'screen.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])

    def read(name):
        return fat['Fat32'](disk.read_bytes(), long_names=True).read(name)

    def image(name, kind, size):
        with Image.open(BytesIO(read(name))) as result:
            assert result.format == kind and result.size == size, (name, result.size)
            return result.convert('RGB')

    with setup['machine'](work/'guest', bin_dir, disk, pcie=True, memory=256) as ui:
        def launch(path):
            ui.open_run()
            for ch in path:
                ui.key('shift-'+ch.lower() if ch.isupper() else {'/':'slash', ' ':'spc'}.get(ch,ch))
            ui.key('ret')
            ui.move(980,692)

        def locate(label, dy):
            return ui.wait(label, lambda f: next(((x,y) for x,y in ((192,224),(320,344),(320,340))
                if setup['MATCH'](f,x+24,y+dy,label,bytes.fromhex('ade8f4'),bytes.fromhex('182532'))),None))

        def text(label,dx=24,dy=36,ink='acbccd'):
            ui.wait(label, lambda f: setup['MATCH'](f,x+dx,y+dy,label,bytes.fromhex(ink),
                                                      bytes.fromhex('182532')),timeout=60)

        def direct_saved(_):
            try:
                return len(read('/SHOT0002.BMP')) == 54+1024*768*3
            except fat['Fat32Error']:
                return False

        launch('/sys/scrshoot DIRECT')
        ui.wait('direct capture',direct_saved,timeout=60)
        assert read('/SHOT0001.BMP') == b'original'
        image('/SHOT0002.BMP','BMP',(1024,768))
        launch('/sys/scrshoot')
        x,y = locate('Screenshooter',18)
        ui.key('down')
        ui.key('ret')
        text('Preview ready. Press F2 to save.')
        ui.key('f2')
        text('/SHOT0003.BMP')
        original = image('/SHOT0003.BMP','BMP',(1024,768))
        # Select in reverse order. Verify the taskbar, rightmost column
        # and last line, and compare against the same immutable snapshot.
        ui.click(x+24+255,y+62+191)
        ui.move(980,692)
        text('Click the opposite corner or press F6 to reset.')
        ui.click(x+24+31,y+62+101)
        ui.move(980,692)
        text('Selection ready. F2 saves, Ctrl+C copies, F6 resets.')
        ui.key('ctrl-c')
        text('Image copied to clipboard.')
        ui.key('f2')
        text('/SHOT0004.BMP')
        crop = image('/SHOT0004.BMP','BMP',(900,364))
        assert crop.tobytes() == original.crop((124,404,1024,768)).tobytes()
        ui.key('f6')
        text('Preview ready. Press F2 to save.')
        ui.key('f2')
        text('/SHOT0005.BMP')
        assert read('/SHOT0005.BMP') == read('/SHOT0003.BMP')
        ui.key('esc')
        print('PASS /SYS/SCRSHOOT DIRECT, occupied name, reversed corners, exact BMP crop and reset')

        launch('/sys/easyshot')
        ui.wait('Ready',easy['label']('Ready.'))
        ui.key('down')
        ui.key('ctrl-c')
        ui.wait('Copied',easy['label']('Image copied to clipboard.'))
        ui.key('ret')
        ui.wait('Saved',easy['label']('/EASY0001.PNG'),timeout=60)
        image('/EASY0001.PNG','PNG',(1024,768))
        ui.key('esc')
        print('PASS /SYS/EASYSHOT hidden capture to clipboard and PNG')

        launch('/sys/develop/clipview')
        x,y = locate('Clipboard Viewer',14)
        for i,(w,h) in enumerate(((900,364),(1024,768))):
            text(str(w*h*3+28),88,54+i*20,'e9edf2')
            text('Image',152,54+i*20,'e9edf2')
        ui.click(x+110,y+60)
        ui.move(980,692)
        text('Tab: Image / Hex   Esc: Back',24,37)
        # ClipView scales the crop into its 592 x 230 client area.
        w,h = 230*900//364,230
        left,top = x+24+(592-w)//2,y+57
        points = [(i,j) for j in (0,66,221,229) for i in (0,3,67,148,399,w-1)]
        expected = tuple(crop.getpixel((i*900//w,j*364//h)) for i,j in points)
        assert len(set(expected)) > 1
        ui.wait('clipboard crop pixels',lambda f: setup['DESKTOP']['pixels'](
            f,[(left+i,top+j) for i,j in points]) == expected)
        print('PASS image slot lengths, order and independently sampled ClipView preview')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-capture.',dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
