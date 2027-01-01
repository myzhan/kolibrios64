#!/usr/bin/env python3
"""Read volume labels through the native syscall and Files."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor

HERE = Path(__file__).resolve().parent
image_test = runpy.run_path(str(HERE / 'check-virtdisk.py'))
hw = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = hw['REPO']
builder = image_test['builder']


def data_volumes(art):
    ext = runpy.run_path(str(HERE / 'check-ext.py'))
    exfat = runpy.run_path(str(HERE / 'check-exfat.py'))
    ntfs = runpy.run_path(str(HERE / 'check-ntfs.py'))
    ext4, _, _ = ext['make_ext'](True)
    ext4[1024+120:1024+136] = b'Archive EXT4'.ljust(16, b'\0')
    ext['seal_super'](ext4)
    exfat_image = exfat['volume'](backup_only=True)
    label = 'Données 🚀'.encode('utf-16le')
    start = exfat['HEAP']*512 + 64
    exfat_image[start:start+32] = (bytes((0x83, len(label)//2)) + label).ljust(32, b'\0')
    ntfs_image = bytearray(ntfs['volume']())
    record = ntfs['file_record'](3, ntfs['resident'](0x60, 'NTFS: café'.encode('utf-16le')))
    start = ntfs['SECTOR'] + 43*ntfs['CLUSTER']
    ntfs_image[start:start+len(record)] = record
    paths = (art / 'ext4.img', art / 'exfat.img', art / 'ntfs.img')
    for path, data in zip(paths, (ext4, exfat_image, ntfs_image)):
        path.write_bytes(data)
    return [f'if=none,id=d{i},format=raw,file={path}' for i, path in enumerate(paths)], [
        f'virtio-blk-pci,drive=d{i}' for i in range(len(paths))]


def optical_volumes(art):
    model = runpy.run_path(str(HERE / 'check-xfs.py'))
    xfs = bytearray(model['make_volume'](5))
    header = xfs[:512]
    header[108:120] = b'XFS Volume'.ljust(12, b'\0')
    struct.pack_into('<I', header, 224, 0)
    model['checksum'](header, 224)
    xfs[:512] = header
    xfs_path = art / 'xfs.img'
    xfs_path.write_bytes(xfs)
    iso = image_test['make_iso'](True)
    offset = 17*image_test['ISO_BLOCK'] + 40
    iso[offset:offset+32] = 'Media é'.ljust(16).encode('utf-16be')
    iso_path = art / 'disc.iso'
    iso_path.write_bytes(iso)
    return [f'if=none,id=xfs,format=raw,file={xfs_path}',
            f'if=none,id=disc,media=cdrom,format=raw,file={iso_path}'], [
                'virtio-blk-pci,drive=xfs', 'ide-cd,drive=disc,bus=ide.1']


def check(art, bin_dir, files, *, optical):
    art.mkdir()
    drives, devices = (optical_volumes if optical else data_volumes)(art)
    probe = art / 'volnames.bin'
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    flags = ['-iOPTICAL_LABELS = 1'] if optical else []
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", *flags, HERE / 'volume-label-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    manifest['/PROGRAMS/FILES.BIN'] = files
    manifest['/PROGRAMS/VOLNAMES.BIN'] = probe
    if optical:
        after_swap = art / 'volnew.bin'
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", '-iREPLACEMENT_LABEL = 1',
                        HERE / 'volume-label-probe.asm', after_swap],
                       env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
        manifest['/PROGRAMS/VOLNEW.BIN'] = after_swap
    boot = art / 'boot.img'
    data = bytearray(builder['build_image'](manifest=manifest)[0])
    for sector in (0, 6):
        offset = sector*512 + 71
        data[offset:offset+11] = 'ДИСК'.encode('cp866').ljust(11)
    boot.write_bytes(data)
    drives.insert(0, f'if=none,id=boot,format=raw,file={boot}')
    devices.insert(0, 'virtio-blk-pci,drive=boot')
    guest = art / 'guest'
    serial = guest / 'serial.log'
    with hw['machine'](guest, bin_dir, serial=f'file:{serial}', memory=256, devices=devices, drives=drives):
        ui = image_test['ImageDesktop'](guest)
        ui.wait('volume label boot', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def run(command):
            ui.keys('meta_l-r')
            ui.text('Run dialog', 214, 252, 'Open a program', 'ade8f4', alternate=((342, 372),))
            ui.type_line(command)
            ui.keys('ret')

        run('volnames')

        def finished(path):
            volume = image_test['Fat32'](boot.read_bytes())
            try:
                return struct.unpack('<Qq', volume.read(path))
            except image_test['Fat32Error']:
                return False

        step, status = ui.wait('volume label syscall checks', lambda _: finished('/VOLNAMES.OK'))
        if step:
            raise ValueError(f'volume label probe failed at step {step}, status {status}')
        if optical:
            replacement = art / 'replacement.iso'
            primary = image_test['make_iso']()
            offset = 16*image_test['ISO_BLOCK'] + 40
            primary[offset:offset+32] = b'Replacement CD'.ljust(32)
            replacement.write_bytes(primary)
            hw['monitor'](guest, 'eject -f disc')
            reply = hw['monitor'](guest, f'change disc {replacement} raw')
            if 'error' in reply.lower():
                raise ValueError(f'QEMU could not replace the optical disc: {reply}')
            run('volnew')
            step, status = ui.wait('label syscall after replacing media', lambda _: finished('/VOLNEW.OK'))
            if step:
                raise ValueError(f'optical replacement label probe failed at step {step}, status {status}')
            run('files /cd0/1/')
            ui.text('Files shows the replacement optical label', 580, 368, 'Replacement CD', 'acbccd')
        else:
            run('files 1:/sample')
            ui.text('Files shows the EXT label', 580, 368, 'Archive EXT4', 'acbccd')
    if optical:
        print('PASS XFS, Joliet and ISO 9660 labels, including optical replacement')
    else:
        print('PASS FAT32 CP866, EXT4, exFAT, NTFS labels, user buffer checks and Files display')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--files', type=Path, default=ROOT / 'build/user-files/files.bin')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-volume-label.', dir='/tmp') as directory:
        art = Path(directory).resolve()
        with ThreadPoolExecutor(max_workers=2) as pool:
            jobs = [pool.submit(check, art / name, options.bin_dir.resolve(),
                                options.files.resolve(), optical=optical)
                    for name, optical in (('data', False), ('optical', True))]
            for job in jobs:
                job.result()
