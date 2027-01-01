#!/usr/bin/env python3
"""Use the installed SEARCHAP and @OPEN to edit an SDK outside the stock tree."""

import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
runner = runpy.run_path(str(HERE / 'check-runod.py'))
ROOT, HW, text = runner['ROOT'], runner['HW'], runner['text']
SEARCHAP, OPEN = '/SYS/SEARCHAP', '/SYS/@OPEN'
SDK = '/Local SDK' + '/development' * 10
SOURCE = SDK + '/src/demo source.c'
ASM = '/KOLIBRIOS/MAIN.ASM'
INI = '/SYS/SETTINGS/ASSOC.INI'
STOCK_INI = (b'[CodeEdit]\r\nexec=/sys/develop/cedit\r\nicon=58\r\nnext=$TinyPad\r\n\r\n'
             b'[TinyPad]\r\nexec=/sys/tinypad\r\nicon=9\r\nnext=$TextEditor\r\n\r\n'
             b'[Assoc]\r\nc=$CodeEdit\r\nasm=$CodeEdit\r\ninc=$CodeEdit\r\n')


def client(work):
    """Act as an IDE with its own current directory. Report the exact failed step."""
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    source, binary = work / 'client.asm', work / 'client.kex'
    source.write_text(f"""
use64
include '{ROOT}/user/common/process.inc'
include '{ROOT}/user/common/console.inc'
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
virtual at 0x100600000
stage rb 1
record rb 64
end virtual

macro run program, argument, status
        lea     rsi,[program]
        lea     rdx,[argument]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     report
        mov     rsi,rax
        mov     edi,PROC_WAIT_BLOCK
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     report
        cmp     rdx,status
        jne     report
end macro

macro exists document, expected
        lea     rdi,[document]
        lea     rsi,[record]
        mov     eax,8
        syscall
        cmp     rax,expected
        jne     report
end macro

start:
        mov     byte [stage],'1'
        run     searchap,discover,0
        exists  original,0
        mov     byte [stage],'2'
        run     searchap,bad_quote,1
        run     searchap,reserved,1
        mov     byte [stage],'3'
        run     searchap,bind_sdk,0
        exists  selected,0
        exists  original,0
        exists  untouched,-3
        mov     byte [stage],'4'
        run     searchap,replace,1
        exists  selected,0
        mov     byte [stage],'5'
        mov     edi,PROCESS_SET_CWD
        lea     rsi,[project]
        xor     edx,edx
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     report
        mov     byte [stage],'6'
        run     dispatcher,relative,0
        mov     byte [stage],'0'
report:
        xor     edi,edi
        lea     rsi,[result]
        lea     rdx,[stage]
        mov     r10d,1
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2

searchap   db '{SEARCHAP}',0
dispatcher db '{OPEN}',0
discover   db '-d 0 ',0
bad_quote  db '-a kolibrios "0:/Local SDK" extra',0
reserved   db '-a sys 0:/Local SDK',0
bind_sdk   db '-a KoLiBrIoS "0:{SDK}"',0
replace    db '-a kolibrios 0:/kolibrios',0
original   db '/k/main.asm',0
selected   db '/kolibrios/src/demo source.c',0
untouched  db '/k/src/demo source.c',0
project    db '/kolibrios/src/debug',0
relative   db '"../demo source.c"',0
result     db '/RESULT.TXT',0
""")
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", source, binary], check=True,
                   env=dict(os.environ, INCLUDE=str(fork / 'include')))
    return binary


def launch(ui, args):
    ui.open_run()
    for ch in '/sys/@open ' + args:
        ui.key({'@': 'shift-2', '/': 'slash', ' ': 'spc', '.': 'dot',
                '~': 'shift-grave_accent', '"': 'shift-apostrophe'}.get(ch, ch))
    ui.key('ret')


def save_difference(name, expected, actual):
    offset = next((i for i, (a, b) in enumerate(zip(expected, actual)) if a != b),
                  min(len(expected), len(actual)))
    window = slice(max(0, offset-12), offset+20)
    return (f'{name} first difference at byte {offset}, '
            f'expected {len(expected)} bytes {expected[window]!r}, '
            f'found {len(actual)} bytes {actual[window]!r}')


def check(work, bin_dir, tools):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    # No /PROGRAMS aliases for either utility or the editors.
    keep = (OPEN, SEARCHAP, '/SYS/DEVELOP/CEDIT', '/SYS/TINYPAD', '/SYS/DEVELOP/BOARD',
            '/PROGRAMS/FILES.BIN', '/PROGRAMS/RUN.BIN')
    manifest = {name: files[name] for name in keep}
    if tools:
        manifest[OPEN], manifest[SEARCHAP] = tools / 'open.bin', tools / 'searchap.bin'
    manifest['/CLIENT.KEX'] = client(work)
    ref = Path(os.environ.get('K64_KTCC_REFERENCE', ROOT.parent / 'kolibrios/programs/develop/ktcc'))
    upstream = ref.resolve().parents[2] / 'data/common/settings/assoc.ini'
    config = upstream.read_bytes() if upstream.is_file() else STOCK_INI
    code = (ROOT / 'user/bcc_lib/binclock.c').read_bytes()
    assembly = (ROOT / 'user/loggroups/loggroups.asm').read_bytes()
    inputs = {INI: config, SOURCE: code, ASM: assembly, SDK + '/src/debug/KEEP.TXT': b'keep',
              '/KOLIBRIOS/RES/SYSTEM/KOLIBRI.LBL': b'KolibriOS\r\n',
              '/SETTINGS/ASSOC.INI': b'[Assoc]\r\nc=/SYS/TINYPAD\r\nasm=/SYS/TINYPAD\r\n'}
    for i, (name, payload) in enumerate(inputs.items()):
        path = work / str(i)
        path.write_bytes(payload)
        manifest[name] = path
    disk, serial = work / 'desktop.img', work / 'serial.log'
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=(ASM, SOURCE))[0])

    def volume():
        return runner['FAT'](disk.read_bytes(), long_names=True)

    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       drives=[f'if=virtio,format=raw,file={disk}']):
        ui = runner['DESKTOP']['Desktop'](work)
        ui.wait('desktop', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        launch(ui, '/client.kex')

        def status(_):
            root = volume()
            return root.read('/RESULT.TXT') if any(e.name.upper() == 'RESULT.TXT' for e in root.root()) else None

        result = ui.wait('IDE client status', status)
        assert result == b'0', f'client failed at step {result!r}'

        def edit(label, name, expected):
            tab = text(label, 158, 150, '000000', 'ffffff')
            ui.wait('CEdit tab ' + label, tab)
            for key in ('ctrl-home', 'end', 'x'):
                ui.key(key)
            # Keep keyboard delivery, save completion and the bytes published
            # at the original long path distinguishable in CI.
            ui.wait('modified ' + label, text('*'+label, 158, 150, '000000', 'ffffff'))
            ui.key('ctrl-s')
            ui.wait('clean tab after save ' + label, tab)
            try:
                ui.wait('saved ' + label, lambda _: volume().read(name) == expected)
            except ValueError as exc:
                actual = volume().read(name)
                if actual != expected:
                    raise ValueError(save_difference(name, expected, actual)) from exc
                raise
            ui.key('esc')
            ui.wait('closed ' + label, lambda f: not tab(f))

        edit('demo source.c', SOURCE, code.replace(b'\n', b'x\n', 1))
        launch(ui, '/k/main.asm')
        edit('main.asm', ASM, assembly.replace(b'\n', b'x\n', 1))
        launch(ui, '~"/k/main.asm"')
        ui.wait('forced chooser for stock SDK', lambda f: any(
            text('Open with', x+24, y+12, 'ade8f4')(f) and text('/k/main.asm', x+24, y+32, 'acbccd')(f)
            for x, y in ((192, 224), (320, 344))))
        ui.key('esc')
        runner['AC97SND']['run_command'](ui, '/sys/develop/board /trace.log')
        ui.wait('SearchAP diagnostic', lambda _: any(e.name == 'TRACE.LOG' for e in volume().root())
                and b'Searchap: mount directory: 0:/kolibrios\r\n' in volume().read('/TRACE.LOG'))
    assert volume().read(INI) == config
    print('PASS /SYS/SEARCHAP and /SYS/@OPEN, independent /kolibrios and /k, long quoted SDK, '
          'CWD, stock associations, CEdit writes, Open with and Board diagnostic')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory containing isolated open.bin and searchap.bin')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-open-paths.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools)
