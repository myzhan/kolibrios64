#!/usr/bin/env python3
"""Exercise LibINI 0.9 in a native process, including on-disk byte preservation."""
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
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/INI.BIN', '/LIB/LIBINI.K64', '/PROGRAMS/TERM.BIN')}
    # The first CRLF crosses the read cache boundary. Preserve the BOM,
    # comments and whitespace around an existing value on replacement.
    prefix = b'\xef\xbb\xbf;' + b'x'*1019 + b'\r\n'
    section = b'[a]\r\nk  =  old \t\r\ns=RCtrl+Shift+Insert\r\n'
    tail = b'[b]\r\nx=1\r\n[c]\r\n# final'
    (work / 'cfg').write_bytes(prefix + section + tail)
    (work / 'bad').write_bytes(b'[a]\nx=\0bad\n')
    manifest['/A'] = work / 'cfg'
    manifest['/B'] = work / 'bad'
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=('/A', '/B'))[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def run(args):
            ui.click(32, 754)
            ui.click(100, 699)
            for ch in 'ini ' + args:
                ui.key({' ': 'spc', '/': 'slash', '-': 'minus', ',': 'comma'}.get(ch, ch))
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

        def command(args, *lines, status=0):
            run(args)
            for expected in lines:
                line(expected)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        command('list /a', '[a]', '[b]', '[c]')
        command('shortcut /a a s', 'Scan 82 modifiers 65')
        command('set /a a k fresh')
        command('get /a a k', 'fresh')
        command('setint /a a i -123')
        command('int /a a i', '-123')
        command('delete /a b')
        command('setcolor /a d c 5,6,255')
        command('color /a d c', '5,6,255')
        command('list /a a', 'k=fresh', 's=RCtrl+Shift+Insert', 'i=-123')
        command('set /b a x test', 'INI operation failed', status=1)
        command('set /z a k v')
    fs = Fat32(disk.read_bytes(), long_names=True)
    expected = (prefix + section.replace(b'old', b'fresh') + b'i=-123\r\n'
                b'[c]\r\n# final\r\n[d]\r\nc=5,6,255\r\n')
    assert fs.read('/A') == expected, fs.read('/A')[1025:]
    assert fs.read('/B') == b'[a]\nx=\0bad\n'
    assert fs.read('/Z') == b'[a]\r\nk=v\r\n'
    print('PASS LIBINI.K64 sections, keys, shortcuts, strings, integers, RGB, updates and rollback')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-libini-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
