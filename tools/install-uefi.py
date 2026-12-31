#!/usr/bin/env python3
"""Install a KolibriOS64 image on an explicitly mounted FAT32 EFI partition.

Use a trusted image. For downloads supply the SHA-256 from a trusted source.
The installer never formats media, edits NVRAM or replaces existing files.
"""
import argparse
from contextlib import ExitStack
import hashlib
import os
from pathlib import Path
import runpy
import signal
import stat
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]
FAT = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))
MIB = 1024 * 1024
IMAGE = ROOT/'build/fasm2/KolibriOS64.img'
LOADER = 'BOOTX64.EFI'
KERNEL = 'KERNEL64.BIN'
RAMDISK = 'RAMDISK.IMG'
# Publish the entry point last, after both inputs are on disk.
SOURCES = {KERNEL: '/EFI/KERNEL64.BIN', RAMDISK: '/EFI/RAMDISK.IMG',
           LOADER: '/EFI/BOOT/BOOTX64.EFI'}


def require(ok, message):
    if not ok:
        raise ValueError(message)


def volume(data, lba):
    fs = FAT['Fat32'](data)
    require(fs.bps == 512 and fs.total_sectors * 512 == len(data) and
            struct.unpack_from('<I', data, 28)[0] == lba, 'unexpected FAT32 geometry')
    require(fs.reserved >= 7 and data[:512] == data[6*512:7*512], 'bad backup BPB')
    a = fs.reserved * 512
    b = a + fs.spf * 512
    require(fs.nfats == 2 and data[a:b] == data[b:b+(b-a)], 'FAT copies disagree')
    return fs


def check_loader(efi):
    require(len(efi) >= 64 and efi[:2] == b'MZ', 'missing EFI DOS header')
    pe, = struct.unpack_from('<I', efi, 60)
    require(64 <= pe <= len(efi)-24, 'invalid PE header offset')
    sig, machine, count = struct.unpack_from('<4sHH', efi, pe)
    size, = struct.unpack_from('<H', efi, pe+20)
    opt = pe+24
    require(sig == b'PE\0\0' and machine == 0x8664 and size >= 112 and
            opt+size+40*count <= len(efi), 'invalid x86-64 PE header')
    require(struct.unpack_from('<H', efi, opt)[0] == 0x20b and
            struct.unpack_from('<H', efi, opt+68)[0] == 10, 'expected PE32+ EFI application')
    entry, = struct.unpack_from('<I', efi, opt+16)
    executable = False
    for i in range(count):
        start = opt + size + 40*i
        va, length, offset = struct.unpack_from('<III', efi, start+12)
        flags, = struct.unpack_from('<I', efi, start+36)
        require(offset+length <= len(efi), 'truncated PE section')
        if flags & 0x20000000 and va <= entry < va+length:
            executable = True
    require(executable, 'EFI entry point outside executable sections')


def check_ramdisk_size(size):
    # Match K64_BOOT_RAMDISK_MAX, including 16 MiB tail chunks.
    require(0 < size <= 148*MIB and not size % 512, 'invalid RAM disk size')


def check_payloads(files):
    check_loader(files[LOADER])
    kernel = files[KERNEL]
    require(len(kernel) > 40, 'truncated kernel header')
    magic, entry, stack, start, end = struct.unpack_from('<8sQQQQ', kernel)
    require(magic == b'KERNEL64' and 40 <= entry < len(kernel) and not (start or end),
            'invalid kernel entry or header')
    require(4096 <= stack <= 16*MIB and not stack % 4096 and
            len(kernel)+stack <= 64*MIB, 'invalid kernel or stack size')
    ramdisk = files[RAMDISK]
    check_ramdisk_size(len(ramdisk))
    desktop = volume(ramdisk, 0)
    require(desktop.read('/PROGRAMS/RUN.BIN', 0, 8) == b'K64APP01',
            'missing native desktop launcher')


def extract(image, sha256=None):
    with image.open('rb') as stream:
        info = os.fstat(stream.fileno())
        # Allow a 148 MiB RAM disk, a 64 MiB kernel and the outer FAT volume.
        require(stat.S_ISREG(info.st_mode) and 512 <= info.st_size <= 224*MIB,
                'expected a regular KolibriOS64.img file')
        data = stream.read(info.st_size+1)
    require(len(data) == info.st_size, 'image size changed during read')
    if sha256 is not None:
        require(hashlib.sha256(data).hexdigest() == sha256.lower(), 'image SHA-256 mismatch')
    lba, sectors = struct.unpack_from('<II', data, 454)
    require(data[510:512] == b'\x55\xaa' and data[450] == 0xef and
            not any(data[462:510]) and lba and (lba+sectors)*512 == len(data),
            'expected a single EFI partition from the Ventoy build')
    try:
        esp = volume(data[lba*512:], lba)
        files = {}
        used = set()
        for directory in ('/', '/EFI', '/EFI/BOOT'):
            for e in esp.readdir(directory):
                chain = esp.cluster_chain(e.cluster)
                require(chain and not used.intersection(chain), 'empty or overlapping ESP chains')
                used.update(chain)
        for name, path in SOURCES.items():
            files[name] = esp.read(path)
        check_payloads(files)
    except FAT['Fat32Error'] as exc:
        raise ValueError(f'invalid FAT32 contents: {exc}') from exc
    return files


def existing(fd, name):
    # Also enforce FAT name semantics on a case-sensitive staging mount.
    names = [item for item in os.listdir(fd) if item.casefold() == name.casefold()]
    require(len(names) <= 1, f'ambiguous directory entries for {name}')
    return names[0] if names else None


def write_verified(fd, payload):
    remaining = memoryview(payload)
    while remaining:
        n = os.write(fd, remaining)
        if not n:
            raise OSError('short write')
        remaining = remaining[n:]
    os.fsync(fd)
    os.lseek(fd, 0, os.SEEK_SET)
    pos = 0
    while pos < len(payload):
        block = os.read(fd, MIB)
        if not block or block != payload[pos:pos+len(block)]:
            raise OSError('installed bytes differ from the source')
        pos += len(block)
    if os.read(fd, 1):
        raise OSError('unexpected trailing data')


def install(files, target, mode):
    """Confine all creation and rollback to the opened directory tree."""
    require(mode in ('disk', 'usb'), 'invalid installation mode')
    flags = os.O_RDONLY | os.O_DIRECTORY | os.O_NOFOLLOW
    created = []
    with ExitStack() as handles:
        root = os.open(target, flags)
        handles.callback(os.close, root)

        def subdir(parent, name):
            found = existing(parent, name)
            if found is None:
                os.mkdir(name, dir_fd=parent)
                identity = os.stat(name, dir_fd=parent, follow_symlinks=False)
                created.append((parent, name, identity, os.rmdir))
            fd = os.open(found or name, flags, dir_fd=parent)
            handles.callback(os.close, fd)
            return fd

        try:
            efi = subdir(root, 'EFI')
            folder = 'BOOT' if mode == 'usb' else 'KolibriOS64'
            boot = subdir(efi, folder)
            destinations = {name: boot if mode == 'disk' or name == LOADER else efi
                            for name in SOURCES}
            for name, parent in destinations.items():
                if existing(parent, name):
                    raise FileExistsError(f'refusing to overwrite {name}')
            for name, parent in destinations.items():
                fd = os.open(name, os.O_RDWR | os.O_CREAT | os.O_EXCL | os.O_NOFOLLOW,
                             0o644, dir_fd=parent)
                try:
                    created.append((parent, name, os.fstat(fd), os.unlink))
                    write_verified(fd, files[name])
                finally:
                    os.close(fd)
        except BaseException:
            for parent, name, identity, remove in reversed(created):
                try:
                    current = os.stat(name, dir_fd=parent, follow_symlinks=False)
                    if os.path.samestat(current, identity):
                        remove(name, dir_fd=parent)
                except FileNotFoundError:
                    pass
                except OSError as error:
                    print(f'Could not roll back {name}: {error}', file=sys.stderr)
            raise
    return f'\\EFI\\{folder}\\{LOADER}'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--image', type=Path, default=IMAGE, help='Ventoy-compatible KolibriOS64.img')
    parser.add_argument('--target', type=Path, required=True, help='root directory of a mounted FAT32 ESP')
    parser.add_argument('--mode', choices=('disk', 'usb'), required=True,
                        help='disk uses EFI/KolibriOS64, usb uses the removable media fallback')
    parser.add_argument('--sha256', help='expected SHA-256 digest of the complete source image')
    args = parser.parse_args()

    def terminate(*_):
        raise InterruptedError('installation interrupted')

    signal.signal(signal.SIGTERM, terminate)
    try:
        files = extract(args.image, args.sha256)
        path = install(files, args.target, args.mode)
    except (OSError, ValueError) as error:
        parser.exit(1, f'Installation failed: {error}\n')
    print(f'Installed and verified {path} on {args.target}')
    if args.mode == 'disk':
        print('Select this file in your x64 UEFI boot manager. No boot entries were changed.')


if __name__ == '__main__':
    main()
