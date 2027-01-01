#!/usr/bin/env python3
"""Exercise the original BIOS payloads read from the desktop's two HD_LOAD paths."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
Fat32 = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))['Fat32']
build = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))['build_image']


def floppy(kernel):
    # Standard 1.44 MiB FAT12 layout. Map the kernel to clusters 2 and 4.
    image = bytearray(2880*512)
    struct.pack_into('<HBHBHHBHHHII', image, 11, 512, 1, 1, 2, 224, 2880, 0xf0, 9, 18, 2, 0, 0)
    image[510:512] = b'\x55\xaa'
    for offset in (512, 10*512):
        image[offset:offset+8] = bytes.fromhex('f0ffff 040000 ff0f')
    struct.pack_into('<11sB14xHI', image, 19*512, b'KERNEL  MNT', 32, 2, len(kernel))
    image[33*512:34*512] = kernel[:512]
    image[35*512:35*512+len(kernel)-512] = kernel[512:]
    return image


def boot(path, label):
    proc = subprocess.run([
        'qemu-system-x86_64', '-machine', 'pc', '-accel', 'tcg', '-m', '32',
        '-nodefaults', '-display', 'none', '-no-reboot', '-boot', 'c',
        '-drive', f'file={path},if=ide,format=raw,snapshot=on',
        '-device', 'isa-debug-exit,iobase=0xf4,iosize=1'], timeout=25)
    if proc.returncode != 33:
        raise ValueError(f'{label} kernel handoff failed, QEMU exited {proc.returncode}')
    print(f'PASS {label} FAT32, KOLIBRI.IMG, fragmented FAT12 KERNEL.MNT and v1 boot parameters')


def check(work, ramdisk):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    host = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    harness = work/'handoff'
    subprocess.run([host, "-iInclude 'fasm2.inc'", HERE/'legacy-handoff.asm', harness],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    data = harness.read_bytes()
    assert len(data) == 1028 and data[1024:] == b'TEST'
    fs = Fat32(ramdisk.read_bytes(), long_names=True)
    hd = fs.read('/SYS/HD_LOAD/MTLDR/MTLDR')
    usb = fs.read('/SYS/HD_LOAD/USB_BOOT/MTLD_F32')
    sector = fs.read('/SYS/HD_LOAD/USB_BOOT/BOOT_F32.BIN')
    assert 0x256 < len(hd) <= 8192 and 0 < len(usb) <= 0x5000
    assert len(sector) == 512 and sector[510:] == b'\x55\xaa'
    (work/'kernel.img').write_bytes(floppy(data[512:]))
    files = {'/KOLIBRI.IMG': work/'kernel.img'}
    disk = work/'test.raw'
    with disk.open('wb') as out:
        out.write(data[:512])
        out.write(hd)
        out.seek(2048*512)
        out.write(build(size_mib=34, manifest=files, hidden_sectors=2048, include_roms=False)[0])
    boot(disk, 'MTLDR')
    (work/'mtld_f32').write_bytes(usb)
    files['/MTLD_F32'] = work/'mtld_f32'
    volume = bytearray(build(size_mib=34, manifest=files, include_roms=False)[0])
    # Preserve the BPB and use the paired loader's real FAT32 routines.
    volume[:3] = sector[:3]
    volume[90:512] = sector[90:]
    disk.write_bytes(volume)
    boot(disk, 'MTLD_F32')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, help=argparse.SUPPRESS)
    parser.add_argument('--ramdisk', type=Path, default=ROOT/'build/fs-v1/disk-desktop.img')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-legacy-') as directory:
        check(Path(directory), args.ramdisk)
