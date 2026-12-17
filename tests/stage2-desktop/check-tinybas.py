#!/usr/bin/env python3
"""Run the file-based Tiny BASIC 1.0.4 interpreter and both translators."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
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
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TINYBAS.BIN', '/PROGRAMS/TERM.BIN')}
    source = (b'10 PRINT "NUMBER?"\r\n20 INPUT A\r\n30 LET A=A*6\r\n40 GOSUB 100\r\n'
              b'50 END\r\n100 IF A>0 THEN PRINT "100% RESULT ",A\r\n110 RETURN')
    for name, data in (('A.BAS', source), ('B.BAS', b'10 PRINT 1/0\n20 END\n')):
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
            for ch in 'tinybas ' + args:
                ui.key({' ': 'spc', '/': 'slash', '.': 'dot', '-': 'minus', 'O': 'shift-o'}.get(ch, ch))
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

        run('/a.bas')
        line('NUMBER?')
        ui.key('7')
        ui.key('ret')
        line('100% RESULT 42')
        line('[Program exited] Status 0')
        ui.key('esc')
        for option, suffix in (('-Olst', 'lst'), ('-Oc', 'c')):
            run(option + ' /a.bas')
            line('Saved /a.bas.' + suffix)
            line('[Program exited] Status 0')
            ui.key('esc')
        run('/b.bas')
        line('Runtime error: Divide by zero')
        ui.key('esc')
    fs = Fat32(disk.read_bytes(), long_names=True)
    listing, c = fs.read('/A.BAS.LST'), fs.read('/A.BAS.C')
    assert b'   30 LET A=A*6\n' in listing and b'GOSUB 100' in listing, listing
    assert b'100%% RESULT %d' in c and b'bas_exec(100)' in c, c
    # Check the translation outside the guest with the same console input.
    translated = work / 'sample'
    subprocess.run([os.environ.get('CLANG', 'clang'), '-x', 'c', '-std=c11', '-O2',
                    '-Werror', '-o', translated, '-'], input=c, check=True)
    result = subprocess.run([translated], input=b'7\n', capture_output=True, timeout=5, check=True)
    assert result.stdout == b'NUMBER?\n100% RESULT 42\n', result.stdout
    print('PASS Tiny BASIC 1.0.4 INPUT, GOSUB, IF, errors, formatted listing and C translation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tinybas-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
