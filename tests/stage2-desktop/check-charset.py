#!/usr/bin/env python3
"""Exercise the dynamically loaded CHARSET.K64 library and native file filter."""
import argparse
import hashlib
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
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/CHARSET.BIN', '/LIB/CHARSET.K64', '/PROGRAMS/TERM.BIN')}
    # Each run contains every byte. Offset runs so a chunk boundary falls
    # within a run of non-ASCII characters.
    source = b'head' + bytes(range(256))*17 + b'\0\0end'
    for name, data in (('A', source), ('B', b''), ('Z', b'keep')):
        path = work / name
        path.write_bytes(data)
        manifest['/' + name] = path
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def run(args):
            ui.click(32, 754)
            ui.click(100, 699)
            for ch in 'charset ' + args:
                ui.key({' ': 'spc', '/': 'slash'}.get(ch, ch))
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

        def convert(args, output):
            run(args)
            line('Saved /' + output)
            line('[Program exited] Status 0')
            ui.key('esc')

        convert('dos2win /a /d', 'd')
        convert('win2dos /a /w', 'w')
        convert('koi2dos /a /j', 'j')
        convert('win2dos /b /e', 'e')
        for args, message in (('koi2dos /a /z', 'Cannot create output'),
                              ('dos2win /c /y', 'Cannot open input'),
                              ('version /a /v', 'charset dos2win|win2dos|koi2dos INPUT OUTPUT')):
            run(args)
            line(message)
            line('[Program exited] Status 1')
            ui.key('esc')

    fs = Fat32(disk.read_bytes(), long_names=True)
    # Golden values computed from upstream charset.asm: the table lookup
    # includes DEL (0x7f), and unrepresentable characters become spaces.
    for name, digest in (
            ('D', '16ee798497c7283d74e0c0f89e5f1826b1afb76bb1e98279ab58a6712563d151'),
            ('W', 'd9261eac9f0a04523cae60873eb59216ae1dddf890a4e11759de588e359c4ac3'),
            ('J', '99be4599fa4e529579c83c87cc03f7bd5ace48d022f232809a8de9cee6ee786b')):
        output = fs.read('/' + name)
        table = output[4:260]
        assert hashlib.sha256(table).hexdigest() == digest, name
        assert output == source.translate(table), name
    assert fs.read('/E') == b''
    assert fs.read('/Z') == b'keep'
    assert fs.read('/A') == source
    print('PASS CHARSET.K64, all 3 native tables, byte values, NULs, chunks, empty and existing files')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-charset-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
