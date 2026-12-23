#!/usr/bin/env python3
"""Exercise dual-panel Eolite context menus and F5/F6 transfers with a real FAT32 destination."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
editor = runpy.run_path(str(HERE / 'check-kfar-editor.py'))
ROOT, HW, UI = editor['ROOT'], editor['HW'], editor['UI']
matches = runpy.run_path(str(HERE / 'check-mp3info.py'))['matches']
TITLE, TEXT, PANEL = (bytes.fromhex(s) for s in ('ade8f4', 'e9edf2', '263b4c'))


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    files = {
        '/KFROM/KTREE/A.TXT': b'new data',
        '/KFROM/KTREE/B.TXT': b'large file' * 3100,
        '/KFROM/KSINGLE.TXT': b'extra file',
        '/KTREE/A.TXT': b'old data',
        '/KTREE/KEEP.TXT': b'destination only',
        '/KSINGLE.TXT': b'original',
        '/KNAME/SOURCE.TXT': b'move and copy under another name' * 1000,
        '/CANCEL.TXT': b'cancelled destination',
        '/NEW FILE.TXT': b'old copy',
        '/MOVED.TXT': b'old move',
    }
    for path, data in files.items():
        payload = art / path[1:].replace('/', '-')
        payload.write_bytes(data)
        manifest[path] = payload
    disk = art / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=list(files))[0])
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, memory=256, serial=f'file:{serial}',
                       drives=[f'if=virtio,format=raw,file={disk}']):
        ui = UI['Desktop'](art)
        ui.wait('desktop', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        editor['run_command'](ui, 'kfm2 /kfrom')

        pane = UI['kfm2_visible']

        def start(key, question):
            ui.key('ctrl-a')
            ui.key(key)
            ui.wait(question, lambda rgb: matches(rgb, 240, 300, question, TITLE, PANEL))
            ui.key('ret')

        def conflict(path, answer):
            ui.wait(path, lambda rgb: matches(rgb, 250, 306, '0:/'+path, TEXT, PANEL))
            ui.key(answer)

        def completed(rgb):
            # The modal worker's client covers the center of both panels.
            return pane(rgb) and rgb.count(PANEL) < 1500

        def right_click(x, y, label):
            ui.move(x, y)
            monitor = UI['runtime']['monitor']
            monitor(art, 'mouse_button 2')
            try:
                ui.wait('menu highlight', lambda rgb:
                        UI['pixels'](rgb, [(x + 205, y + 4)])[0] == (54, 86, 114))
            finally:
                monitor(art, 'mouse_button 0')
            ui.move(x + 180, y + 4)
            ui.wait(label + ' menu', lambda rgb:
                    matches(rgb, x + 12, y + 3, label, TEXT, bytes.fromhex('365672')))

        ui.wait('KFM2 panels', pane)
        # Copy KSINGLE.TXT in the left pane, then target the inactive pane.
        right_click(320, 262, 'Open')
        ui.click(335, 339)
        ui.wait('closed Copy menu', completed)
        right_click(620, 222, 'Open')
        ui.click(640, 343)
        ui.move(960, 650)
        ui.wait('Paste into right pane', lambda rgb:
                matches(rgb, 240, 300, 'Copy 1 clipboard item here?', TITLE, PANEL)
                and matches(rgb, 240, 345, 'KSINGLE.TXT', TEXT, PANEL))
        ui.key('esc')
        ui.wait('dismissed Paste', completed)
        right_click(320, 320, 'Paste')
        ui.key('esc')
        ui.wait('closed blank area menu', completed)
        start('f5', 'Copy to the other pane?')
        conflict('KTREE/A.TXT', 'r')
        conflict('KSINGLE.TXT', 's')
        ui.wait('Copy complete', completed)
        start('f6', 'Move to the other pane?')
        conflict('KTREE/A.TXT', 's')
        conflict('KTREE/B.TXT', 'r')
        conflict('KSINGLE.TXT', 'r')
        ui.wait('Move complete', completed)
        ui.key('esc')
        ui.wait('closed KFM2', lambda rgb: not pane(rgb))
        editor['run_command'](ui, 'kfm2 /kname')
        ui.wait('KFM2 source panel', pane)

        def named(key, filename, answer):
            ui.key('end')
            ui.key(key)
            question = ('Copy' if key == 'f5' else 'Move') + ' to the other pane?'
            ui.wait(question, lambda rgb: matches(rgb, 240, 300, question, TITLE, PANEL))
            for c in filename:
                ui.key({'.': 'dot', ' ': 'spc'}.get(c, c))
            ui.key('ret')
            conflict(filename, answer)
            ui.wait('named transfer complete', completed)

        named('f6', 'cancel.txt', 'esc')
        named('f5', 'new file.txt', 'r')
        named('f6', 'moved.txt', 'r')
        ui.key('esc')

    fs = editor['Fat32'](disk.read_bytes(), long_names=True)
    assert fs.read('/CANCEL.TXT') == files['/CANCEL.TXT']
    assert fs.read('/NEW FILE.TXT') == fs.read('/MOVED.TXT') == files['/KNAME/SOURCE.TXT']
    assert 'SOURCE.TXT' not in {entry.name.upper() for entry in fs.readdir('/KNAME')}
    for path in ('/KTREE/A.TXT', '/KTREE/B.TXT', '/KSINGLE.TXT'):
        assert fs.read(path) == files['/KFROM'+path]
    assert fs.read('/KTREE/KEEP.TXT') == files['/KTREE/KEEP.TXT']
    assert fs.read('/KFROM/KTREE/A.TXT') == files['/KFROM/KTREE/A.TXT']
    for folder, removed in (('/KFROM/KTREE', 'B.TXT'), ('/KFROM', 'KSINGLE.TXT')):
        assert removed not in {entry.name.upper() for entry in fs.readdir(folder)}
    print('PASS KFM2 cross-pane context menus, F5 and F6 selection, merge, skip, replace, named copy/move and cancel')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    if args.art_dir:
        check(args.art_dir.resolve(), args.bin_dir.resolve())
    else:
        with tempfile.TemporaryDirectory(prefix='k64-kfm2.') as tmp:
            check(Path(tmp), args.bin_dir.resolve())
