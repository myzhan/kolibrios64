#!/usr/bin/env python3
"""Build or check an MBR disk with two independent FAT32 volumes."""

import argparse
from pathlib import Path
import runpy
import struct
import tempfile
import time

REPO = Path(__file__).resolve().parents[2]
builder = runpy.run_path(str(REPO / 'tools/build-fat32-image.py'))
native = runpy.run_path(str(REPO / 'tests/stage2-desktop/check-native.py'))
runtime = runpy.run_path(str(REPO / 'tests/stage2-desktop/check-runtime.py'))
Fat32 = native['Fat32']
monitor = native['monitor']
SECTOR_BYTES = 512
PARTITION_STARTS = (2048, 2048 + 34 * 2048)
PARTITION_SIZES = (34, 36)
PAYLOAD = bytes(range(256)) * 400 + b'\x00end'


def prepare(disk, near_full_move=False):
    manifest = builder['load_manifest'](REPO / 'tests/stage2-desktop/native-manifest.json')
    image = bytearray((PARTITION_STARTS[1] + PARTITION_SIZES[1] * 2048) * SECTOR_BYTES)
    image[510:512] = b'\x55\xaa'
    with tempfile.TemporaryDirectory() as directory:
        private = Path(directory)
        source = private / 'source.bin'
        source.write_bytes(PAYLOAD)
        zero = private / 'zero.txt'
        zero.write_bytes(b'ZERO')
        one = private / 'one.txt'
        one.write_bytes(b'ONE!')
        transfer = private / 'transfer.txt'
        transfer.write_bytes(b'DATA')
        first_files = dict(manifest, **{'/SOURCE.BIN': str(source), '/MARK.TXT': str(zero),
                                      '/XFER.TXT': str(transfer)})
        if near_full_move:
            first_files.update({'/SHARED/A.TXT': str(transfer), '/SHARED/B.TXT': str(transfer)})
        manifests = (first_files, {'/MARK.TXT': str(one)})
        for index, (start, size, files) in enumerate(zip(
                PARTITION_STARTS, PARTITION_SIZES, manifests)):
            volume, geometry = builder['build_image'](size, files)
            fat = Fat32(volume)
            free = fat.clusters - len(native['allocated'](fat))
            if index == 1 and near_full_move:
                filler = private / 'filler.bin'
                with filler.open('wb') as stream:
                    stream.truncate((free - 24) * fat.cluster_bytes)
                volume, geometry = builder['build_image'](size, dict(files, **{'/FILLER.BIN': str(filler)}))
                free = 24
            struct.pack_into('<B3xB3xII', image, 446 + index * 16,
                             0x80 if index == 0 else 0, 0x0c, start,
                             geometry['total_sectors'])
            offset = start * SECTOR_BYTES
            image[offset:offset + len(volume)] = volume
            if index == 0:
                root = offset + fat.root_start
                slot = next(i for i in range(root, root + fat.bps, 32)
                            if image[i:i + 11] == b'XFER    TXT')
                image[slot + 11] = 0x22    # writable, hidden and archive
                if near_full_move:
                    a = fat.resolve('/SHARED/A.TXT').cluster
                    b = fat.resolve('/SHARED/B.TXT').cluster
                    directory = offset + fat.cluster_off(fat.resolve('/SHARED').cluster)
                    image[directory + 2 * 32 + 11] = 0x20
                    image[directory + 3 * 32 + 11] = 0x20
                    struct.pack_into('<H', image, directory + 3 * 32 + 20, a >> 16)
                    struct.pack_into('<H', image, directory + 3 * 32 + 26, a & 0xffff)
                    for mirror in range(fat.nfats):
                        table = offset + fat.fat_start + mirror * fat.spf * fat.bps
                        struct.pack_into('<I', image, table + b * 4, 0)
                    free += 1
            for sector in (1, 7):
                struct.pack_into('<II', image, offset + sector * SECTOR_BYTES + 488, free, 2)
            if index == 1:
                # The primary is valid, but the backup is unrecognised.
                image[offset + 7 * SECTOR_BYTES] = 0
    # A valid-looking BPB claims a volume larger than its partition.
    first_boot = PARTITION_STARTS[0] * SECTOR_BYTES
    image[SECTOR_BYTES:2 * SECTOR_BYTES] = image[first_boot:first_boot + SECTOR_BYTES]
    struct.pack_into('<B3xB3xII', image, 446 + 2 * 16, 0, 0x0b, 1,
                     PARTITION_STARTS[0] - 1)
    # The final entry starts beyond the end of the device.
    struct.pack_into('<B3xB3xII', image, 446 + 3 * 16, 0, 0x0c,
                     len(image) // SECTOR_BYTES, 16)
    disk.write_bytes(image)


def read_partitions(disk):
    image = disk.read_bytes()
    partitions = tuple(image[start * SECTOR_BYTES:(start + size * 2048) * SECTOR_BYTES]
                       for start, size in zip(PARTITION_STARTS, PARTITION_SIZES))
    return image[:PARTITION_STARTS[0] * SECTOR_BYTES], partitions


def check(art, disk, near_full_move=False):
    disk_prefix, originals = read_partitions(disk)
    info_sectors = tuple((volume[SECTOR_BYTES:2 * SECTOR_BYTES],
                          volume[7 * SECTOR_BYTES:8 * SECTOR_BYTES])
                         for volume in originals)
    before_target = Fat32(originals[1]) if near_full_move else None
    if not near_full_move:
        original_clusters = [native['allocated'](Fat32(data)) for data in originals]
    original = Fat32(originals[0])
    start = original.root_start
    entry = next(original.data[i:i + 32] for i in range(start, start + original.bps, 32)
                 if original.data[i:i + 11] == b'XFER    TXT')
    original_metadata = entry[11:20] + entry[22:26]
    del original
    del originals
    deadline = time.monotonic() + 30
    serial = art / 'serial.log'
    while time.monotonic() < deadline:
        if serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text():
            break
        time.sleep(0.15)
    else:
        raise ValueError('desktop did not boot from the MBR disk')

    def keys(*names):
        for name in names:
            reply = monitor(art, f'sendkey {name} 30')
            if 'invalid parameter' in reply.lower():
                raise ValueError(f'QEMU rejected {name}')
            time.sleep(0.16)

    def click(x, y, target_x, target_y):
        while (x, y) != (target_x, target_y):
            dx = min(127, max(-127, target_x - x))
            dy = min(127, max(-127, target_y - y))
            monitor(art, f'mouse_move {dx} {dy}')
            x += dx
            y += dy
            time.sleep(0.06)
        for pressed in (1, 0):
            monitor(art, f'mouse_button {pressed}')
            time.sleep(0.18)

    def heading(path, screenshot):
        pixels = runtime['glyph_line'](path + ' ', b'\xad\xe8\xf4', b'\x18\x25\x32')
        deadline = time.monotonic() + 10
        while time.monotonic() < deadline:
            frame = runtime['logical_capture'](art, screenshot)
            if runtime['crop'](frame, 204, 232, (len(path) + 1) * 8, 16) == pixels:
                return
            time.sleep(0.15)
        raise ValueError(f'Files did not show {path!r}')

    def volumes():
        return tuple(Fat32(partition) for partition in read_partitions(disk)[1])

    x, y = 517, 387
    for tx, ty in runtime['FILES_CLICKS']:
        click(x, y, tx, ty)
        x, y = tx, ty
    heading('0:/', 'volume-0.ppm')
    keys('down', 'ret', 'down', 'down', 'f9', 'y' if near_full_move else 'v', 'ret')

    deadline = time.monotonic() + 15
    while time.monotonic() < deadline:
        first, second = volumes()
        names = {entry.name for entry in first.root()}
        if 'FAIL.TXT' in names:
            raise ValueError(f'volume probe failed at {first.read("/FAIL.TXT")!r}')
        if 'PASS.TXT' in names and first.read('/PASS.TXT') == b'DATA':
            break
        time.sleep(0.20)
    else:
        raise ValueError('volume probe did not finish')
    if near_full_move:
        if first.read('/FAILTREE/BIG.BIN') != PAYLOAD:
            raise ValueError('a failed move changed the source tree')
        if [e.as_dict() for e in second.root()] != [e.as_dict() for e in before_target.root()]:
            raise ValueError('a failed move published a target name')
        if native['allocated'](second) != native['allocated'](before_target):
            raise ValueError('a failed move leaked target clusters')
        native['check_mirrors'](second)
        if (first.resolve('/SHARED/A.TXT').cluster != first.resolve('/SHARED/B.TXT').cluster
                or first.read('/SHARED/B.TXT') != b'DATA'):
            raise ValueError('cross-linked source rejection changed the shared file')
        print('PASS: disk-full directory move preserves the source and frees target allocations')
        print('PASS: cross-linked source files are refused before releasing any source cluster')
        try:
            monitor(art, 'quit')
        except OSError:
            pass
        return
    for volume, initial in zip((first, second), original_clusters):
        native['check_new_chains'](volume, initial)
        native['check_mirrors'](volume)
    print('PASS: suspended directory move and removal respect late pins and release new chains')
    if second.read('/STREAM.TXT') != b'DATADATA' or 'STREAM.TXT' in names:
        raise ValueError('staged writes did not stay on their original volume')
    print('PASS: invalid partition bounds are rejected; descriptor and stream volumes stay independent')
    for name in ('IBM.CH8', 'TETRIS1.CH8'):
        if first.read('/ROMS/' + name) != second.read('/ROMCOPY/' + name):
            raise ValueError('recursive copy between volumes changed a payload')
    print('PASS: directory copy between volumes preserves both ROM files')
    if second.read('/SMTO.BIN') != b'a' * 16384 + b'b' * 173:
        raise ValueError('staged cross-volume move changed the block or tail')
    if {'K64~0001', 'XFER.TXT', 'SMFROM.BIN'} & names:
        raise ValueError('cross-volume move left a source entry')
    if (second.read('/K64~0001/CHILD/K64~0001.TXT') != b'DATA'
            or second.read('/K64~0001.TXT') != b'DATA'):
        raise ValueError('cross-volume move changed the file or a descendant')
    parent = second.resolve('/K64~0001').cluster
    child = second.resolve('/K64~0001/CHILD').cluster
    for cluster, expected in ((parent, 0), (child, parent)):
        offset = second.cluster_off(cluster) + 32
        dotdot = second.data[offset:offset + 32]
        actual = (int.from_bytes(dotdot[20:22], 'little') << 16
                  | int.from_bytes(dotdot[26:28], 'little'))
        if dotdot[:11] != b'..         ' or actual != expected:
            raise ValueError('cross-volume move retained a foreign parent cluster')
    root = second.root_start
    entry = next(second.data[i:i + 32] for i in range(root, root + second.bps, 32)
                 if second.data[i:i + 11] == b'K64~0001TXT')
    if entry[11:20] + entry[22:26] != original_metadata:
        raise ValueError('cross-volume file move changed FAT attributes or timestamps')
    print('PASS: cross-volume file and directory moves preserve data and respect source pins')

    keys('backspace')
    heading('0:/', 'volume-0-back.ppm')
    root_names = [entry.name for entry in first.readdir()]
    keys(*(['down'] * root_names.index('SOURCE.BIN')))
    keys('f5', '1', 'shift-semicolon', 'slash', 'd', 'e', 's', 't',
         'dot', 'b', 'i', 'n', 'ret')
    click(*runtime['FILES_CLICKS'][-1], 314, 255)
    heading('1:/', 'volume-1.ppm')
    first, second = volumes()
    if second.read('/DEST.BIN') != PAYLOAD:
        raise ValueError('Files copy from volume 0 to volume 1 changed the payload')
    root_names = [entry.name for entry in second.readdir()]
    keys(*(['down'] * root_names.index('DEST.BIN')), 'ret')
    heading('1:/DEST.BIN', 'volume-1-preview.ppm')
    keys('backspace', 'f5', '0', 'shift-semicolon', 'slash', 'b', 'a', 'c', 'k',
         'dot', 'b', 'i', 'n', 'ret')
    keys('f7', 'slash', 'w', 'o', 'r', 'k', 'ret')
    keys('f6')
    heading('0:/', 'volume-wrap.ppm')
    first, second = volumes()
    if first.read('/BACK.BIN') != PAYLOAD or first.read('/SOURCE.BIN') != PAYLOAD:
        raise ValueError('Files copy back to volume 0 changed a payload')
    if not second.resolve('/WORK').is_dir or 'WORK' in {entry.name for entry in first.root()}:
        raise ValueError('absolute local directory creation crossed volumes')
    keys('f6')
    heading('1:/', 'volume-move-source.ppm')
    source_names = [entry.name for entry in second.readdir()]
    keys(*(['down'] * source_names.index('K64~0001')), 'f2',
         '0', 'shift-semicolon', 'slash', *'ui', 'spc', *'returned', 'spc', *'tree', 'ret')
    first, second = volumes()
    if (first.read('/K64~0001/CHILD/K64~0001.TXT') != b'DATA'
            or 'K64~0001' in {entry.name for entry in second.root()}):
        raise ValueError('Files F2 did not move the directory back across volumes')
    print('PASS: Files F2 moves a long-name directory between volumes')
    for volume in (first, second):
        native['check_mirrors'](volume)
    actual_prefix, partitions = read_partitions(disk)
    if actual_prefix != disk_prefix:
        raise ValueError('a FAT write changed sectors before the mounted volumes')
    for index, partition in enumerate(partitions):
        for sector, original in zip((1, 7), info_sectors[index]):
            expected = bytearray(original)
            if sector == 1 or index == 0:
                struct.pack_into('<II', expected, 488, 0xffffffff, 0xffffffff)
            offset = sector * SECTOR_BYTES
            if partition[offset:offset + SECTOR_BYTES] != expected:
                raise ValueError(f'FSInfo update on volume {index}, sector {sector} differs')
        (art / f'volume-{index}.img').write_bytes(partition)
    print('PASS: Files copies both ways, preserving MBR, FAT mirrors and unrecognised FSInfo')
    try:
        monitor(art, 'quit')
    except OSError:
        pass


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('disk', type=Path)
    runner = parser.add_mutually_exclusive_group(required=True)
    runner.add_argument('--prepare', action='store_true')
    runner.add_argument('--art-dir', type=Path)
    parser.add_argument('--near-full-move', action='store_true',
                        help='use the near-full second volume and verify failed-move rollback')
    args = parser.parse_args()
    try:
        if args.prepare:
            prepare(args.disk.resolve(), args.near_full_move)
        else:
            check(args.art_dir.resolve(), args.disk.resolve(), args.near_full_move)
    except (OSError, ValueError, native['Fat32Error']) as error:
        parser.exit(1, f'FAIL: {error}\n')
