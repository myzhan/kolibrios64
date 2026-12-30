#!/usr/bin/env python3
"""Build a KTCC keyboard client in the guest and drive it through USB HID."""
import argparse
from pathlib import Path
import re
import runpy
import struct
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, builder, fat = (suite[name] for name in ('ROOT', 'builder', 'fat'))
LIB = suite['SDK']+'LIB/'


def scan_assertions():
    # Original libc.obj/include/sys/ksys.h in Set 1 order. Paired keys
    # differ by the E0 prefix. Keep this test usable in a standalone tree.
    keys = '''
        ANY ESC 1 2 3 4 5 6 7 8 9 0 MINUS EQUAL BACKSPACE TAB Q W E R T Y U I O P LBRACE
        RBRACE ENTER/EXT_NUMPAD_ENTER LCTRL/EXT_RCTRL A S D F G H J K L SEMICOLON SQUOTE
        BQUOTE LSHIFT BACKSLASH Z X C V B N M COMMA POINT SLASH/EXT_NUMPAD_DIV RSHIFT
        NUMPAD_MULT/EXT_PRTSCR LALT/EXT_RALT SPACE CAPSLOCK F1 F2 F3 F4 F5 F6 F7 F8 F9 F10
        NUMLOCK SCRLOCK NUMPAD_7/EXT_HOME NUMPAD_8/EXT_UP NUMPAD_9/EXT_PGUP NUMPAD_MINUS
        NUMPAD_4/EXT_LEFT NUMPAD_5 NUMPAD_6/EXT_RIGHT NUMPAD_PLUS NUMPAD_1/EXT_END
        NUMPAD_2/EXT_DOWN NUMPAD_3/EXT_PGDOWN NUMPAD_0/EXT_INSERT NUMPAD_COMMA/EXT_DELETE
        - - - F11 F12 - - EXT_LWIN EXT_RWIN EXT_MENU
    '''
    scans = {name: code for code, pair in enumerate(keys.split()) if pair != '-'
             for name in pair.split('/')}
    scans.update(EXT=0xe0, UNK_M_UP=250)
    reference = suite['REFERENCE']/'libc.obj/include/sys/ksys.h'
    if reference.is_file():
        original = reference.read_text().split('enum KSYS_SCANCODES {')[1].split('};')[0]
        pairs = re.findall(r'KSYS_SCANCODE_(\w+)\s*=\s*(\w+)', original)
        assert scans == {name: int(value, 0) for name, value in pairs}
    assert len(scans) == 106
    return ''.join(f'typedef char verify_{name}[(KSYS_SCANCODE_{name} == {code}) ? 1 : -1];\n'
                   for name, code in scans.items())


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', LIB+'LIBC.A')
    manifest = {p: f for p, f in files.items() if p in apps or '/TCC/INCLUDE/' in p}
    source = (HERE/'ktcc-keyboard.c').read_text()
    (work/'key.c').write_text(source + '\n' + scan_assertions())
    manifest['/KEY.C'] = work/'key.c'
    manifest['/CRT.O'] = files[LIB+'CRT0.O']
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])

    def stage(target):
        deadline = time.monotonic() + 25
        step = key = 0
        while time.monotonic() < deadline:
            time.sleep(.15)
            try:
                data = fat['Fat32'](disk.read_bytes(), long_names=True).read('/KEYS.DAT')
            except fat['Fat32Error']:
                continue
            if len(data) != 8:
                continue
            step, key = struct.unpack('<iI', data)
            if step < 0:
                raise AssertionError(f'ktcc-keyboard.c:{-step} failed, last key {key:#010x}')
            if step == target:
                return
        raise TimeoutError(f'waiting for stage {target}, saw {step} with key {key:#010x}')

    art = work/'vm'
    with suite['setup']['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = suite['ktcc']['compiler_session'](art, disk)
        for mode, args in [('embedded', '/key.c'), ('libc.a', '-nostdlib /crt.o /key.c -lc')]:
            run(f'tcc -Werror -o /key.bin {args}')
            line('TCC: /key.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            run('/key.bin')
            for index, keys in enumerate((('a', 'shift-a', 'alt-a', 'ctrl-b'),
                                          ('b', 'kp_8', 'up', 'ret', 'kp_enter', 'ctrl', 'ctrl_r', 'f11'),
                                          ('ctrl_r-f6', 'f7')), 1):
                stage(index)
                for key in keys:
                    if key in ('ctrl', 'ctrl_r'):
                        # Hold the key until the C client can query the live
                        # modifier bits independently from queued scan codes.
                        suite['setup']['RUNTIME']['monitor'](art, f'sendkey {key} 750')
                        time.sleep(1)
                    else:
                        ui.key(key)
            stage(4)
            print('PASS', mode, 'KTCC layout tables, independent languages, USB ASCII,')
            print('     106 scan codes, keypad, E0 make/break and background hotkey snapshots')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-keys.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
