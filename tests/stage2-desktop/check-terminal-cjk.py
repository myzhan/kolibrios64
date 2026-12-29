#!/usr/bin/env python3
"""Check TERM's UTF-8 history, wide cells and per-column colours on two private disks."""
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
coverage_line = runpy.run_path(str(HERE/'check-nec8-image.py'))['coverage_line']
FONTS = ROOT/'user/charsets/fonts'
BOUNDARIES = 'A\u2fff\u3000\u9fff\ua000\U0001f642B'
LINES = [
    'A中\x1b[31;44m文\x1b[32;41mB\x1b[0mC',
    'a中b\r\x1b[2CX', 'a中b\r\x1b[1CX', 'a中b\r\x1b[2C国',
    'a中b\r\x1b[2C\x1b[1K', 'a中\b!', 'a'*73+'中\b!', 'x'*73+'中Z',
    BOUNDARIES, 'ABCD\r\x1b[1C中', 'x中文z\r\x1b[2C\x1b[K!', 'DONE',
]
EXPECTED = ['A中文BC', 'a Xb', 'aX b', 'a 国', '   b', 'a!', 'a'*73+'!',
            'x'*73, '中Z', BOUNDARIES, 'A中D', 'x ! ', 'DONE']


def writer(work):
    # Place the first byte of 中 at the very end of the first 512-byte read.
    payload = b'\n'*509 + b'\f' + '\n'.join(LINES).encode()
    assert payload[511] == 0xe4 and len(payload) < 1024
    (work/'msg.bin').write_bytes(payload)
    asm = work/'probe.asm'
    asm.write_text("""use64
org 0x100400000
db 'K64APP01'
dd 24,start-0x100400000
dq 0
start:
        mov     eax,14              ; SYS_CONSOLE
        mov     edi,1               ; CONSOLE_WRITE
        lea     rsi,[msg]
        mov     edx,finish-msg
        xor     r10d,r10d
        syscall
        xor     eax,eax
        xor     edi,edi
        syscall
msg file 'msg.bin'
finish:
""")
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", asm, work/'probe.bin'],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), cwd=work, check=True)
    return work/'probe.bin'


def reference(coverage):
    cjk = (FONTS/'CJK16.RAW').read_bytes()

    def tile(ch, row):
        fg, bg = 'e9edf2', '10171f'
        if row == 0 and ch == '文':
            fg, bg = 'aa0000', '0000aa'
        elif row == 0 and ch == 'B':
            fg, bg = '00aa00', 'aa0000'
        fg, bg = bytes.fromhex(fg), bytes.fromhex(bg)
        if coverage:
            raw = coverage_line(ch, fg, bg)
        elif 0x3000 <= ord(ch) <= 0x9fff:
            pos = (ord(ch)-0x3000)*32
            raw = b''.join(fg if b & mask else bg for b in cjk[pos:pos+32]
                           for mask in (128, 64, 32, 16, 8, 4, 2, 1))
        else:
            raw = setup['RUNTIME']['glyph_line'](ch if ord(ch) < 128 else '?', fg, bg)
        pitch = len(raw)//16
        return [raw[i:i+pitch] for i in range(0, len(raw), pitch)]

    rows = []
    for row, text in enumerate(EXPECTED[:1] if coverage else EXPECTED):
        cells = [tile(ch, row) for ch in text]
        rows.extend(b''.join(parts) for parts in zip(*cells, strict=True))
    return rows


def check(work, kernel):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {k: files[k] for k in ('/PROGRAMS/LAUNCHER.BIN', '/PROGRAMS/TERM.BIN', '/FONTS/CJK16.RAW')}
    manifest['/PROBE.BIN'] = writer(work)
    auto = work/'autorun.dat'
    auto.write_text('/PROGRAMS/TERM.BIN "--exec /probe.bin" 0\n')
    manifest['/SETTINGS/AUTORUN.DAT'] = auto
    for coverage in (False, True):
        mode = 'coverage' if coverage else 'bitmap'
        if coverage:
            for font in ('UI8.A4', 'UI16.A4'):
                manifest['/FONTS/'+font] = FONTS/font
        disk = work/'disk.img'
        disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
        rows = reference(coverage)

        def visible(rgb):
            for x, y in ((204, 234), (332, 354), (332, 350)):
                start = 3*(1024*y+x)
                if all(rgb[start+i*3072:start+i*3072+len(row)] == row for i, row in enumerate(rows)):
                    return True
            return False

        with setup['machine'](work/mode, kernel, disk, pcie=True) as ui:
            ui.move(930, 710)
            ui.wait('TERM '+mode, visible)
        print(f'PASS TERM {mode}, split UTF-8 and styled A中文BC')
    print('PASS double-width range, cursor positioning, partial overwrites, line erasure, wrap and backspace')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-term-cjk.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
