#!/usr/bin/env python3
"""Exercise partial and complete multi-CPU unmaps of a 4K window buffer."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
hw = runpy.run_path(str(HERE/'check-hardware-boot.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))


def check(work, bin_dir):
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](include_roms=False, manifest={
        '/PROGRAMS/RUN.BIN': ROOT/'build/user-run/run.bin'})[0])
    fixture = hw['fixture_kernel'](work, bin_dir, [
        ('mm/data.inc', 'mm_trim_busy            dd 0', '''trim_abort dd -1
trim_size dd 0
trim_ipis dd 0
trim_invalidations dd 0
mm_trim_busy            dd 0'''),
        ('core/foundation.inc', '        k64_report smp_msg_tlb_ok, .fail',
         '        k64_report smp_msg_tlb_ok, .fail\n        call    fixture_trim'),
        ('cpu/smp.inc', 'smp_tlb_selftest:',
         (HERE/'tlb-trim-fixture.inc').read_text() + '\nsmp_tlb_selftest:'),
        ('cpu/smp.inc', '        mov     [r14+SMP_CPU_TLB_VA], r15', '''        cmp     edi,SMP_TLB_SAMPLE
        je      @f
        mov     eax,[trim_ipis]
        cmp     eax,[trim_abort]
        je      .failed
        inc     dword [trim_ipis]
@@:
        mov     [r14+SMP_CPU_TLB_VA], r15'''),
        ('cpu/smp.inc', '.range:\n        invlpg  [rcx]',
         '.range:\n        invlpg  [rcx]\n        lock inc dword [trim_invalidations]'),
    ])
    for memory, machine in [(256, 'pc'), (1088, 'q35,max-ram-below-4g=1G')]:
        art = work/str(memory)
        log = art/'serial.log'
        with hw['machine'](art, fixture, disk, cpus=4, memory=memory, machine=machine,
                           serial=f'file:{log}'):
            deadline = time.monotonic()+80
            while time.monotonic() < deadline:
                serial = log.read_bytes() if log.exists() else b''
                if b'TRIM-FAIL' in serial or b'K64-FOUNDATION-FAIL' in serial:
                    raise AssertionError(serial[-500:])
                if b'TRIM-OK' in serial and b'K64-FOUNDATION-OK' in serial:
                    break
                time.sleep(.1)
            else:
                raise AssertionError(serial[-500:])
        print(f'{memory} MiB: rollback, partial commit, 48 IPIs, 24300 AP invalidations, remap OK')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-trim-') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
