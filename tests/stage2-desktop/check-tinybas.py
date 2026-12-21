#!/usr/bin/env python3
"""Run the file-based Tiny BASIC 1.0.4 interpreter and all three output modes."""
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


def run(ui, args, program='tinybas '):
    ui.click(32, 754)
    ui.click(100, 699)
    for ch in program + args:
        ui.key({' ': 'spc', '/': 'slash', '.': 'dot', '-': 'minus', 'O': 'shift-o'}.get(ch, ch))
    ui.key('ret')

def line(ui, text):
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
    native = work / 'native.bas'
    native.write_bytes(b'10 LET A=5\n20 LET B=3\n30 IF A<>B THEN IF A>=5 THEN GOSUB 80+20\n'
                       b'40 GOTO 60\n50 PRINT "BAD"\n60 END\n100 PRINT "SIGNED ",(B-A)*9/2\n110 RETURN\n')
    manifest['/N.BAS'] = native
    samples = {k.lower(): v for k, v in files.items() if '/tinybasic/bas/' in k.lower()}
    assert len(samples) == 6
    manifest['/L.BAS'] = samples['/kolibrios/develop/tinybasic/bas/lander.bas']
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        run(ui, '/a.bas')
        line(ui, 'NUMBER?')
        ui.key('7')
        ui.key('ret')
        line(ui, '100% RESULT 42')
        line(ui, '[Program exited] Status 0')
        ui.key('esc')
        for option, suffix in (('-Olst', 'lst'), ('-Oc', 'c')):
            run(ui, option + ' /a.bas')
            line(ui, 'Saved /a.bas.' + suffix)
            line(ui, '[Program exited] Status 0')
            ui.key('esc')
        run(ui, '/b.bas')
        line(ui, 'Runtime error: Divide by zero')
        ui.key('esc')
        for stem in ('a', 'b', 'n', 'l'):
            run(ui, '-Oexe /' + stem + '.bas')
            line(ui, 'Saved /' + stem)
            line(ui, '[Program exited] Status 0')
            ui.key('esc')
        run(ui, '-Oexe /a.bas')
        line(ui, 'Cannot create executable.')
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
    # Boot a separate volume without compiler or source files.
    programs = {p: files[p] for p in ('/PROGRAMS/RUN.BIN','/PROGRAMS/TERM.BIN')}
    for stem in ('A','B','N','L'):
        exe = work / stem
        payload = fs.read('/' + stem)
        assert payload[:8] == b'K64APP01' and source not in payload
        exe.write_bytes(payload)
        programs['/' + stem] = exe
    clean = work / 'exe'
    clean.mkdir()
    disk = clean / 'compiled.img'
    disk.write_bytes(builder['build_image'](manifest=programs, include_roms=False)[0])
    check_executables(clean, bin_dir, disk)
    print('PASS Tiny BASIC 1.0.4 INPUT, GOSUB, IF, errors, formatted listing, C translation and standalone native programs')


def check_executables(clean, bin_dir, disk):
    serial = clean / 'serial.log'
    with HW['machine'](clean, bin_dir, disk, serial=f'file:{serial}', memory=256):
        ui = Desktop(clean)
        ui.wait('standalone boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        run(ui, '/a', '')
        line(ui, 'NUMBER?')
        ui.key('7')
        ui.key('ret')
        line(ui, '100% RESULT 42')
        line(ui, '[Program exited] Status 0')
        ui.key('esc')
        run(ui, '/n', '')
        line(ui, 'SIGNED -9')
        line(ui, '[Program exited] Status 0')
        ui.key('esc')
        run(ui, '/l', '')
        line(ui, 'Thrust (0-30)?')
        ui.key('5')
        ui.key('ret')
        line(ui, 'Time:1 Alt:950 Velocity:50 Fuel:145 Thrust:5')
        ui.key('esc')
        run(ui, '/b', '')
        line(ui, 'Runtime error: Divide by zero')
        line(ui, '[Program exited] Status 1')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tinybas-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
