#!/usr/bin/env python3
"""Check stock TinyBasic programs and native terminal I/O in QEMU."""
import argparse
from pathlib import Path
import runpy

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
session = runpy.run_path(str(HERE / 'demo-session.py'))
ROOT = session['ROOT']
fat = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    source = disk.with_name('sample.bas')
    source.write_bytes(b'10 LET A=6*7\r\n20 GOSUB 100\r\n30 PRINT "BASIC RESULT ";A\r\n'
                       b'40 END\r\n100 LET A=A+7\r\n110 RETURN\r\nRUN')
    manifest['/SAMPLE.BAS'] = source
    batch = disk.with_name('batch.bas')
    batch.write_bytes(b'10 LET A=7*7\n20 PRINT "BASIC RESULT ",A\n30 END\n')
    manifest['/Sample Program.bas'] = batch
    alt = disk.with_name('alt.il')
    # Print the literal, emit a newline and wait for console input (GL).
    alt.write_bytes(b'0000 ; alternate listing\r\n0000 24414c5445524e4154452049cc2327;')
    manifest['/ALT.IL'] = alt
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art, disk):
    ui = session['Desktop'](art)
    glyph_line = session['runtime']['glyph_line']

    def line(value):
        glyphs = glyph_line(value, b'\xe9\xed\xf2', b'\x10\x17\x1f')
        width = 24*len(value)

        def visible(frame):
            for x, y in ((204,234), (332,354), (332,350)):
                for row in range(17):
                    pos = 3*(1024*(y+16*row)+x)
                    if all(frame[pos+3072*r:pos+3072*r+width] == glyphs[r*width:(r+1)*width]
                           for r in range(16)):
                        return True
            return False
        ui.wait(value, visible)

    def type_command(command):
        for char in command:
            ui.key({' ': 'spc', '/': 'slash', '.': 'dot', '-': 'minus',
                    '"': 'shift-apostrophe', '*': 'shift-8'}.get(char, char))
        ui.key('ret')

    def run(command):
        ui.click(32,754)
        ui.click(100,699)
        type_command(command)

    run('tinybasic -i /sample.bas -o "/basic log.txt"')
    line('BASIC RESULT 49')
    type_command('print 8*9')
    line('72')
    ui.key('ctrl-d')
    line('[Program exited] Status 0')
    volume = fat['Fat32'](disk.read_bytes(), long_names=True)
    transcript = volume.read('/basic log.txt')
    if b'BASIC RESULT 49\n' not in transcript or b'72\n' not in transcript:
        raise ValueError('TinyBasic transcript is missing program output')
    ui.key('ret')
    line('BASIC RESULT 49')
    ui.key('ctrl-d')
    line('[Program exited] Status 0')
    ui.key('esc')
    run('term --exec "/programs/tinybasic.bin" -b /alt.il -o /altout.txt')
    line('ALTERNATE IL')
    ui.key('ctrl-d')
    line('[Program exited] Status 0')
    volume = fat['Fat32'](disk.read_bytes())
    if volume.read('/ALTOUT.TXT') != b'ALTERNATE IL\n':
        raise ValueError('alternate IL transcript differs from console output')
    ui.key('esc')
    run('open "/sample program.bas"')
    line('BASIC RESULT 49')
    line('[Program exited] Status 0')
    print('PASS: TinyBasic script, interactive execution, alternate IL, transcript and console restart')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.art)
    else:
        check(args.art, args.disk)
