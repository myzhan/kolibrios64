#!/usr/bin/env python3
"""Compile a native C IPC client and run it against the guest syscall ABI."""
import argparse
import os
from pathlib import Path
import runpy
import shutil
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']


def build_client(work):
    tool = runpy.run_path(str(ROOT / 'tools/native_fasm.py'))
    source = work / 'libipc-probe.c'
    shutil.copyfile(HERE / source.name, source)
    common = ROOT / 'user/common'
    asm = tool['compile_c'](source, os.environ.get('CLANG', 'clang'),
                            extra_flags=('-I', str(common), '-Wall', '-Wextra', '-Werror'))
    generated = tool['fasm_source'](asm, 'ipc_test', '0x100600000')
    wrapper = work / 'libipc.asm'
    wrapper.write_text(f"""use64
include '{common}/window.inc'
include '{common}/events.inc'
org 0x100400000
        db 'K64APP01'
        dd 24,entry-0x100400000
        dq 0
entry:
        call ipc_probe
        mov edi,eax
        mov eax,SYS_EXIT
        syscall
        ud2
ipc_peer_entry:
        call ipc_peer
        mov edi,3
        mov eax,10
        syscall
        ud2
frame = 0x100600000
font = 0x100600000
include '{common}/native-calls.inc'
""" + generated)
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    binary = work / 'cipc.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", str(wrapper), str(binary)],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    return binary


def check(work, bin_dir, cpus):
    client = build_client(work)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = builder['load_manifest'](ROOT / 'user/desktop-manifest.json')
    files = {name: manifest[name] for name in ('/PROGRAMS/TERM.BIN', '/PROGRAMS/SHELL.BIN')}
    files['/PROGRAMS/CIPC.BIN'] = client
    disk = work / 'ipc.img'
    disk.write_bytes(builder['build_image'](manifest=files)[0])
    guest = work / 'guest'
    serial = guest / 'serial.log'
    with HW['machine'](guest, bin_dir, disk, serial=f'file:{serial}', cpus=cpus):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = DESKTOP(guest)
        ui.click(854, 160)
        ui.click(854, 160)
        special = {' ': 'spc', '/': 'slash', '.': 'dot'}
        for char in 'run /programs/cipc.bin':
            ui.key(special.get(char, char))
        ui.key('ret')
        statuses = [HW['glyph_line'](f'Exit status: {code}', bytes.fromhex('e9edf2'),
                                     bytes.fromhex('10171f')) for code in range(10)]

        def passed(frame):
            for row in range(17):
                pixels = HW['crop'](frame, 204, 234 + 16*row, 8*14, 16)
                if pixels in statuses:
                    code = statuses.index(pixels)
                    if code:
                        raise ValueError(f'libIPC failed at stage {code}')
                    return True
            return False

        HW['wait_frame'](guest, 'libipc-result', passed)
    print(f'PASS: libIPC on {cpus} CPU(s), locks, FIFO, bounds, large messages and worker wakeup')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--cpus', type=int, default=4)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-libipc.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.cpus)
