#!/usr/bin/env python3
"""Exercise Diff and ClipView with only original application paths installed."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
runtime = setup['RUNTIME']
matches = setup['MATCH']
Fat32 = setup['FAT']
DIFF = '/SYS/DEVELOP/DIFF'
CLIPVIEW = '/SYS/DEVELOP/CLIPVIEW'
FIRST, SECOND = '/original a.txt', '/new b.txt'

# A second guest process edits the comparison inputs on disk. It also
# supplies a rectangular CP1251 slot and a raw slot, unlike Run's ASCII
# edit field. No host writes occur while the volume is mounted.
HELPER = f"""
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
include 'user/common/clipboard.inc'
start:
        cmp     byte [rdi],'b'
        je      .second
        mov     edi,SYSTEM_CLIP_PUSH_BLOCK
        lea     rsi,[block]
        mov     edx,3
        mov     r10d,CLIP_CP1251
        mov     eax,13
        syscall
        mov     edi,SYSTEM_CLIP_PUSH
        lea     rsi,[raw]
        mov     edx,7
        mov     r10d,CLIPBOARD_RAW
        mov     eax,13
        syscall
        mov     edi,2
        lea     rsi,[right]
        mov     eax,11
        syscall
        lea     rsi,[left]
        lea     rdx,[one]
        jmp     .write
.second:
        lea     rsi,[right]
        lea     rdx,[two]
.write:
        xor     edi,edi
        mov     r10d,3
        mov     eax,11
        syscall
        mov     rdi,rax
        xor     eax,eax
        syscall
left    db '{FIRST}',0
right   db '{SECOND}',0
one     db 'one'
two     db 'two'
block   db 'B42'
raw     db 'RawView'
"""


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {path: files[path] for path in (DIFF, CLIPVIEW, '/SYS/DEVELOP/CEDIT',
                '/SYS/DEVELOP/HEED', '/SYS/TINYPAD', '/PROGRAMS/RUN.BIN', '/LIB/UNICODE.K64')}
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    source, helper = work/'writer.asm', work/'writer'
    source.write_text(HELPER)
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", source, helper], check=True,
                   env=dict(os.environ, INCLUDE=f'{fork}/include;{ROOT}'))
    manifest['/writer'] = helper
    for name, edit, newline in ((FIRST, 'old', b'\r\n'), (SECOND, 'new', b'\n')):
        data = newline.join([b'common line in a large source file']*10000 +
                            [edit.encode()] + [b'last line']*16)
        assert len(data)>128*1024
        path = work/name[1:]
        path.write_bytes(data)
        manifest[name] = path
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=(FIRST, SECOND))[0])

    def read(name):
        return Fat32(disk.read_bytes(), long_names=True).read(name)

    with setup['machine'](work/'vm', bin_dir, disk, pcie=True, memory=256) as ui:
        def launch(command):
            ui.open_run()
            for c in command:
                ui.key({' ': 'spc', '/': 'slash', '.': 'dot', '"': 'shift-apostrophe'}.get(c,c))
            ui.key('ret')
            ui.move(975, 692)

        def click(x, y):
            ui.click(x, y)
            ui.move(975, 692)

        def locate(value, dx, dy):
            return ui.wait(value, lambda f: next(((a,b) for a,b in ((192,224), (320,344), (320,340))
                if matches(f, a+dx, b+dy, value, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))), None))

        def text(value, dx, dy, fg='e9edf2', bg='182532'):
            ui.wait(value, lambda f: matches(f, x+dx, y+dy, value, bytes.fromhex(fg), bytes.fromhex(bg)))

        launch(f'{DIFF.lower()} "{FIRST}" "{SECOND}"')
        x,y = locate('Diff Tool', 20, 14)
        text('10001', 20, 96, 'acbccd', '2e344a')
        text('old', 66, 96, bg='2e344a')
        text('new', 374, 96, bg='2e344a')
        text('1 ', 238, 75, 'ade8f4')
        launch('/writer')
        assert read(FIRST) == b'one'
        click(x+58, y+80)
        text('Cannot read second file.', 20, 299, 'acbccd')
        text('old', 66, 96, bg='2e344a')
        text('new', 374, 96, bg='2e344a')
        launch('/writer b')
        assert read(SECOND) == b'two'
        click(x+100, y+100)
        ui.key('ret')
        text('one', 58, 96, bg='2e344a')
        text('two', 366, 96, bg='2e344a')
        ui.key('esc')
        print('PASS /SYS/DEVELOP/DIFF large CRLF/LF inputs, line 10001, failed and successful Go')

        launch(CLIPVIEW.lower())
        x,y = locate('Clipboard Viewer', 24, 14)
        text('Block', 152, 54)
        text('B42', 232, 54)
        text('Raw', 152, 74)
        text('RawView', 232, 74)
        text('TEXT', 512, 74, 'ade8f4')
        click(x+243, y+62)
        text('B42', 24, 67)
        ui.key('tab')
        text('42 34 32', 24, 67)
        ui.key('ctrl-c')
        text('Copied to the latest clipboard slot.', 24, 300, 'ade8f4')
        text('Block', 152, 94)
        text('B42', 232, 94)

        # HEED gets the original slot container, including block and encoding flags.
        click(x+577, y+101)
        a,b = locate('Opened.', 18, 279)
        for index, expected in ((4,'01'), (8,'02'), (12,'42'), (13,'34'), (14,'32')):
            ui.wait('slot byte '+str(index), lambda f: matches(f, a+104+index*24, b+79, expected,
                    bytes.fromhex('e9edf2'), bytes.fromhex('182532')))
        ui.key('esc')
        text('B42', 232, 94)
        click(x+243, y+102)
        ui.key('f4')
        locate('Clipboard text opened as a new document.', 12, 275)
        ui.key('esc')
        ui.key('ret')
        text('B42', 24, 67)
        ui.key('esc')

        # TEXT on raw data passes bytes from offset zero, without a slot
        # header or the four-byte truncation of a text-only interpretation.
        click(x+521, y+81)
        ui.key('end')
        font = (ROOT/'user/charsets/fonts/Unicode-8x16.raw').read_bytes()
        expected = tuple(tuple(bytes.fromhex('cfd0d1' if font[ord(ch)*16+r] & (1<<c)
                         else '25282d')) for ch in 'RawView' for r in range(16) for c in range(8))
        points = [(199+8*i+c, 171+r) for i in range(7) for r in range(16) for c in range(8)]
        ui.wait('CEdit complete raw slot', lambda f: setup['DESKTOP']['pixels'](f, points)==expected)
        print('PASS /SYS/DEVELOP/CLIPVIEW restores block and encoding, original HEED, TINYPAD and CEDIT')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-extras.', dir='/tmp') as d:
        check(Path(d), parser.parse_args().bin_dir.resolve())
