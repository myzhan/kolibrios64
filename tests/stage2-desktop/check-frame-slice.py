#!/usr/bin/env python3
"""A busy CPL3 task on the only CPU cannot monopolize display deadlines."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import time

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
hw = runpy.run_path(str(HERE/'check-hardware-boot.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work/'probe.bin'
    subprocess.run([asm, "-iInclude 'fasm2.inc'", HERE/'frame-slice-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    auto = work/'autorun.dat'
    auto.write_text('/probe.bin "" 0\n')
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](include_roms=False, manifest={
        '/SETTINGS/AUTORUN.DAT': auto, '/PROGRAMS/LAUNCHER.BIN': probe})[0])
    fixture = hw['fixture_kernel'](work, bin_dir, [
        ('app/data.inc', 'app_task_host_rsp:', '''align 8
slice_iterations dq 0
slice_tick dq 0
slice_thread dq 0
slice_count dq 0
slice_switches dq 0
slice_first dq 0
slice_verified dd 0
slice_color dd 0
slice_waiting db 0
align 8
app_task_host_rsp:'''),
        ('desktop/frame.inc', 'desktop_frame_user_due:',
         (HERE/'frame-slice-fixture.inc').read_text() + '\ndesktop_frame_user_due:'),
        ('irq/dispatch.inc', '        call    desktop_frame_interrupt', '''        mov     rcx,[rbp-8]
        test    byte [rcx+CPU_FRAME_CS],3
        jz      @f
        call    slice_enter
@@:
        call    desktop_frame_interrupt'''),
        ('irq/dispatch.inc', '        call    desktop_frame_user_due',
         '        call    slice_damage\n        call    desktop_frame_user_due'),
        ('app/tasks.inc', '        jmp     .restore_slice',
         '        call    slice_check\n        jmp     .restore_slice'),
    ])
    log = work/'serial.log'
    with hw['machine'](work, fixture, disk, cpus=1, memory=256, serial=f'file:{log}'):
        deadline = time.monotonic()+45
        while time.monotonic() < deadline:
            serial = log.read_bytes() if log.exists() else b''
            if b'FRAME-SLICE-FAIL' in serial:
                raise AssertionError(serial[-420:])
            if b'FRAME-SLICE-OK' in serial:
                print('PASS 8 in-slice GOP submissions, uninterrupted service clock, kernel root, '
                      'busy user progress, stack, SSE and x87 state')
                return
            time.sleep(.1)
        raise TimeoutError(serial[-420:])


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-slice-', dir='/tmp') as directory:
        check(Path(directory), args.bin_dir.resolve())
