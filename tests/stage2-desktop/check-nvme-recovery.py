#!/usr/bin/env python3
"""Exercise D3hot BAR loss, unaligned 4Kn writes and NVMe completion errors."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
base = runpy.run_path(str(HERE/'check-nvme.py'))
hw = base['HW']
ROOT = base['ROOT']


def check(work, bin_dir):
    # Firmware power management is simulated. BAR sizing, DMA, queues,
    # controller errors and all file transfers use QEMU's NVMe device.
    pci = 'drivers/block/nvme-pci.inc'
    anchor = '        k64_report kmsg_nvme_disk_ok, .fail'
    probe = (HERE/'nvme-io-probe.inc').read_text()
    fixture = hw['fixture_kernel'](work/'fixture', bin_dir, [
        (pci, '        call    pci_find_capability', '''        cmp     r8b,1
        jne     .failed
        lea     ecx,[rbx+0xe0]
        clc'''),
        (pci, '        mov     r15d,ecx\n        call    pci_cfg_read',
         '        mov     r15d,ecx\n        mov     eax,0x8103'),
        (pci, '        call    pci_cfg_write_sized', '''        cmp     cl,0xe4
        jne     .failed
        cmp     r8d,2
        jne     .failed
        cmp     r9w,0x100
        jne     .failed
        lea     ecx,[rbx+4]
        xor     edx,edx
        call    pci_cfg_write
        lea     ecx,[rbx+0x10]
        xor     edx,edx
        call    pci_cfg_write
        add     ecx,4
        xor     edx,edx
        call    pci_cfg_write'''),
        (pci, '        mov     ecx,r15d\n        call    pci_cfg_read',
         '        mov     ecx,r15d\n        cmp     cl,0xe4\n        jne     .failed\n        mov     eax,0x8100'),
        ('drivers/block/nvme-io.inc', 'nvme_rw_command:', probe+'\nnvme_rw_command:'),
        ('drivers/block/nvme-state.inc', 'nvme_cursor:', 'nvme_test_buf: db 32*512 dup 0\nnvme_cursor:'),
        ('core/foundation.inc', anchor, anchor+'\n        call    nvme_io_probe'),
    ])
    disk = work/'mbr.raw'
    payload = (ROOT/'build/fs-v1/disk-desktop.img').read_bytes()
    mbr = bytearray(512)
    struct.pack_into('<B3xB3xII', mbr, 446, 0, 12, 256, len(payload)//4096)
    mbr[510:] = b'\x55\xaa'
    with disk.open('wb') as f:
        f.write(mbr)
        f.seek(64*512)
        f.write(b'\xaa' * (32*512))
        f.seek(256*4096)
        f.write(payload)
    art = work/'machine'
    serial = art/'serial.log'
    trace = base['TRACE'] + ('pci_nvme_err_invalid_lba_range',)
    with hw['machine'](art, fixture, memory=256, serial=f'file:{serial}', trace=trace,
                       **base['devices']([('n0', 7, disk, 4096)])):
        base['boot'](art, serial, True)
        assert 'K64-NVME-IO-PROBE-OK' in serial.read_text()
    assert 'pci_nvme_err_invalid_lba_range' in (art/'qemu.log').read_text()
    with disk.open('rb') as f:
        assert f.read(512) == mbr
        f.seek(64*512)
        assert f.read(32*512) == b'\xaa'*512 + b's'*(30*512) + b'\xaa'*512
    print('PASS NVMe simulated D3hot BAR loss, 4Kn MBR, partial block guards, bounds and error recovery')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-nvme-io.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
