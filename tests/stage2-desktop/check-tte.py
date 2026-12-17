#!/usr/bin/env python3
"""TinyTextEditor 0.0.5 editing, search, highlighter and on-disk saves."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
matches = runpy.run_path(str(HERE / 'check-mp3info.py'))['matches']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']


def text(f, x, y, message, color='cccccc'):
    return matches(f, 192 + 8*x, 180 + 16*y, message, bytes.fromhex(color), bytes(3))


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TTE.BIN')}
    sample = work / 'main.c'
    sample.write_bytes(b'int value = 42;\r\nfirst\r\nsecond\r\n')
    manifest['/MAIN.C'] = sample
    manifest['/LOCK.C'] = sample
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=('/MAIN.C',))[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def keys(*labels):
            for name in labels:
                ui.key(name)

        run(ui, 'tte /main.c')
        ui.wait('literal and file', lambda f: text(f, 12, 0, '42', 'ff55ff') and text(f, 0, 1, 'first'))
        ui.key('end')
        ui.wait('C keyword', lambda f: text(f, 0, 0, 'int', '55ff55'))
        keys('ctrl-f', 's', 'e', 'c')
        ui.wait('incremental search', lambda f: text(f, 0, 24, 'Search: sec') and text(f, 1, 0, 'ec', '5599ff'))
        keys('ret', 'ctrl-e', 'end')
        ui.wait('flip', lambda f: text(f, 0, 0, 'second') and text(f, 0, 1, 'first'))
        keys('ctrl-c', 'end', 'ret', 'ctrl-v', 'end', 'x', 'ctrl-s')
        final = b'int value = 42;\r\nsecond\r\nsecondx\r\nfirst\r\n'
        ui.wait('save', lambda f: text(f, 0, 24, f'{len(final)} bytes written to disk'))
        keys('ctrl-x', 'ctrl-q')
        ui.wait('unsaved changes', lambda f: text(f, 0, 24, 'Warning! File has unsaved changes.'))
        keys('ctrl-q', 'ctrl-q')
        run(ui, 'tte')
        ui.wait('welcome', lambda f: text(f, 29, 7, 'TinyTextEditor 0.0.5'))
        keys('a', 'tab', 'b', 'ctrl-s')
        ui.wait('save as', lambda f: text(f, 0, 24, 'Save as:'))
        keys('slash', 'n', 'dot', 't', 'x', 't', 'ret')
        ui.wait('new file', lambda f: text(f, 0, 24, '4 bytes written to disk'))
        keys('ctrl-z')
        run(ui, 'tte /lock.c')
        ui.wait('read-only file', lambda f: text(f, 0, 1, 'first'))
        keys('pgdn', 'z', 'ctrl-s')
        ui.wait('save denied', lambda f: text(f, 0, 24, 'Read-only file. Press F2 to save a copy.'))
        keys('f2', 'slash', 'm', 'dot', 'c', 'ret')
        ui.wait('save copy after page down', lambda f: text(
            f, 0, 24, f'{len(sample.read_bytes())+3} bytes written to disk'))
        keys('ctrl-q')
    fs = Fat32(disk.read_bytes())
    assert fs.read('/MAIN.C') == final
    assert fs.read('/LOCK.C') == sample.read_bytes()
    assert fs.read('/M.C') == sample.read_bytes() + b'z\r\n'
    assert fs.read('/N.TXT') == b'a\tb\n'
    print('PASS TTE syntax, incremental search, line edits, quit guard, CRLF, tabs, new file and read-only save-as')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tte-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
