#!/usr/bin/env python3
"""Compile a native C futex client and run it against the guest syscall ABI."""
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
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))


def build_client(work, name='mutex'):
    tool = runpy.run_path(str(ROOT / 'tools/native_fasm.py'))
    source = work / f'{name}-probe.c'
    shutil.copyfile(HERE / source.name, source)
    common = ROOT / 'user/common'
    asm = tool['compile_c'](source, os.environ.get('CLANG', 'clang'),
                            extra_flags=('-I', str(common), '-Wall', '-Wextra', '-Werror'))
    generated = tool['fasm_source'](asm, name.replace('-', '_') + '_test', '0x100600000')
    wrapper = work / f'{name}.asm'
    wrapper.write_text(f"""use64
include '{common}/window.inc'
include '{common}/events.inc'
org 0x100400000
        db 'K64APP01'
        dd 24,entry-0x100400000
        dq 0
entry:
        push rdi
        sub rsp,8
        call probe
        add rsp,8
        pop rdi
        cmp byte [rdi],'x'
        je child_exit
        mov [status],eax
        lea rsi,[path]
        lea rdx,[status]
        mov r10d,4
        xor edi,edi
        mov eax,11
        syscall
        xor eax,eax
child_exit:
        mov edi,eax
        mov eax,SYS_EXIT
        syscall
        ud2
peer_entry:
        call peer
        mov edi,3
        mov eax,10
        syscall
        ud2
probe_free_bytes:
        mov edi,85
        mov eax,13
        syscall
        mov rax,rdx
        ret
wait_child:
        mov rsi,rdi
        mov edi,11
        mov eax,10
        syscall
        test rax,rax
        cmovz rax,rdx
        ret
path db '/STATUS.BIN',0
status = 0x100620000
frame = 0x100600000
font = 0x100600000
include '{common}/native-calls.inc'
""" + generated)
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    binary = work / f'{name}.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", str(wrapper), str(binary)],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    return binary


def check(work, bin_dir, cpus, name='mutex'):
    client = build_client(work, name)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk = work / 'test.img'
    manifest = {'/PROGRAMS/RUN.BIN': client}
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = work / 'guest'
    serial = guest / 'serial.log'

    def done(_):
        image = FAT['Fat32'](disk.read_bytes())
        try:
            data = image.read('/STATUS.BIN')
        except FAT['Fat32Error']:
            return False
        if data != bytes(4):
            raise ValueError(f'{name} probe failed at stage {int.from_bytes(data, "little")}')
        return True

    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=cpus,
                       devices=('virtio-blk-pci,drive=desktop',),
                       drives=(f'if=none,id=desktop,format=raw,file={disk}',)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        Desktop(guest).key('meta_l-r')
        HW['wait_frame'](guest, name, done)
    print(f'PASS {cpus} CPUs native {name} probe')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--cpus', type=int, default=4)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-mutex.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.cpus)
