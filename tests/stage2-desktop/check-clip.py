#!/usr/bin/env python3
"""Exercise @clip, original IPC test, daemon replacement and two GUI clients."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE / 'check-setup.py'))
root = setup['ROOT']
fat = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))
font = (root / 'kernel/desktop/assets/classic-font.raw').read_bytes()


def line(x, y, text):
    def visible(rgb):
        for i, ch in enumerate(text.encode()):
            for row in range(9):
                p = ((124+y+row)*1024+100+x+6*i)*3
                bits = font[ch*9+row]
                for col in range(6):
                    expected = 0 if bits & (1 << col) else 255
                    if rgb[p+col*3] != expected:
                        return False
        return True
    return visible


def run(ui, command):
    ui.key('meta_l-r')
    ui.wait('Run', lambda frame: any(setup['MATCH'](frame, x, y, 'Open a program',
                                                    bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
                                      for x, y in ((214, 252), (342, 372))))
    for c in command:
        ui.key({'@':'shift-2', '/':'slash', '.':'dot'}.get(c, c))
    ui.key('ret')


def check(work, bin_dir):
    builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    names = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/@CLIP.BIN', '/SYS/@CLIP', '/PROGRAMS/CLIPTEST.BIN',
             '/PROGRAMS/TEST2.BIN', '/PROGRAMS/BOARD.BIN')
    disk = work / 'desktop.img'
    manifest = {path: files[path] for path in names}
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work/'guest', bin_dir, disk) as ui:
        def saved(_):
            try:
                log = fat['Fat32'](disk.read_bytes()).read('/BOARDLOG.TXT')
            except (fat['Fat32Error'], OSError):
                return None
            return log if b'test complete!' in log or b'error!' in log else None

        def state(text):
            ui.wait(text, line(10, 100, text))

        def contents(text):
            ui.wait('entry ' + text, line(13, 74, text))

        run(ui, '/sys/@clip')
        run(ui, 'cliptest')
        run(ui, 'board')
        log = ui.wait('clipboard diagnostics', saved)
        assert b'mega buf read: 100000 bytes verified' in log and b'test complete!' in log, log[-800:]
        ui.key('esc')
        print('PASS @clip 100000-byte transfer, bounds and delete')
        run(ui, 'test2')
        state('@clip ready')
        for c in 'abc':
            ui.key(c)
        contents('abc')
        ui.click(125, 170)
        state('Copied')
        ui.key('0')
        ui.wait('format zero', line(200, 20, '00'))
        ui.key('d')
        ui.click(125, 170)
        state('Copied')
        run(ui, 'test2')
        state('@clip ready')
        ui.click(196, 170)
        state('Pasted')
        contents('abc')
        ui.key('0')
        ui.click(196, 170)
        contents('abcd')
        ui.key('9')
        ui.click(196, 170)
        state('Empty or unavailable')
        contents('abcd')
        ui.key('2')
        ui.click(196, 170)
        contents('Cthulhu Fhtagn')
        ui.key('esc')
        contents('abcd')
        ui.key('ctrl-alt-v')
        contents('abcdabc')
        # Run has no @clip client code. Check both native history paste
        # and direct delivery from the registered daemon.
        for shortcut in ('ctrl-v', 'ctrl-alt-v'):
            ui.key('meta_l-r')
            ui.wait('open Run for '+shortcut, lambda f: any(setup['MATCH'](
                f, x, y, 'Open a program', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
                for x, y in ((214, 252), (342, 372))))
            ui.key(shortcut)
            ui.wait('format 1 text via '+shortcut, lambda f: any(setup['MATCH'](
                f, x, y, 'abc', bytes.fromhex('e9edf2'), bytes.fromhex('263b4c'))
                for x, y in ((216, 325), (344, 445))))
            ui.key('esc')
        run(ui, '/programs/@clip.bin')
        ui.key('1')
        ui.click(196, 170)
        state('Empty or unavailable')
        ui.click(125, 170)
        state('Copied')
        ui.key('backspace')
        ui.click(196, 170)
        contents('abcdabc')
        ui.key('esc')
    print('PASS @clip GUI exchange, formats 0/1/2/9, hotkey and daemon replacement')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=root/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-clip.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
