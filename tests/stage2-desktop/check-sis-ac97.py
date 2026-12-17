#!/usr/bin/env python3
"""Exercise shared AC-link startup and SiS 7012 DMA through QEMU."""

import argparse
import os
from pathlib import Path
import runpy
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))


def check_link():
    root = hardware['REPO']
    fork = Path(os.environ.get('FASM2_DIR', root.parent / 'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    with tempfile.TemporaryDirectory(prefix='k64-aclink-') as tmp:
        boot = Path(tmp) / 'EFI/BOOT'
        boot.mkdir(parents=True)
        subprocess.run([asm, "-iInclude 'fasm2.inc'", HERE / 'ac97-link.asm', boot / 'BOOTX64.EFI'],
                       env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
        vm = subprocess.run(['qemu-system-x86_64', '-accel', 'tcg', '-m', '128',
                             '-bios', root / 'OVMF.fd', '-drive', f'format=raw,file=fat:rw:{tmp}',
                             '-device', 'isa-debug-exit,iobase=0xf4,iosize=4', '-display', 'none',
                             '-serial', 'none', '-monitor', 'none', '-nic', 'none', '-no-reboot'],
                            timeout=30)
        if vm.returncode != 67:
            raise RuntimeError(f'AC-link register fixture exited with status {vm.returncode}')
    print('PASS: AC-link warm/cold reset, codec power, VRA and fixed rates, headphones, semaphore, timeouts and SiS gate isolation')


def check(bin_dir):
    with tempfile.TemporaryDirectory(prefix='k64-sis-ac97-', dir='/tmp') as directory:
        driver = 'drivers/audio/ac97.inc'
        ports = 'drivers/audio/ich-ac97.inc'
        fixture = hardware['fixture_kernel'](Path(directory), bin_dir, [
            # Enter the SiS path using the real emulated Intel AC'97 PCI function.
            ('drivers/audio/sis-ac97.inc', 'AC97_SIS_7012 = 0x70121039',
             'AC97_SIS_7012 = 0x24158086'),
            (ports, '        in      reg, dx', '''        if reg eq ax
                local analog, sis_status, sis_count, read_done
                lea     r11,[rdx-0x4c]
                cmp     r11,[ac97_bus]
                je      analog
                lea     r11,[rdx-0x18]
                cmp     r11,[ac97_bus]
                je      sis_status
                lea     r11,[rdx-0x16]
                cmp     r11,[ac97_bus]
                je      sis_count
                in      ax,dx
                jmp     read_done
        analog: mov     ax,0xa020
                jmp     read_done
        sis_status:
                sub     dx,2
                in      ax,dx
                add     dx,2
                jmp     read_done
        sis_count:
                add     dx,2
                in      ax,dx
                sub     dx,2
        read_done:
        else
                in      reg,dx
        end if'''),
            (ports, '        out     dx, reg', '''        if reg eq ax
                local actual_port, write_done
                lea     r11,[rdx-0x4c]
                cmp     r11,[ac97_bus]
                jne     actual_port
                mov     [ac97_test_gate],ax
                jmp     write_done
        actual_port:
                out     dx,ax
        write_done:
        else
                out     dx,reg
        end if'''),
            ('drivers/audio/state.inc', 'ac97_sis db 0', 'ac97_sis db 0\nac97_test_gate dw 0'),
            (driver, '.codec_ready:\n        xor     ebx,ebx',
             '''.codec_ready:
        cmp     word [ac97_test_gate],0xa021
        je      .gate_valid
        mov     eax,FS_EIO
        jmp     .codec_error
.gate_valid:
        xor     ebx,ebx'''),
            # Check byte units before converting to Intel words for QEMU DMA.
            (driver, '        mov     [rax+rbx*8+4],ecx', '''        mov     r11d,r13d
        cmp     r14d,1
        jne     .length_valid
        add     r11d,r11d
.length_valid:
        cmp     ecx,r11d
        jne     .length_error
        shr     ecx,1
        mov     [rax+rbx*8+4],ecx
        jmp     .length_published
.length_error:
        mov     eax,FS_EIO
        ret
.length_published:'''),
        ])
        subprocess.run([sys.executable, HERE / 'run-app-checks.py',
                        '--bin-dir', fixture, '--jobs', '1', 'playnote'],
                       cwd=hardware['REPO'], check=True)
    print('PASS: SiS 7012 AC-link, analog gate, status offset and byte lengths with captured DMA audio')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    args = parser.parse_args()
    check_link()
    check(args.bin_dir.resolve())
