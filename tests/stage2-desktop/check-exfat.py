#!/usr/bin/env python3
"""Read a native exFAT data volume and verify it receives no writes."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
import time

HERE = Path(__file__).resolve().parent
image_test = runpy.run_path(str(HERE / 'check-virtdisk.py'))
hw = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = hw['REPO']
SECTOR = 512
HEAP = 26
CLUSTERS = 108
LONG_NAME = 'Résumé fragmented.txt'
FRAGMENTED = bytes((index % 251 for index in range(700)))
LINEAR = bytes((index % 171 for index in range(630))) + bytes(94)


def checksum(data, bits, skip=()):
    result = 0
    mask = (1 << bits) - 1
    for offset, value in enumerate(data):
        if offset not in skip:
            result = (((result >> 1) | (result << (bits - 1))) + value) & mask
    return result


def volume(*, backup_only=True):
    image = bytearray((HEAP + CLUSTERS) * SECTOR)
    boot = bytearray(12 * SECTOR)
    boot[:11] = b'\xeb\x76\x90EXFAT   '
    struct.pack_into('<QQIIIIIIHHBBBBB', boot, 64, 0, len(image) // SECTOR,
                     24, 2, HEAP, CLUSTERS, 2, 0x124578ae, 0x100, 0, 9, 0, 1, 0x80, 0)
    struct.pack_into('<H', boot, 510, 0xaa55)
    for sector in range(1, 9):
        struct.pack_into('<I', boot, (sector + 1) * SECTOR - 4, 0xaa550000)
    struct.pack_into('<128I', boot, 11 * SECTOR,
                     *([checksum(boot[:11 * SECTOR], 32, (106, 107, 112))] * 128))
    image[:12 * SECTOR] = boot
    image[12 * SECTOR:24 * SECTOR] = boot
    if backup_only:
        image[4] ^= 1                   # requires the verified backup
    fat = 24 * SECTOR
    for cluster, target in ((0, 0xfffffff8), (1, 0xffffffff), (2, 7), (7, 0xffffffff),
                            (3, 0xffffffff), (4, 0xffffffff),
                            (8, 10), (10, 0xffffffff), (11, 0xffffffff)):
        struct.pack_into('<I', image, fat + cluster * 4, target)

    def address(cluster):
        return (HEAP + cluster - 2) * SECTOR

    upcase = {ord(letter): ord(letter.upper()) for letter in 'abcdefghijklmnopqrstuvwxyzé'}
    upcase_table = [0xffff, ord('a'), *(upcase[index] for index in range(ord('a'), ord('z') + 1)),
                    0xffff, ord('é') - ord('z') - 1, ord('É'), 0xffff, 65536 - ord('é') - 1]
    encoded = struct.pack(f'<{len(upcase_table)}H', *upcase_table)
    image[address(3):address(3) + len(encoded)] = encoded

    bitmap = bytearray(32)
    bitmap[0] = 0x81
    bitmap_bytes = (CLUSTERS + 7) // 8
    struct.pack_into('<IQ', bitmap, 20, 4, bitmap_bytes)
    for cluster in (2, 3, 4, 5, 6, 7, 8, 10, 11):
        index = cluster - 2
        image[address(4) + index // 8] |= 1 << (index % 8)
    upcase_entry = bytearray(32)
    upcase_entry[0] = 0x82
    struct.pack_into('<I', upcase_entry, 4, checksum(encoded, 32))
    struct.pack_into('<IQ', upcase_entry, 20, 3, len(encoded))

    def entry(name, cluster, size, valid, *, attributes=0x20, contiguous=False):
        units = name.encode('utf-16le')
        upper = ''.join(chr(upcase.get(ord(c), ord(c))) for c in name).encode('utf-16le')
        names = (len(units) + 29) // 30
        data = bytearray((2 + names) * 32)
        struct.pack_into('<BB2xH', data, 0, 0x85, names + 1, attributes)
        struct.pack_into('<II', data, 8, 0x585d1234, 0x585d5678)
        struct.pack_into('<BBxBHQ', data, 32, 0xc0, 3 if contiguous else 1,
                         len(units) // 2, checksum(upper, 16), 0)
        struct.pack_into('<Q4xIQ', data, 40, valid, cluster, size)
        for index in range(names):
            offset = 64 + index * 32
            data[offset] = 0xc1
            part = units[index * 30:(index + 1) * 30]
            data[offset + 2:offset + 2 + len(part)] = part
        struct.pack_into('<H', data, 2, checksum(data, 16, (2, 3)))
        return data

    fragmented = entry(LONG_NAME, 8, len(FRAGMENTED), len(FRAGMENTED))
    folder = entry('Nested', 11, SECTOR, SECTOR, attributes=0x10)
    linear = entry('Linear.bin', 5, len(LINEAR), 630, contiguous=True)
    info = entry('Info.txt', 0, 0, 0)
    root = bitmap + upcase_entry + (b'\x05' + bytes(31)) * 13 + fragmented + folder + info
    image[address(2):address(2) + SECTOR] = root[:SECTOR]
    tail = root[SECTOR:]
    image[address(7):address(7) + len(tail)] = tail
    image[address(11):address(11) + len(linear)] = linear
    image[address(5):address(5) + len(LINEAR)] = LINEAR[:630] + b'Z' * 94
    image[address(8):address(8) + SECTOR] = FRAGMENTED[:SECTOR]
    image[address(10):address(10) + len(FRAGMENTED) - SECTOR] = FRAGMENTED[SECTOR:]
    return image


def mbr_disk(contents):
    mbr = bytearray(SECTOR)
    struct.pack_into('<B3xB3xII', mbr, 446, 0, 7, 1, len(contents) // SECTOR)
    mbr[510:512] = b'\x55\xaa'
    return mbr + contents


def check_case(art, bin_dir, *, writable):
    art.mkdir(parents=True, exist_ok=True)
    data = art / 'exfat.img'
    original = mbr_disk(volume(backup_only=not writable))
    data.write_bytes(original)
    damaged = art / 'damaged.img'
    damaged_bytes = bytearray(original)
    if writable:
        damaged_bytes[cluster_offset(4) + 1] &= ~1      # cluster 10 falsely marked free
    else:
        damaged_bytes[24 * SECTOR] ^= 1                 # backup checksum
    damaged.write_bytes(damaged_bytes)
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    script = art / 'exfat.shs'
    commands = ('#SHS\ncp "1:/RÉSUMÉ FRAGMENTED.TXT" 0:/FRAG.BIN\n'
                      'cp 1:/Nested/../Nested/linear.bin 0:/LINEAR.BIN\n'
                      'cp 1:/Nested 0:/EXPORT\n'
                      'run /programs/exfatp.bin\n'
                      'touch 1:/Blocked.txt\n')
    if not writable:
        commands += 'touch 1:/Info.txt\ncp 2:/Nested/linear.bin 0:/BAD.BIN\n'
    script.write_text(commands + 'touch 0:/DONE.OK\n')
    manifest['/EXFAT.SHS'] = script
    probe = art / 'exfatp.bin'
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    flags = ['-iEXFAT_WRITE_PROBE = 1'] if writable else []
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", *flags, HERE / 'exfat-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/PROGRAMS/EXFATP.BIN'] = probe
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    launch = art / 'q'
    serial = launch / 'serial.log'
    with hw['machine'](launch, bin_dir, memory=256, serial=f'file:{serial}',
                       devices=('virtio-blk-pci,drive=boot', 'virtio-blk-pci,drive=data',
                                'virtio-blk-pci,drive=damaged'),
                       drives=(f'if=none,id=boot,format=raw,file={boot}',
                               f'if=none,id=data,format=raw,file={data}',
                               f'if=none,id=damaged,format=raw,file={damaged}')):
        deadline = time.monotonic() + 45
        while not serial.exists() or b'K64-FOUNDATION-OK' not in serial.read_bytes():
            if time.monotonic() >= deadline:
                raise AssertionError(f'boot did not reach desktop, see {serial}')
            time.sleep(0.1)
        ui = image_test['ImageDesktop'](launch)
        ui.click(32, 754)
        ui.click(100, 699)
        ui.type_line('term /exfat.shs')
        ui.keys('ret')

        def done(_):
            try:
                return image_test['Fat32'](boot.read_bytes()).read('/DONE.OK') == b''
            except image_test['Fat32Error']:
                return False

        ui.wait('exFAT commands completed', done, timeout=50)
    output = image_test['Fat32'](boot.read_bytes())
    assert output.read('/FRAG.BIN') == FRAGMENTED
    assert output.read('/LINEAR.BIN') == LINEAR
    assert output.read('/EXPORT/LINEAR.BIN') == LINEAR
    assert output.read('/PROBE.OK') == b'1'
    expected = updated(original) if writable else original
    assert data.read_bytes() == expected
    assert damaged.read_bytes() == damaged_bytes
    assert not any(entry.name == 'BAD.BIN' for entry in output.root())


def cluster_offset(cluster):
    return (1 + HEAP + cluster - 2) * SECTOR


def updated(original):
    expected = bytearray(original)
    expected[SECTOR + 112] = 0xff
    for cluster in (8, 10, 11):
        struct.pack_into('<I', expected, 25 * SECTOR + cluster * 4, 0)
    for cluster in (5, 6, 8, 10, 11):
        bit = cluster - 2
        expected[cluster_offset(4) + bit // 8] &= ~(1 << (bit % 8))

    root_tail = cluster_offset(7)
    for offset in (cluster_offset(2) + 480, root_tail, root_tail + 32, root_tail + 64,
                   root_tail + 96, root_tail + 128, root_tail + 160,
                   cluster_offset(11), cluster_offset(11) + 32, cluster_offset(11) + 64):
        expected[offset] &= 0x7f

    info = root_tail + 192
    expected[info + 4] = 0x22
    struct.pack_into('<III', expected, info + 8, 0x588d1234, 0x589f1357, 0x589f1357)
    expected[info + 20] = 177
    struct.pack_into('<H', expected, info + 2, checksum(expected[info:info + 96], 16, (2, 3)))
    return expected


def bitmap_disk(path, *, cycle):
    # Exceed one 64-sector scan while keeping the 128 MiB volume sparse.
    clusters = 64*SECTOR*8 + 3
    fat_sectors = (clusters + 2 + 127) // 128
    heap = 24 + fat_sectors
    sectors = heap + clusters
    original = volume(backup_only=False)
    chain = [4, *range(213, 149, -1)]
    prefix = bytearray((heap + max(chain))*SECTOR)
    prefix[:HEAP*SECTOR] = original[:HEAP*SECTOR]
    prefix[heap*SECTOR:(heap+CLUSTERS)*SECTOR] = original[HEAP*SECTOR:]
    for copy in (0, 12*SECTOR):
        struct.pack_into('<Q', prefix, copy + 72, sectors)
        struct.pack_into('<III', prefix, copy + 84, fat_sectors, heap, clusters)
        boot = prefix[copy:copy + 11*SECTOR]
        struct.pack_into('<128I', prefix, copy + 11*SECTOR,
                         *([checksum(boot, 32, (106, 107, 112))]*128))
    bitmap = bytearray((clusters + 7) // 8)
    bitmap[:(CLUSTERS + 7)//8] = original[(HEAP+2)*SECTOR:(HEAP+2)*SECTOR+(CLUSTERS+7)//8]
    for cluster in chain:
        bit = cluster - 2
        bitmap[bit//8] |= 1 << (bit % 8)
    bitmap[-1] = 0xfa                 # one allocated valid bit and five padding bits
    free = clusters - sum(byte.bit_count() for byte in bitmap[:-1]) - (bitmap[-1] & 7).bit_count()
    struct.pack_into('<Q', prefix, heap*SECTOR + 24, len(bitmap))
    for index, (cluster, target) in enumerate(zip(chain, chain[1:] + [0xffffffff])):
        if cycle and index == 35:
            target = chain[12]
        struct.pack_into('<I', prefix, 24*SECTOR + cluster*4, target)
        offset = (heap + cluster - 2)*SECTOR
        part = bitmap[index*SECTOR:(index+1)*SECTOR]
        prefix[offset:offset+len(part)] = part
    with path.open('wb') as stream:
        stream.write(prefix)
        stream.truncate(sectors*SECTOR)
    return clusters, free


def check_bitmap_scan(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    good, bad = art / 'bitmap.img', art / 'cycle.img'
    clusters, free = bitmap_disk(good, cycle=False)
    bitmap_disk(bad, cycle=True)
    probe = art / 'exfatp.bin'
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", '-iEXFAT_LARGE_SPACE = 1',
                    f'-iEXFAT_SPACE_CLUSTERS = {clusters}', f'-iEXFAT_SPACE_FREE = {free}',
                    HERE / 'exfat-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    manifest['/PROGRAMS/EXFATP.BIN'] = probe
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = art / 'guest'
    serial = guest / 'serial.log'
    disks = (boot, good, bad)
    with hw['machine'](guest, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=tuple(f'virtio-blk-pci,drive=d{i}' for i in range(len(disks))),
                       drives=tuple(f'if=none,id=d{i},format=raw,file={path}' for i, path in enumerate(disks))):
        ui = image_test['ImageDesktop'](guest)
        ui.wait('bitmap test boot', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        ui.keys('meta_l-r')
        ui.text('Run dialog', 214, 252, 'Open a program', 'ade8f4', alternate=((342, 372),))
        ui.type_line('exfatp')
        ui.keys('ret')

        def done(_):
            try:
                return image_test['Fat32'](boot.read_bytes()).read('/PROBE.OK') == b'1'
            except image_test['Fat32Error']:
                return False

        ui.wait('exFAT bitmap scan completed', done)
    print('PASS exFAT bitmap resumability, fragmented clusters, padding and a cyclic bitmap')


def check(art, bin_dir):
    with ThreadPoolExecutor(max_workers=2) as pool:
        jobs = [pool.submit(check_case, art / label, bin_dir, writable=writable)
                for label, writable in (('backup', False), ('writable', True))]
        for job in jobs:
            job.result()
    print('exFAT read, backup protection, metadata, deletion, free space and FAT checks passed')
    check_bitmap_scan(art / 'bitmap-scan', bin_dir)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path, nargs='?')
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    if args.art is None:
        with tempfile.TemporaryDirectory(prefix='k64-exfat-') as directory:
            check(Path(directory), args.bin_dir.resolve())
    else:
        check(args.art.resolve(), args.bin_dir.resolve())
