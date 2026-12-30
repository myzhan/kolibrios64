#!/usr/bin/env python3
"""Verify installed Board paths, native diagnostic streams, CEdit and saved logs."""

import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
runner = runpy.run_path(str(HERE / 'check-runod.py'))
ROOT, HW = runner['ROOT'], runner['HW']
text = runner['text']
BOARD, CONSOLE = '/SYS/DEVELOP/BOARD', '/SYS/DEVELOP/DBGBOARD'
LOGGROUPS = '/KOLIBRIOS/DEVELOP/EXAMPLES/LOGGROUPS'
CLASSIC_LOG = '/BUILD.LOG'
CONSOLE_LOG = '/' + 'diagnostics/' * 11 + 'SESSION.LOG'
PREVIOUS = b'Prior session\r\n'
GROUPS = b'1 flow\r\n2 flow\r\n3 flow\r\n3 calc\r\n2 send\r\n3 send\r\n2 blah\r\n3 blah\r\n'
LEGACY = 'K : legacy kernel'
COMPACT = 'K: compact kernel'
INFO = 'I: user K : marker'
CONTINUATION = 'S: still a warning'
PREFIX = b'I: user K : marker\r\nK '
SUFFIX = (': legacy kernel\r\n' + COMPACT + '\nW: ' + 'a' * 77 + CONTINUATION
          + '\nE: error\nS: finished\n').encode()


def assemble_probe(work):
    """Split the classic prefix across refreshes, then seed Run with a long path."""
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    source, binary = work / 'emit.asm', work / 'emit.bin'
    source.write_text(f"""
use64
include '{ROOT}/user/common/system.inc'
include '{ROOT}/user/common/debuglog.inc'
include '{ROOT}/user/common/console.inc'
include '{ROOT}/user/common/clipboard.inc'
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
start:
        lea     rsi,[first]
        mov     edx,second-first
        call    write
        mov     eax,SYS_PROCESS
        mov     edi,PROC_SLEEP
        mov     esi,120
        syscall
        lea     rsi,[second]
        mov     edx,command-second
        call    write
        mov     edi,SYSTEM_CLIP_PUSH
        lea     rsi,[command]
        mov     edx,finish-command
        mov     r10d,CLIPBOARD_TEXT
        mov     eax,SYS_SYSTEM
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
write:
        mov     edi,SYSTEM_DEBUG_WRITE
        mov     eax,SYS_SYSTEM
        syscall
        ret
first   db {','.join(map(str, PREFIX))}
second  db {','.join(map(str, SUFFIX))}
command db '{CONSOLE} {CONSOLE_LOG}'
finish:
""")
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", source, binary], check=True,
                   env=dict(os.environ, INCLUDE=str(fork / 'include')))
    return binary


def classic_line(value):
    font = (ROOT / 'user/charsets/fonts/cp866-6x9.raw').read_bytes()
    glyphs = b''.join(bytes(3) if font[glyph*9+row] & (1 << bit) else b'\xff'*3
                      for row in range(9) for glyph in value.encode('cp866') for bit in range(6))
    width = len(value)*6*3

    def matches(frame):
        return any(all(frame[pos+i*3072:pos+i*3072+width] == glyphs[i*width:(i+1)*width]
                       for i in range(9)) for pos in (3*(640+y*1024) for y in range(86, 536, 10)))

    return matches


def check_classic(ui):
    launch = runner['AC97SND']['run_command']
    launch(ui, BOARD.lower() + ' ' + CLASSIC_LOG.lower())
    selected = text('User', 925, 60, 'ade8f4', '365672')
    ui.wait('Board user mode', selected)
    launch(ui, BOARD.lower() + ' /second.log')
    launch(ui, LOGGROUPS.lower())
    ui.wait('stock LOGGROUPS output', classic_line('3 blah'))
    launch(ui, 'emit')
    legacy, compact, info = map(classic_line, (LEGACY, COMPACT, INFO))
    ui.wait('Board recognizes only its full kernel prefix',
            lambda f: selected(f) and info(f) and compact(f) and not legacy(f))
    ui.key('tab')
    ui.wait('Board kernel stream excludes application text', lambda f:
            text('Kernel', 925, 60, 'ade8f4', '365672')(f) and legacy(f) and not info(f) and not compact(f))
    ui.key('f4')
    ui.wait('saved classic log', text('Log saved.', 637, 535, '4b5563', 'ffffff'))
    open_editor(ui, CLASSIC_LOG)
    ui.key('esc')
    ui.wait('Board closed', lambda f: not legacy(f))


def open_editor(ui, path):
    ui.key('f2')
    title = Path(path).name
    tab = [text(value, 158, 150, '000000', 'ffffff') for value in (title, title.lower())]
    ui.wait('CEdit opened ' + title, lambda f: any(test(f) for test in tab))
    ui.key('esc')
    ui.wait('CEdit closed', lambda f: not any(test(f) for test in tab))


def check_console(ui):
    # The probe supplied an absolute command with a log path over 127 bytes.
    ui.open_run()
    ui.key('ctrl-v')
    ui.key('ret')
    ui.move(975, 716)

    def line(value, ink):
        rows = [text(value, 192, y, ink) for y in range(120, 632, 16)]
        return lambda f: any(row(f) for row in rows)

    kernel = [line(v, 'ffff55') for v in (LEGACY, COMPACT)]
    user = [line(INFO, '55ffff'), line(CONTINUATION, 'ff55ff'),
            line('E: error', 'ff5555'), line('S: finished', '55ff55')]

    def mode(title, include, exclude):
        selected = text(title, 620, 92, 'ade8f4', '365672')
        ui.wait(title + ' mode and wrapped message color', lambda f:
                selected(f) and all(test(f) for test in include) and not any(test(f) for test in exclude))

    mode('Both', kernel + user, ())
    runner['AC97SND']['run_command'](ui, CONSOLE.lower() + ' /ignored.log')
    ui.key('tab')
    mode('User', user, kernel)
    ui.key('tab')
    mode('Kernel', kernel, user)
    ui.key('tab')
    mode('Both', kernel + user, ())
    ui.key('f4')
    open_editor(ui, CONSOLE_LOG)
    ui.key('esc')


def check(work, bin_dir, tools):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    # The boards, CEdit and the unmodified LOGGROUPS example are available
    # exclusively by their original installation paths.
    manifest = {k: files[k] for k in (BOARD, CONSOLE, LOGGROUPS, '/SYS/DEVELOP/CEDIT', '/PROGRAMS/RUN.BIN')}
    if tools:
        for path in (BOARD, CONSOLE):
            manifest[path] = tools / (Path(path).name.lower() + '.bin')
    previous = work / 'previous'
    previous.write_bytes(PREVIOUS)
    manifest[CONSOLE_LOG] = previous
    manifest['/PROGRAMS/EMIT.BIN'] = assemble_probe(work)
    disk, serial = work / 'boards.img', work / 'serial.log'
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=(CONSOLE_LOG,))[0])
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       drives=[f'if=virtio,format=raw,file={disk}']):
        ui = runner['DESKTOP']['Desktop'](work)
        ui.wait('desktop', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        check_classic(ui)
        check_console(ui)
    volume = runner['FAT'](disk.read_bytes(), long_names=True)
    snapshot = volume.read(CLASSIC_LOG)
    assert snapshot.endswith(GROUPS + PREFIX + SUFFIX), snapshot[-300:]
    assert b'K64-FOUNDATION-OK' in snapshot
    assert volume.read(CONSOLE_LOG) == PREVIOUS + snapshot
    assert not {'SECOND.LOG', 'IGNORED.LOG', 'CONSOLE.LOG', 'BOARDLOG.TXT'} & {e.name.upper() for e in volume.root()}
    print('PASS /SYS/DEVELOP/BOARD and DBGBOARD, LOGGROUPS, kernel prefixes, wrapped severity, '
          'single instance, long path, CEdit and byte-exact logs')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory containing isolated board.bin and dbgboard.bin')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-boards.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools)
