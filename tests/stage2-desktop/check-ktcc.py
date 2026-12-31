#!/usr/bin/env python3
"""Compile and run a native program entirely inside the guest."""
from argparse import ArgumentParser
from pathlib import Path
import runpy
import struct

HERE = Path(__file__).resolve().parent
session = runpy.run_path(str(HERE/'demo-session.py'))
Fat32 = runpy.run_path(str(session['ROOT']/'tests/stage2-fs/fat32_model.py'))['Fat32']


def compiler_session(art, disk=None, *, timeout=35):
    if disk is None:
        disk = art/'disk.img'
    ui = session['Desktop'](art)
    keys = {' ': 'spc', '/': 'slash', '.': 'dot', '-': 'minus', '=': 'equal', '_': 'shift-minus', '@': 'shift-2',
            '"': 'shift-apostrophe'}

    def run(command):
        ui.open_run()
        for c in command:
            ui.key('shift-'+c.lower() if c.isupper() else keys.get(c, c))
        ui.key('ret')
        ui.move(930, 710)

    def line(text, fg='e9edf2', bg='10171f'):
        glyphs = session['runtime']['glyph_line'](
            text, bytes.fromhex(fg), bytes.fromhex(bg))
        w = len(text)*24

        def visible(rgb):
            for x, y in ((204, 234), (332, 354), (332, 350)):
                for row in range(17):
                    at = ((y+row*16)*1024+x)*3
                    if all(rgb[at+3072*r:at+3072*r+w] == glyphs[r*w:r*w+w]
                           for r in range(16)):
                        return True
            return False

        ui.wait(text, visible, timeout=timeout)

    def binary():
        return Fat32(disk.read_bytes(), long_names=True).read('/TEST.BIN')

    return ui, run, line, binary


def check(art):
    ui, run, line, binary = compiler_session(art)
    run('tcc -DLIMIT=20 -o /test.bin /kolibrios/develop/tcc/hello.c')
    line('TCC: /test.bin')
    line('[Program exited] Status 0')
    ui.key('esc')
    image = binary()
    magic, hdr, start, flags, entry, data, copied = struct.unpack_from('<8sIIQQII', image)
    assert (magic, hdr, start, flags) == (b'K64APP01', 24, 40, 1)
    assert 0x100400000+224 <= entry < 0x100400000+data
    assert data+copied == len(image) and copied > 0
    run('term --exec /test.bin guest')
    line('Hello from KolibriOS64')
    line('sum = 210')
    line('guest')
    line('[Program exited] Status 0')
    ui.key('esc')
    run('tcc -o /test.bin /missing.c')
    line('tcc: error: cannot open')
    line('[Program exited] Status 1')
    assert binary() == image
    ui.key('esc')
    print('PASS TinyCC C preprocessing, native image, launch, argv, heap and failed output preservation')


def streams(art):
    ui, run, line, _ = compiler_session(art)
    run('tcc -o /stream.bin /streams.c')
    line('TCC: /stream.bin')
    line('[Program exited] Status 0')
    ui.key('esc')
    run('term --exec /stream.bin')
    line('input now')
    def caption(title):
        ui.wait(title, lambda frame: any(
            session['runtime']['caption_at'](frame,title,x-4,y-30)
            for x,y in ((204,234),(332,354),(332,350))))
    caption('KTCC Console')
    for key in ('7','a','x','backspace','b','ret'):
        ui.key(key)
    line('stdio OK')
    line('[Program exited] Status 0')
    caption('Terminal')
    disk = Fat32((art/'disk.img').read_bytes())
    assert disk.read('/KSTREAM.BIN') == b'file -007 XYZ\n\xff'
    assert all(e.name.upper()!='KSTREAM.TMP' for e in disk.root())
    print('PASS guest stdio formatted writes, binary streams, seek, append, EOF, rename and removal')


if __name__ == '__main__':
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('--streams',action='store_true')
    args=parser.parse_args()
    (streams if args.streams else check)(args.art)
