#!/usr/bin/env python3
"""Exercise the dynamically loaded PROC_LIB.K64 open, save, choose folder and color dialogs."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/DIALOG.BIN',
             '/SYS/File Managers/OPENDIAL', '/SYS/COLRDIAL', '/LIB/PROC_LIB.K64', '/LIB/SORT.K64')
    manifest = {p: files[p] for p in paths}
    src = work / 'example'
    src.write_bytes(b'example')
    manifest.update({'/SYS/Z.TXT': src, '/NEST/child/item.txt': src,
                     '/TEST/OTHER.BIN': src, '/TEST/Example File.txt': src})
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def run(args, program='dialog'):
            ui.click(32, 754)
            ui.click(100, 699)
            for ch in (program + ' ' + args).strip():
                ui.key({'"': 'shift-apostrophe', ' ': 'spc', '/': 'slash', '.': 'dot'}.get(ch, ch))
            ui.key('ret')

        def line(text):
            glyphs = HW['runtime']['glyph_line'](text, bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))
            width = len(text)*24

            def visible(frame):
                for x, y in ((204, 234), (332, 354), (332, 350)):
                    for i in range(17):
                        at = ((y+16*i)*1024+x)*3
                        if all(frame[at+3072*r:at+3072*r+width] == glyphs[r*width:(r+1)*width]
                               for r in range(16)):
                            return True
                return False
            ui.wait(text, visible)

        def picker(title):
            ui.wait(title, lambda f: any(HW['runtime']['caption_at'](f, title, x, y)
                                        for x, y in ((200, 204), (328, 324), (328, 320))))

        def color():
            ui.wait('ColorDialog', lambda f: f[(204*1024+215)*3:(204*1024+216)*3] == b'\xff\0\0')

        def finish(*texts):
            for text in texts:
                line(text)
            line('[Program exited] Status 0')
            ui.key('esc')

        run('')
        picker('Open file')
        ui.key('esc')
        color()
        ui.click(215, 204)
        ui.key('ret')
        finish('No file selected!', 'Color selected: #FF0000', 'Red:255 Green:0 Blue:0')

        run('open /test txt')
        picker('Open file')
        ui.key('kp_enter')
        finish("File selected '/test/Example File.txt'")

        run('save /test one.dat txt')
        picker('Save file')
        ui.key('ret')
        finish("File selected '/test/one.txt'")

        run('save /nest one.dat txt')
        picker('Save file')
        for key in ('n', 'e', 'w', 'tab', 'ret', 'tab', 'kp_enter'):
            ui.key(key)
        finish("File selected '/nest/child/new'")

        run('folder /test')
        picker('Choose folder')
        ui.key('f4')
        finish("File selected '/test'")

        run('color 12abff')
        color()
        ui.key('ret')
        finish('Color selected: #12ABFF', 'Red:18 Green:171 Blue:255')

        run('color')
        color()
        ui.key('esc')
        finish('No color selected!')

        run('', '"/sys/file managers/opendial"')
        picker('Open file')
        text = runpy.run_path(str(HERE / 'check-runod.py'))['text']

        def heading(path):
            matches = [text(path, x+12, y+8, 'ade8f4') for x, y in ((192, 224), (320, 344))]
            ui.wait(path, lambda f: any(match(f) for match in matches))

        heading('/sys')
        ui.key('end')
        ui.key('kp_enter')
        heading('/sys/Z.TXT')
        ui.key('backspace')
        heading('/sys')
        ui.key('esc')
    fs = Fat32(disk.read_bytes(), long_names=True)
    assert len(fs.readdir('/TEST')) == 2  # Save As returns a name only.
    print('PASS PROC_LIB.K64, ktcc sample, filtered open, save draft, folder, RGB and standalone preview')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-dialog-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
