#!/usr/bin/env python3
"""Run /SYS/MYKEY and /SYS/ZKEY without either /PROGRAMS alias."""
import argparse
import configparser
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
matches = runpy.run_path(str(HERE/'check-mp3info.py'))['matches']
fat = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))

# Extracts from programs/system/MyKey/mykey.ini. Preserve original side
# bits, relative paths and embedded spaces. The launch probe is added via UI.
INI = '/SYS/SETTINGS/MYKEY.INI'
SOURCE = ('''[main]
keynum=2
[hotkey0]
name=kfar
keycode=4137
keycode_name=LAlt + `
path=file managers/kfar
param=
[hotkey1]
name=System Message Board
keycode=4127
keycode_name=LAlt + s
path=develop/board
param=
''').replace('\n', '\r\n').encode('cp866')

# Log the actual argument, key makes, translated Unicode and modifier mask
# received in another process. An empty log still proves successful launch.
RECEIVER = """
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include 'system.inc'
include 'events.inc'
include 'keyboard-layout.inc'
virtual at 0x100600000
record rb 16
keys rb 64*12
end virtual
start:
        cld
        mov     rsi, rdi
        lea     rdi, [record]
        mov     ecx, 15
.copy:
        lodsb
        stosb
        test    al, al
        jz      .ready
        loop    .copy
.ready:
        mov     ebx, 16
.write:
        xor     edi, edi
        lea     rsi, [path]
        lea     rdx, [record]
        mov     r10d, ebx
        mov     eax, 11
        syscall
.wait:
        mov     edi, EVENT_KEY
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     edi, SYSTEM_READ_KEY_EVENT
        mov     eax, SYS_SYSTEM
        syscall
        test    edx, 0x80
        jnz     .wait
        test    edx, edx
        jz      .wait
        cmp     ebx, 16+64*12
        jae     .wait
        lea     rdi, [record]
        mov     [rdi+rbx], edx
        mov     [rdi+rbx+4], eax
        mov     [rdi+rbx+8], r9d
        add     ebx, 12
        jmp     .write
path db '/KEYS.LOG', 0
"""


def check(work, bin_dir):
    fork = Path(os.getenv('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.getenv('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    source = work/'receiver.asm'
    source.write_text(RECEIVER)
    probe = work/'receiver.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", source, probe],
                   env=dict(os.environ, INCLUDE=f"{fork}/include;{ROOT}/user/common"), check=True)
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/SYS/MYKEY', '/SYS/ZKEY', '/PROGRAMS/RUN.BIN', '/LIB/UNICODE.K64',
                                      '/SYS/File Managers/KFAR', '/SYS/DEVELOP/BOARD')}
    ini = work/'mykey.ini'
    ini.write_bytes(SOURCE)
    manifest.update({INI: ini, '/SYS/test tool': probe})
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=(INI,), include_roms=False)[0])

    def read(path):
        try:
            return fat['Fat32'](disk.read_bytes(), long_names=True).read(path)
        except fat['Fat32Error']:
            return b''

    with setup['machine'](work/'vm', bin_dir, disk, pcie=True, memory=256) as ui:
        def enter(value):
            for c in value:
                ui.key({'/': 'slash', ' ': 'spc'}.get(c, c))
            ui.key('ret')

        def run(path):
            ui.open_run()
            enter(path)
            ui.move(940, 692)

        def click(x, y):
            ui.click(x, y)
            ui.move(940, 692)

        title, ink, back, panel, selected, normal, on, off = (bytes.fromhex(c) for c in (
            'ade8f4', 'e9edf2', '182532', '263b4c', '365672', '677889', '258778', '344556'))
        run('/sys/mykey')
        left, top = ui.wait('MyKey editor', lambda f: next(((x, y) for x, y in
            ((192, 224), (320, 344), (320, 340)) if matches(f, x+12, y+7, 'Hotkeys', title, panel)), None))

        def text(value, x=12, y=264, fg=title, bg=back):
            ui.wait(value, lambda f: matches(f, left+x, top+y, value, fg, bg))

        text('Imported 2. Skipped 0.')
        text('/SYS/file managers/kfar', 98, 232, ink)
        assert not read('/MYKEY.DAT')
        click(left+100, top+15)
        text('Press a key combination')
        ui.key('ctrl-k')
        text('Shortcut name')
        enter('test')
        text('LCtrl+K', 12, 72, ink, selected)
        click(left+124, top+238)
        text('Absolute program path')
        enter('/sys/test tool')
        click(left+124, top+252)
        text('Program arguments')
        enter('abc')
        ui.key('f3')
        ui.key('left')
        ui.key('backspace')
        enter('x')
        text('axc', 98, 248, ink)
        click(left+325, top+15)
        text('Replace /SYS/SETTINGS/MYKEY.INI?')
        ui.key('esc')
        text('Unsaved changes.')
        assert read(INI) == SOURCE
        ui.key('f9')
        ui.key('ret')
        text('INI exported.')
        saved = read(INI)
        config = configparser.ConfigParser(interpolation=None)
        config.read_string(saved.decode('cp866'))
        assert config.getint('main', 'keynum') == 3
        assert config.getint('hotkey0', 'keycode') == 4137
        assert config.get('hotkey1', 'path') == '/SYS/develop/board'
        assert dict(config['hotkey2']) == dict(name='test', keycode='1061', keycode_name='LCtrl+K',
                                                path='/sys/test tool', param='axc')
        ui.key('f6')
        ui.key('ctrl-k')
        ui.key('f9')
        ui.key('ret')
        text('INI needs plain scan codes')
        assert read(INI) == saved
        click(left+275, top+15)
        text('Imported 3. Skipped 0.')
        click(left+214, top+15)
        text('Shortcuts saved.')
        data = read('/MYKEY.DAT')
        assert data[:4] == b'KHK3'
        assert struct.unpack_from('<I', data, 8+2*264)[0] == 0x200025
        ui.key('delete')
        text('Unsaved changes.')
        click(left+161, top+15)
        text('Active shortcuts loaded.')
        text('kfar', 376, 40, ink, selected)
        ui.key('esc')
        print('PASS /SYS/MYKEY stock INI, Add, edits, cancel, export, loss rejection and save/reload')

        run('/sys/zkey')

        def face(value, x, y, bg=normal, fg=ink):
            ui.wait(value, lambda f: matches(f, 192+x, 420+y, value, fg, bg))

        face('Screen keyboard', 24, 16, back, title)
        face('a', 79, 140)
        click(276, 568)
        face('Select the window', 24, 252, back, bytes.fromhex('acbccd'))
        ui.key('ctrl-k')
        ui.wait('hotkey started the receiver with the edited argument',
                lambda _: read('/KEYS.LOG')[:16].rstrip(b'\0') == b'axc')
        print('PASS global shortcut launched /sys/test tool with arguments after MYKEY exited')

        seen = []

        def tap(x, y, raw, char, mask=0):
            click(192+x, 420+y)
            seen.append((raw, ord(char) if char else 0))

            def received(_):
                data = read('/KEYS.LOG')[16:]
                if not data or len(data)%12:
                    return False
                events = list(struct.iter_unpack('<III', data))
                pairs = [(code, scalar) for code, scalar, mods in events
                         if code not in (0x2a, 0x36, 0x3a, 0x45, 0x46)]
                return pairs == seen and events[-1][2] & mask == mask

            ui.wait(f'key {raw:#x} -> {char!r}', received)

        click(244, 592)
        face('A', 79, 140)
        face('!', 54, 90)
        tap(86, 148, 0x1e, 'A', 1)
        face('a', 79, 140)
        tap(86, 148, 0x1e, 'a')
        ui.key('caps_lock')
        face('Caps', 368, 16, on)
        face('A', 79, 140)
        face('1', 54, 90)
        click(232, 566)
        face('a', 79, 140)
        tap(86, 148, 0x1e, 'a')
        click(232, 566)
        ui.key('caps_lock')
        face('Caps', 368, 16, off)
        tap(439, 65, 0x137, '')
        tap(600, 65, 0x15d, '')
        print('PASS /SYS/ZKEY no target, Shift, Caps inversion, lock lamp, Print Screen and Menu')
        for layout in ('FI', 'DE'):
            click(426, 444)
            face(layout, 258, 16, off, title)
        face('z', 199, 115)
        tap(206, 122, 0x15, 'z')
        click(426, 444)
        face('RU', 258, 16, off, title)
        tap(86, 148, 0x1e, 'ф')
        click(244, 592)
        tap(86, 148, 0x1e, 'Ф', 1)
        # Raw mode suppresses text without losing make codes, Shift,
        # extended keys, or changing the system's selected layout.
        face('ASCII', 311, 16, off)
        click(192+330, 420+22)
        face('SCAN', 311, 16, on)
        tap(86, 148, 0x1e, '')
        click(244, 592)
        tap(86, 148, 0x1e, '', 1)
        tap(439, 65, 0x137, '')
        click(192+330, 420+22)
        face('ASCII', 311, 16, off)
        tap(86, 148, 0x1e, 'ф')
        print('PASS SCAN, shifted and extended raw events, translated text restored')
        print('PASS live keymaps, German QWERTZ, Russian Unicode input with unchanged raw scan codes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-key-tools-', dir='/tmp') as tmp:
        check(Path(tmp), parser.parse_args().bin_dir.resolve())
