#!/usr/bin/env python3
"""Convert TASM source to FASM macros through the native T2FASM filter."""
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
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/T2FASM.BIN', '/PROGRAMS/TERM.BIN')}
    source = (b'.386\r\nlocalm macro\r\nignore this line\r\nendm\r\n'
              b'BSS segment\r\nspace DB 8 DUP (?)\r\nBSS ends\r\n'
              b'CODE segment\r\nlocalm\r\nthing proc near\r\n'
              b'mov eax,dword ptr value\r\nmov ebx,table[edx]\r\n'
              b'next:\r\nfadd st(0),st(2)\r\nret\r\nthing endp\r\nCODE ends\r\n'
              b'DATA segment\r\nlabel1 label byte\r\ndb "a;st(1)"\r\nDATA ends\r\n'
              b'CODE segment\r\nmov eax,HIGH(value)\r\nCODE ends')
    expected = (b'\nsegment CODE\ndefine  thing\nmov eax,dword ptr [value]\nmov ebx,[table+edx]\n'
                b'nextdef next\nfadd st0,st2\nret\nenddef\nmov eax,HIGH(value)\nendseg  CODE\n'
                b'\nsegment DATA\nlabel1:\ndb "a;st(1)"\nendseg  DATA\n'
                b'\nI_END:\n\nsegment BSS\nspace RB 8\nendseg  BSS\n\nalign 0x10\nU_END:\n')
    for name, data in (('A.ASM', source), ('B.ASM', b'mov ' + b'x'*20000), ('Z.ASM', b'keep')):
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
            for ch in 't2fasm ' + args:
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

        run('/a.asm /o.asm')
        line('Saved /o.asm')
        line('[Program exited] Status 0')
        ui.key('esc')
        run('/b.asm /z.asm')
        line('T2FASM: line too long')
        line('[Program exited] Status 1')
        ui.key('esc')
        run('/a.asm')
        line('I_END:')
        line('space RB 8')
        ui.key('esc')
        run('- /s.asm')
        line('T2FASM: enter source')
        for key in ('n', 'o', 'p', 'ret', 'ctrl-d'):
            ui.key(key)
        line('Saved /s.asm')
        line('[Program exited] Status 0')
        ui.key('esc')
    fs = Fat32(disk.read_bytes(), long_names=True)
    assert fs.read('/A.ASM') == source
    assert fs.read('/O.ASM') == expected, fs.read('/O.ASM')
    assert b'segment\nnop\nendseg' in fs.read('/S.ASM'), fs.read('/S.ASM')
    assert fs.read('/Z.ASM') == b'keep'
    print('PASS T2FASM segments, procedures, macro filtering, operands, literals, BSS and errors')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-t2fasm-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
