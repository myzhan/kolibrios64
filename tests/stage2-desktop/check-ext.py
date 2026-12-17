#!/usr/bin/env python3
"""Check native EXT mounts and copying sparse files into a FAT32 boot disk."""
import argparse
import binascii
from datetime import datetime, timezone
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
import time
from uuid import UUID

HERE = Path(__file__).resolve().parent
image_test = runpy.run_path(str(HERE / 'check-virtdisk.py'))
hw = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = hw['REPO']
SECTOR = 512
HEADER = b'EXT native bytes'
OVERWRITE = b'overwrite-data!'
CREATED = b'hello\n\rmore\n\r'
LEAF_APPEND = b'leaf\n\r'
DX_SEED = (0x12345678, 0x78563412, 0x13579bdf, 0xabcdef01)


def dir_hash(name, version=1, *, unsigned=False):
    words = list(DX_SEED)
    mask = (1 << 32) - 1
    chars = [byte if unsigned or byte < 128 else byte - 256 for byte in name]
    if version == 0:
        first, second = 0x12a3fe2d, 0x37abe8f9
        for char in chars:
            mixed = (second + (first ^ ((char * 7152373) & mask))) & mask
            first, second = mixed - (0x7fffffff if mixed >> 31 else 0), first
        value = first << 1
    else:
        chunk_size = 32 if version == 1 else 16
        for start in range(0, len(chars), chunk_size):
            remaining = len(chars) - start
            pad = remaining * 0x01010101
            chunk = chars[start:start + chunk_size]
            message = []
            for word_begin in range(0, chunk_size, 4):
                word = pad
                for char in chunk[word_begin:word_begin + 4]:
                    word = ((word << 8) + char) & mask
                message.append(word)
            if version == 1:
                state = words.copy()
                orders = ((0, 1, 2, 3, 4, 5, 6, 7), (1, 3, 5, 7, 0, 2, 4, 6),
                          (3, 7, 2, 6, 1, 5, 0, 4))
                shifts = ((3, 7, 11, 19), (3, 5, 9, 13), (3, 9, 11, 15))
                constants = (0, 0x5a827999, 0x6ed9eba1)
                for round_number in range(3):
                    for step, index in enumerate(orders[round_number]):
                        target = (-step) % 4
                        x, y, z = [state[(target + offset) % 4] for offset in (1, 2, 3)]
                        f = (z ^ (x & (y ^ z)), (x & y) | (x & z) | (y & z), x ^ y ^ z)[round_number]
                        word = (state[target] + f + message[index] + constants[round_number]) & mask
                        shift = shifts[round_number][step % 4]
                        state[target] = ((word << shift) | (word >> (32 - shift))) & mask
                words = [(old + new) & mask for old, new in zip(words, state)]
            else:
                left, right = words[:2]
                for turn in range(1, 17):
                    key = turn * 0x9e3779b9
                    left = (left + (((right << 4) + message[0]) ^ (right + key)
                                    ^ ((right >> 5) + message[1]))) & mask
                    right = (right + (((left << 4) + message[2]) ^ (left + key)
                                      ^ ((left >> 5) + message[3]))) & mask
                words[0] = (words[0] + left) & mask
                words[1] = (words[1] + right) & mask
        value = words[1 if version == 1 else 0]
    return min(value & 0xfffffffe, 0xfffffffc)


def indexed_name(prefix, upper, version=1, *, unsigned=False):
    for suffix in range(100):
        name = f'{prefix}-{suffix}'.encode()
        if (dir_hash(name, version, unsigned=unsigned) >= 0x80000000) == upper:
            return name
    raise AssertionError('could not select an indexed name')


DX_CREATE = indexed_name('temporary', True)
DX_MOVE = indexed_name('旧名称-用于检测非ASCII字节和多轮哈希', True)
DX_LOW = indexed_name('moved', False)
DX_HIGH = indexed_name('linked', True)
DX_TEA = indexed_name('茶哈希-跨多组输入字节', True, 2, unsigned=True)
DX_LEGACY = indexed_name('旧式哈希', True, 0, unsigned=True)
DX_TREE_BLOCKS = 4096
DX_FULL_FIXTURES = ((16, 1100, b'rootfull', 0), (17, 1700, b'innerfull', 1))
DX_ROOT_LIMIT = 507
DX_NODE_LIMIT = 510
DX_LINEAR_DIR = (22, 37, b'linearfull')

DX_BOUNDARY = 0x80000000
DX_BOUNDARY_STEP = 0x10000


def htree_filler_names():
    entries = []
    for seq in range(1000):
        name = f'fill-{seq:04d}-'.encode().ljust(92, b'x')
        if dir_hash(name, unsigned=True) >= DX_BOUNDARY + 510 * DX_BOUNDARY_STEP:
            entries.append(name)
        if len(entries) == 40:
            return entries
    raise AssertionError('could not fill indexed directory leaf')


DX_FILLERS = htree_filler_names()
DX_MOVE_SOURCE = max(DX_FILLERS, key=lambda name: dir_hash(name, unsigned=True))


def htree_split_target(prefix):
    for seq in range(1000):
        name = f'{prefix}-{seq:04d}-'.encode().ljust(212, b'y')
        value = dir_hash(name, unsigned=True)
        if 0x83000000 <= value < sorted(dir_hash(name, unsigned=True) for name in DX_FILLERS)[17]:
            return name
    raise AssertionError('could not choose a name for the left side of the split')


DX_NEW_LEAF = htree_split_target('created')
DX_RENAMED_LEAF = htree_split_target('renamed')




def crc(seed, data, polynomial=0x82f63b78):
    for byte in data:
        seed ^= byte
        for _ in range(8):
            seed = (seed >> 1) ^ (polynomial if seed & 1 else 0)
    return seed


def seal_super(image):
    struct.pack_into('<I', image, 1024 + 1020, crc(0xffffffff, image[1024:1024 + 1020]))


def make_ext(large, *, seed=None, damaged_objects=False):
    """Create a minimal volume with independently specified logical file bytes."""
    block_size = 4096 if large else 1024
    block_count = 64
    image = bytearray(block_size * block_count)
    inode_table = 5
    inode_size = 256 if large else 128
    desc_block = 1 if large else 2
    features = 0xc2 if large else 2
    filesystem_uuid = UUID('4fb361ab-4979-4cae-93b4-ba76796520b3').bytes
    explicit_seed = seed is not None
    if explicit_seed:
        features |= 0x2000
        struct.pack_into('<I', image, 1024 + 0x270, seed)
    else:
        seed = crc(0xffffffff, filesystem_uuid)
    struct.pack_into('<IIIIIIIIIII', image, 1024, 32, block_count, 0, (23 if damaged_objects else 24) if large else 2, 0,
                     0 if large else 1, 2 if large else 0, 2 if large else 0,
                     block_count, block_count, 32)
    struct.pack_into('<HH', image, 1024 + 56, 0xef53, 1)  # clean
    struct.pack_into('<I', image, 1024 + 76, 1)
    if explicit_seed:
        struct.pack_into('<I', image, 1024 + 92, 4)       # has journal
    struct.pack_into('<H', image, 1024 + 88, inode_size)
    struct.pack_into('<II16s', image, 1024 + 96, features, 0x402 if large else 0x12,
                     filesystem_uuid)
    struct.pack_into('<H', image, 1024 + 254, 64 if large else 32)
    desc = desc_block * block_size
    struct.pack_into('<IIIH', image, desc, 38, 39, inode_table,
                     (23 if damaged_objects else 24) if large else 2)
    bitmap = bytearray(8)
    first_data = 0 if large else 1
    for block in range(first_data, 40):
        bit = block - first_data
        bitmap[bit // 8] |= 1 << (bit % 8)
    if damaged_objects:
        bitmap[42 // 8] |= 1 << (42 % 8)  # unwritten preallocation
        image[42 * block_size:43 * block_size] = b'V' * block_size
    if not large:
        for bit in range(41, 64):      # only blocks 40 and 41 remain free
            bitmap[bit // 8] |= 1 << (bit % 8)
    image[38 * block_size:38 * block_size + 8] = bitmap
    image[40 * block_size:42 * block_size] = b'X' * (2 * block_size)
    if large:
        bitmap_checksum = crc(seed, bitmap)
        struct.pack_into('<H', image, desc + 24, bitmap_checksum & 0xffff)
        struct.pack_into('<H', image, desc + 56, bitmap_checksum >> 16)
        image[1024 + 0x175] = 1
        struct.pack_into('<4I', image, 1024 + 0xec, *DX_SEED)
        struct.pack_into('<H', image, 1024 + 0x15e, 32)  # desired extra_isize
    inodes = {}

    def pack_time(offset, extra, when, nanoseconds=0):
        seconds = int(when.replace(tzinfo=timezone.utc).timestamp())
        struct.pack_into('<I', image, offset, seconds & 0xffffffff)
        if extra is not None:
            epoch = (seconds + (1 << 31)) >> 32
            struct.pack_into('<I', image, extra, (nanoseconds << 2) | epoch)

    def inode(number, mode, size):
        offset = inode_table * block_size + (number - 1) * inode_size
        inodes[number] = offset
        struct.pack_into('<H2xI', image, offset, mode, size)
        struct.pack_into('<H', image, offset + 26, 2 if mode & 0xf000 == 0x4000 else 1)
        struct.pack_into('<I', image, offset + 100, number * 123456)
        if large and number != 15:
            struct.pack_into('<H', image, offset + 128, 32)
        return offset + 40

    def inode_seed(number):
        return crc(seed, struct.pack('<II', number, number * 123456))

    def leaf_entries(number, block, entries):
        start = block * block_size
        cursor = start
        end = start + block_size - (12 if large else 0)
        if not entries:
            struct.pack_into('<IHBB', image, start, 0, end - start, 0, 0)
        for index, (child, entry, kind) in enumerate(entries):
            length = (len(entry) + 11) & ~3 if index + 1 < len(entries) else end - cursor
            struct.pack_into('<IHBB', image, cursor, child, length, len(entry), kind)
            image[cursor + 8:cursor + 8 + len(entry)] = entry
            cursor += length
        if large:
            struct.pack_into('<IHBBI', image, end, 0, 12, 0, 0xde,
                             crc(inode_seed(number), image[start:end]))

    def directory(number, parent, block, items):
        pointer = inode(number, 0x41ed, block_size)
        links = 2 + sum(kind == 2 for _, _, kind in items)
        struct.pack_into('<H', image, pointer - 14, links)
        struct.pack_into('<I', image, pointer - 12, block_size // SECTOR)
        struct.pack_into('<I', image, pointer, block)
        leaf_entries(number, block, [(number, b'.', 2), (parent, b'..', 2), *items])

    def indexed_directory(number, block):
        leaves = (block + 2, 8) if number == 19 else (block + 2,)
        pointer = inode(number, 0x41ed, block_size * (2 + len(leaves)))
        struct.pack_into('<I', image, pointer - 8, 0x1000)
        for index, physical in enumerate((block, block + 1, *leaves)):
            struct.pack_into('<I', image, pointer + 4 * index, physical)
        root_offset = block * block_size
        struct.pack_into('<IHBB2s2x', image, root_offset, number, 12, 1, 2, b'.')
        struct.pack_into('<IHBB2s2x', image, root_offset + 12, 2, block_size - 12, 2, 2, b'..')
        struct.pack_into('<IBBBB', image, root_offset + 24, 0, 1, 8, 1, 0)
        node_offset = root_offset + block_size
        struct.pack_into('<IHBB', image, node_offset, 0, block_size, 0, 0)
        for base, header, target in ((root_offset, 32, 1), (node_offset, 8, 2)):
            count = 1 if target == 1 else len(leaves)
            struct.pack_into('<HHI', image, base + header, (block_size - header - 8) // 8,
                             count, target)
            if count == 2:
                struct.pack_into('<II', image, base + header + 8, 0x80000000, 3)
            check = crc(inode_seed(number), image[base:base + header + 8 * count] + bytes(8))
            struct.pack_into('<I', image, base + block_size - 4, check)
        good_bucket = int(len(leaves) == 2 and dir_hash(b'good.txt') >= 0x80000000)
        for bucket, physical in enumerate(leaves):
            leaf_entries(number, physical, [(5, b'good.txt', 1)] if bucket == good_bucket else [])

    def link(number, target, block=None):
        location = inode(number, 0xa1ff, len(target))
        if block is None:
            image[location:location + len(target)] = target
            return
        struct.pack_into('<I', image, location - 12, block_size // SECTOR)
        struct.pack_into('<I', image, location, block)
        offset = block * block_size
        image[offset:offset + len(target)] = target

    name = b'Wide-extent.txt' if large else b'Direct-and-indirect.txt'
    root = [(4, b'sample', 2), (6, b'short', 7), (7, b'absolute', 7),
            (8, b'loop', 7), (9, b'broken', 7), (10, b'cycle', 2)]
    if large:
        root.append((15, b'longlink', 7))
        link(15, b'/sample/' + b'./' * 35 + name, block=25)
    if damaged_objects:
        root.extend(((16, b'badinode.txt', 1), (17, b'badextent.txt', 1),
                     (18, b'baddir', 2), (19, b'indexed', 2), (20, b'badindex', 2),
                     (22, b'gap.bin', 1)))
        gap_inode = inode(22, 0x81a4, 100)
        struct.pack_into('<I', image, gap_inode - 8, 0x80000)
        struct.pack_into('<I', image, gap_inode - 12, 2 * block_size // SECTOR)
        struct.pack_into('<HHHHIIHHIIHHI', image, gap_inode,
                         0xf30a, 2, 4, 0, 0, 4, 1, 0, 37, 5, 32769, 0, 42)
        image[37 * block_size:38 * block_size] = b'Z' * block_size
    if damaged_objects:
        root.append((29, b'full', 2))
    directory(2, 2, 9, root)
    sample = [(5, name, 1), (11, b'alias.txt', 7),
              (13, b'nested', 2), (21, b'writable.bin', 1), (23, b'alloc.bin', 1)]
    if damaged_objects:
        sample.extend(((27, b'throwaway-link', 7), (21, b'duplicate.bin', 1)))
        link(27, b'nonexistent')
        sample.append((30, b'legacy-map.bin', 1))
        inode(30, 0x81a4, 0)
        sample.append((32, b'external-map.bin', 1))
        mapping = inode(32, 0x81a4, 2 * block_size)
        struct.pack_into('<I', image, mapping - 8, 0x80000)
        struct.pack_into('<I', image, mapping - 12, 7 * block_size // SECTOR)
        struct.pack_into('<HHHHIIHH', image, mapping, 0xf30a, 1, 4, 2, 0, 1, 18, 0)
        for node, depth, records in (
                (18, 1, ((1, 19, 0, 0), (8, 7, 0, 0))),
                (19, 0, ((1, 1, 0, 14),)),
                (7, 0, ((8, 32771, 0, 2),))):
            base = node * block_size
            capacity = (block_size - 12) // 12
            struct.pack_into('<HHHHI', image, base, 0xf30a, len(records), capacity, depth, 0)
            for index, record in enumerate(records):
                pattern = '<IIHH' if depth else '<IHHI'
                struct.pack_into(pattern, image, base + 12 + index * 12, *record)
            tail = base + 12 + 12 * capacity
            struct.pack_into('<I', image, tail, crc(inode_seed(32), image[base:tail]))
        image[14 * block_size:15 * block_size] = b'L' * block_size
        image[2 * block_size:5 * block_size] = b'U' * (3 * block_size)
    directory(4, 2, 10, sample)
    fillers = [(5, bytes([65 + i]) * 255, 1) for i in range(15)] if damaged_objects else []
    if damaged_objects:
        fillers.append((5, b'z' * 60, 1))
    directory(10, 2, 23, [(5, b'early.txt', 1), (12, b'back', 7), *fillers])
    if damaged_objects:
        # Exactly full leaf, plus an inline extent mapping for the growth case.
        directory(29, 2, 17, [*fillers[:-1], (5, b'Y' * 92, 1)])
        mapping = inodes[29] + 40
        struct.pack_into('<I', image, mapping - 8, 0x80000)
        struct.pack_into('<HHHHIIHHI', image, mapping, 0xf30a, 1, 4, 0, 0, 0, 1, 0, 17)
    nested = [(14, b'up.txt', 7)]
    if damaged_objects:
        nested.append((28, b'root-link', 7))
        link(28, b'../sample/' + name)
    directory(13, 4, 24, nested)
    for number, target in ((6, b'sample'), (7, b'/sample/' + name), (8, b'loop'),
                           (9, b'missing'), (11, name), (12, b'.'), (14, b'../' + name)):
        link(number, target)

    alloc_pointer = inode(23, 0x81a4, 0)
    if large:
        struct.pack_into('<I', image, alloc_pointer - 8, 0x80000)
        struct.pack_into('<HHHHI', image, alloc_pointer, 0xf30a, 0, 4, 0, 0)

    write_pointer = inode(21, 0x81a4, block_size * 2 - 20)
    if damaged_objects:
        struct.pack_into('<H', image, write_pointer - 14, 2)
    image[35 * block_size:37 * block_size] = b'W' * (2 * block_size)
    if large:
        struct.pack_into('<I', image, write_pointer - 8, 0x80000)
        struct.pack_into('<HHHHIIHHI', image, write_pointer,
                         0xf30a, 1, 4, 0, 0, 0, 2, 0, 35)
    else:
        struct.pack_into('<II', image, write_pointer, 35, 36)

    logical_blocks = (0, 4) if large else (0, 12, 268)
    expected = bytearray((logical_blocks[-1] + 1) * block_size - 19)
    data = inode(5, 0x81a4, len(expected))
    offset = inodes[5]
    if large:
        pack_time(offset + 8, offset + 140, datetime(2100, 2, 28))
        pack_time(offset + 16, offset + 136, datetime(2100, 3, 1, 1, 2, 3))
        pack_time(offset + 144, offset + 148, datetime(2020, 2, 29, 23, 59, 59), 750_000_000)
    else:
        pack_time(offset + 8, None, datetime(2024, 2, 28))
        pack_time(offset + 16, None, datetime(2024, 2, 29, 12, 34, 56))
    for seq, logical in enumerate(logical_blocks):
        content = bytes((n + 37 * seq) % 251 for n in range(block_size))
        if logical == 0:
            content = HEADER + content[len(HEADER):]
        start = (11 + seq) * block_size
        image[start:start + block_size] = content
        start = logical * block_size
        end = min(start + block_size, len(expected))
        expected[start:end] = content[:end - start]
    if large:
        struct.pack_into('<I', image, data - 8, 0x80000)
        struct.pack_into('<HHHHIIHH', image, data, 0xf30a, 1, 4, 1, 0, 0, 15, 0)
        leaf = 15 * block_size
        struct.pack_into('<HHHHI', image, leaf, 0xf30a, 3, 340, 0, 0)
        for n, (logical, length, disk) in enumerate(((0, 1, 11), (2, 32769, 20), (4, 1, 12))):
            struct.pack_into('<IHHI', image, leaf + 12 + n * 12, logical, length, 0, disk)
        extent_end = 12 + 340 * 12
        struct.pack_into('<I', image, leaf + extent_end,
                         crc(inode_seed(5), image[leaf:leaf + extent_end]))
        image[20 * block_size:21 * block_size] = b'X' * block_size
        if damaged_objects:
            for number, leaf_block in ((16, 34), (17, 26)):
                pointer = inode(number, 0x81a4, len(expected))
                struct.pack_into('<I', image, pointer - 8, 0x80000)
                image[pointer:pointer + 60] = image[data:data + 60]
                struct.pack_into('<I', image, pointer + 16, leaf_block)
            for number, leaf_block in ((16, 34), (17, 26)):
                start = leaf_block * block_size
                image[start:start + extent_end] = image[leaf:leaf + extent_end]
                struct.pack_into('<I', image, start + extent_end,
                                 crc(inode_seed(number), image[start:start + extent_end]))
            directory(18, 2, 27, [(5, b'good.txt', 1)])
            indexed_directory(19, 28)
            indexed_directory(20, 31)
        for number, offset in inodes.items():
            check = crc(inode_seed(number), image[offset:offset + inode_size])
            struct.pack_into('<H', image, offset + 124, check & 0xffff)
            if number != 15:
                struct.pack_into('<H', image, offset + 130, check >> 16)
        if damaged_objects:
            for offset in (inodes[16] + 16, 26 * block_size + 304,
                           28 * block_size - 1, 33 * block_size - 1):
                image[offset] ^= 1
    else:
        struct.pack_into('<I', image, data, 11)
        struct.pack_into('<II', image, data + 48, 14, 15)
        for block, value in ((14, 12), (15, 16), (16, 13)):
            struct.pack_into('<I', image, block * block_size, value)
    used_inodes = set(range(1, 11)) | set(inodes)
    inode_bitmap = bytearray(4)
    for number in used_inodes:
        index = number - 1
        inode_bitmap[index // 8] |= 1 << (index % 8)
    image[39 * block_size:39 * block_size + 4] = inode_bitmap
    free_inodes = 32 - len(used_inodes)
    struct.pack_into('<I', image, 1024 + 16, free_inodes)
    struct.pack_into('<H', image, desc + 14, free_inodes)
    used_dirs = sum(image[offset + 1] & 0xf0 == 0x40 for offset in inodes.values())
    struct.pack_into('<H', image, desc + 16, used_dirs)
    struct.pack_into('<H', image, desc + 28, 32 - max(used_inodes))
    if large:
        inode_crc = crc(seed, inode_bitmap)
        struct.pack_into('<H', image, desc + 26, inode_crc & 0xffff)
        struct.pack_into('<H', image, desc + 58, inode_crc >> 16)
        seal_super(image)
        checksum = crc(seed, bytes(4) + image[desc:desc + 64])
    else:
        checksum = crc(0xffff, filesystem_uuid + bytes(4) + image[desc:desc + 30], 0xa001)
    struct.pack_into('<H', image, desc + 30, checksum & 0xffff)
    return image, name.decode(), expected


def partitioned(image, gpt):
    start = 64
    sectors = len(image) // SECTOR
    last = start + sectors + (33 if gpt else 0)
    disk = bytearray((last + 1) * SECTOR)
    disk[start * SECTOR:start * SECTOR + len(image)] = image
    struct.pack_into('<B3xB3xII', disk, 446, 0, 0xee if gpt else 0x83,
                     1 if gpt else start, last if gpt else sectors)
    disk[510:512] = b'\x55\xaa'
    if gpt:
        entries = bytearray(128 * 128)
        guid = UUID('0fc63daf-8483-4772-8e79-3d69d8477de4')
        struct.pack_into('<16s16sQQ', entries, 0, guid.bytes_le, UUID(int=1).bytes_le,
                         start, start + sectors - 1)
        for local, other, table in ((1, last, 2), (last, 1, last - 32)):
            offset = local * SECTOR
            struct.pack_into('<8sIIIIQQQQ16sQIII', disk, offset, b'EFI PART', 0x10000, 92,
                             0, 0, local, other, 34, last - 33, UUID(int=2).bytes_le,
                             table, 128, 128, binascii.crc32(entries))
            struct.pack_into('<I', disk, offset + 16, binascii.crc32(disk[offset:offset + 92]))
            disk[table * SECTOR:table * SECTOR + len(entries)] = entries
    return disk


def ext_boot_manifest(builder):
    # The EXT copies (including the recursive directory export and several
    # sparse files expanded on FAT32) need free clusters on the boot volume.
    # Keep that capacity independent of unrelated desktop applications.
    files = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/FILES.BIN', '/PROGRAMS/HEED.BIN',
             '/PROGRAMS/TERM.BIN', '/PROGRAMS/SHELL.BIN', '/LIB/SORT.K64')
    return {path: files[path] for path in paths}


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    ext2, name2, data2 = make_ext(False)
    ext4, name4, data4 = make_ext(True, damaged_objects=True)
    seeded, _, _ = make_ext(True, seed=0x3a72b54d)
    drives = []
    devices = []
    volumes = (partitioned(ext2, False), partitioned(ext4, True), seeded)
    for index, contents in enumerate(volumes):
        disk = art / f'ext{index}.img'
        disk.write_bytes(contents)
        drives.append(f'if=none,id=ext{index},format=raw,file={disk}')
        devices.append(f'virtio-blk-pci,drive=ext{index}')
    dirty_ext4 = bytearray(ext4)
    struct.pack_into('<I', dirty_ext4, 1024 + 96, 0xc6)
    seal_super(dirty_ext4)
    bad_super = bytearray(ext4)
    bad_super[1024 + 1020] ^= 1
    bad_group = bytearray(ext4)
    bad_group[4096 + 30] ^= 1
    bad_legacy = bytearray(ext2)
    bad_legacy[2048 + 30] ^= 1
    bad_media = bytearray(SECTOR)
    for slot, volume in enumerate((dirty_ext4, bad_super, bad_group, bad_legacy)):
        struct.pack_into('<B3xB3xII', bad_media, 446 + 16 * slot, 0, 0x83,
                         len(bad_media) // SECTOR, len(volume) // SECTOR)
        bad_media.extend(volume)
    bad_media[510:512] = b'\x55\xaa'
    disk = art / 'bad.img'
    disk.write_bytes(bad_media)
    drives.append(f'if=none,id=bad,format=raw,file={disk}')
    devices.append('virtio-blk-pci,drive=bad')

    commands = art / 'exttest.shs'
    commands.write_text(f'#SHS\ncp 1:/sample/{name2} 0:/EXT2.TXT\n'
                        f'cp 2:/sample/../sample/{name4} 0:/EXT4.TXT\n'
                        f'cp 3:/sample/{name4} 0:/WHOLE.TXT\n'
                        f'cp 3:/sample/{name4.lower()} 0:/WRONG.TXT\n'
                        f'rm 1:/sample/{name2}\n'
                        f'cp 1:/sample/{name2} 0:/SAFE.TXT\n'
                        f'cp 4:/sample/{name4} 0:/DIRTY.TXT\n'
                        f'cp 1:/short/{name2} 0:/SHORT.TXT\n'
                        'cp 1:/absolute 0:/ABS.TXT\n'
                        'cp 2:/longlink 0:/LONG.TXT\n'
                        'cp 1:/loop 0:/LOOP.TXT\n'
                        'cp 1:/broken 0:/BROKEN.TXT\n'
                        'cp 1:/sample 0:/EXPORT\n'
                        'cp 1:/cycle 0:/FAILTREE\n'
                        'cp 2:/indexed/good.txt 0:/INDEX.TXT\n'
                        f'touch 2:/indexed/{DX_CREATE.decode()}\n'
                        f'cp 2:/indexed/{DX_CREATE.decode()} 0:/IDXEMPTY.TXT\n'
                        f'rm 2:/indexed/{DX_CREATE.decode()}\n'
                        'cp 2:/badinode.txt 0:/BADINO.TXT\n'
                        'cp 2:/badextent.txt 0:/BADEXT.TXT\n'
                        'cp 2:/baddir/good.txt 0:/BADDIR.TXT\n'
                        'cp 2:/badindex/good.txt 0:/BADIDX.TXT\n'
                        'mkdir 1:/sample/newdir\n'
                        f'cp 1:/sample/newdir/../{name2} 0:/DIR2.TXT\n'
                        'rmdir 1:/sample/newdir\n'
                        'cp 1:/sample/newdir 0:/LEFT2\n'
                        'run /programs/extprobe.bin\n'
                        'cp 1:/sample/writable.bin 0:/WRITE2.BIN\n'
                        'cp 2:/sample/writable.bin 0:/WRITE4.BIN\n'
                        'cp 1:/sample/alloc.bin 0:/ALLOC2.BIN\n'
                        'cp 2:/sample/alloc.bin 0:/ALLOC4.BIN\n'
                        'touch 1:/sample/new-empty.txt\n'
                        'mv 1:/sample/new-empty.txt 1:/sample/new-final.txt\n'
                        'cp 1:/sample/new-final.txt 0:/EMPTY2.TXT\n'
                        f'ln -s ../sample/{name2} 1:/sample/new-short\n'
                        'ln 1:/sample/new-short 1:/sample/hard-to-link\n'
                        'ln -s no-such-file 1:/sample/new-short\n'
                        'cp 1:/sample/new-short 0:/SHORTNEW.TXT\n'
                        'cp 1:/sample/hard-to-link 0:/LINKHARD.TXT\n'
                        'ln 1:/sample/writable.bin 1:/sample/file-hard\n'
                        'cp 1:/sample/file-hard 0:/HARDNEW.BIN\n'
                        'rm 1:/sample/file-hard\n'
                        'ln 1:/sample/writable.bin 2:/sample/cross-denied\n'
                        'cp 2:/sample/cross-denied 0:/LINKERR.TXT\n'
                        'ln 1:/sample 1:/sample/dir-denied\n'
                        'cp 1:/sample/dir-denied 0:/LINKDIR\n'
                        'echo hello > "2:/sample/new file.txt"\n'
                        'echo more >> "2:/sample/new file.txt"\n'
                        'echo refused > "2:/sample/new file.txt"\n'
                        'touch 2:/sample/anchor.tmp\n'
                        'mv "2:/sample/new file.txt" "2:/sample/renamed file with spaces.txt"\n'
                        'rm 2:/sample/anchor.tmp\n'
                        'mv 2:/sample/throwaway-link 2:/sample/nested/throwaway-link\n'
                        'mv 2:/sample/duplicate.bin 2:/sample/nested/duplicate.bin\n'
                        'cp 2:/sample/writable.bin 0:/HARD.BIN\n'
                        'mv "2:/sample/renamed file with spaces.txt" 2:/sample/nested/cross-file.txt\n'
                        'mv 2:/absolute 2:/sample/nested/absolute-link\n'
                        'mv 2:/sample/nested 2:/moved-dir\n'
                        'mv 2:/moved-dir 2:/moved-dir/inside\n'
                        'cp 2:/moved-dir/cross-file.txt 0:/NEW4.TXT\n'
                        'cp 2:/moved-dir/absolute-link 0:/CROSSLNK.TXT\n'
                        'cp 2:/moved-dir/root-link 0:/PARENT.TXT\n'
                        f'ln -s /sample/{"./" * 35}{name4} 2:/sample/new-long\n'
                        'cp 2:/sample/new-long 0:/LONGNEW.TXT\n'
                        'rm 2:/sample/new-long\n'
                        'mkdir 2:/cycle/grown\n'
                        f'cp 2:/cycle/grown/../../sample/{name4} 0:/GROWN.TXT\n'
                        'rmdir 2:/cycle/grown\n'
                        'mv 2:/moved-dir/absolute-link 2:/full/longer-link\n'
                        'cp 2:/full/longer-link 0:/GROWMV.TXT\n'
                        'mv 2:/full/longer-link 2:/moved-dir/absolute-link\n'
                        'mkdir 2:/moved-dir/newdir\n'
                        'touch 2:/moved-dir/newdir/child\n'
                        'rmdir 2:/moved-dir/newdir\n'
                        'cp 2:/moved-dir/newdir/child 0:/CHILD.TXT\n'
                        'cp 2:/moved-dir/newdir/../cross-file.txt 0:/DIR4.TXT\n'
                        'mkdir 2:/moved-dir/newdir/deep\n'
                        'mv 2:/moved-dir/throwaway-link 2:/moved-dir/newdir/deep/throwaway-link\n'
                        'mv 2:/moved-dir/duplicate.bin 2:/moved-dir/newdir/duplicate.bin\n'
                        'rm -r 2:/moved-dir/newdir\n'
                        'cp 2:/moved-dir/newdir 0:/LEFT4\n'
                        'cp 2:/sample/writable.bin 0:/KEPT.BIN\n'
                        'rm -r 2:/cycle\n'
                        'cp 2:/cycle/early.txt 0:/INTACT.TXT\n'
                        'echo leaf >> 2:/sample/external-map.bin\n'
                        'cp 2:/sample/external-map.bin 0:/EXTLEAF.BIN\n'
                        'run /programs/extconv.bin\n'
                        'cp 2:/sample/external-map.bin 0:/EXTTRIM.BIN\n'
                        'rm 2:/sample/external-map.bin\n'
                        'cp 2:/sample/external-map.bin 0:/EXTLEFT.BIN\n'
                        f'ln 2:/sample/writable.bin 2:/indexed/{DX_MOVE.decode()}\n'
                        f'mv 2:/indexed/{DX_MOVE.decode()} 2:/indexed/{DX_LOW.decode()}\n'
                        f'ln 2:/sample/writable.bin 2:/indexed/{DX_HIGH.decode()}\n'
                        'mv 2:/indexed 2:/sample/indexed\n'
                        f'cp 2:/sample/indexed/{DX_LOW.decode()} 0:/HTREE.BIN\n'
                        'mv 2:/sample/indexed 2:/indexed\n'
                        'touch 3:/sample/journal-new\n'
                        'cp 0:/SAFE.TXT 0:/DONE.TXT\n')
    builder = image_test['builder']
    manifest = ext_boot_manifest(builder)
    manifest['/EXTTEST.SHS'] = commands
    probe = art / 'extprobe.bin'
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'ext-metadata-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/PROGRAMS/EXTPROBE.BIN'] = probe
    conversion_probe = art / 'extconv.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", '-iEXT_UNWRITTEN_PROBE = 1',
                    HERE / 'ext-metadata-probe.asm', conversion_probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/PROGRAMS/EXTCONV.BIN'] = conversion_probe
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    launch = art / 'q'
    serial = launch / 'serial.log'
    with hw['machine'](launch, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=boot', devices[-1], *devices[:-1]),
                       drives=(f'if=none,id=boot,format=raw,file={boot}', *drives)):
        deadline = time.monotonic() + 90
        while not serial.exists() or b'K64-FOUNDATION-OK' not in serial.read_bytes():
            if time.monotonic() >= deadline:
                details = serial.read_text() if serial.exists() else 'no serial output'
                raise ValueError(f'EXT guest did not boot\n{details}\n{(launch / "qemu.log").read_text()}')
            time.sleep(0.1)
        ui = image_test['ImageDesktop'](launch)

        def run(command):
            ui.click(32, 754)
            ui.click(100, 699)
            title = 'Open a program'
            row_bytes = len(title) * 24
            glyphs = hw['glyph_line'](title, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))

            def run_origin(frame):
                for x, y in ((214, 252), (342, 372)):
                    start = (y * 1024 + x) * 3
                    if all(frame[start + row * 3072:start + row * 3072 + row_bytes] ==
                           glyphs[row * row_bytes:(row + 1) * row_bytes] for row in range(16)):
                        return x, y
                return None

            x, y = ui.wait('Run dialog', run_origin)
            ui.type_line(command)
            ui.text('Run command', x + 2, y + 73, command, 'e9edf2', '263b4c')
            ui.keys('ret')
            ui.move(990, 700)

        run('files 1:/')
        ui.text('EXT2 volume root', 332, 352, '1:/', 'ade8f4')
        ui.keys('down', 'ret')
        ui.text('EXT2 link opens as a directory', 332, 352, '1:/short ', 'ade8f4')
        ui.text('EXT2 directory entry', 396, 385, name2, bg='304b65')
        ui.keys('f3')
        ui.text('Read an EXT2 file through a native descriptor', 732, 380, HEADER.decode())
        ui.keys('backspace', 'f10')
        ui.text('EXT2 modification time in Files', 472, 512, '2024-02-29 12:34:56', 'acbccd')
        ui.text('EXT2 access date in Files', 472, 532, '2024-02-28', 'acbccd')
        ui.keys('esc', 'esc')
        run('term /exttest.shs')

        def expected_write(block_size):
            data = bytearray(b'W' * (2 * block_size - 20))
            start = block_size - 4
            data[start:start + len(OVERWRITE)] = OVERWRITE
            if block_size == 4096:
                data.extend(bytes(4))
                data.extend(OVERWRITE)
            return data

        def copied(_):
            volume = image_test['Fat32'](boot.read_bytes(), long_names=True)
            try:
                return all(volume.read(path) == content for path, content in (
                    ('/EXT2.TXT', data2), ('/EXT4.TXT', data4),
                    ('/WHOLE.TXT', data4), ('/SHORT.TXT', data2), ('/ABS.TXT', data2),
                    ('/LONG.TXT', data4), ('/INDEX.TXT', data4), ('/DONE.TXT', data2),
                    ('/EXTMETA.OK', b'1'),
                    ('/WRITE2.BIN', expected_write(1024)), ('/WRITE4.BIN', expected_write(4096)),
                    ('/ALLOC2.BIN', bytes(1020) + OVERWRITE), ('/ALLOC4.BIN', bytes(4092) + OVERWRITE),
                    ('/EMPTY2.TXT', b''), ('/NEW4.TXT', CREATED),
                    ('/DIR2.TXT', data2), ('/DIR4.TXT', CREATED), ('/CHILD.TXT', b''),
                    ('/GROWN.TXT', data4), ('/GROWMV.TXT', data4),
                    ('/SHORTNEW.TXT', data2), ('/LINKHARD.TXT', data2), ('/LONGNEW.TXT', data4),
                    ('/HARDNEW.BIN', expected_write(1024)),
                    ('/CROSSLNK.TXT', data4), ('/PARENT.TXT', data4),
                    ('/HARD.BIN', expected_write(4096)), ('/KEPT.BIN', expected_write(4096)),
                    ('/HTREE.BIN', expected_write(4096)), ('/IDXEMPTY.TXT', b''),
                    ('/INTACT.TXT', data4),
                    ('/EXTLEAF.BIN', bytes(4096) + b'L' * 4096 + LEAF_APPEND),
                    ('/EXTCONV.OK', b'1'),
                    ('/EXTTRIM.BIN', (bytes(16) + OVERWRITE).ljust(4096, b'\0')
                     + b'L' * 4096 + LEAF_APPEND.ljust(4096, b'\0')),
                    ('/EXTCONV.BIN', bytes(4096) + b'L' * 4096
                     + LEAF_APPEND.ljust(7 * 4096, b'\0')
                     + (bytes(32) + OVERWRITE).ljust(4096, b'\0')
                     + (bytes(16) + OVERWRITE).ljust(4096, b'\0')),
                    (f'/EXPORT/{name2}', data2), ('/EXPORT/ALIAS.TXT', data2),
                    ('/EXPORT/NESTED/UP.TXT', data2)))
            except image_test['Fat32Error']:
                return False

        ui.wait('EXT data copied into FAT32 and native metadata probe passed', copied)

        ui.type_line('readlink 1:/broken')
        ui.keys('ret')

        def shows_link_target(frame):
            value = 'missing'
            glyphs = image_test['desktop']['runtime']['glyph_line'](
                value, bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))
            pitch = 1024 * 3
            width = len(value) * 8 * 3
            needle = glyphs[5 * width:6 * width]
            offset = frame.find(needle)
            while offset >= 5 * pitch:
                start = offset - 5 * pitch
                if all(frame[start + row * pitch:start + row * pitch + width]
                       == glyphs[row * width:(row + 1) * width] for row in range(16)):
                    return True
                offset = frame.find(needle, offset + 1)
            return False

        ui.wait('Shell readlink prints the stored dangling target', shows_link_target)
        run('heed 1:/sample/writable.bin')
        ui.keys('4', '1', 'f2')

        def heed_saved(_):
            with (art / 'ext0.img').open('rb') as media:
                media.seek(64 * SECTOR + 35 * 1024)
                return media.read(1) == b'A'

        ui.wait('Native Hex editor saves the modified EXT2 byte', heed_saved)
    volume = image_test['Fat32'](boot.read_bytes())
    names = {entry.name for entry in volume.root()}
    absent = {'WRONG.TXT', 'DIRTY.TXT', 'LOOP.TXT', 'BROKEN.TXT', 'FAILTREE',
              'BADINO.TXT', 'BADEXT.TXT', 'BADDIR.TXT', 'BADIDX.TXT', 'LEFT2', 'LEFT4',
              'LINKERR.TXT', 'LINKDIR', 'EXTLEFT.BIN'}
    assert not absent & names, names
    def check_allocation(current, original, start, block_size, inode_size):
        superblock = start + 1024
        ext4 = block_size == 4096
        descriptor = start + (1 if ext4 else 2) * block_size
        bitmap = start + 38 * block_size
        allocation = start + 40 * block_size
        inode = start + 5 * block_size + 22 * inode_size

        assert struct.unpack_from('<H', current, superblock + 58)[0] == 1
        assert struct.unpack_from('<I', current, superblock + 12)[0] == (27 if ext4 else 0)
        assert struct.unpack_from('<H', current, descriptor + 12)[0] == (27 if ext4 else 0)
        expected_bitmap = bytearray(original[bitmap:bitmap + 8])
        for block in (40, 41):
            bit = block - (0 if ext4 else 1)
            expected_bitmap[bit // 8] |= 1 << (bit % 8)
        if ext4:
            expected_bitmap[43 // 8] |= 1 << (43 % 8)
            for block in (2, 3, 4, 7, 14, 18, 19):
                expected_bitmap[block // 8] &= ~(1 << (block % 8))
        assert current[bitmap:bitmap + 8] == expected_bitmap

        length = block_size - 4 + len(OVERWRITE)
        assert struct.unpack_from('<I', current, inode + 4)[0] == length
        assert struct.unpack_from('<I', current, inode + 28)[0] == 2 * block_size // SECTOR
        assert current[allocation:allocation + 2 * block_size] == (
            bytes(block_size - 4) + OVERWRITE + bytes(2 * block_size - length))

        uuid = current[superblock + 104:superblock + 120]
        descriptor_size = 64 if ext4 else 32
        desc = bytearray(current[descriptor:descriptor + descriptor_size])
        stored = struct.unpack_from('<H', desc, 30)[0]
        if ext4:
            assert struct.unpack_from('<HHH', current, inode + 40) == (0xf30a, 1, 4)
            assert struct.unpack_from('<IHHI', current, inode + 52) == (0, 2, 0, 40)
            seed = crc(0xffffffff, uuid)
            bitmap_crc = (struct.unpack_from('<H', desc, 24)[0]
                          | struct.unpack_from('<H', desc, 56)[0] << 16)
            assert bitmap_crc == crc(seed, expected_bitmap)
            desc[30:32] = bytes(2)
            assert stored == crc(seed, bytes(4) + desc) & 0xffff
            assert struct.unpack_from('<I', current, superblock + 1020)[0] == crc(
                0xffffffff, current[superblock:superblock + 1020])
        else:
            assert struct.unpack_from('<II', current, inode + 40) == (40, 41)
            assert stored == crc(0xffff, uuid + bytes(4) + desc[:30], 0xa001)

        allowed = [(superblock + 12, 4), (descriptor + 12, 2), (descriptor + 30, 2),
                   (bitmap, 8), (allocation, 2 * block_size), (inode + 4, 16),
                   (inode + 28, 4), (inode + 40, 24 if ext4 else 8)]
        if ext4:
            allowed.extend(((superblock + 1020, 4), (descriptor + 24, 2),
                            (descriptor + 56, 2), (inode + 124, 2), (inode + 130, 14)))
        for offset, size in allowed:
            current[offset:offset + size] = original[offset:offset + size]

    def check_creation(current, original, start, block_size, inode_size):
        ext4 = block_size == 4096
        superblock = start + 1024
        descriptor = start + (1 if ext4 else 2) * block_size
        old_count = struct.unpack_from('<I', original, superblock + 16)[0]
        expected_count = old_count + 1 if ext4 else old_count - 2
        assert struct.unpack_from('<I', current, superblock + 16)[0] == expected_count
        assert struct.unpack_from('<H', current, descriptor + 14)[0] == expected_count
        assert current[descriptor + 16:descriptor + 18] == original[descriptor + 16:descriptor + 18]
        bitmap = start + 39 * block_size
        expected = bytearray(original[bitmap:bitmap + 4])
        bit = next(i for i in range(10, 32) if not expected[i // 8] & (1 << (i % 8)))
        expected[bit // 8] |= 1 << (bit % 8)
        if ext4:
            for number in (27, 32):
                index = number - 1
                expected[index // 8] &= ~(1 << (index % 8))
        else:
            expected[(bit + 1) // 8] |= 1 << ((bit + 1) % 8)
        assert current[bitmap:bitmap + 4] == expected
        old_unused = struct.unpack_from('<H', original, descriptor + 28)[0]
        expected_unused = min(old_unused, 31 - bit, 1) if ext4 else min(old_unused, 31 - bit)
        assert struct.unpack_from('<H', current, descriptor + 28)[0] == expected_unused
        inode = start + 5 * block_size + bit * inode_size
        assert struct.unpack_from('<H', current, inode)[0] == 0x81a4
        assert struct.unpack_from('<H', current, inode + 26)[0] == 1
        assert struct.unpack_from('<I', current, inode + 4)[0] == (len(CREATED) if ext4 else 0)
        parent = start + 5 * block_size + 3 * inode_size
        directory = start + 10 * block_size

        def entries(image, block):
            result = []
            offset = block
            limit = block + block_size - (12 if ext4 else 0)
            while offset < limit:
                number, size, length, _ = struct.unpack_from('<IHBB', image, offset)
                assert size >= 8 and offset + size <= limit
                if number:
                    result.append((number, image[offset + 8:offset + 8 + length]))
                offset += size
            return result

        allowed = [(superblock + 16, 4), (descriptor + 14, 2), (descriptor + 28, 2),
                   (bitmap, 4), (inode, inode_size), (directory, block_size), (parent + 8, 12)]
        if not ext4:
            assert entries(current, directory) == entries(original, directory) + [
                (bit + 1, b'new-final.txt'), (bit + 2, b'new-short'), (bit + 2, b'hard-to-link')]
            link = inode + inode_size
            target = f'../sample/{name2}'.encode()
            assert struct.unpack_from('<H', current, link)[0] == 0xa1ff
            assert struct.unpack_from('<I', current, link + 4)[0] == len(target)
            assert struct.unpack_from('<HII', current, link + 26) == (2, 0, 0)
            assert current[link + 40:link + 100] == target.ljust(60, b'\0')
            allowed.append((link, inode_size))
        else:
            expected_sample = [item for item in entries(original, directory)
                               if item[1] not in (b'throwaway-link', b'duplicate.bin', b'nested',
                                                  b'external-map.bin')]
            assert entries(current, directory) == expected_sample
            root = start + 9 * block_size
            nested = start + 24 * block_size
            expected_root = [item for item in entries(original, root) if item[1] != b'absolute']
            assert sorted(entries(current, root)) == sorted(expected_root + [(13, b'moved-dir')])
            expected_nested = [(2, b'..') if item[1] == b'..' else item
                               for item in entries(original, nested)]
            assert sorted(entries(current, nested)) == sorted(
                expected_nested + [(bit + 1, b'cross-file.txt'), (7, b'absolute-link')])

            seed = crc(0xffffffff, original[superblock + 104:superblock + 120])
            low = struct.unpack_from('<H', current, descriptor + 26)[0]
            high = struct.unpack_from('<H', current, descriptor + 58)[0]
            assert low | high << 16 == crc(seed, expected)
            for number, block in ((2, root), (4, directory), (13, nested)):
                stored = struct.unpack_from('<I', current, block + block_size - 4)[0]
                assert stored == crc(seed, struct.pack('<II', number, number * 123456)
                                     + current[block:block + block_size - 12])
                ino = start + 5 * block_size + (number - 1) * inode_size
                before_links = struct.unpack_from('<H', original, ino + 26)[0]
                after_links = struct.unpack_from('<H', current, ino + 26)[0]
                assert after_links == before_links + {2: 1, 4: -1, 13: 0}[number]
                allowed.extend(((block, block_size), (ino + 8, 12), (ino + 26, 2),
                                (ino + 124, 2), (ino + 130, 14)))
            for number, block, pointer in ((10, 42, 23), (29, 43, 17)):
                ino = start + 5 * block_size + (number - 1) * inode_size
                data = start + block * block_size
                assert struct.unpack_from('<I', current, ino + 4)[0] == block_size * 2
                assert struct.unpack_from('<I', current, ino + 28)[0] == 2 * block_size // SECTOR
                assert entries(current, data) == []
                stored = struct.unpack_from('<I', current, data + block_size - 4)[0]
                assert stored == crc(seed, struct.pack('<II', number, number * 123456)
                                     + current[data:data + block_size - 12])
                if number == 10:
                    assert struct.unpack_from('<II', current, ino + 40) == (pointer, block)
                else:
                    assert struct.unpack_from('<HHH', current, ino + 40) == (0xf30a, 2, 4)
                    assert struct.unpack_from('<IHHI', current, ino + 64) == (1, 1, 0, block)
                allowed.extend(((data, block_size), (ino, inode_size)))

            new_dir = bit + 2
            new_inode = start + 5 * block_size + (new_dir - 1) * inode_size
            assert struct.unpack_from('<H', current, new_inode)[0] == 0x41ed
            assert struct.unpack_from('<I', current, new_inode + 28)[0] == 0
            external_inode = start + 5 * block_size + 31 * inode_size
            assert struct.unpack_from('<I', current, external_inode + 4)[0] == 0
            assert struct.unpack_from('<I', current, external_inode + 28)[0] == 0
            assert struct.unpack_from('<HHHHI', current, external_inode + 40) == (0xf30a, 0, 4, 0, 0)
            assert current[external_inode + 52:external_inode + 100] == bytes(48)
            for block, depth in ((7, 0), (18, 1), (19, 0)):
                node = start + block * block_size
                assert struct.unpack_from('<HHHHI', current, node) == (0xf30a, 0, 340, depth, 0)
                tail = node + block_size - 4
                check = crc(seed, struct.pack('<II', 32, 32 * 123456) + current[node:tail])
                assert struct.unpack_from('<I', current, tail)[0] == check
                allowed.append((node, block_size))
            appended = start + 44 * block_size
            assert current[appended:appended + block_size] == LEAF_APPEND.ljust(block_size, b'\0')
            allowed.append((appended, block_size))
            for block, offset in ((2, 16), (3, 32), (4, 16)):
                location = start + block * block_size
                assert current[location:location + block_size] == (
                    bytes(offset) + OVERWRITE).ljust(block_size, b'\0')
                allowed.append((location, block_size))
            legacy = start + 5 * block_size + 29 * inode_size
            assert struct.unpack_from('<I', current, legacy + 4)[0] == 0
            assert struct.unpack_from('<I', current, legacy + 28)[0] == 0
            assert struct.unpack_from('<III', current, legacy + 88) == (0, 0, 0)
            assert struct.unpack_from('<I', current, legacy + 108)[0] == 0
            inode_bytes = bytearray(current[legacy:legacy + inode_size])
            stored = struct.unpack_from('<H', inode_bytes, 124)[0]
            stored |= struct.unpack_from('<H', inode_bytes, 130)[0] << 16
            inode_bytes[124:126] = inode_bytes[130:132] = bytes(2)
            assert stored == crc(seed, struct.pack('<II', 30, 30 * 123456) + inode_bytes)
            allowed.append((legacy, inode_size))
            deep_dir = start + 45 * block_size
            assert entries(current, deep_dir) == [(31, b'.'), (new_dir, b'..')]
            deep_inode = start + 5 * block_size + 30 * inode_size
            generation = struct.unpack_from('<I', current, deep_inode + 100)[0]
            stored = struct.unpack_from('<I', current, deep_dir + block_size - 4)[0]
            assert stored == crc(seed, struct.pack('<II', 31, generation)
                                 + current[deep_dir:deep_dir + block_size - 12])
            assert struct.unpack_from('<I', current, deep_inode + 28)[0] == 0
            allowed.append((deep_dir, block_size))
            for removed in (new_dir, new_dir + 1, 27, 31, 32):
                dead = start + 5 * block_size + (removed - 1) * inode_size
                assert struct.unpack_from('<H', current, dead + 26)[0] == 0
                assert struct.unpack_from('<I', current, dead + 4)[0] == 0
                allowed.append((dead, inode_size))
            indexed_inode = start + 5 * block_size + 18 * inode_size
            allowed.append((indexed_inode, inode_size))
            for node, name in ((30, DX_LOW), (8, DX_HIGH)):
                loc = start + node * block_size
                assert sorted(entries(current, loc)) == sorted(entries(original, loc) + [(21, name)])
                crc_at = loc + block_size - 4
                stored = struct.unpack_from('<I', current, crc_at)[0]
                assert stored == crc(seed, struct.pack('<II', 19, 19 * 123456)
                                     + current[loc:crc_at - 8])
                allowed.append((loc, block_size))
            allowed.extend(((descriptor + 26, 2), (descriptor + 58, 2)))
        for offset, size in allowed:
            current[offset:offset + size] = original[offset:offset + size]

    for index, (contents, block_size, inode_size) in enumerate(zip(volumes, (1024, 4096, 4096),
                                                                   (128, 256, 256))):
        current = bytearray((art / f'ext{index}.img').read_bytes())
        if index < 2:
            start = 64 * SECTOR
            check_allocation(current, contents, start, block_size, inode_size)
            check_creation(current, contents, start, block_size, inode_size)
            patch = start + 36 * block_size - 4
            assert current[patch:patch + len(OVERWRITE)] == OVERWRITE
            current[patch:patch + len(OVERWRITE)] = contents[patch:patch + len(OVERWRITE)]
            tail = start + 37 * block_size - 20
            expected_tail = bytes(20) if index == 0 else bytes(4) + OVERWRITE + b'\0'
            assert current[tail:tail + 20] == expected_tail
            current[tail:tail + 20] = contents[tail:tail + 20]
            if index == 0:
                first_byte = start + 35 * block_size
                assert current[first_byte:first_byte + 1] == b'A'
                current[first_byte] = contents[first_byte]
            inode = start + 5 * block_size + 20 * inode_size
            assert current[inode + 16:inode + 20] != contents[inode + 16:inode + 20]
            spans = [(8, 20)] if index == 0 else [(8, 20), (124, 126), (130, 144)]
            for lo, hi in spans:
                current[inode + lo:inode + hi] = contents[inode + lo:inode + hi]
            if index == 1:
                assert struct.unpack_from('<I', current, inode + 4)[0] == 8191
                assert struct.unpack_from('<H', current, inode + 26)[0] == 3
                current[inode + 4:inode + 8] = contents[inode + 4:inode + 8]
                current[inode + 26:inode + 28] = contents[inode + 26:inode + 28]
                gap = start + 37 * block_size
                assert current[gap:gap + block_size] == CREATED + bytes(block_size - len(CREATED))
                current[gap:gap + block_size] = contents[gap:gap + block_size]
                gap_inode = inode + inode_size
                assert struct.unpack_from('<I', current, gap_inode + 4)[0] == 100
                assert struct.unpack_from('<I', current, gap_inode + 28)[0] == 0
                assert struct.unpack_from('<H', current, gap_inode + 42)[0] == 0
                for lo, hi in [(4, 20), (28, 32), (42, 76), (124, 126), (130, 144)]:
                    current[gap_inode + lo:gap_inode + hi] = contents[gap_inode + lo:gap_inode + hi]
        assert current == contents, f'unexpected changes to EXT disk {index}'
    assert (art / 'bad.img').read_bytes() == bad_media
    print('PASS: EXT metadata, sparse resizing, block reuse, file creation, cross-directory move, '
          'unlink, mkdir/rmdir and Hex editor save')


def add_hash_fixtures(image, seed):
    block = 4096
    fixtures = ((18, 31, b'tea', 2), (19, 34, b'legacy', 0))

    def seal_inode(number):
        offset = 5 * block + (number - 1) * 256
        image[offset + 124:offset + 126] = image[offset + 130:offset + 132] = bytes(2)
        checksum = crc(node_seed(number), image[offset:offset + 256])
        struct.pack_into('<H', image, offset + 124, checksum & 65535)
        struct.pack_into('<H', image, offset + 130, checksum >> 16)

    def node_seed(number):
        return crc(seed, struct.pack('<II', number, number * 123456))

    def directory_leaf(number, physical, entries):
        start = physical * block
        limit = start + block - 12
        image[start:start + block] = bytes(block)
        current = start
        for index, (child, name, kind) in enumerate(entries):
            size = (len(name) + 11) & ~3 if index + 1 < len(entries) else limit - current
            struct.pack_into('<IHBB', image, current, child, size, len(name), kind)
            image[current + 8:current + 8 + len(name)] = name
            current += size
        struct.pack_into('<IHBBI', image, limit, 0, 12, 0, 0xde,
                         crc(node_seed(number), image[start:limit]))

    root = []
    offset = 9 * block
    while offset < 10 * block - 12:
        child, size, length, kind = struct.unpack_from('<IHBB', image, offset)
        root.append((child, bytes(image[offset + 8:offset + 8 + length]), kind))
        offset += size
    root.extend((number, name, 2) for number, _, name, _ in (*fixtures, *DX_FULL_FIXTURES))
    root.append((DX_LINEAR_DIR[0], DX_LINEAR_DIR[2], 2))
    directory_leaf(2, 9, root)
    offset = 5 * block + 256 + 26
    struct.pack_into('<H', image, offset, 2 + sum(kind == 2 for _, _, kind in root[2:]))
    seal_inode(2)

    for number, physical, _, hash_version in fixtures:
        offset = 5 * block + (number - 1) * 256
        struct.pack_into('<H2xI', image, offset, 0x41ed, 3 * block)
        struct.pack_into('<HII', image, offset + 26, 2, 3 * block // SECTOR, 0x1000)
        struct.pack_into('<III', image, offset + 40, physical, physical + 1, physical + 2)
        struct.pack_into('<I', image, offset + 100, number * 123456)
        struct.pack_into('<H', image, offset + 128, 32)
        seal_inode(number)

        start = physical * block
        struct.pack_into('<IHBB2s2x', image, start, number, 12, 1, 2, b'.')
        struct.pack_into('<IHBB2s2x', image, start + 12, 2, block - 12, 2, 2, b'..')
        struct.pack_into('<IBBBB', image, start + 24, 0, hash_version, 8, 0, 0)
        struct.pack_into('<HHIII', image, start + 32, (block - 40) // 8, 2, 1, 0x80000000, 2)
        check = crc(node_seed(number), image[start:start + 48] + bytes(8))
        struct.pack_into('<I', image, start + block - 4, check)
        for leaf in (physical + 1, physical + 2):
            directory_leaf(number, leaf, [(0, b'', 0)])
        index = number - 1
        image[39 * block + index // 8] |= 1 << (index % 8)
    def index_block(number, physical, header, entries):
        start = physical * block
        if header == 8:
            struct.pack_into('<IHBB', image, start, 0, block, 0, 0)
        records = start + header
        struct.pack_into('<HHI', image, records, (block - header - 8) // 8,
                         len(entries), entries[0][1])
        for index, (key, child) in enumerate(entries[1:], 1):
            struct.pack_into('<II', image, records + index * 8, key, child)
        check = crc(node_seed(number), image[start:records + 8 * len(entries)] + bytes(8))
        struct.pack_into('<I', image, start + block - 4, check)

    for number, physical, _, depth in DX_FULL_FIXTURES:
        offset = 5 * block + (number - 1) * 256
        total = (2 * DX_ROOT_LIMIT + DX_NODE_LIMIT if depth else 1 + DX_ROOT_LIMIT)
        struct.pack_into('<H2xI', image, offset, 0x41ed, total * block)
        struct.pack_into('<HII', image, offset + 26, 2, total * block // SECTOR, 0x81000)
        struct.pack_into('<HHHHIIHHI', image, offset + 40, 0xf30a, 1, 4, 0, 0,
                         0, total, 0, physical)
        struct.pack_into('<I', image, offset + 100, number * 123456)
        struct.pack_into('<H', image, offset + 128, 32)
        seal_inode(number)
        root = physical * block
        struct.pack_into('<IHBB2s2x', image, root, number, 12, 1, 2, b'.')
        struct.pack_into('<IHBB2s2x', image, root + 12, 2, block - 12, 2, 2, b'..')
        struct.pack_into('<IBBBB', image, root + 24, 0, 1, 8, depth, 0)
        if depth:
            # Force root promotion, followed by a split of its last child.
            root_entries = [(index * DX_BOUNDARY_STEP, index + 1)
                            for index in range(DX_ROOT_LIMIT)]
            index_block(number, physical, 32, root_entries)
            for child in range(DX_ROOT_LIMIT - 1):
                logical_leaf = 1 + DX_ROOT_LIMIT + child
                index_block(number, physical + child + 1, 8, [(0, logical_leaf)])
                directory_leaf(number, physical + logical_leaf, [(0, b'', 0)])
            index_block(number, physical + DX_ROOT_LIMIT, 8,
                        [(DX_BOUNDARY + index * DX_BOUNDARY_STEP, 2 * DX_ROOT_LIMIT + index)
                         for index in range(DX_NODE_LIMIT)])
            first_leaf = 2 * DX_ROOT_LIMIT
            limit = DX_NODE_LIMIT
        else:
            index_block(number, physical, 32,
                        [(DX_BOUNDARY + index * DX_BOUNDARY_STEP, index + 1)
                         for index in range(DX_ROOT_LIMIT)])
            first_leaf = 1
            limit = DX_ROOT_LIMIT
        for leaf in range(limit - 1):
            directory_leaf(number, physical + first_leaf + leaf, [(0, b'', 0)])
        directory_leaf(number, physical + total - 1,
                       [(23, name, 1) for name in DX_FILLERS])
        index = number - 1
        image[39 * block + index // 8] |= 1 << (index % 8)
    number, physical, _ = DX_LINEAR_DIR
    offset = 5 * block + (number - 1) * 256
    struct.pack_into('<H2xI', image, offset, 0x41ed, block)
    struct.pack_into('<HI', image, offset + 26, 2, block // SECTOR)
    struct.pack_into('<I', image, offset + 40, physical)
    struct.pack_into('<I', image, offset + 100, number * 123456)
    struct.pack_into('<H', image, offset + 128, 32)
    seal_inode(number)
    directory_leaf(number, physical, [(number, b'.', 2), (2, b'..', 2),
                                      *[(23, name, 1) for name in DX_FILLERS]])
    image[39 * block + (number - 1) // 8] |= 1 << ((number - 1) % 8)

    offset = 5 * block + 22 * 256 + 26
    struct.pack_into('<H', image, offset, 1 + 3 * len(DX_FILLERS))
    seal_inode(23)
    struct.pack_into('<I', image, 1024 + 0x160, 2)
    free_inodes = 32 - sum(byte.bit_count() for byte in image[39 * block:39 * block + 4])
    struct.pack_into('<I', image, 1024 + 16, free_inodes)
    struct.pack_into('<H', image, block + 14, free_inodes)
    used_dirs = struct.unpack_from('<H', image, block + 16)[0] + len(fixtures) + len(DX_FULL_FIXTURES) + 1
    struct.pack_into('<H', image, block + 16, used_dirs)
    check = crc(seed, image[39 * block:39 * block + 4])
    struct.pack_into('<H', image, block + 26, check & 65535)
    struct.pack_into('<H', image, block + 58, check >> 16)


def growth_bitmap(new_blocks=0):
    used = set(range(1060 + new_blocks))
    for _, physical, _, depth in DX_FULL_FIXTURES:
        count = 2 * DX_ROOT_LIMIT + DX_NODE_LIMIT if depth else 1 + DX_ROOT_LIMIT
        used.update(range(physical, physical + count))
    bitmap = bytearray(DX_TREE_BLOCKS // 8)
    for number in used:
        bitmap[number // 8] |= 1 << (number % 8)
    return bitmap, len(used)


def make_growth_volume():
    image = make_ext(True)[0]
    block = 4096
    blocks = DX_TREE_BLOCKS
    bitmap, allocated = growth_bitmap()
    image.extend(bytes(blocks * block - len(image)))
    superblock = 1024
    desc = block
    seed = crc(0xffffffff, image[superblock + 104:superblock + 120])
    add_hash_fixtures(image, seed)
    struct.pack_into('<I', image, superblock + 0x5c, 0x20)
    features = struct.unpack_from('<I', image, superblock + 0x60)[0]
    struct.pack_into('<I', image, superblock + 0x60, features | 0x4000)
    image[superblock + 0xfc] = 1
    for offset, count in ((4, blocks), (12, blocks - allocated), (32, blocks), (36, blocks)):
        struct.pack_into('<I', image, superblock + offset, count)
    image[38 * block:38 * block + len(bitmap)] = bitmap
    bitmap_crc = crc(seed, bitmap)
    for offset, value in ((12, blocks - allocated), (24, bitmap_crc & 65535),
                          (30, 0), (56, bitmap_crc >> 16)):
        struct.pack_into('<H', image, desc + offset, value)
    struct.pack_into('<H', image, desc + 30, crc(seed, bytes(4) + image[desc:desc+64]) & 65535)
    seal_super(image)

    inode = 5 * block + 20 * 256
    inode_seed = crc(seed, struct.pack('<II', 21, 21 * 123456))
    struct.pack_into('<I', image, inode + 4, (339 * 1024 + 679) * block)
    struct.pack_into('<I', image, inode + 28, (1060 - 40) * block // SECTOR)
    image[inode + 40:inode + 100] = bytes(60)
    struct.pack_into('<HHHHIIIHH', image, inode + 40, 0xf30a, 1, 4, 2, 0, 0, 40, 0, 0)
    struct.pack_into('<H', image, inode + 124, 0)
    struct.pack_into('<H', image, inode + 130, 0)
    inode_crc = crc(inode_seed, image[inode:inode+256])
    struct.pack_into('<H', image, inode + 124, inode_crc & 65535)
    struct.pack_into('<H', image, inode + 130, inode_crc >> 16)

    def node(number, depth, entries):
        start = number * block
        struct.pack_into('<HHHHI', image, start, 0xf30a, len(entries), 340, depth, 0)
        for index, entry in enumerate(entries):
            struct.pack_into('<IIHH' if depth else '<IHHI', image, start + 12 + index * 12, *entry)
        tail = start + block - 4
        struct.pack_into('<I', image, tail, crc(inode_seed, image[start:tail]))

    node(40, 1, [(i * 1024, i + 41, 0, 0) for i in range(340)])
    for i in range(339):
        node(i + 41, 0, [(i * 1024, 1, 0, i + 381)])
    node(380, 0, [(339 * 1024 + i * 2, 1, 0, i + 720) for i in range(340)])
    return image


def check_growth(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    probe = art / 'growth.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", '-iEXT_GROWTH_PROBE = 1',
                    HERE / 'ext-metadata-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = image_test['builder']
    manifest = ext_boot_manifest(builder)
    manifest['/PROGRAMS/GROWTH.BIN'] = probe
    commands = art / 'growth.shs'
    commands.write_text('#SHS\nrun /programs/growth.bin\n'
                        f'ln 1:/sample/alloc.bin 1:/tea/{DX_TEA.decode()}\n'
                        f'ln 1:/sample/alloc.bin 1:/legacy/{DX_LEGACY.decode()}\n'
                        f'touch 1:/rootfull/{DX_NEW_LEAF.decode()}\n'
                        f'mv 1:/innerfull/{DX_MOVE_SOURCE.decode()} 1:/innerfull/{DX_RENAMED_LEAF.decode()}\n'
                        f'cp 1:/rootfull/{DX_NEW_LEAF.decode()} 0:/DXTOUCH.OK\n'
                        f'touch 1:/linearfull/{DX_NEW_LEAF.decode()}\n'
                        f'cp 1:/linearfull/{DX_NEW_LEAF.decode()} 0:/DXAUTO.OK\n'
                        'touch 0:/HASHDONE.OK\n')
    manifest['/GROWTH.SHS'] = commands
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = art / 'split.img'
    original = make_growth_volume()
    drive.write_bytes(original)
    launch = art / 'q'
    with hw['machine'](launch, bin_dir, memory=256, serial=f'file:{launch / "serial.log"}',
                       devices=('virtio-blk-pci,drive=boot', 'virtio-blk-pci,drive=split'),
                       drives=(f'if=none,id=boot,format=raw,file={boot}',
                               f'if=none,id=split,format=raw,file={drive}')):
        wallpaper = (ROOT / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
        x, y = 500, 300
        offset = (1024 * y + x) * 4
        hw['wait_frame'](launch, 'desktop', lambda ppm:
                         hw['crop'](ppm, x, y, 1, 1) == wallpaper[offset:offset + 3][::-1])
        ui = image_test['ImageDesktop'](launch)
        ui.click(32, 754)
        ui.click(100, 699)
        ui.type_line('term /growth.shs')
        ui.keys('ret')

        def passed(_):
            try:
                volume = image_test['Fat32'](boot.read_bytes())
                return (volume.read('/EXTGROW.OK') == b'1' and volume.read('/HASHDONE.OK') == b''
                        and volume.read('/DXTOUCH.OK') == b'' and volume.read('/DXAUTO.OK') == b'')
            except image_test['Fat32Error']:
                return False

        ui.wait('Native extent and directory index growth completes', passed, timeout=120)

    current = drive.read_bytes()
    block = 4096
    inode21 = 5 * block + 20 * 256
    inode23 = 5 * block + 22 * 256
    assert struct.unpack_from('<HHHHI', current, inode21 + 40) == (0xf30a, 2, 4, 2, 0)
    assert struct.unpack_from('<IIHH', current, inode21 + 52) == (0, 40, 0, 0)
    assert struct.unpack_from('<IIHH', current, inode21 + 64) == (170 * 1024, 1060, 0, 0)
    assert struct.unpack_from('<HHHHI', current, inode23 + 40) == (0xf30a, 1, 4, 1, 0)
    assert struct.unpack_from('<IIHH', current, inode23 + 52) == (0, 1067, 0, 0)
    seed = crc(0xffffffff, current[1128:1144])
    last_key = 339 * 1024 + 680

    def verify_node(number, inode, depth, records):
        base = number * block
        assert struct.unpack_from('<HHHHI', current, base) == (0xf30a, len(records), 340, depth, 0)
        fmt = '<IIHH' if depth else '<IHHI'
        assert list(struct.iter_unpack(fmt, current[base + 12:base + 12 + 12 * len(records)])) == records
        tail = base + block - 4
        node_seed = crc(seed, struct.pack('<II', inode, inode * 123456))
        assert struct.unpack_from('<I', current, tail)[0] == crc(node_seed, current[base:tail])

    verify_node(40, 21, 1, [(i * 1024, i + 41, 0, 0) for i in range(170)])
    verify_node(1060, 21, 1, [(i * 1024, i + 41, 0, 0) for i in range(170, 340)]
                + [(339 * 1024 + 340, 1061, 0, 0)])
    verify_node(380, 21, 0, [(339 * 1024 + i * 2, 1, 0, i + 720) for i in range(170)])
    verify_node(1061, 21, 0, [(339 * 1024 + i * 2, 1, 0, i + 720) for i in range(170, 340)]
                + [(last_key, 1, 0, 1062)])
    verify_node(1067, 23, 0, [(i * 2, 1, 0, number)
                              for i, number in enumerate((1063, 1064, 1065, 1066, 1068))])
    bitmap, allocated = growth_bitmap(new_blocks=16)
    assert struct.unpack_from('<I', current, 1024 + 12)[0] == DX_TREE_BLOCKS - allocated
    assert struct.unpack_from('<H', current, block + 12)[0] == DX_TREE_BLOCKS - allocated
    assert struct.unpack_from('<I', current, inode21 + 28)[0] == 1023 * block // SECTOR
    assert struct.unpack_from('<I', current, inode23 + 28)[0] == 6 * block // SECTOR

    assert current[38 * block:38 * block + len(bitmap)] == bitmap
    assert struct.unpack_from('<H', current, 1024 + 58)[0] == 1
    descriptor = bytearray(current[block:block + 64])
    assert struct.unpack_from('<H', descriptor, 24)[0] | (
        struct.unpack_from('<H', descriptor, 56)[0] << 16) == crc(seed, bitmap)
    stored = struct.unpack_from('<H', descriptor, 30)[0]
    descriptor[30:32] = bytes(2)
    assert stored == crc(seed, bytes(4) + descriptor) & 65535
    for number, offset in ((21, inode21), (23, inode23)):
        inode = bytearray(current[offset:offset + 256])
        stored = struct.unpack_from('<H', inode, 124)[0] | (struct.unpack_from('<H', inode, 130)[0] << 16)
        inode[124:126] = inode[130:132] = bytes(2)
        assert stored == crc(seed, struct.pack('<II', number, number * 123456) + inode)
    assert current[41 * block:380 * block] == original[41 * block:380 * block]
    assert current[381 * block:1060 * block] == original[381 * block:1060 * block]
    assert struct.unpack_from('<H', current, inode23 + 26)[0] == 3 + 3 * len(DX_FILLERS)
    for number, physical, expected in ((18, 33, DX_TEA), (19, 36, DX_LEGACY)):
        base = physical * block
        assert current[base - block:base] == original[base - block:base]
        child, _, length, kind = struct.unpack_from('<IHBB', current, base)
        assert (child, length, kind) == (23, len(expected), 1)
        assert current[base + 8:base + 8 + length] == expected
        seed_for_inode = crc(seed, struct.pack('<II', number, number * 123456))
        tail = base + block - 12
        assert struct.unpack_from('<I', current, base + block - 4)[0] == crc(
            seed_for_inode, current[base:tail])

    def htree_index(number, physical, offset, count):
        base = physical * block
        limit = (block - offset - 8) // 8
        assert struct.unpack_from('<HH', current, base + offset) == (limit, count)
        tail = base + offset + 8 * limit
        prefix = current[base:base + offset + count * 8]
        seed_for_inode = crc(seed, struct.pack('<II', number, number * 123456))
        assert struct.unpack_from('<I', current, tail + 4)[0] == crc(seed_for_inode, prefix + bytes(8))
        return [struct.unpack_from('<II', current, base + offset + i * 8) for i in range(count)]

    def htree_leaf(number, physical):
        start = physical * block
        stop = start + block - 12
        offset = start
        entries = {}
        while offset < stop:
            child, size, length, _ = struct.unpack_from('<IHBB', current, offset)
            assert size >= 8 and offset + size <= stop
            if child:
                name = current[offset + 8:offset + 8 + length]
                assert name not in entries
                entries[name] = child
            offset += size
        seed_for_inode = crc(seed, struct.pack('<II', number, number * 123456))
        assert struct.unpack_from('<I', current, stop + 8)[0] == crc(seed_for_inode, current[start:stop])
        return entries

    assert current[1100 * block + 30] == 1
    full_root = htree_index(16, 1100, 32, 1)
    assert full_root[0][1] == 508
    promoted = htree_index(16, 1069, 8, 508)
    assert promoted[-1][1] == 509
    assert current[1700 * block + 30] == 2
    grown_root = htree_index(17, 1700, 32, 1)
    assert grown_root[0][1] == 1524
    intermediate = htree_index(17, 1071, 8, 508)
    assert intermediate[-1][1] == 1525
    htree_index(17, 2207, 8, 255)
    new_inner = htree_index(17, 1072, 8, 256)
    assert new_inner[-1][1] == 1526
    auto_root = htree_index(22, 37, 32, 2)
    assert current[37 * block + 28:37 * block + 31] == bytes((1, 8, 0))
    assert [child for _, child in auto_root] == [1, 2]
    auto_inode = 5 * block + 21 * 256
    assert struct.unpack_from('<I', current, auto_inode + 32)[0] == 0x1000
    assert struct.unpack_from('<I', current, auto_inode + 4)[0] == 3 * block
    assert struct.unpack_from('<III', current, auto_inode + 40) == (37, 1074, 1075)
    for inode, left, right, last, incoming, child, deleted in (
            (16, 1607, 1070, promoted[-1][0], DX_NEW_LEAF, 20, None),
            (17, 3223, 1073, new_inner[-1][0], DX_RENAMED_LEAF, 23, DX_MOVE_SOURCE),
            (22, 1074, 1075, auto_root[-1][0], DX_NEW_LEAF, 24, None)):
        old_entries = htree_leaf(inode, left)
        new_entries = htree_leaf(inode, right)
        assert not old_entries.keys() & new_entries.keys()
        expected = dict.fromkeys(DX_FILLERS, 23)
        if deleted:
            del expected[deleted]
        expected[incoming] = child
        assert old_entries | new_entries == expected
        assert max(dir_hash(name, unsigned=True) for name in old_entries) < last
        assert min(dir_hash(name, unsigned=True) for name in new_entries) == last
    print('PASS: extent and HTree node growth, rename after split, and block accounting')


def check_timestamps(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    ext2, _, _ = make_ext(False)
    ext4, _, _ = make_ext(True)
    journaled, _, _ = make_ext(True, seed=0x3a72b54d)
    struct.pack_into('<I', ext2, 5*1024 + (21-1)*128 + 32, 0x10)
    volumes = tuple(art / f'media{i}.img' for i in range(3))
    for path, contents in zip(volumes, (ext2, ext4, journaled)):
        path.write_bytes(contents)

    probe = art / 'exttimes.bin'
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'ext-times-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = image_test['builder']
    manifest = ext_boot_manifest(builder)
    manifest['/PROGRAMS/EXTTIMES.BIN'] = probe
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    drives = tuple(f'if=none,id=d{i},format=raw,file={path}'
                   for i, path in enumerate((boot, *volumes)))
    devices = tuple(f'virtio-blk-pci,drive=d{i}' for i in range(len(drives)))
    guest = art / 'guest'
    serial = guest / 'serial.log'
    with hw['machine'](guest, bin_dir, serial=f'file:{serial}', devices=devices, drives=drives):
        ui = image_test['ImageDesktop'](guest)
        ui.wait('EXT boot', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        ui.keys('meta_l-r')
        ui.text('Run dialog', 214, 252, 'Open a program', 'ade8f4')
        ui.type_line('exttimes')
        ui.keys('ret')

        def finished(_):
            volume = image_test['Fat32'](boot.read_bytes())
            try:
                return struct.unpack('<Qq', volume.read('/EXTTIMES.OK'))
            except image_test['Fat32Error']:
                return False

        step, status = ui.wait('EXT timestamp probe finished', finished)
        if step:
            raise ValueError(f'EXT timestamp probe failed at step {step}, status {status}')

    def utc(year, month, day, hour=0, minute=0, second=0):
        return int(datetime(year, month, day, hour, minute, second, tzinfo=timezone.utc).timestamp())

    offset = 5*1024 + (5-1)*128
    struct.pack_into('<I', ext2, offset + 8, utc(2036, 2, 29))
    struct.pack_into('<I', ext2, offset + 16, utc(2037, 12, 31, 23, 58, 58))
    offset = 5*4096 + (5-1)*256
    for field, extra, stamp in ((8, 140, utc(2100, 3, 1)),
                                (16, 136, utc(2099, 12, 31, 3, 4, 6))):
        struct.pack_into('<I', ext4, offset + field, stamp & 0xffffffff)
        struct.pack_into('<I', ext4, offset + extra, (stamp + (1 << 31)) >> 32)
    ext4[offset + 124:offset + 126] = bytes(2)
    ext4[offset + 130:offset + 132] = bytes(2)
    seed = crc(0xffffffff, ext4[1024+0x68:1024+0x78])
    seed = crc(seed, struct.pack('<II', 5, 5*123456))
    checksum = crc(seed, ext4[offset:offset + 256])
    struct.pack_into('<H', ext4, offset + 124, checksum & 0xffff)
    struct.pack_into('<H', ext4, offset + 130, checksum >> 16)
    for path, expected in zip(volumes, (ext2, ext4, journaled)):
        if path.read_bytes() != expected:
            raise ValueError(f'unexpected on-disk timestamp or unrelated change in {path.name}')
    print('PASS EXT access and modification timestamps, 2038 epoch range, checksum and read-only guards')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--timestamps-only', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ext-') as work:
        art = Path(work).resolve()
        check_timestamps(art / 'timestamps', args.bin_dir.resolve())
        if not args.timestamps_only:
            check(art, args.bin_dir.resolve())
            check_growth(art / 'growth', args.bin_dir.resolve())
