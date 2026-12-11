#!/usr/bin/env python3
"""Exercise a native NTFS volume through the desktop shell."""
import argparse
import calendar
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
CLUSTER = 1024
INDEX = 2048
RESIZE_INDEX_CLUSTERS = (430, 440)
MULTINAME_INDEX_CLUSTERS = ((430, 431, 440, 441), (450, 451, 452, 453))
INSERT_INDEX_BRANCH = 460
INSERT_INDEX_MIDDLE = 470
PROMOTION_CLUSTERS = (350, 360, 370, 380)
SPLIT_CLUSTERS = (390, 400, 410, 420, 430, 440, 450, 460)
SPLIT_SIBLING = (470, 480, 490, 500)
SPLIT_BRANCH_CLUSTERS = (462, 464, 466, 468)
SPLIT_TOP_CLUSTERS = (472, 476, 482, 486)
OLD_PATH_CLUSTERS = ((401, 402, 403, 404), (411, 412, 413, 414),
                     (421, 422, 423, 424), (431, 432, 433, 434),
                     (441, 442, 443, 444), SPLIT_SIBLING)
CASCADE_OLD_CLUSTERS = tuple(range(344, 428))
CASCADE_NEW_CLUSTERS = tuple(range(450, 478))
DRAINED_INDEX_CLUSTERS = (412, 413, 416, 417, 420, 421)
DRAINED_BITMAP_CLUSTER = 424
STREAM_DELETE_CLUSTERS = (390, 380, 398, 397, 411)
LONG_ROOT_SEPARATOR = 'Under' + 'z' * 213
CLUSTERS = 896
SPACE_CLUSTERS = 32773
MFT_RECORDS = 206
LONG_NAME = 'Résumé sparse.bin'
RESIDENT = b'NTFS resident bytes\r\n'
NESTED = b'Nested NTFS file\r\n'
FRAGMENTED = bytes(index % 251 for index in range(CLUSTER))
TAIL = bytes((index + 97) % 251 for index in range(CLUSTER))
SPARSE = FRAGMENTED + bytes(CLUSTER) + TAIL[:552] + bytes(400)
LARGE_RESIDENT = FRAGMENTED[:640]
PATCH = b'NTFS-WRITE!'
SPARSE_ADVANCE = 2650
GAP_INITIALIZED = 1017
GAP_WRITE = 2060
GAP = FRAGMENTED[:GAP_INITIALIZED] + bytes(3 * CLUSTER - GAP_INITIALIZED)
GROW_NAME = 'Large.bin'
TINY_NAME = 'Tiny.bin'
GROW_SIZE = 4 * CLUSTER
GROW_WRITE = 2 * CLUSTER + 16
TINY_DATA = b'resident payload'
TINY_SIZE = 55
CUT_NAME = 'Cut.bin'
CUT_SIZE = CLUSTER + 10
CUT_REGROW = 1100
CUT_DATA = FRAGMENTED + TAIL + b'A' * CLUSTER + b'B' * CLUSTER
ZERO_NAME = 'Zero.bin'
ZERO_SIZE = 19
CONVERT_DATA = FRAGMENTED[:640]
CONVERT_SIZE = 2059
CONVERT_WRITE = CLUSTER + 16
EMPTY_CONVERT_SIZE = 1100
CONVERT_RUNS = (350, 360, 370)
SHORT_DATA = b'short'
SHORT_WRITE = 24
RESERVE_SIZE = 180
RESERVE_WRITE = 210
EXTEND_TINY_WRITE = 2 * CLUSTER + 16
EXTEND_LARGE_WRITE = CLUSTER - 5


def reference(number, sequence=None):
    return ((sequence if sequence is not None else number + 1) << 48) | number


def fixups(record, offset, usn=0x9adf):
    count = len(record) // SECTOR + 1
    struct.pack_into('<HH', record, 4, offset, count)
    struct.pack_into('<H', record, offset, usn)
    for sector in range(1, count):
        end = sector * SECTOR - 2
        original, = struct.unpack_from('<H', record, end)
        struct.pack_into('<H', record, offset + sector * 2, original)
        struct.pack_into('<H', record, end, usn)


def index_block(entries, size, vcn, usn=0x9adf, *, branch=False):
    block = bytearray(size)
    block[:4] = b'INDX'
    fixup_offset = 40
    entries_start = (fixup_offset + 2 * (size // SECTOR + 1) + 7) & ~7
    assert entries_start + len(entries) <= size
    relative_start = entries_start - 24
    struct.pack_into('<QIIII', block, 16, vcn, relative_start,
                     relative_start + len(entries), size - 24, int(branch))
    block[entries_start:entries_start + len(entries)] = entries
    fixups(block, fixup_offset, usn)
    return block


def unfix_file(record):
    data = bytearray(record)
    offset, count = struct.unpack_from('<HH', data, 4)
    assert count == len(data) // SECTOR + 1
    marker = data[offset:offset + 2]
    for sector in range(1, count):
        end = sector * SECTOR - 2
        assert data[end:end + 2] == marker
        saved = offset + sector * 2
        data[end:end + 2] = data[saved:saved + 2]
    return data


def resident(kind, contents, name='', *, instance=0):
    encoded = name.encode('utf-16le')
    offset = 24 + len(encoded)
    length = (offset + len(contents) + 7) & ~7
    attr = bytearray(length)
    struct.pack_into('<IIBBHHHIH', attr, 0, kind, length, 0, len(name),
                     24 if name else 0, 0, instance, len(contents), offset)
    attr[24:offset] = encoded
    attr[offset:offset + len(contents)] = contents
    return attr


def nonresident(kind, runs, length, initialized, name='', flags=0, *, lowest=0, instance=0):
    encoded = name.encode('utf-16le')
    pairs = bytearray()
    previous = 0
    for count, cluster in runs:
        if cluster is None:
            pairs.extend((1, count))
        else:
            delta = cluster - previous
            pairs.extend((0x21, count))
            pairs.extend(struct.pack('<h', delta))
            previous = cluster
    pairs.append(0)
    header = 72 if flags & 0x8000 else 64
    offset = header + len(encoded)
    size = (offset + len(pairs) + 7) & ~7
    attr = bytearray(size)
    struct.pack_into('<IIBBHHHQQH', attr, 0, kind, size, 1, len(name),
                     header if name else 0, flags, instance, lowest,
                     lowest + sum(count for count, _ in runs) - 1, offset)
    allocated = sum(count for count, cluster in runs if cluster is not None) * CLUSTER
    logical = (length + CLUSTER - 1) // CLUSTER * CLUSTER if not lowest else 0
    struct.pack_into('<QQQ', attr, 40, logical, length, initialized)
    if header == 72:
        struct.pack_into('<Q', attr, 64, allocated)
    attr[header:offset] = encoded
    attr[offset:offset + len(pairs)] = pairs
    return attr


def file_record(number, *attrs, directory=False, base=0, usn=0x9adf, links=1):
    data = bytearray(CLUSTER)
    data[:4] = b'FILE'
    offset = 56
    entries = b''.join(attrs) + b'\xff' * 4
    if offset + len(entries) > len(data):
        raise ValueError(f'MFT record {number} overflows its attribute area')
    struct.pack_into('<HHHHIIQHHI', data, 16, number + 1, links, offset,
                     3 if directory else 1, offset + len(entries), len(data),
                     base, len(attrs), 0, number)
    data[offset:offset + len(entries)] = entries
    fixups(data, 48, usn)
    return data


def list_record(kind, number, instance, lowest=0, *, sequence=None, name=''):
    encoded = name.encode('utf-16le')
    size = (26 + len(encoded) + 7) & ~7
    return (struct.pack('<IHBBQQH', kind, size, len(name), 26, lowest,
                        reference(number, sequence), instance)
            + encoded + bytes(size - 26 - len(encoded)))


def index_key(name, number, parent, size, *, directory=False, alias=False, sequence=None,
              allocated=None, namespace=1):
    encoded = name.encode('utf-16le')
    value = bytearray(66 + len(encoded))
    struct.pack_into('<Q', value, 0, reference(parent))
    struct.pack_into('<QQI', value, 40, size if allocated is None else allocated, size,
                     0x10000000 if directory else 0x20)
    value[64:66] = bytes((len(encoded) // 2, 2 if alias else namespace))
    value[66:] = encoded
    length = (16 + len(value) + 7) & ~7
    key = bytearray(length)
    struct.pack_into('<QHHHH', key, 0, reference(number, sequence), length, len(value), 0, 0)
    key[16:16 + len(value)] = value
    return key


def index_node(keys, *, allocated=False, child_vcn=2):
    child = struct.pack('<Q', child_vcn) if allocated else b''
    end = struct.pack('<QHHHH', 0, 16 + len(child), 0, 2 | (1 if child else 0), 0) + child
    entries = b''.join(keys) + end
    return entries


def index_branch_key(key, child_vcn):
    entry = key + struct.pack('<Q', child_vcn)
    struct.pack_into('<H', entry, 8, len(entry))
    struct.pack_into('<H', entry, 12, 1)
    return entry


def restart_page(lsn, *, clean):
    page = bytearray(4096)
    page[:4] = b'RSTR'
    struct.pack_into('<IIHHH', page, 16, len(page), len(page), 64, 1, 1)
    struct.pack_into('<QHHHHIHH', page, 64, lsn, 1, 0xffff, 0, 2 if clean else 0, 0, 208, 48)
    fixups(page, 32)
    return page


def volume(*, torn_index=False, wrong_extent=False, wrong_mft=False, split_mft=True,
           write_state=None, patched=False, allocation=None, resize=False, cut_published=False,
           convert=False, extend_write=False, index_layout=None, multi_name=False, wrong_link=False,
           create_bitmap=None, delete_layout=False, insert_layout=None, promote_layout=None,
           recycled_slots=0, drained_layout=None, stream_delete_layout=None):
    clusters = SPACE_CLUSTERS if allocation == 'listed' else CLUSTERS
    taller_layout = bool(promote_layout and promote_layout.startswith('split-raise'))
    deep_layout = promote_layout in ('split-path', 'split-path-full')
    cascade_layout = promote_layout in ('split-cascade', 'split-cascade-full')
    split_layout = taller_layout or deep_layout or cascade_layout or promote_layout in (
        'split', 'split-full', 'split-overlap')
    index_bytes = 4096 if multi_name or promote_layout else INDEX
    index_clusters = index_bytes // CLUSTER
    image = bytearray(clusters * CLUSTER)
    used = {0}
    image[:11] = b'\xeb\x52\x90NTFS    '
    struct.pack_into('<HB', image, 11, SECTOR, CLUSTER // SECTOR)
    struct.pack_into('<QQQb3xb', image, 40, len(image) // SECTOR - 1, 40, 70, -10,
                     1 - index_bytes.bit_length())
    struct.pack_into('<H', image, 510, 0xaa55)

    def store(cluster, contents):
        start = cluster * CLUSTER
        image[start:start + len(contents)] = contents
        used.update(range(cluster, cluster + (len(contents) + CLUSTER - 1) // CLUSTER))

    def mft(number, contents):
        if number < 12:
            cluster = 40 + number
        elif number < 32:
            cluster = 4 + number - 12
        else:
            cluster = 512 + 2 * (number - 32)
        store(cluster, contents)

    def root_index(keys, *, allocated=False, child_vcn=None):
        entries = index_node(keys, allocated=allocated,
                             child_vcn=index_clusters if child_vcn is None else child_vcn)
        return (struct.pack('<IIIB3x', 0x30, 1, index_bytes, index_clusters)
                + struct.pack('<IIIB3x', 16, 16 + len(entries), 16 + len(entries), int(allocated))
                + entries)

    mft_size = MFT_RECORDS * CLUSTER
    first_runs = [(12, 40), (6, 4)]
    tail_runs = [(9, 15)] + [(1, 512 + index * 2) for index in range(MFT_RECORDS - 32)]
    bitmap_attr = []
    if create_bitmap:
        slots = bytearray(b'\xff' * ((MFT_RECORDS + 7) // 8))
        slots[5] &= 0x7f  # 47 was used before and has a stale sequence.
        slots[6] &= 0xf8  # 48 through 50 are zeroed, initialized slots.
        if create_bitmap == 'resident':
            bitmap_attr.append(resident(0xb0, slots, instance=7))
        else:
            bitmap_attr.append(nonresident(0xb0, [(1, 342)], len(slots), len(slots), instance=7))
            store(342, slots)
        old = unfix_file(file_record(47, resident(0x80, b'old data'), usn=3, links=0))
        struct.pack_into('<H', old, 22, 0)
        fixups(old, 48, 3)
        mft(47, old)
    if split_mft:
        mft_list = (list_record(0x80, 0, 2) + list_record(0x80, 19 if wrong_mft else 16, 2, 18)
                    + list_record(0x80, 19, 2, 23))
        if bitmap_attr:
            mft_list += list_record(0xb0, 0, 7)
        mft_list += b'\xff' * 4
        mft_data = nonresident(0x80, first_runs, mft_size, mft_size, instance=2)
        first = file_record(0, resident(0x20, mft_list, instance=1), mft_data, *bitmap_attr)
        mft(16, file_record(16, nonresident(0x80, [(5, 10)], 0, 0, lowest=18, instance=2),
                            base=reference(0)))
        mft(19, file_record(19, nonresident(0x80, tail_runs, 0, 0, lowest=23, instance=2),
                            base=reference(0)))
    else:
        first = file_record(0, nonresident(0x80, first_runs + [(5, 10)] + tail_runs,
                                           mft_size, mft_size), *bitmap_attr)
    store(70, first)
    if write_state is None:
        first[510] ^= 1                     # bootstrap through the mirror
    mft(0, first)

    keys = [index_key('Hello.txt', 20, 5, len(RESIDENT)),
            index_key('Nested', 22, 5, 0, directory=True)]
    allocated_keys = []
    if drained_layout:
        drained_key = index_key('Drained', 51, 5, 0, directory=True)
        allocated_keys.append(drained_key)
    if write_state is not None:
        mirror = file_record(1, nonresident(0x80, [(4, 70)], 4096, 4096))
        logfile_record = file_record(2, nonresident(0x80, [(8, 300)], 8192, 8192))
        volume_sequence = 0x9ae7 if patched else 0x9adf
        volume_info = file_record(3, resident(0x70, struct.pack('<QBBH', 0, 3, 1, 0)),
                                  usn=volume_sequence)
        mft(1, mirror)
        mft(2, logfile_record)
        mft(3, volume_info)
        store(71, mirror)
        store(72, logfile_record)
        if write_state == 'mirror-dirty':
            volume_info = file_record(3, resident(0x70, struct.pack('<QBBH', 0, 3, 1, 1)))
        store(73, volume_info)
        if write_state in ('empty', 'partial'):
            logfile = bytearray(b'\xff' * 8192)
            if write_state == 'partial':
                logfile[4096:] = restart_page(512, clean=False)
            store(300, logfile)
        else:
            store(300, restart_page(256, clean=write_state == 'dirty'))
            store(304, restart_page(512, clean=write_state != 'dirty'))
        if write_state == 'hibernated':
            keys.append(index_key('hiberfil.sys', 29, 5, 4096))
            mft(29, file_record(29, nonresident(0x80, [(4, 310)], 4096, 4096)))
            store(310, b'HIBR')
        keys.extend((index_key('$Extend', 11, 5, 0, directory=True),
                     index_key('Resident.bin', 30, 5, len(LARGE_RESIDENT)),
                     index_key('Runs.bin', 31, 5, 2 * CLUSTER),
                     index_key('ReadOnly.bin', 32, 5, len(RESIDENT))))
        allocated_keys.extend((index_key('$LogFile', 2, 5, 8192),
                               index_key('Gap.bin', 35, 5, len(GAP))))
        system_keys = [index_key('$Private', 33, 11, len(RESIDENT))]
        mft(11, file_record(11, resident(0x90, root_index(system_keys), '$I30'), directory=True))
        mft(33, file_record(33, resident(0x80, RESIDENT)))
    index_root = resident(0x90, root_index(keys, allocated=True), '$I30', instance=3)
    index_data = nonresident(0xa0, [(index_clusters, 240 - index_clusters)],
                             2 * index_bytes, 2 * index_bytes, '$I30', instance=4)
    index_tail = nonresident(0xa0, [(index_clusters, 240)], 0, 0, '$I30', lowest=index_clusters, instance=5)
    bitmap = resident(0xb0, b'\x02', '$I30', instance=6)  # index block 0 is unallocated
    index_list = (list_record(0x90, 27, 3, name='$I30') + list_record(0xa0, 5, 4, name='$I30')
                  + list_record(0xa0, 26, 5, index_clusters, name='$I30')
                  + list_record(0xb0, 27, 6, name='$I30'))
    mft(5, file_record(5, resident(0x20, index_list, instance=1), index_data, directory=True))
    mft(26, file_record(26, index_tail, base=reference(5)))
    mft(27, file_record(27, index_root, bitmap, base=reference(5)))
    contents = b''.join(struct.pack('<H', ord(chr(index).upper())
                                   if chr(index) in 'abcdefghijklmnopqrstuvwxyzé' else index)
                        for index in range(65536))
    store(80, contents)
    upcase_list = list_record(0x80, 10, 2) + list_record(0x80, 28, 2, 64)
    mft(10, file_record(10, resident(0x20, upcase_list, instance=1),
                        nonresident(0x80, [(64, 80)], len(contents), len(contents), instance=2)))
    mft(28, file_record(28, nonresident(0x80, [(64, 144)], 0, 0, lowest=64, instance=2),
                        base=reference(10)))

    ticks = (1709208000 + 11644473600) * 10000000
    info = resident(0x10, struct.pack('<QQQQI', ticks, ticks, ticks, ticks, 0x20))
    resident_list = list_record(0x10, 20, 0) + list_record(0x80, 25, 3)
    store(270, resident_list)
    mft(20, file_record(20, info, nonresident(0x20, [(1, 270)], len(resident_list),
                                               len(resident_list), instance=1)))
    def payload(original, offset):
        if patched:
            return original[:offset] + PATCH + original[offset + len(PATCH):]
        return original

    mft(25, file_record(25, resident(0x80, payload(RESIDENT, 3), instance=3),
                        base=reference(20), usn=0x9ae0 if patched else 0x9adf))
    if write_state is not None:
        mft(30, file_record(30, info, resident(0x80, payload(LARGE_RESIDENT, 363)),
                            usn=1 if patched else 0xfffe))
        mft(31, file_record(31, info, nonresident(0x80, [(1, 273), (1, 276)],
                                                2 * CLUSTER, 2 * CLUSTER)))
        readonly_info = resident(0x10, struct.pack('<QQQQI', ticks, ticks, ticks, ticks, 0x21))
        mft(32, file_record(32, readonly_info, resident(0x80, RESIDENT)))
        runs = payload(FRAGMENTED + TAIL, 1019)
        store(273, runs[:CLUSTER])
        store(276, runs[CLUSTER:])
        gap_init = GAP_WRITE + len(PATCH) if patched else GAP_INITIALIZED
        mft(35, file_record(35, info, nonresident(0x80, [(1, 277), (1, None), (1, 278)],
                                                len(GAP), gap_init, flags=0x8000),
                            usn=0x9ae0 if patched else 0x9adf))
        store(277, GAP[:CLUSTER] if patched else FRAGMENTED)
        start = GAP_WRITE - 2 * CLUSTER
        store(278, bytes(start) + PATCH + TAIL[start + len(PATCH):] if patched else TAIL)

    split_list = (list_record(0x10, 21, 0) + list_record(0x80, 21, 4)
                  + list_record(0x80, 24, 2, 2, sequence=99 if wrong_extent else None))
    sparse_init = SPARSE_ADVANCE + len(PATCH) if patched else 2600
    mft(21, file_record(21, info, resident(0x20, split_list, instance=1),
                        nonresident(0x80, [(1, 260), (1, None)], len(SPARSE), sparse_init,
                                    flags=0x8000, instance=4), usn=0x9ae0 if patched else 0x9adf))
    mft(24, file_record(24, nonresident(0x80, [(1, 255)], 0, 0, flags=0x8000,
                                       lowest=2, instance=2), base=reference(21)))
    child_keys = [index_key('Small.txt', 202, 22, len(NESTED))]
    child_attrs = []
    child_tail = []
    if create_bitmap:
        standard = bytearray(72)
        struct.pack_into('<I', standard, 52, 256)
        child_attrs.append(resident(0x10, standard, instance=1))
    if promote_layout:
        keys = []
        for number in range(60, 66):
            keys.append(index_key(f'A{number}' + 'x' * 8, number, 22, 0))
            mft(number, file_record(number, info, resident(0x80, b'')))
        child_keys = keys + child_keys
        child_tail.append(resident(0x100, b'private tail', 'keep', instance=2))
    if split_layout:
        remaining = index_bytes - 64 - len(index_node(child_keys))
        max_name = 140 if recycled_slots else 180
        number = 66
        fillers = []
        while remaining >= 88:
            length = min(max_name, (remaining - 82) // 2)
            prefix = f'B{number}'
            key = index_key(prefix.ljust(length, 'x'), number, 22, 0)
            fillers.append(key)
            mft(number, file_record(number, info, resident(0x80, b'')))
            number += 1
            remaining -= len(key)
        leaf = index_node(child_keys[:-1] + fillers + child_keys[-1:])
        block = index_block(leaf, index_bytes, 0)
        first_leaf = CASCADE_OLD_CLUSTERS[:index_clusters] if cascade_layout else PROMOTION_CLUSTERS
        for i, cluster in enumerate(first_leaf):
            store(cluster, block[i * CLUSTER:(i + 1) * CLUSTER])
        root_keys = []
        active = 1
        end_child = 0
        mapped_clusters = PROMOTION_CLUSTERS
        if cascade_layout:
            end_child = index_clusters
            mapped_clusters = CASCADE_OLD_CLUSTERS
            active = (1 << (len(mapped_clusters) // index_clusters)) - 1
            child_tail = [resident(0x100, b'private tail'.ljust(96, b'X'), 'keep', instance=2)]
            for slot in (1, 2):
                left_slots = (2, 9, 10, 11, 12, 13) if slot == 1 else (0, 3, 4, 5, 6, 7)
                label = 'U' if slot == 1 else 'T'
                keys = []
                for i, left in enumerate(left_slots):
                    number = 90 + (slot - 1) * 20 + i
                    name = f'{label}{i:02}'.ljust(255, 'x')
                    key = index_key(name, number, 22, 0)
                    keys.append(index_branch_key(key, left * index_clusters))
                    mft(number, file_record(number, info, resident(0x80, b'')))
                right = 14 if slot == 1 else 8
                entries = index_node(keys, allocated=True, child_vcn=right * index_clusters)
                store(mapped_clusters[slot * index_clusters],
                      index_block(entries, index_bytes, slot * index_clusters, branch=True))
            for slot in range(3, 21):
                branch = 9 <= slot <= 14
                entries = index_node([], allocated=branch, child_vcn=(slot + 6) * index_clusters)
                store(mapped_clusters[slot * index_clusters],
                      index_block(entries, index_bytes, slot * index_clusters, branch=branch))
        elif deep_layout:
            end_child = index_clusters
            active = 0x7f
            names = [(name, number) for number, name in enumerate(
                ('Under.bin', 'Triage.bin', 'Twilight.bin', 'X-ray.bin', 'Vivid.bin', 'Z-preserved'), 100)]
            keys = []
            for name, number in names:
                keys.append(index_key(name, number, 22, 0))
                mft(number, file_record(number, info, resident(0x80, b'')))
            layouts = ((2, 4), (0, 3), None, (5, 6), None, None)
            for slot, (clusters_on_disk, layout) in enumerate(zip(OLD_PATH_CLUSTERS, layouts), 1):
                key = keys[slot - 1]
                if layout:
                    left, right = (child * index_clusters for child in layout)
                    entries = index_node([index_branch_key(key, left)], allocated=True, child_vcn=right)
                else:
                    entries = index_node([key])
                block = index_block(entries, index_bytes, slot * index_clusters, branch=bool(layout))
                for i, cluster in enumerate(clusters_on_disk):
                    store(cluster, block[i * CLUSTER:(i + 1) * CLUSTER])
                mapped_clusters += clusters_on_disk
        elif recycled_slots or taller_layout:
            sibling_slot = 1 if taller_layout else 2
            end_child = sibling_slot * index_clusters
            active |= 1 << sibling_slot
            short_root = promote_layout in ('split-raise-retry', 'split-raise-retry-full')
            name = LONG_ROOT_SEPARATOR if taller_layout and not short_root else 'Under.bin'
            separator = index_key(name, 100, 22, 0) + struct.pack('<Q', 0)
            struct.pack_into('<H', separator, 8, len(separator))
            struct.pack_into('<H', separator, 12, 1)
            root_keys.append(separator)
            mft(100, file_record(100, info, resident(0x80, b'')))
            sibling = index_key('Z-preserved', 101, 22, 0)
            mft(101, file_record(101, info, resident(0x80, b'')))
            block = index_block(index_node([sibling]), index_bytes, end_child)
            for i, cluster in enumerate(SPLIT_SIBLING):
                store(cluster, block[i * CLUSTER:(i + 1) * CLUSTER])
            if taller_layout:
                mapped_clusters += SPLIT_SIBLING
            else:
                recycled = SPLIT_CLUSTERS[:4]
                if promote_layout == 'split-overlap':
                    recycled = recycled[:3] + SPLIT_SIBLING[:1]
                mapped_clusters += recycled + SPLIT_SIBLING
                if recycled_slots == 2:
                    mapped_clusters += SPLIT_CLUSTERS[4:]
        index_size = len(mapped_clusters) * CLUSTER
        runs = ([(len(mapped_clusters), mapped_clusters[0])] if cascade_layout
                else [(1, c) for c in mapped_clusters])
        directory_index = [resident(0x90, root_index(root_keys, allocated=True, child_vcn=end_child),
                                    '$I30', instance=3),
                           nonresident(0xa0, runs, index_size, index_size, '$I30', instance=4),
                           resident(0xb0, active.to_bytes(8, 'little'), '$I30', instance=5)]
    else:
        directory_index = [resident(0x90, root_index(child_keys), '$I30')]
    mft(22, file_record(22, *child_attrs, *directory_index, *child_tail, directory=True))
    mft(202, file_record(202, info, resident(0x80, NESTED)))
    store(260, FRAGMENTED)
    tail = payload(TAIL, 2300 - 2 * CLUSTER)
    if patched:
        start = SPARSE_ADVANCE - 2 * CLUSTER
        tail = tail[:552] + bytes(start - 552) + PATCH + tail[start + len(PATCH):]
    store(255, tail)

    entries = index_node([index_key('RESUME~1.BIN', 21, 5, len(SPARSE), alias=True),
                          index_key(LONG_NAME, 21, 5, len(SPARSE)),
                          index_key('Stale.bin', 21, 5, len(SPARSE), sequence=99),
                          *allocated_keys])
    block = index_block(entries, index_bytes, index_clusters)
    if torn_index:
        block[index_bytes - 2] ^= 1
    store(240, block)

    # The final physical cluster contains the backup boot sector and is
    # outside the filesystem cluster count. Deliberately leave tail bits zero.
    bitmap_bytes = (clusters - 1 + 7) // 8
    if promote_layout:
        bitmap = bytearray(b'\xff' * bitmap_bytes)
        available = SPLIT_CLUSTERS if split_layout else PROMOTION_CLUSTERS
        if taller_layout or deep_layout:
            available += SPLIT_BRANCH_CLUSTERS
        if deep_layout:
            available += SPLIT_TOP_CLUSTERS
        if cascade_layout:
            available = CASCADE_NEW_CLUSTERS
        for index, cluster in enumerate(available):
            store(cluster, bytes((0xc0 + index,)) * CLUSTER)
            spare = index >= recycled_slots * index_clusters
            if spare and (not promote_layout.endswith('full') or index < len(available) - 1):
                bitmap[cluster // 8] &= ~(1 << (cluster % 8))
        mft(6, file_record(6, nonresident(0x80, [(1, 340)], len(bitmap), len(bitmap))))
        store(340, bitmap)
    if allocation == 'listed':
        for count, start in first_runs + [(5, 10)] + tail_runs:
            used.update(range(start, start + count))
        used.update((320, 321, 330, 331, 332))
        bitmap = bytearray(bitmap_bytes)
        for cluster in used:
            bitmap[cluster // 8] |= 1 << (cluster % 8)
        entries = list_record(0x80, 6, 1) + list_record(0x80, 34, 1, 2)
        mft(6, file_record(6, resident(0x20, entries),
                           nonresident(0x80, [(2, 320)], bitmap_bytes, bitmap_bytes, instance=1)))
        mft(34, file_record(34, nonresident(0x80, [(3, 330)], 0, 0, lowest=2, instance=1),
                            base=reference(6)))
        store(320, bitmap[:2 * CLUSTER])
        store(330, bitmap[2 * CLUSTER:])
    elif allocation == 'hole':
        mft(6, file_record(6, nonresident(0x80, [(1, None)], bitmap_bytes, bitmap_bytes)))
    elif allocation == 'short':
        mft(6, file_record(6, resident(0x80, bytes(bitmap_bytes - 1))))

    if resize:
        # Publish the test directory in the allocated root block, while the
        # files being resized themselves are in a resident directory index.
        extra = index_key('Grow', 36, 5, 0, directory=True)
        if multi_name:
            extra += index_key('Links', 46, 5, 0, directory=True)
        entries = entries[:-16] + extra + entries[-16:]
        store(240, index_block(entries, index_bytes, index_clusters))
        large_key = index_key(GROW_NAME, 37, 36, CLUSTER)
        tiny_data = CONVERT_DATA if convert else TINY_DATA
        tiny_key = index_key(TINY_NAME, 38, 36, len(tiny_data))
        cut_length = CUT_SIZE if cut_published else len(CUT_DATA)
        if stream_delete_layout:
            cut_length = 1022 * CLUSTER
        cut_key = index_key(CUT_NAME, 39, 36, cut_length,
                            allocated=2 * CLUSTER if cut_published else len(CUT_DATA))
        zero_key = index_key(ZERO_NAME, 40, 36, 0 if convert else CLUSTER)
        cut_usn = 0x9ae0 if cut_published else 0x9adf
        children = [cut_key, large_key, tiny_key, zero_key]
        large_names = [large_key]
        grow_attrs = []
        if insert_layout:
            standard = bytearray(72)
            struct.pack_into('<I', standard, 52, 256)
            grow_attrs.append(resident(0x10, standard, instance=1))
        if multi_name:
            alias = index_key('LARGE~1.BIN', 37, 36, CLUSTER, alias=True)
            second_block = index_key('Zzz.bin', 37, 36, CLUSTER, namespace=0 if delete_layout else 1)
            link = index_key('Linked.bin', 37, 46, CLUSTER)
            link_index = index_key('Linked.bin', 37, 46, CLUSTER, sequence=99) if wrong_link else link
            mft(46, file_record(46, resident(0x90, root_index([link_index]), '$I30'), directory=True))
            large_names.extend((alias, second_block, link))
            children.append(alias)
        if extend_write:
            short_key = index_key('Short.bin', 42, 36, len(SHORT_DATA))
            reserve_key = index_key('Reserve.bin', 43, 36, RESERVE_SIZE, allocated=2 * CLUSTER)
            children.extend((short_key, reserve_key))
            mft(42, file_record(42, info, resident(0x30, short_key[16:16 + 66 + 18]),
                                resident(0x80, SHORT_DATA)))
            preallocated = nonresident(0x80, [(2, 396)], RESERVE_SIZE, RESERVE_SIZE)
            struct.pack_into('<Q', preallocated, 40, 2 * CLUSTER)
            mft(43, file_record(43, info, resident(0x30, reserve_key[16:16 + 66 + 22]), preallocated))
            store(396, FRAGMENTED + TAIL)
        if allocation == 'bad-shrink':
            linked_name = 'Linked.bin'
            linked_key = index_key(linked_name, 41, 36, 3 * CLUSTER)
            children.append(linked_key)
            linked_value = linked_key[16:16 + 66 + 2 * len(linked_name)]
            mft(41, file_record(41, info, resident(0x30, linked_value),
                                nonresident(0x80, [(2, 410), (1, 411)], 3 * CLUSTER, 3 * CLUSTER)))
            store(410, FRAGMENTED + TAIL)
        if index_layout == 'allocated':
            # Put the live block after an unallocated slot. Its two clusters
            # belong to different I30 extents and are physically disjoint.
            first_span_count = index_clusters // 2
            extent_boundary = index_clusters + first_span_count
            ext_list = (list_record(0x90, 45, 3, name='$I30')
                        + list_record(0xa0, 36, 4, name='$I30')
                        + list_record(0xa0, 44, 5, extent_boundary, name='$I30')
                        + list_record(0xb0, 45, 6, name='$I30'))
            index_size = (5 if insert_layout else 3 if multi_name else 2) * index_bytes
            head = nonresident(0xa0, [(index_clusters, 425), (first_span_count, RESIZE_INDEX_CLUSTERS[0])],
                               index_size, index_size, '$I30', instance=4)
            i30_tail_runs = [(first_span_count, RESIZE_INDEX_CLUSTERS[1])]
            root_keys = []
            if multi_name:
                i30_tail_runs.append((index_clusters, MULTINAME_INDEX_CLUSTERS[1][0]))
                # Zero.bin separates the two leaf blocks.
                separator = zero_key + struct.pack('<Q', (3 if insert_layout else 1) * index_clusters)
                struct.pack_into('<H', separator, 8, len(separator))
                struct.pack_into('<H', separator, 12, 1)
                root_keys.append(separator)
                children.remove(zero_key)
                if insert_layout:
                    i30_tail_runs.extend(((index_clusters, INSERT_INDEX_BRANCH),
                                          (index_clusters, INSERT_INDEX_MIDDLE)))
                    cut_at = index_key('Ybound.bin', 41, 36, 0) + struct.pack('<Q', index_clusters)
                    struct.pack_into('<H', cut_at, 8, len(cut_at))
                    struct.pack_into('<H', cut_at, 12, 1)
                    mft(41, file_record(41, info, resident(0x80, b'')))
                    branch = index_node([cut_at], allocated=True, child_vcn=4 * index_clusters)
                    store(INSERT_INDEX_BRANCH, index_block(branch, index_bytes, 3 * index_clusters, branch=True))
                    store(INSERT_INDEX_MIDDLE, index_block(index_node([]), index_bytes, 4 * index_clusters))
            continuation = nonresident(0xa0, i30_tail_runs, 0, 0, '$I30', lowest=extent_boundary, instance=5)
            mft(36, file_record(36, *grow_attrs, resident(0x20, ext_list), head, directory=True))
            mft(44, file_record(44, continuation, base=reference(36)))
            child_vcn = 2 * index_clusters if multi_name else index_clusters
            index_root = root_index(root_keys, allocated=True, child_vcn=child_vcn)
            if insert_layout:
                bitmap = b'\x1c' if insert_layout == 'unallocated' else b'\x1e'
            else:
                bitmap = b'\x06' if multi_name else b'\x02'
            mft(45, file_record(45, resident(0x90, index_root, '$I30', instance=3),
                                resident(0xb0, bitmap, '$I30', instance=6), base=reference(36)))
            # Put every resize target in the second physical cluster.
            fillers = []
            for number in range(60, 66):
                name = f'A{number}' + 'x' * 54
                fillers.append(index_key(name, number, 36, 0))
                mft(number, file_record(number, info, resident(0x80, b'')))
            if insert_layout == 'full':
                number = 66
                remaining = index_bytes - 64 - len(index_node(fillers + children))
                while remaining >= 88:
                    length = min(255, (remaining - 82) // 2)
                    prefix = f'B{number}'
                    key = index_key(prefix.ljust(length, 'x'), number, 36, 0)
                    fillers.append(key)
                    mft(number, file_record(number, info, resident(0x80, b'')))
                    number += 1
                    remaining -= len(key)
            keys = fillers + children
            if insert_layout:
                keys.sort(key=lambda key: key[82:82 + 2 * key[80]].decode('utf-16le').upper())
            records = index_node(keys)
            leaf = index_block(records, index_bytes, index_clusters, cut_usn)
            index_clusters_on_disk = MULTINAME_INDEX_CLUSTERS[0] if multi_name else RESIZE_INDEX_CLUSTERS
            for position, cluster in enumerate(index_clusters_on_disk):
                store(cluster, leaf[position * CLUSTER:(position + 1) * CLUSTER])
            store(425, b'\xa5' * index_bytes)
            if multi_name:
                records = index_node([second_block])
                store(MULTINAME_INDEX_CLUSTERS[1][0], index_block(records, index_bytes, child_vcn))
        elif index_layout == 'root-extension':
            index_list = list_record(0x90, 45, 3, name='$I30')
            mft(36, file_record(36, *grow_attrs, resident(0x20, index_list), directory=True))
            mft(45, file_record(45, resident(0x90, root_index(children), '$I30', instance=3),
                                base=reference(36), usn=cut_usn))
        else:
            mft(36, file_record(36, resident(0x90, root_index(children), '$I30'), directory=True, usn=cut_usn))
        name_attrs = [resident(0x30, key[16:16 + struct.unpack_from('<H', key, 10)[0]], instance=8 + i)
                      for i, key in enumerate(large_names)]
        mft(37, file_record(37, info, *name_attrs, nonresident(0x80, [(1, 400)], CLUSTER, CLUSTER),
                            resident(0x80, b'named stream stays intact', 'keep', instance=4),
                            links=len(large_names)))
        tiny_attrs = [info, resident(0x30, tiny_key[16:16 + 66 + 2 * len(TINY_NAME)]),
                      resident(0x80, tiny_data, instance=3)]
        if convert:
            tiny_attrs.append(resident(0x80, b'conversion trailer', 'keep', instance=4))
        mft(38, file_record(38, *tiny_attrs))
        cut_runs = [(2, 390)] if cut_published else [(3, 390), (1, 380)]
        cut_attrs = [info, resident(0x30, cut_key[16:16 + 66 + 2 * len(CUT_NAME)])]
        if stream_delete_layout:
            holes = [(255, None)] * 4
            head, tail, named, named_tail, named_data = STREAM_DELETE_CLUSTERS
            pure_hole = stream_delete_layout == 'all-hole'
            cut_runs = holes + [(2, None)] if pure_hole else [(1, head), *holes, (1, tail)]
            sparse = nonresident(0x80, cut_runs, cut_length, cut_length, flags=0x8000)
            if stream_delete_layout == 'unflagged':
                struct.pack_into('<H', sparse, 12, 0)
            if stream_delete_layout == 'bad-accounting':
                struct.pack_into('<Q', sparse, 64, CLUSTER)
            cut_attrs.append(sparse)
            if not pure_hole:
                if stream_delete_layout == 'overlap':
                    named_tail = tail
                cut_attrs.append(nonresident(0x80, [(1, named), (4, None), (1, named_tail)],
                                             6 * CLUSTER, 4 * CLUSTER, 'extra', 0x8000, instance=5))
                cut_attrs.append(nonresident(0x80, [(1, named_data)], CLUSTER, CLUSTER,
                                             'ordinary', instance=6))
            cut_attrs.append(nonresident(0x80, [(1, None)], CLUSTER, CLUSTER,
                                         'hole', 0x8000, instance=7))
        else:
            cut_attrs.append(nonresident(0x80, cut_runs, cut_length, cut_length))
        cut_attrs.append(resident(0x80, b'cut trailer', 'keep', instance=4))
        mft(39, file_record(39, *cut_attrs, usn=cut_usn))
        zero_data = resident(0x80, b'') if convert else nonresident(0x80, [(1, 395)], CLUSTER, CLUSTER)
        mft(40, file_record(40, info, resident(0x30, zero_key[16:16 + 66 + 2 * len(ZERO_NAME)]), zero_data))
        store(400, FRAGMENTED)
        store(350, b'\xb7' * CLUSTER)
        store(360, b'\xc8' * CLUSTER)
        store(390, CUT_DATA[:3 * CLUSTER])
        store(380, CUT_DATA[3 * CLUSTER:])
        store(395, b'\xd9' * CLUSTER)
        bitmap = bytearray(b'\xff' * bitmap_bytes)
        free = {'full': (350,), 'bad-shrink': (350, 360, 392)}.get(allocation, (350, 360))
        if convert:
            free = CONVERT_RUNS[:2] if allocation == 'full' else (*CONVERT_RUNS, 375, 376)
            store(370, b'\xda' * CLUSTER)
            store(375, b'\xeb' * (2 * CLUSTER))
        if extend_write and allocation != 'full':
            free = (*free, 378)
            store(378, b'\xfa' * CLUSTER)
        for cluster in free:
            bitmap[cluster // 8] &= ~(1 << (cluster % 8))
        if stream_delete_layout == 'unmarked':
            cluster = STREAM_DELETE_CLUSTERS[2]
            bitmap[cluster // 8] &= ~(1 << (cluster % 8))
        bitmap_attr = (resident(0x80, bitmap) if stream_delete_layout == 'all-hole'
                       else nonresident(0x80, [(1, 340)], len(bitmap), len(bitmap)))
        mft(6, file_record(6, bitmap_attr))
        store(340, bitmap)

    if drained_layout:
        active = 0 if drained_layout == 'leaf-root' else 3
        if drained_layout == 'orphan':
            active |= 4
        if drained_layout == 'unallocated':
            active &= ~2
        branch = index_node([], allocated=True, child_vcn=index_clusters)
        store(DRAINED_INDEX_CLUSTERS[0], index_block(branch, index_bytes, 0, branch=True))
        names = []
        if drained_layout == 'nonempty':
            hidden = index_key('Hidden', 52, 51, 0)
            struct.pack_into('<I', hidden, 16 + 56, 0x400)
            names.append(hidden)
        store(DRAINED_INDEX_CLUSTERS[2], index_block(index_node(names), index_bytes, index_clusters))
        bitmap_cluster = (DRAINED_INDEX_CLUSTERS[-1] if drained_layout == 'overlap'
                          else DRAINED_BITMAP_CLUSTER)
        if drained_layout == 'resident-bitmap':
            bitmap = resident(0xb0, bytes([active]), '$I30', instance=5)
        else:
            store(bitmap_cluster, bytes([active]))
            bitmap = nonresident(0xb0, [(1, bitmap_cluster)], 1, 1, '$I30', instance=5)
        root = root_index([], allocated=drained_layout != 'leaf-root', child_vcn=0)
        stream_bytes = len(DRAINED_INDEX_CLUSTERS) * CLUSTER
        runs = [(2, cluster) for cluster in DRAINED_INDEX_CLUSTERS[::2]]
        value = drained_key[16:16 + 66 + 2 * len('Drained')]
        mft(51, file_record(51, info, resident(0x30, value),
                            resident(0x90, root, '$I30', instance=3),
                            nonresident(0xa0, runs, stream_bytes, stream_bytes, '$I30', instance=4),
                            bitmap, directory=True))

    mbr = bytearray(SECTOR)
    struct.pack_into('<B3xB3xII', mbr, 446, 0, 7, 1, len(image) // SECTOR)
    mbr[510:512] = b'\x55\xaa'
    return mbr + image


def assemble_probe(name, path, *definitions):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", *definitions, HERE / name, path],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)


def run_shell_fixture(art, bin_dir, boot, sources, script, done_path='/DONE.OK'):
    launch = art / 'q'
    serial = launch / 'serial.log'
    serial.unlink(missing_ok=True)
    media = (('boot', boot), *sources)
    with hw['machine'](launch, bin_dir, memory=256, serial=f'file:{serial}',
                       devices=tuple(f'virtio-blk-pci,drive={name}' for name, _ in media),
                       drives=tuple(f'if=none,id={name},format=raw,werror=report,file={path}'
                                    for name, path in media)):
        deadline = time.monotonic() + 45
        while not serial.exists() or b'K64-FOUNDATION-OK' not in serial.read_bytes():
            if time.monotonic() >= deadline:
                raise AssertionError(f'boot did not reach desktop, see {serial}')
            time.sleep(0.1)
        ui = image_test['ImageDesktop'](launch)
        ui.click(32, 754)
        ui.click(100, 699)
        ui.type_line(f'term /{script}')
        ui.keys('ret')

        def done(_):
            try:
                return image_test['Fat32'](boot.read_bytes()).read(done_path) == b''
            except image_test['Fat32Error']:
                return False

        ui.wait(f'{script} completed', done, timeout=50)
    return image_test['Fat32'](boot.read_bytes())


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    source = art / 'ntfs.img'
    torn = art / 'torn.img'
    wrong = art / 'wrong-extent.img'
    bad_mft = art / 'wrong-mft.img'
    original = volume(allocation='listed')
    damaged = volume(torn_index=True, split_mft=False, allocation='hole')
    source.write_bytes(original)
    torn.write_bytes(damaged)
    wrong_extent = volume(wrong_extent=True, allocation='short')
    wrong.write_bytes(wrong_extent)
    wrong_bootstrap = volume(wrong_mft=True)
    bad_mft.write_bytes(wrong_bootstrap)
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    script = art / 'ntfs.shs'
    script.write_text('#SHS\ncp 1:/hello.txt 0:/RESIDENT.TXT\n'
                      'cp "1:/RÉSUMÉ SPARSE.BIN" 0:/SPARSE.BIN\n'
                      'cp 1:/resume~1.bin 0:/ALIAS.BIN\n'
                      'cp 1:/Nested/../Nested 0:/EXPORT\n'
                      'cp 1:/Stale.bin 0:/STALE.BIN\n'
                      'cp 2:/hello.txt 0:/OTHER.TXT\n'
                      'cp "2:/Résumé sparse.bin" 0:/TORN.BIN\n'
                      'cp "3:/Résumé sparse.bin" 0:/BADLIST.BIN\n'
                      'run /programs/ntfsp.bin\n'
                      'touch 1:/New.txt\ntouch 0:/DONE.OK\n')
    manifest['/NTFS.SHS'] = script
    probe = art / 'ntfsp.bin'
    assemble_probe('ntfs-probe.asm', probe)
    manifest['/PROGRAMS/NTFSP.BIN'] = probe
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    sources = (('badmft', bad_mft), ('ntfs', source), ('torn', torn), ('wrong', wrong))
    output = run_shell_fixture(art, bin_dir, boot, sources, 'ntfs.shs')
    assert output.read('/RESIDENT.TXT') == RESIDENT
    assert output.read('/OTHER.TXT') == RESIDENT
    assert output.read('/SPARSE.BIN') == SPARSE
    assert output.read('/ALIAS.BIN') == SPARSE
    assert output.read('/EXPORT/SMALL.TXT') == NESTED
    assert not {entry.name for entry in output.root()} & {'STALE.BIN', 'TORN.BIN', 'BADLIST.BIN'}
    assert output.read('/NTPROBE.OK') == b'1'
    total, free = struct.unpack('<QQ', output.read('/NTSPACE.BIN'))
    assert total == (SPACE_CLUSTERS - 1) * CLUSTER
    bitmap = (original[SECTOR + 320 * CLUSTER:SECTOR + 322 * CLUSTER]
              + original[SECTOR + 330 * CLUSTER:SECTOR + 332 * CLUSTER + 1])
    expected_used = sum(value.bit_count() for value in bitmap)
    assert free == total - expected_used * CLUSTER
    assert source.read_bytes() == original
    assert torn.read_bytes() == damaged
    assert wrong.read_bytes() == wrong_extent
    assert bad_mft.read_bytes() == wrong_bootstrap
    print('NTFS split MFT, attribute lists, sparse reads and volume bitmap accounting passed')


def check_write(art, bin_dir, states):
    art.mkdir(parents=True, exist_ok=True)
    sources = {state: art / f'{state}.img' for state in states}
    for state, path in sources.items():
        path.write_bytes(volume(write_state=state))
    probe = art / 'ntfswrite.bin'
    assemble_probe('ntfs-write-probe.asm', probe)
    script = art / 'ntfswrite.shs'
    script.write_text('#SHS\nrun /programs/ntfswrite.bin\n'
                      'cp 1:/Hello.txt 0:/HELLO.TXT\n'
                      'cp 1:/Resident.bin 0:/RESIDENT.BIN\n'
                      'cp 1:/Runs.bin 0:/RUNS.BIN\n'
                      'cp 1:/Gap.bin 0:/GAP.BIN\n'
                      'cp 1:/RESUME~1.BIN 0:/SPARSE.BIN\ntouch 0:/DONE.OK\n')
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    manifest.update({'/NTFSWRITE.SHS': script, '/PROGRAMS/NTFSWRITE.BIN': probe})
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    output = run_shell_fixture(art, bin_dir, boot, sources.items(), 'ntfswrite.shs')
    status = output.read('/NTWRITE.OK')
    assert status == bytes(1), f'write probe failed with status {status!r}'
    for path, original, offset in (('/HELLO.TXT', RESIDENT, 3),
                                   ('/RESIDENT.BIN', LARGE_RESIDENT, 363),
                                   ('/RUNS.BIN', FRAGMENTED + TAIL, 1019),
                                   ('/GAP.BIN', GAP, GAP_WRITE)):
        assert output.read(path) == original[:offset] + PATCH + original[offset + len(PATCH):], path
    sparse = SPARSE[:2300] + PATCH + SPARSE[2300 + len(PATCH):]
    assert output.read('/SPARSE.BIN') == sparse[:SPARSE_ADVANCE] + PATCH + sparse[SPARSE_ADVANCE + len(PATCH):]
    for state, path in sources.items():
        assert path.read_bytes() == volume(write_state=state, patched=state == states[0]), state
    print(f'NTFS overwrite and mount protection passed ({", ".join(states)})')


def check_write_fault(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    original = volume(write_state='clean')
    source = art / 'fault.img'
    source.write_bytes(original)
    fault = art / 'write.conf'
    # The first sector written when clearing the old uninitialized tail.
    sector = 1 + 255 * CLUSTER // SECTOR + 552 // SECTOR
    fault.write_text(f'[inject-error]\nevent = "write_aio"\nsector = "{sector}"\nonce = "on"\n')
    probe = art / 'ntfault.bin'
    assemble_probe('ntfs-write-probe.asm', probe, '-iNTFS_WRITE_FAULT = 1')
    reopen = art / 'ntreopen.bin'
    assemble_probe('ntfs-write-probe.asm', reopen, '-iNTFS_DIRTY_REOPEN = 1')
    script = art / 'ntfault.shs'
    script.write_text('#SHS\nrun /programs/ntfault.bin\ntouch 0:/DONE.OK\n')
    reopen_script = art / 'ntreopen.shs'
    reopen_script.write_text('#SHS\nrun /programs/ntreopen.bin\ntouch 0:/REOPEN.OK\n')
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    manifest.update({'/NTFAULT.SHS': script, '/PROGRAMS/NTFAULT.BIN': probe})
    manifest.update({'/NTREOPEN.SHS': reopen_script, '/PROGRAMS/NTREOPEN.BIN': reopen})
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    output = run_shell_fixture(art, bin_dir, boot, (('fault', f'blkdebug:{fault}:{source}'),),
                               'ntfault.shs')
    status = output.read('/NTWRITE.OK')
    assert status == bytes(1), f'fault probe failed with status {status!r}'
    expected = bytearray(original)
    dirty_record = file_record(3, resident(0x70, struct.pack('<QBBH', 0, 3, 1, 1)), usn=0x9ae0)
    for cluster in (43, 73):
        offset = SECTOR + cluster * CLUSTER
        expected[offset:offset + CLUSTER] = dirty_record
    assert source.read_bytes() == expected
    output = run_shell_fixture(art / 'reopen', bin_dir, boot, (('fault', source),),
                               'ntreopen.shs', done_path='/REOPEN.OK')
    status = output.read('/NTREOPEN.OK')
    assert status == bytes(1), f'reopen probe failed with status {status!r}'
    assert source.read_bytes() == expected
    print('NTFS write failure preserved both dirty markers and hid uninitialized bytes')


def disk_clusters(disk, clusters):
    return b''.join(disk[SECTOR + c * CLUSTER:SECTOR + (c + 1) * CLUSTER] for c in clusters)


def resize_directory(disk, layout):
    if layout == 'allocated':
        clusters = RESIZE_INDEX_CLUSTERS
    elif layout == 'root-extension':
        clusters = (538,)
    else:
        clusters = (520,)
    return unfix_file(disk_clusters(disk, clusters))


def check_resize(art, bin_dir, *, index_layout=None):
    art.mkdir(parents=True, exist_ok=True)
    source = art / 'resize.img'
    original = volume(write_state='clean', resize=True, index_layout=index_layout)
    source.write_bytes(original)
    full = art / 'full.img'
    full_original = volume(write_state='clean', allocation='full', resize=True, index_layout=index_layout)
    full.write_bytes(full_original)
    bad = art / 'bad-shrink.img'
    bad_original = volume(write_state='clean', allocation='bad-shrink', resize=True, index_layout=index_layout)
    bad.write_bytes(bad_original)
    probe = art / 'ntresize.bin'
    assemble_probe('ntfs-resize-probe.asm', probe)
    script = art / 'ntresize.shs'
    script.write_text('#SHS\nrun /programs/ntresize.bin\n'
                      'cp 1:/Grow/Large.bin 0:/LARGE.BIN\n'
                      'cp 1:/Grow/Tiny.bin 0:/TINY.BIN\n'
                      'cp 1:/Grow/Cut.bin 0:/CUT.BIN\n'
                      'cp 1:/Grow/Zero.bin 0:/ZERO.BIN\ntouch 0:/DONE.OK\n')
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    manifest.update({'/NTRESIZE.SHS': script, '/PROGRAMS/NTRESIZE.BIN': probe})
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    sources = (('resize', source), ('full', full), ('bad', bad))
    output = run_shell_fixture(art, bin_dir, boot, sources, 'ntresize.shs')
    status = output.read('/NTRES.OK')
    assert status == bytes(1), f'resize probe failed with status {status!r}'
    large = FRAGMENTED + bytes(GROW_WRITE - CLUSTER) + PATCH
    assert output.read('/LARGE.BIN') == large.ljust(GROW_SIZE, b'\0')
    assert output.read('/TINY.BIN') == TINY_DATA.ljust(TINY_SIZE, b'\0')
    assert output.read('/CUT.BIN') == CUT_DATA[:CUT_SIZE].ljust(CUT_REGROW, b'\0')
    assert output.read('/ZERO.BIN') == bytes(ZERO_SIZE)
    assert full.read_bytes() == full_original
    assert bad.read_bytes() == bad_original
    written = source.read_bytes()
    bitmap_end = (CLUSTERS + 6) // 8
    bitmap = written[SECTOR + 340 * CLUSTER:SECTOR + 340 * CLUSTER + bitmap_end]
    expected_bitmap = bytearray(b'\xff' * bitmap_end)
    for cluster in (392, 395):
        expected_bitmap[cluster // 8] &= ~(1 << (cluster % 8))
    assert bitmap == expected_bitmap
    assert written[SECTOR + 380 * CLUSTER:SECTOR + 381 * CLUSTER] == b'B' * CLUSTER
    assert written[SECTOR + 350 * CLUSTER:SECTOR + 351 * CLUSTER] == bytes(CLUSTER)
    assert written[SECTOR + 360 * CLUSTER:SECTOR + 361 * CLUSTER] == (bytes(16) + PATCH).ljust(CLUSTER, b'\xc8')
    def record(cluster):
        start = SECTOR + cluster * CLUSTER
        return unfix_file(written[start:start + CLUSTER])

    large_record = record(522)
    assert b'named stream stays intact' in large_record
    assert b'cut trailer' in record(526)
    directory = resize_directory(written, index_layout)
    if index_layout:
        assert disk_clusters(written, (520,)) == disk_clusters(original, (520,))
    if index_layout == 'allocated':
        assert disk_clusters(written, (425, 426, 536, 538)) == disk_clusters(original, (425, 426, 536, 538))
    for path, cluster, length, allocated in ((GROW_NAME, 522, GROW_SIZE, 4 * CLUSTER),
                                              (TINY_NAME, 524, TINY_SIZE, 56),
                                              (CUT_NAME, 526, CUT_REGROW, 2 * CLUSTER),
                                              (ZERO_NAME, 528, ZERO_SIZE, 24)):
        name = path.encode('utf-16le')
        for metadata in (directory, record(cluster)):
            entry = metadata.index(name) - 66
            assert struct.unpack_from('<QQ', metadata, entry + 40) == (allocated, length)
    print(f'NTFS resize, fragmented growth, reclamation and ENOSPC passed ({index_layout or "root"})')


def check_resize_fault(art, bin_dir, *, truncate=False):
    art.mkdir(parents=True, exist_ok=True)
    source = art / 'resize-fault.img'
    original = volume(write_state='clean', resize=True)
    source.write_bytes(original)
    fault = art / 'resize.conf'
    # Fail at FILE write on growth, or at bitmap release after truncation.
    sector = 1 + (340 if truncate else 522) * CLUSTER // SECTOR
    fault.write_text(f'[inject-error]\nevent = "write_aio"\nsector = "{sector}"\nonce = "on"\n')
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    target = CUT_NAME if truncate else GROW_NAME
    for name, define, commands in (
            ('failres', 'NTFS_RESIZE_FAULT', 'touch 0:/DONE.OK\n'),
            ('openres', 'NTFS_RESIZE_REOPEN', f'cp 1:/Grow/{target} 0:/OLD.BIN\ntouch 0:/REOPEN.OK\n')):
        probe = art / f'{name}.bin'
        script = art / f'{name}.shs'
        definitions = [f'-i{define} = 1']
        if truncate:
            definitions.append('-iNTFS_TRUNCATE_FAULT = 1')
        assemble_probe('ntfs-resize-probe.asm', probe, *definitions)
        script.write_text(f'#SHS\nrun /programs/{name}.bin\n{commands}')
        manifest[f'/PROGRAMS/{name.upper()}.BIN'] = probe
        manifest[f'/{name.upper()}.SHS'] = script
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    output = run_shell_fixture(art, bin_dir, boot, (('fault', f'blkdebug:{fault}:{source}'),), 'failres.shs')
    status = output.read('/NTRES.OK')
    assert status == bytes(1), f'failed-resize probe returned {status!r}'
    expected = bytearray(volume(write_state='clean', resize=True, cut_published=True) if truncate else original)
    if not truncate:
        for cluster in (350, 360):
            expected[SECTOR + 340 * CLUSTER + cluster // 8] |= 1 << (cluster % 8)
    dirty_record = file_record(3, resident(0x70, struct.pack('<QBBH', 0, 3, 1, 1)), usn=0x9ae0)
    for cluster in (43, 73):
        offset = SECTOR + cluster * CLUSTER
        expected[offset:offset + CLUSTER] = dirty_record
    assert source.read_bytes() == expected
    output = run_shell_fixture(art / 'reopen', bin_dir, boot, (('fault', source),),
                               'openres.shs', done_path='/REOPEN.OK')
    status = output.read('/NTRES2.OK')
    assert status == bytes(1), f'reopen after failed resize returned {status!r}'
    assert output.read('/OLD.BIN') == (CUT_DATA[:CUT_SIZE] if truncate else FRAGMENTED)
    assert source.read_bytes() == expected
    if truncate:
        print('NTFS failed reclamation kept both dirty markers and the published shorter file')
    else:
        print('NTFS failed growth leaves both markers set, the old size intact and new clusters reserved')


def check_conversion(art, bin_dir, *, inject_fault=False):
    art.mkdir(parents=True, exist_ok=True)
    source = art / 'convert.img'
    original = volume(write_state='clean', resize=True, convert=True)
    source.write_bytes(original)
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    probe = art / 'ntconv.bin'
    script = art / 'ntconv.shs'
    done = 'touch 0:/DONE.OK\n'
    if inject_fault:
        fault = art / 'convert.conf'
        # Fail only on the second sector of the first copied resident value.
        lba = 1 + CONVERT_RUNS[0] * CLUSTER // SECTOR + 1
        fault.write_text(f'[inject-error]\nevent = "write_aio"\nsector = "{lba}"\nonce = "on"\n')
        sources = (('convert', f'blkdebug:{fault}:{source}'),)
        assemble_probe('ntfs-convert-probe.asm', probe, '-iNTFS_CONVERT_FAULT = 1')
        reopen = art / 'convopen.bin'
        reopen_script = art / 'convopen.shs'
        assemble_probe('ntfs-convert-probe.asm', reopen, '-iNTFS_CONVERT_REOPEN = 1')
        reopen_script.write_text('#SHS\nrun /programs/convopen.bin\n'
                                 'cp 1:/Grow/Tiny.bin 0:/OLD.BIN\ntouch 0:/REOPEN.OK\n')
        manifest.update({'/PROGRAMS/CONVOPEN.BIN': reopen, '/CONVOPEN.SHS': reopen_script})
    else:
        full = art / 'full.img'
        full_original = volume(write_state='clean', allocation='full', resize=True, convert=True)
        full.write_bytes(full_original)
        sources = (('convert', source), ('full', full))
        assemble_probe('ntfs-convert-probe.asm', probe)
        done = ('cp 1:/Grow/Tiny.bin 0:/TINY.BIN\n'
                'cp 1:/Grow/Zero.bin 0:/ZERO.BIN\n' + done)
    script.write_text('#SHS\nrun /programs/ntconv.bin\n' + done)
    manifest.update({'/PROGRAMS/NTCONV.BIN': probe, '/NTCONV.SHS': script})
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    output = run_shell_fixture(art, bin_dir, boot, sources, 'ntconv.shs')
    status = output.read('/NTCONV.OK')
    assert status == bytes(1), f'conversion probe returned {status!r}'
    if inject_fault:
        expected = bytearray(original)
        for cluster in CONVERT_RUNS:
            expected[SECTOR + 340 * CLUSTER + cluster // 8] |= 1 << (cluster % 8)
        start = SECTOR + CONVERT_RUNS[0] * CLUSTER
        expected[start:start + SECTOR] = CONVERT_DATA[:SECTOR]
        dirty = file_record(3, resident(0x70, struct.pack('<QBBH', 0, 3, 1, 1)), usn=0x9ae0)
        for cluster in (43, 73):
            start = SECTOR + cluster * CLUSTER
            expected[start:start + CLUSTER] = dirty
        assert source.read_bytes() == expected
        output = run_shell_fixture(art / 'reopen', bin_dir, boot, (('convert', source),),
                                   'convopen.shs', done_path='/REOPEN.OK')
        status = output.read('/CONVOPEN.OK')
        assert status == bytes(1), f'conversion reopen probe returned {status!r}'
        assert output.read('/OLD.BIN') == CONVERT_DATA
        assert source.read_bytes() == expected
        print('NTFS failed resident conversion kept the complete original file and both dirty markers')
        return

    written = source.read_bytes()
    assert full.read_bytes() == full_original
    expected = CONVERT_DATA.ljust(CONVERT_WRITE, b'\0') + PATCH
    assert output.read('/TINY.BIN') == expected.ljust(CONVERT_SIZE, b'\0')
    assert output.read('/ZERO.BIN') == bytes(EMPTY_CONVERT_SIZE)
    fetched = {}
    for cluster in (*CONVERT_RUNS, 375, 376, 520, 524, 528):
        start = SECTOR + cluster * CLUSTER
        fetched[cluster] = written[start:start + CLUSTER]
    assert fetched[350] == CONVERT_DATA.ljust(CLUSTER, b'\0')
    assert fetched[360] == (bytes(16) + PATCH).ljust(CLUSTER, b'\xc8')
    assert fetched[370] == b'\xda' * CLUSTER
    assert fetched[375] == fetched[376] == b'\xeb' * CLUSTER
    assert b'conversion trailer' in unfix_file(fetched[524])
    for cluster, name, allocated, size, initialized in (
            (524, TINY_NAME, 3 * CLUSTER, CONVERT_SIZE, len(expected)),
            (528, ZERO_NAME, 2 * CLUSTER, EMPTY_CONVERT_SIZE, 0)):
        record = unfix_file(fetched[cluster])
        offset, = struct.unpack_from('<H', record, 20)
        while struct.unpack_from('<I', record, offset)[0] != 0x80:
            attribute_size, = struct.unpack_from('<I', record, offset + 4)
            assert attribute_size >= 24
            offset += attribute_size
        assert record[offset + 8] == 1
        assert struct.unpack_from('<QQQ', record, offset + 40) == (allocated, size, initialized)
        for metadata in (record, unfix_file(fetched[520])):
            entry = metadata.index(name.encode('utf-16le')) - 66
            assert struct.unpack_from('<QQ', metadata, entry + 40) == (allocated, size)
    print('NTFS resident conversion preserved payloads, named streams and zero-read semantics')


def check_extend_write(art, bin_dir, *, inject_fault=False, index_layout=None):
    art.mkdir(parents=True, exist_ok=True)
    original = volume(write_state='clean', resize=True, convert=True, extend_write=True,
                      index_layout=index_layout)
    source = art / 'extend.img'
    source.write_bytes(original)
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    probe = art / 'ntextend.bin'
    script = art / 'ntextend.shs'
    if inject_fault:
        fault = art / 'extend.conf'
        index_fault = index_layout == 'allocated'
        failed_cluster = RESIZE_INDEX_CLUSTERS[1] if index_fault else CONVERT_RUNS[0]
        lba = 1 + failed_cluster * CLUSTER // SECTOR
        fault.write_text(f'[inject-error]\nevent = "write_aio"\nsector = "{lba}"\nonce = "on"\n')
        sources = (('extend', f'blkdebug:{fault}:{source}'),)
        flags = ('-iNTFS_INDEX_WRITE_FAULT = 1',) if index_fault else ()
        assemble_probe('ntfs-extend-probe.asm', probe, '-iNTFS_EXTEND_FAULT = 1', *flags)
        reopen = art / 'extopen.bin'
        reopen_script = art / 'extopen.shs'
        assemble_probe('ntfs-extend-probe.asm', reopen, '-iNTFS_EXTEND_REOPEN = 1', *flags)
        reopen_copy = '' if index_fault else 'cp 1:/Grow/Large.bin 0:/OLD.BIN\n'
        reopen_script.write_text(f'#SHS\nrun /programs/extopen.bin\n{reopen_copy}touch 0:/REOPEN.OK\n')
        manifest.update({'/PROGRAMS/EXTOPEN.BIN': reopen, '/EXTOPEN.SHS': reopen_script})
        script.write_text('#SHS\nrun /programs/ntextend.bin\ntouch 0:/DONE.OK\n')
    else:
        full = art / 'full.img'
        full_original = volume(write_state='clean', allocation='full', resize=True,
                               convert=True, extend_write=True, index_layout=index_layout)
        full.write_bytes(full_original)
        sources = (('extend', source), ('full', full))
        assemble_probe('ntfs-extend-probe.asm', probe)
        script.write_text('#SHS\nrun /programs/ntextend.bin\n'
                          'cp 1:/Grow/Tiny.bin 0:/TINY.BIN\n'
                          'cp 1:/Grow/Zero.bin 0:/ZERO.BIN\n'
                          'cp 1:/Grow/Large.bin 0:/LARGE.BIN\n'
                          'cp 1:/Grow/Short.bin 0:/SHORT.BIN\n'
                          'cp 1:/Grow/Reserve.bin 0:/RESERVE.BIN\ntouch 0:/DONE.OK\n')
    manifest.update({'/PROGRAMS/NTEXTEND.BIN': probe, '/NTEXTEND.SHS': script})
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    output = run_shell_fixture(art, bin_dir, boot, sources, 'ntextend.shs')
    status = output.read('/NTEXT.OK')
    assert status == bytes(1), f'write extension probe returned {status!r}'
    if inject_fault:
        expected = bytearray(original)
        cluster = CONVERT_RUNS[0]
        expected[SECTOR + 340 * CLUSTER + cluster // 8] |= 1 << (cluster % 8)
        start = SECTOR + 400 * CLUSTER + EXTEND_LARGE_WRITE
        old_bytes = CLUSTER - EXTEND_LARGE_WRITE
        expected[start:start + old_bytes] = PATCH[:old_bytes]
        dirty = file_record(3, resident(0x70, struct.pack('<QBBH', 0, 3, 1, 1)), usn=0x9ae0)
        for cluster in (43, 73):
            start = SECTOR + cluster * CLUSTER
            expected[start:start + CLUSTER] = dirty
        if index_fault:
            observed = source.read_bytes()
            # Both file data and the file record are durable before the
            # failed directory write. Only the first INDX span changes.
            start = SECTOR + CONVERT_RUNS[0] * CLUSTER
            expected[start:start + len(PATCH) - old_bytes] = PATCH[old_bytes:]
            start = SECTOR + 522 * CLUSTER
            record = disk_clusters(observed, (522,))
            value = unfix_file(record)
            key = value.index(GROW_NAME.encode('utf-16le')) - 66
            sizes = (2 * CLUSTER, EXTEND_LARGE_WRITE + len(PATCH))
            assert struct.unpack_from('<QQ', value, key + 40) == sizes
            attribute, = struct.unpack_from('<H', value, 20)
            while struct.unpack_from('<I', value, attribute)[0] != 0x80:
                attr_length, = struct.unpack_from('<I', value, attribute + 4)
                assert attr_length >= 24
                attribute += attr_length
            assert struct.unpack_from('<QQQ', value, attribute + 40) == (*sizes, sizes[1])
            expected[start:start + CLUSTER] = record
            staged = resize_directory(original, index_layout)
            index_key_at = staged.index(GROW_NAME.encode('utf-16le')) - 66
            assert index_key_at + 40 >= CLUSTER
            struct.pack_into('<QQ', staged, index_key_at + 40, *sizes)
            fixups(staged, 40, 0x9ae0)
            start = SECTOR + RESIZE_INDEX_CLUSTERS[0] * CLUSTER
            expected[start:start + CLUSTER] = staged[:CLUSTER]
        assert source.read_bytes() == expected
        output = run_shell_fixture(art / 'reopen', bin_dir, boot, (('extend', source),),
                                   'extopen.shs', done_path='/REOPEN.OK')
        status = output.read('/EXTOPEN.OK')
        assert status == bytes(1), f'write extension reopen probe returned {status!r}'
        if not index_fault:
            assert output.read('/OLD.BIN') == FRAGMENTED[:EXTEND_LARGE_WRITE] + PATCH[:old_bytes]
        assert source.read_bytes() == expected
        if index_fault:
            print('NTFS interrupted index write preserved dirty markers and rejected a torn INDX block')
        else:
            print('NTFS interrupted write reported the visible prefix and retained the old EOF')
        return

    assert full.read_bytes() == full_original
    expected = {'/TINY.BIN': CONVERT_DATA.ljust(EXTEND_TINY_WRITE, b'\0') + PATCH,
                '/ZERO.BIN': bytes(1089) + PATCH,
                '/LARGE.BIN': FRAGMENTED[:EXTEND_LARGE_WRITE] + PATCH,
                '/SHORT.BIN': SHORT_DATA.ljust(SHORT_WRITE, b'\0') + PATCH,
                '/RESERVE.BIN': FRAGMENTED[:RESERVE_SIZE].ljust(RESERVE_WRITE, b'\0') + PATCH}
    for path, payload in expected.items():
        assert output.read(path) == payload, path
    written = source.read_bytes()
    directory = resize_directory(written, index_layout)
    for path, cluster, allocation_size in (('/TINY.BIN', 524, 3072), ('/ZERO.BIN', 528, 2048),
                                          ('/LARGE.BIN', 522, 2048), ('/SHORT.BIN', 532, 40),
                                          ('/RESERVE.BIN', 534, 2048)):
        start = SECTOR + cluster * CLUSTER
        record = unfix_file(written[start:start + CLUSTER])
        name = path[1:].capitalize()
        for metadata in (record, directory):
            key = metadata.index(name.encode('utf-16le')) - 66
            assert struct.unpack_from('<QQ', metadata, key + 40) == (allocation_size, len(expected[path]))
    print('NTFS write-at extended resident and nonresident files with zeroed gaps and intact metadata')


def check_multi_name(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    source = art / 'linked.img'
    original = volume(write_state='clean', resize=True, index_layout='allocated', multi_name=True)
    source.write_bytes(original)
    stale = art / 'stale-link.img'
    stale_original = volume(write_state='clean', resize=True, index_layout='allocated',
                            multi_name=True, wrong_link=True)
    stale.write_bytes(stale_original)
    overlap = art / 'overlapping-fixups.img'
    block_start = SECTOR + MULTINAME_INDEX_CLUSTERS[1][0] * CLUSTER
    block = unfix_file(original[block_start:block_start + 4096])
    first, end = struct.unpack_from('<II', block, 24)
    block[24 + first - 8:24 + end - 8] = block[24 + first:24 + end]
    struct.pack_into('<II', block, 24, first - 8, end - 8)
    # Keep the first key otherwise valid by sharing its first word with
    # the last saved sector-tail word. A valid node separates these fields.
    block[-2:] = block[24 + first - 8:24 + first - 6]
    fixups(block, 40)
    overlap_original = original[:block_start] + block + original[block_start + len(block):]
    overlap.write_bytes(overlap_original)
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    probe = art / 'ntmulti.bin'
    assemble_probe('ntfs-multi-name-probe.asm', probe)
    script = art / 'ntmulti.shs'
    script.write_text('#SHS\nrun /programs/ntmulti.bin\n'
                      'cp 1:/Grow/Large.bin 0:/LARGE.BIN\n'
                      'cp 1:/Grow/LARGE~1.BIN 0:/SHORT.BIN\n'
                      'cp 1:/Grow/Zzz.bin 0:/OTHER.BIN\n'
                      'cp 1:/Links/Linked.bin 0:/LINKED.BIN\ntouch 0:/DONE.OK\n')
    manifest.update({'/PROGRAMS/NTMULTI.BIN': probe, '/NTMULTI.SHS': script})
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    sources = (('linked', source), ('stale', stale), ('overlap', overlap))
    output = run_shell_fixture(art, bin_dir, boot, sources, 'ntmulti.shs')
    status = output.read('/NTMULTI.OK')
    assert status == bytes(1), f'multi-name write probe returned {status!r}'
    length = CONVERT_SIZE
    expected = (FRAGMENTED[:EXTEND_LARGE_WRITE] + PATCH).ljust(length, b'\0')
    for path in ('/LARGE.BIN', '/SHORT.BIN', '/OTHER.BIN', '/LINKED.BIN'):
        assert output.read(path) == expected, path
    assert stale.read_bytes() == stale_original
    assert overlap.read_bytes() == overlap_original
    written = source.read_bytes()
    raw = [disk_clusters(written, clusters) for clusters in (*MULTINAME_INDEX_CLUSTERS, (540,))]
    # Each container is written once per operation, even for two names in one leaf.
    for block, usn_offset in zip(raw, (40, 40, 48)):
        assert struct.unpack_from('<H', block, usn_offset)[0] == 0x9ae1
    first, second, other_parent = map(unfix_file, raw)
    file = unfix_file(disk_clusters(written, (522,)))
    names = (('Large.bin', first), ('LARGE~1.BIN', first), ('Zzz.bin', second), ('Linked.bin', other_parent))
    for name, node in names:
        encoded = name.encode('utf-16le')
        for record in (node, file):
            key = record.index(encoded) - 66
            assert struct.unpack_from('<QQ', record, key + 40) == (3 * CLUSTER, length)
    assert disk_clusters(written, (425, 426, 427, 428)) == disk_clusters(original, (425, 426, 427, 428))
    print('NTFS long name, DOS alias and two hard links share one size across three staged index records')


def check_create(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    mapped = art / 'mapped.img'
    resident_map = art / 'resident.img'
    failed = art / 'parent-failure.img'
    config = art / 'parent-failure.conf'
    original = volume(write_state='clean', create_bitmap='mapped')
    mapped.write_bytes(original)
    resident_map.write_bytes(volume(write_state='clean', create_bitmap='resident'))
    failed.write_bytes(original)
    parent_lba = 1 + 14 * CLUSTER // SECTOR
    config.write_text(f'[inject-error]\nevent = "write_aio"\nsector = "{parent_lba}"\nonce = "on"\n')
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    script = art / 'ntcreate.shs'
    script.write_text('#SHS\nmkdir 1:/Nested/Work\n'
                      'echo hello > 1:/Nested/Work/message.txt\n'
                      'echo more >> 1:/Nested/Work/message.txt\n'
                      'mkdir 1:/Nested/work\n'
                      'touch 1:/Nested/Alpha\ntouch 1:/Nested/Zed\n'
                      'touch 1:/Nested/no-space\n'
                      'touch 2:/Nested/Resident\n'
                      'touch 3:/Nested/failure\n'
                      'cp 1:/Nested/Work/message.txt 0:/NEW.TXT\n'
                      'cp 1:/Nested/Alpha 0:/EMPTY.TXT\n'
                      'cp 2:/Nested/Resident 0:/RES.TXT\n'
                      'touch 0:/DONE.OK\n')
    manifest['/NTCREATE.SHS'] = script
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    sources = (('mapped', mapped), ('resident', resident_map), ('failed', f'blkdebug:{config}:{failed}'))
    output = run_shell_fixture(art, bin_dir, boot, sources, 'ntcreate.shs')
    payload = b'hello\n\rmore\n\r'
    assert output.read('/NEW.TXT') == payload
    assert output.read('/EMPTY.TXT') == output.read('/RES.TXT') == b''

    def attributes(data, cluster):
        record = unfix_file(disk_clusters(data, (cluster,)))
        values = {}
        offset, = struct.unpack_from('<H', record, 20)
        while True:
            kind, size = struct.unpack_from('<II', record, offset)
            if kind == 0xffffffff:
                return record, values
            assert size >= 24
            if record[offset + 8] == 0:
                length, start = struct.unpack_from('<IH', record, offset + 16)
                values[kind] = record[offset + start:offset + start + length]
            offset += size

    def index_names(index):
        start, end = struct.unpack_from('<II', index, 16)
        offset = 16 + start
        entries = []
        while offset < 16 + end:
            ref, size, _, flags = struct.unpack_from('<QHHH', index, offset)
            if flags == 2:
                assert offset + 16 == 16 + end
                return entries
            count = index[offset + 80]
            start = offset + 82
            entries.append((index[start:start + count*2].decode('utf-16le'), ref))
            offset += size
        raise AssertionError('missing index end key')

    written = mapped.read_bytes()
    _, root = attributes(written, 14)
    assert index_names(root[0x90]) == [('Alpha', reference(49, 1)), ('Small.txt', reference(202)),
                                       ('Work', reference(47, 49)), ('Zed', reference(50, 1))]
    directory, attrs = attributes(written, 542)
    assert struct.unpack_from('<HH', directory, 16) == (49, 1)
    assert struct.unpack_from('<H', directory, 48)[0] == 7  # reuse, child insertion and two writes
    assert index_names(attrs[0x90]) == [('message.txt', reference(48, 1))]
    _, data = attributes(written, 544)
    assert data[0x80] == payload
    assert struct.unpack_from('<Q', data[0x30])[0] == reference(47, 49)
    assert struct.unpack_from('<I', data[0x10], 52)[0] == 256
    assert disk_clusters(written, (342,))[5:7] == b'\xff\xff'
    written = resident_map.read_bytes()
    assert disk_clusters(written, (40,)) == disk_clusters(written, (70,))
    _, mft = attributes(written, 40)
    assert mft[0xb0][5:7] == b'\xff\xf8'
    assert struct.unpack_from('<H', disk_clusters(written, (542,)), 48)[0] == 4
    failure = failed.read_bytes()
    assert disk_clusters(failure, (14,)) == disk_clusters(original, (14,))
    assert disk_clusters(failure, (342,))[5:7] == b'\xff\xf8'
    _, orphan = attributes(failure, 542)
    assert orphan[0x30][66:].decode('utf-16le') == 'failure'
    for disk, flags in ((written, 0), (mapped.read_bytes(), 0), (failure, 1)):
        for cluster in (43, 73):
            _, metadata = attributes(disk, cluster)
            assert struct.unpack_from('<H', metadata[0x70], 10)[0] == flags
    print('NTFS created and reopened new files and a directory with resident and mapped MFT bitmaps')


def check_replace(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    args = dict(write_state='clean', resize=True, index_layout='allocated', multi_name=True)
    original = volume(**args)
    full_original = volume(**args, allocation='full')
    mapped, full, fault = (art / f'{name}.img' for name in ('mapped', 'full', 'fault'))
    mapped.write_bytes(original)
    full.write_bytes(full_original)
    fault.write_bytes(original)
    config = art / 'fault.conf'
    sector = 1 + 360 * CLUSTER // SECTOR
    config.write_text(f'[inject-error]\nevent = "write_aio"\nsector = "{sector}"\nonce = "on"\n')

    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    probe = art / 'ntrepl.bin'
    assemble_probe('ntfs-replace-probe.asm', probe)
    reopen = art / 'ntopen.bin'
    assemble_probe('ntfs-replace-probe.asm', reopen, '-iNTFS_REPLACE_REOPEN = 1')
    script = art / 'ntrepl.shs'
    script.write_text('#SHS\nrun /programs/ntrepl.bin\n'
                      'cp 1:/Grow/Large.bin 0:/NATIVE.BIN\n'
                      'cp 1:/Grow/LARGE~1.BIN 0:/SHORT.BIN\n'
                      'cp 1:/Grow/Zzz.bin 0:/OTHER.BIN\n'
                      'cp 1:/Links/Linked.bin 0:/LINKED.BIN\n'
                      'cp 1:/Grow/Tiny.bin 0:/TINY.BIN\n'
                      'cp 1:/Grow/Zero.bin 0:/SMALL.BIN\n'
                      'cp 1:/Grow/Cut.bin 0:/EMPTY.BIN\n'
                      'touch 0:/DONE.OK\n')
    reopen_script = art / 'ntopen.shs'
    reopen_script.write_text('#SHS\nrun /programs/ntopen.bin\n'
                             'cp 1:/Grow/Large.bin 0:/OLD.BIN\ntouch 0:/REOPEN.OK\n')
    manifest.update({'/PROGRAMS/NTREPL.BIN': probe, '/NTREPL.SHS': script,
                     '/PROGRAMS/NTOPEN.BIN': reopen, '/NTOPEN.SHS': reopen_script})
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    sources = (('mapped', mapped), ('full', full), ('fault', f'blkdebug:{config}:{fault}'))
    output = run_shell_fixture(art, bin_dir, boot, sources, 'ntrepl.shs')
    status = output.read('/NTREPL.OK')
    assert status == bytes(1), f'replace probe returned {status!r}'
    replacement = bytes((index * 13 + 21) & 255 for index in range(1500))
    for name in ('NATIVE', 'SHORT', 'OTHER', 'LINKED'):
        assert output.read(f'/{name}.BIN') == replacement
    for name in ('TINY', 'SMALL'):
        assert output.read(f'/{name}.BIN') == b'new tiny payload'
    assert output.read('/EMPTY.BIN') == b''
    assert full.read_bytes() == full_original

    replaced = mapped.read_bytes()
    failed = fault.read_bytes()
    assert disk_clusters(replaced, (350, 360))[:len(replacement)] == replacement
    assert disk_clusters(failed, (350,)) == replacement[:CLUSTER]
    assert disk_clusters(failed, (360, 400, 522)) == disk_clusters(original, (360, 400, 522))
    for clusters in MULTINAME_INDEX_CLUSTERS:
        assert disk_clusters(failed, clusters) == disk_clusters(original, clusters)
    for cluster, stream in ((522, b'named stream stays intact'), (526, b'cut trailer')):
        assert stream in unfix_file(disk_clusters(replaced, (cluster,)))
    released = {380, 390, 391, 392, 395, 400}
    for disk, free, dirty in ((replaced, released, 0), (failed, set(), 1)):
        bits = disk_clusters(disk, (340,))
        for cluster in released | {350, 360}:
            assert bool(bits[cluster // 8] & (1 << (cluster % 8))) == (cluster not in free)
        for cluster in (43, 73):
            metadata = unfix_file(disk_clusters(disk, (cluster,)))
            assert struct.unpack_from('<H', metadata, 56 + 24 + 10)[0] == dirty
    output = run_shell_fixture(art / 'reopen', bin_dir, boot, (('fault', fault),),
                               'ntopen.shs', done_path='/REOPEN.OK')
    assert output.read('/NTOPEN.OK') == bytes(1)
    assert output.read('/OLD.BIN') == FRAGMENTED
    assert fault.read_bytes() == failed
    print('NTFS replacement preserved aliases, named streams and the original file on allocation or data failure')


def check_delete(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    source, fault, resident_map = (art / f'{name}.img' for name in ('delete', 'fault', 'resident'))
    options = dict(write_state='clean', resize=True, index_layout='allocated', multi_name=True,
                   delete_layout=True)
    original = volume(**options, create_bitmap='mapped')
    resident_original = volume(**options, create_bitmap='resident')
    source.write_bytes(original)
    fault.write_bytes(original)
    resident_map.write_bytes(resident_original)
    config = art / 'fault.conf'
    sector = 1 + MULTINAME_INDEX_CLUSTERS[0][0] * CLUSTER // SECTOR
    config.write_text(f'[inject-error]\nevent = "write_aio"\nsector = "{sector}"\nonce = "on"\n')

    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    probe = art / 'ntdel.bin'
    assemble_probe('ntfs-delete-probe.asm', probe)
    script = art / 'ntdel.shs'
    script.write_text('#SHS\nmkdir 1:/Nested/Temp\nrmdir 1:/Nested/Temp\n'
                      'mkdir 1:/Nested/Reused\ntouch 1:/Nested/Reused/alive\n'
                      'mkdir 3:/Nested/Empty\nrmdir 3:/Nested/Empty\n'
                      'run /programs/ntdel.bin\n'
                      'cp 1:/Links/Linked.bin 0:/LINKED.BIN\n'
                      'cp 1:/Nested/Reused/alive 0:/ALIVE.OK\n'
                      'touch 0:/DONE.OK\n')
    manifest.update({'/PROGRAMS/NTDEL.BIN': probe, '/NTDEL.SHS': script})
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    sources = (('source', source), ('fault', f'blkdebug:{config}:{fault}'), ('resident', resident_map))
    output = run_shell_fixture(art, bin_dir, boot, sources, 'ntdel.shs')
    step, status = struct.unpack('<Bq', output.read('/NTDEL.OK'))
    assert step == 0, f'delete probe returned {status} at case {step}'
    assert output.read('/LINKED.BIN') == FRAGMENTED
    assert output.read('/ALIVE.OK') == b''

    written = source.read_bytes()
    linked = unfix_file(disk_clusters(written, (522,)))
    first, second = (unfix_file(disk_clusters(written, block)) for block in MULTINAME_INDEX_CLUSTERS)
    for name in ('Large.bin', 'LARGE~1.BIN', 'Zzz.bin'):
        encoded = name.encode('utf-16le')
        assert all(encoded not in record for record in (linked, first, second))
    assert 'Linked.bin'.encode('utf-16le') in linked
    assert struct.unpack_from('<H', linked, 18)[0] == 1
    assert struct.unpack_from('<H', first, 40)[0] == 0x9ae1
    assert struct.unpack_from('<H', second, 40)[0] == 0x9ae0
    retired = unfix_file(disk_clusters(written, (526,)))
    assert struct.unpack_from('<H', retired, 18)[0] == 0
    assert not struct.unpack_from('<H', retired, 22)[0] & 1
    bitmap = disk_clusters(written, (340,))
    for cluster in (380, 390, 391, 392):
        assert not bitmap[cluster // 8] & (1 << (cluster % 8))
    assert bitmap[400 // 8] & 1
    assert not disk_clusters(written, (342,))[39 // 8] & (1 << (39 % 8))
    parent = unfix_file(disk_clusters(written, (14,)))
    reused = unfix_file(disk_clusters(written, (542,)))
    assert 'Temp'.encode('utf-16le') not in parent
    assert struct.unpack_from('<H', reused, 16)[0] == 50
    assert struct.pack('<Q', reference(47, 50)) in parent
    assert 'alive'.encode('utf-16le') in reused

    failed = fault.read_bytes()
    for clusters in (*MULTINAME_INDEX_CLUSTERS, (340,), (526,)):
        assert disk_clusters(failed, clusters) == disk_clusters(original, clusters)
    written_resident = resident_map.read_bytes()
    record = unfix_file(disk_clusters(written_resident, (542,)))
    assert not struct.unpack_from('<H', record, 22)[0] & 1
    mft = disk_clusters(written_resident, (40,))
    assert mft == disk_clusters(written_resident, (70,))
    # Empty's temporary slot was returned and Cut's original slot was cleared.
    expected = unfix_file(disk_clusters(resident_original, (40,)))
    offset, = struct.unpack_from('<H', expected, 20)
    while struct.unpack_from('<I', expected, offset)[0] != 0xb0:
        offset += struct.unpack_from('<I', expected, offset + 4)[0]
    value, = struct.unpack_from('<H', expected, offset + 20)
    expected[offset + value + 39 // 8] &= ~(1 << (39 % 8))
    assert unfix_file(mft)[56:] == expected[56:]
    retired = unfix_file(disk_clusters(written_resident, (526,)))
    assert not struct.unpack_from('<H', retired, 22)[0] & 1
    for disk, dirty in ((written, 0), (failed, 1), (written_resident, 0)):
        for cluster in (43, 73):
            metadata = unfix_file(disk_clusters(disk, (cluster,)))
            assert struct.unpack_from('<H', metadata, 90)[0] == dirty
    print('NTFS removed leaf names and empty directories, preserved hard links and reclaimed the last link')


def check_empty_index_delete(art, bin_dir, group):
    art.mkdir(parents=True, exist_ok=True)
    layouts = (
        ('drained', 'leaf-root', 'resident-bitmap'),
        ('nonempty', 'orphan', 'unallocated'),
        ('overlap', 'release-fault'),
    )[group - 1]
    originals = {}
    paths = {}
    for layout in layouts:
        disk = volume(write_state='clean', resize=True, create_bitmap='mapped', drained_layout=layout)
        paths[layout] = art / f'{layout}.img'
        paths[layout].write_bytes(disk)
        originals[layout] = disk
    config = art / 'fault.conf'
    sector = 1 + 340 * CLUSTER // SECTOR
    config.write_text(f'[inject-error]\nevent = "write_aio"\nsector = "{sector}"\nonce = "on"\n')
    sources = tuple((layout, f'blkdebug:{config}:{path}' if layout == 'release-fault' else path)
                    for layout, path in paths.items())
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    probe = art / 'ntdel.bin'
    assemble_probe('ntfs-delete-probe.asm', probe, f'-iNTFS_EMPTY_INDEX = {group}')
    script = art / 'ntdel.shs'
    script.write_text('#SHS\nrun /programs/ntdel.bin\ntouch 0:/DONE.OK\n')
    manifest.update({'/PROGRAMS/NTDEL.BIN': probe, '/NTDEL.SHS': script})
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    output = run_shell_fixture(art, bin_dir, boot, sources, 'ntdel.shs')
    step, status = struct.unpack('<Bq', output.read('/NTDEL.OK'))
    assert step == 0, f'empty index delete returned {status} at case {step}'

    for layout, path in paths.items():
        written = path.read_bytes()
        if layout in ('nonempty', 'orphan', 'unallocated', 'overlap'):
            assert written == originals[layout], layout
            continue
        parent = disk_clusters(written, (240, 241))
        assert 'Drained'.encode('utf-16le') not in unfix_file(parent), layout
        child = unfix_file(disk_clusters(written, (550,)))
        assert not struct.unpack_from('<H', child, 22)[0] & 1, layout
        volume_map = disk_clusters(written, (340,))
        mft_map = disk_clusters(written, (342,))
        dirty = int(layout == 'release-fault')
        detached = DRAINED_INDEX_CLUSTERS
        if layout != 'resident-bitmap':
            detached += (DRAINED_BITMAP_CLUSTER,)
        for cluster in detached:
            assert (volume_map[cluster // 8] >> (cluster % 8)) & 1 == dirty, (layout, cluster)
        assert (mft_map[51 // 8] >> (51 % 8)) & 1 == dirty, layout
        for cluster in (43, 73):
            volume_info = unfix_file(disk_clusters(written, (cluster,)))
            assert struct.unpack_from('<H', volume_info, 90)[0] == dirty, layout
    print(f'NTFS empty index deletion verified {", ".join(layouts)}')


def check_stream_delete(art, bin_dir, group):
    art.mkdir(parents=True, exist_ok=True)
    layouts = (('sparse', 'all-hole', 'overlap'),
               ('bad-accounting', 'unflagged', 'unmarked'))[group - 1]
    paths = {layout: art / f'{layout}.img' for layout in layouts}
    originals = {
        layout: volume(write_state='clean', resize=True, create_bitmap='mapped',
                       stream_delete_layout=layout)
        for layout in layouts
    }
    for layout, path in paths.items():
        path.write_bytes(originals[layout])
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    probe = art / 'ntdel.bin'
    assemble_probe('ntfs-delete-probe.asm', probe, f'-iNTFS_DELETE_STREAMS = {group}')
    script = art / 'ntdel.shs'
    script.write_text('#SHS\nrun /programs/ntdel.bin\ntouch 0:/DONE.OK\n')
    manifest.update({'/PROGRAMS/NTDEL.BIN': probe, '/NTDEL.SHS': script})
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    output = run_shell_fixture(art, bin_dir, boot, tuple(paths.items()), 'ntdel.shs')
    step, status = struct.unpack('<Bq', output.read('/NTDEL.OK'))
    assert step == 0, f'stream delete returned {status} at case {step}'

    for layout, path in paths.items():
        written = path.read_bytes()
        if layout not in ('sparse', 'all-hole'):
            assert written == originals[layout], layout
            continue
        parent = unfix_file(disk_clusters(written, (520,)))
        assert CUT_NAME.encode('utf-16le') not in parent, layout
        assert not unfix_file(disk_clusters(written, (526,)))[22] & 1, layout
        assert not disk_clusters(written, (342,))[39 // 8] & (1 << (39 % 8)), layout
        for cluster in (43, 73):
            volume_info = unfix_file(disk_clusters(written, (cluster,)))
            assert struct.unpack_from('<H', volume_info, 90)[0] == 0, layout
        expected = bytearray(disk_clusters(originals[layout], (340,)))
        if layout == 'sparse':
            for cluster in STREAM_DELETE_CLUSTERS:
                assert expected[cluster // 8] & (1 << (cluster % 8)), cluster
                expected[cluster // 8] &= ~(1 << (cluster % 8))
        assert disk_clusters(written, (340,)) == expected, layout
        assert disk_clusters(written, (46,)) == disk_clusters(originals[layout], (46,)), layout
    print(f'NTFS sparse and named stream deletion verified {", ".join(layouts)}')


def check_info(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    source, invalid = (art / f'{name}.img' for name in ('info', 'invalid'))
    original = volume(write_state='clean', resize=True, index_layout='allocated',
                      multi_name=True, create_bitmap='mapped')
    source.write_bytes(original)
    invalid.write_bytes(original)
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    probe = art / 'ntinfo.bin'
    assemble_probe('ntfs-info-probe.asm', probe)
    script = art / 'ntinfo.shs'
    script.write_text('#SHS\nrun /programs/ntinfo.bin\n'
                      'cp 1:/Links/Linked.bin 0:/LINKED.BIN\n'
                      'cp 1:/Grow/Tiny.bin 0:/TINY.BIN\n'
                      'cp 1:/Nested/Clock 0:/NEW.BIN\ntouch 0:/DONE.OK\n')
    manifest.update({'/PROGRAMS/NTINFO.BIN': probe, '/NTINFO.SHS': script})
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    output = run_shell_fixture(art, bin_dir, boot, (('source', source), ('invalid', invalid)), 'ntinfo.shs')
    step, status = struct.unpack('<Bq', output.read('/NTINFO.OK'))
    assert step == 0, f'NTFS metadata probe returned {status} at step {step}'
    assert output.read('/LINKED.BIN') == FRAGMENTED
    assert output.read('/TINY.BIN') == TINY_DATA
    assert output.read('/NEW.BIN') == b''
    assert invalid.read_bytes() == original

    def ticks(*calendar_fields):
        return (calendar.timegm(calendar_fields) + 11644473600) * 10000000

    def standard(record):
        offset, = struct.unpack_from('<H', record, 20)
        assert struct.unpack_from('<I', record, offset)[0] == 0x10
        offset += struct.unpack_from('<H', record, offset + 20)[0]
        return struct.unpack_from('<QQQQI', record, offset)

    written = source.read_bytes()
    created = ticks(2000, 2, 29, 23, 59, 58) + 19300000
    touched = ticks(2024, 2, 29, 12, 34, 54)
    file = unfix_file(disk_clusters(written, (522,)))
    created_on_disk, modified, changed, accessed, attrs = standard(file)
    assert (created_on_disk, modified, accessed, attrs) == (created, touched, touched, 0x26)
    assert changed > touched
    first, second, other_parent = (unfix_file(disk_clusters(written, clusters))
                                   for clusters in (*MULTINAME_INDEX_CLUSTERS, (540,)))
    for name, directory in (('Large.bin', first), ('LARGE~1.BIN', first),
                            ('Zzz.bin', second), ('Linked.bin', other_parent)):
        for record in (file, directory):
            entry = record.index(name.encode('utf-16le')) - 66
            assert struct.unpack_from('<QQQQ', record, entry + 8) == (created, touched, changed, touched)
            assert struct.unpack_from('<I', record, entry + 56)[0] == 0x26
    tiny = standard(unfix_file(disk_clusters(written, (524,))))
    assert tiny[1] == tiny[3] and tiny[1] > touched
    new = standard(unfix_file(disk_clusters(written, (542,))))
    assert new == (touched, touched, touched, touched, 0)
    print('NTFS metadata, centiseconds, touch and timestamp-only writes are consistent across aliases')


def check_index_insert(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    source, fault, absent, full, extension = (art / f'{name}.img' for name in
                                             ('source', 'fault', 'absent', 'full', 'extension'))
    args = dict(write_state='clean', resize=True, create_bitmap='mapped')
    allocated = dict(index_layout='allocated', multi_name=True, **args)
    original = volume(**allocated, insert_layout='normal')
    source.write_bytes(original)
    fault.write_bytes(original)
    absent_original = volume(**allocated, insert_layout='unallocated')
    absent.write_bytes(absent_original)
    full_original = volume(**allocated, insert_layout='full')
    full.write_bytes(full_original)
    extension_original = volume(**args, index_layout='root-extension', insert_layout='normal')
    extension.write_bytes(extension_original)
    config = art / 'fault.conf'
    sector = 1 + MULTINAME_INDEX_CLUSTERS[0][2] * CLUSTER // SECTOR
    config.write_text(f'[inject-error]\nevent = "write_aio"\nsector = "{sector}"\nonce = "on"\n')

    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    probe = art / 'ntinsert.bin'
    assemble_probe('ntfs-index-insert-probe.asm', probe)
    extra_probe = art / 'ntextra.bin'
    assemble_probe('ntfs-index-insert-probe.asm', extra_probe, '-iNTFS_INSERT_EXTRA = 1')
    script = art / 'ntinsert.shs'
    script.write_text('#SHS\nrun /programs/ntinsert.bin\n'
                      'echo nested > 1:/Grow/Yodel/inside.txt\n'
                      'cp 1:/Grow/Maple.txt 0:/LOWER.BIN\n'
                      'cp 1:/Grow/Yodel/inside.txt 0:/MIDDLE.BIN\n'
                      'cp 1:/Grow/Zygo.txt 0:/UPPER.BIN\n'
                      'touch 0:/DONE.OK\n')
    extra_script = art / 'ntextra.shs'
    extra_script.write_text('#SHS\nrun /programs/ntextra.bin\n'
                            'cp 2:/Grow/Middle.bin 0:/EXT.BIN\ntouch 0:/EXTDONE.OK\n')
    manifest.update({'/PROGRAMS/NTINSERT.BIN': probe, '/NTINSERT.SHS': script,
                     '/PROGRAMS/NTEXTRA.BIN': extra_probe, '/NTEXTRA.SHS': extra_script})
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    sources = (('source', source), ('fault', f'blkdebug:{config}:{fault}'), ('absent', absent))
    output = run_shell_fixture(art, bin_dir, boot, sources, 'ntinsert.shs')
    step, status = struct.unpack('<Bq', output.read('/NTINSERT.OK'))
    assert step == 0, f'index insertion probe returned {status} at step {step}'
    assert output.read('/LOWER.BIN') == b''
    assert output.read('/MIDDLE.BIN') == b'nested\n\r'
    assert output.read('/UPPER.BIN') == b'external index'
    assert absent.read_bytes() == absent_original
    extra = run_shell_fixture(art / 'extra', bin_dir, boot, (('full', full), ('extension', extension)),
                              'ntextra.shs', done_path='/EXTDONE.OK')
    step, status = struct.unpack('<Bq', extra.read('/NTEXTRA.OK'))
    assert step == 0, f'extra index insertion probe returned {status} at step {step}'
    assert extra.read('/EXT.BIN') == b''
    assert full.read_bytes() == full_original

    def leaf_keys(record):
        data = unfix_file(record)
        start, used = struct.unpack_from('<II', data, 24)
        offset = 24 + start
        keys = []
        while offset < 24 + used:
            ref, size, _, flags = struct.unpack_from('<QHHH', data, offset)
            if flags == 2:
                assert offset + size == 24 + used
                return keys
            assert flags == 0 and size >= 88
            count = data[offset + 80]
            name_at = offset + 82
            keys.append((data[name_at:name_at + 2*count].decode('utf-16le'), ref))
            offset += size
        raise AssertionError('missing end key')

    disk = source.read_bytes()
    middle_clusters = tuple(range(INSERT_INDEX_MIDDLE, INSERT_INDEX_MIDDLE + 4))
    inserted = ((MULTINAME_INDEX_CLUSTERS[0], ('Maple.txt', reference(47, 49))),
                (MULTINAME_INDEX_CLUSTERS[1], ('Zygo.txt', reference(49, 1))),
                (middle_clusters, ('Yodel', reference(48, 1))))
    for clusters, entry in inserted:
        keys = leaf_keys(disk_clusters(disk, clusters))
        assert keys == sorted(keys, key=lambda entry: entry[0].upper())
        assert entry in keys
    for clusters in ((538,), tuple(range(INSERT_INDEX_BRANCH, INSERT_INDEX_BRANCH + 4))):
        assert disk_clusters(disk, clusters) == disk_clusters(original, clusters)
    extended = extension.read_bytes()
    assert disk_clusters(extended, (520,)) == disk_clusters(extension_original, (520,))
    assert 'Middle.bin'.encode('utf-16le') in unfix_file(disk_clusters(extended, (538,)))
    failed = fault.read_bytes()
    spans = MULTINAME_INDEX_CLUSTERS[0]
    assert disk_clusters(failed, spans[:2]) != disk_clusters(original, spans[:2])
    assert disk_clusters(failed, spans[2:]) == disk_clusters(original, spans[2:])
    assert 'FaultDir'.encode('utf-16le') in unfix_file(disk_clusters(failed, (542,)))
    for written, dirty in ((disk, 0), (extended, 0), (failed, 1)):
        for cluster in (43, 73):
            metadata = unfix_file(disk_clusters(written, (cluster,)))
            assert struct.unpack_from('<H', metadata, 90)[0] == dirty
    print('NTFS insertion followed three index paths and preserved allocation on a torn leaf write')


def check_index_promotion(art, bin_dir, *, split=False, recycled_slots=0, raise_root=False,
                          retry_height=False, external_path=False, cascade=False):
    art.mkdir(parents=True, exist_ok=True)
    source, fault, full = (art / f'{name}.img' for name in ('source', 'fault', 'full'))
    args = dict(write_state='clean', create_bitmap='mapped', recycled_slots=recycled_slots)
    layout = 'split-raise' if raise_root else 'split' if split else 'normal'
    if retry_height:
        layout += '-retry'
    if external_path:
        layout = 'split-path'
    if cascade:
        layout = 'split-cascade'
    original = volume(**args, promote_layout=layout)
    negative_layout = f'{layout}-full' if split else 'full'
    if recycled_slots == 2:
        negative_layout = 'split-overlap'
    full_original = volume(**args, promote_layout=negative_layout)
    added = SPLIT_CLUSTERS if split else PROMOTION_CLUSTERS
    fault_position = len(added) // 2
    if raise_root:
        fault_position = len(added)
        added += SPLIT_BRANCH_CLUSTERS
    if external_path:
        added += SPLIT_BRANCH_CLUSTERS
        fault_position = len(added)
        added += SPLIT_TOP_CLUSTERS
    if cascade:
        added = CASCADE_NEW_CLUSTERS
        fault_position = len(added) - 4
    source.write_bytes(original)
    fault.write_bytes(original)
    full.write_bytes(full_original)
    config = art / 'fault.conf'
    sector = 1 + added[fault_position] * CLUSTER // SECTOR
    config.write_text(f'[inject-error]\nevent = "write_aio"\nsector = "{sector}"\nonce = "on"\n')

    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    probe = art / 'ntprom.bin'
    reopen = art / 'ntpreop.bin'
    flags = ('-iNTFS_PROMOTE_OVERLAP = 1',) if recycled_slots == 2 else ()
    assemble_probe('ntfs-index-promote-probe.asm', probe, *flags)
    assemble_probe('ntfs-index-promote-probe.asm', reopen, '-iNTFS_PROMOTE_REOPEN = 1')
    script = art / 'ntprom.shs'
    script.write_text('#SHS\nrun /programs/ntprom.bin\n'
                      'echo follow-up > 1:/Nested/Hall/Inside.txt\n'
                      'cp 1:/Nested/Grow.dat 0:/NEW.BIN\n'
                      'cp 1:/Nested/Small.txt 0:/ORIGINAL.BIN\n'
                      'cp 1:/Nested/Hall/Inside.txt 0:/INNER.BIN\ntouch 0:/DONE.OK\n')
    reopen_script = art / 'ntpreop.shs'
    reopen_script.write_text('#SHS\nrun /programs/ntpreop.bin\n'
                             'cp 1:/Nested/Small.txt 0:/AFTER.BIN\ntouch 0:/REOPEN.OK\n')
    manifest.update({'/PROGRAMS/NTPROM.BIN': probe, '/NTPROM.SHS': script,
                     '/PROGRAMS/NTPREOP.BIN': reopen, '/NTPREOP.SHS': reopen_script})
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    sources = (('source', source), ('fault', f'blkdebug:{config}:{fault}'), ('full', full))
    output = run_shell_fixture(art, bin_dir, boot, sources, 'ntprom.shs')
    step, status = struct.unpack('<Bq', output.read('/NTPROM.OK'))
    assert step == 0, f'index promotion probe returned {status} at step {step}'
    assert output.read('/NEW.BIN') == b''
    assert output.read('/ORIGINAL.BIN') == NESTED
    assert output.read('/INNER.BIN') == b'follow-up\n\r'
    assert full.read_bytes() == full_original

    def directory_attrs(disk):
        record = unfix_file(disk_clusters(disk, (14,)))
        offset, = struct.unpack_from('<H', record, 20)
        attrs = {}
        while True:
            kind, length = struct.unpack_from('<II', record, offset)
            if kind == 0xffffffff:
                return attrs
            assert length >= 24
            attrs[kind] = record[offset:offset + length]
            offset += length

    def resident_value(attribute):
        length, offset = struct.unpack_from('<IH', attribute, 16)
        return attribute[offset:offset + length]

    def node_keys(node):
        start, used = struct.unpack_from('<II', node)
        offset = start
        keys = []
        children = []
        while offset < used:
            ref, size, _, flags = struct.unpack_from('<QHHH', node, offset)
            if flags & 1:
                children.append(struct.unpack_from('<Q', node, offset + size - 8)[0])
            if flags & 2:
                assert offset + size == used
                return keys, children
            count = node[offset + 80]
            name_at = offset + 82
            keys.append((node[name_at:name_at + 2*count].decode('utf-16le'), ref))
            offset += size
        raise AssertionError('missing index terminator')

    written = source.read_bytes()
    attrs = directory_attrs(written)
    old_attrs = directory_attrs(original)
    assert attrs[0x100] == old_attrs[0x100]
    root = resident_value(attrs[0x90])
    root_keys, children = node_keys(root[16:])
    occupied = 0x1e if raise_root else 0x0e if recycled_slots else 6 if split else 1
    expected_bitmap = b'\xf8\x07' + bytes(6) if external_path else bytes((occupied,)) + bytes(7)
    if cascade:
        expected_bitmap = ((1 << 28) - 8).to_bytes(8, 'little')
    assert resident_value(attrs[0xb0]) == expected_bitmap
    mapping = attrs[0xa0]
    if cascade:
        all_clusters = CASCADE_OLD_CLUSTERS + added
    elif external_path:
        all_clusters = PROMOTION_CLUSTERS + sum(OLD_PATH_CLUSTERS, ()) + added
    elif raise_root:
        all_clusters = PROMOTION_CLUSTERS + SPLIT_SIBLING + added
    elif recycled_slots:
        all_clusters = PROMOTION_CLUSTERS + SPLIT_CLUSTERS[:4] + SPLIT_SIBLING + SPLIT_CLUSTERS[4:]
    else:
        all_clusters = PROMOTION_CLUSTERS + SPLIT_CLUSTERS if split else PROMOTION_CLUSTERS
    assert struct.unpack_from('<QQQ', mapping, 40) == (CLUSTER * len(all_clusters),) * 3
    pos, = struct.unpack_from('<H', mapping, 32)
    lcn = 0
    mapped = []
    while mapping[pos]:
        lengths = mapping[pos]
        count_bytes, delta_bytes = lengths & 15, lengths >> 4
        pos += 1
        count = int.from_bytes(mapping[pos:pos + count_bytes], 'little')
        assert count > 0
        pos += count_bytes
        lcn += int.from_bytes(mapping[pos:pos + delta_bytes], 'little', signed=True)
        pos += delta_bytes
        mapped.extend(range(lcn, lcn + count))
    assert tuple(mapped) == all_clusters
    if cascade:
        def read_tree(disk, root_node, stream):
            depth_values = set()
            seen = set()

            def names(node, depth):
                keys, child_vcns = node_keys(node)
                if not child_vcns:
                    depth_values.add(depth)
                    return keys
                result = []
                for i, vcn in enumerate(child_vcns):
                    assert vcn not in seen
                    seen.add(vcn)
                    child = unfix_file(disk_clusters(disk, stream[vcn:vcn + 4]))
                    assert struct.unpack_from('<Q', child, 16)[0] == vcn
                    result.extend(names(child[24:], depth + 1))
                    if i < len(keys):
                        result.append(keys[i])
                return result

            keys = names(root_node, 0)
            return keys, depth_values, seen

        old_root = resident_value(old_attrs[0x90])
        original_keys, old_depth, old_vcns = read_tree(original, old_root[16:], CASCADE_OLD_CLUSTERS)
        new_keys, new_depth, new_vcns = read_tree(written, root[16:], all_clusters)
        assert old_depth == {3} and new_depth == {4}
        assert old_vcns - new_vcns == {0, 4, 8}
        assert new_vcns - old_vcns == set(range(84, 112, 4))
        original_keys.extend((('Grow.dat', reference(47, 49)), ('Hall', reference(48, 1))))
        assert new_keys == sorted(original_keys, key=lambda key: key[0].upper())
        assert disk_clusters(written, CASCADE_OLD_CLUSTERS) == disk_clusters(original, CASCADE_OLD_CLUSTERS)
    elif split:
        if external_path:
            assert root_keys == [] and children == [40]
            top = unfix_file(disk_clusters(written, SPLIT_TOP_CLUSTERS))
            assert top[:4] == b'INDX' and top[36] == 1
            assert struct.unpack_from('<Q', top, 16)[0] == 40
            assert node_keys(top[24:]) == ([('Under.bin', reference(100))], [36, 16])
            branch = unfix_file(disk_clusters(written, SPLIT_BRANCH_CLUSTERS))
            assert branch[:4] == b'INDX' and branch[36] == 1
            assert struct.unpack_from('<Q', branch, 16)[0] == 36
            root_keys, children = node_keys(branch[24:])
            assert root_keys[1] == ('Triage.bin', reference(101))
        elif raise_root:
            assert root_keys == [] and children == [16]
            branch = unfix_file(disk_clusters(written, SPLIT_BRANCH_CLUSTERS))
            assert branch[:4] == b'INDX' and branch[36] == 1
            assert struct.unpack_from('<Q', branch, 16)[0] == 16
            if retry_height:
                old_parent = unfix_file(disk_clusters(original, (14,)))
                used, = struct.unpack_from('<I', old_parent, 24)
                first, = struct.unpack_from('<I', branch, 24)
                separator_size, = struct.unpack_from('<H', branch, 24 + first + 8)
                # The original split would append eight three-byte mapping pairs.
                assert used + separator_size <= CLUSTER < used + separator_size + 24
            root_keys, children = node_keys(branch[24:])
        child_vcns = [8, 12, 4] if raise_root else [4, 12, 8] if recycled_slots else [4, 8]
        if external_path:
            child_vcns = [28, 32, 12]
        assert len(root_keys) == len(child_vcns) - 1 and children == child_vcns
        if recycled_slots or raise_root:
            separator = LONG_ROOT_SEPARATOR if raise_root and not retry_height else 'Under.bin'
            assert root_keys[1] == (separator, reference(100))
            assert disk_clusters(written, SPLIT_SIBLING) == disk_clusters(original, SPLIT_SIBLING)
        original_leaf = disk_clusters(original, PROMOTION_CLUSTERS)
        assert disk_clusters(written, PROMOTION_CLUSTERS) == original_leaf
        if external_path:
            assert disk_clusters(written, sum(OLD_PATH_CLUSTERS, ())) == disk_clusters(original, sum(OLD_PATH_CLUSTERS, ()))
        left = unfix_file(disk_clusters(written, SPLIT_CLUSTERS[:4]))
        right = unfix_file(disk_clusters(written, SPLIT_CLUSTERS[4:]))
        assert struct.unpack_from('<Q', left, 16)[0] == child_vcns[0]
        assert struct.unpack_from('<Q', right, 16)[0] == child_vcns[1]
        observed = node_keys(left[24:])[0] + root_keys[:1] + node_keys(right[24:])[0]
        expected = node_keys(unfix_file(original_leaf)[24:])[0]
        expected.extend((('Grow.dat', reference(47, 49)), ('Hall', reference(48, 1))))
        assert observed == sorted(expected, key=lambda key: key[0].upper())
    else:
        assert not root_keys and children == [0]
        raw = disk_clusters(written, PROMOTION_CLUSTERS)
        leaf = unfix_file(raw)
        assert leaf[:4] == b'INDX' and struct.unpack_from('<Q', leaf, 16)[0] == 0
        for name in ('Small.txt', 'Grow.dat', 'Hall'):
            assert name.encode('utf-16le') in leaf
        assert struct.unpack_from('<H', raw, 40)[0] == 2

    failed = fault.read_bytes()
    assert disk_clusters(failed, (14,)) == disk_clusters(original, (14,))
    assert disk_clusters(failed, added[:fault_position]) != disk_clusters(original, added[:fault_position])
    assert disk_clusters(failed, added[fault_position:]) == disk_clusters(original, added[fault_position:])
    if cascade:
        assert disk_clusters(failed, CASCADE_OLD_CLUSTERS) == disk_clusters(original, CASCADE_OLD_CLUSTERS)
    elif split:
        assert disk_clusters(failed, PROMOTION_CLUSTERS) == disk_clusters(original, PROMOTION_CLUSTERS)
    if external_path:
        assert disk_clusters(failed, sum(OLD_PATH_CLUSTERS, ())) == disk_clusters(original, sum(OLD_PATH_CLUSTERS, ()))
    if recycled_slots or raise_root:
        assert disk_clusters(failed, SPLIT_SIBLING) == disk_clusters(original, SPLIT_SIBLING)
    if recycled_slots == 2:
        assert disk_clusters(written, (340,)) == disk_clusters(failed, (340,)) == disk_clusters(original, (340,))
    for disk, dirty in ((written, 0), (failed, 1)):
        bitmap = disk_clusters(disk, (340,))
        assert all(bitmap[cluster // 8] & (1 << (cluster % 8)) for cluster in added)
        for cluster in (43, 73):
            metadata = unfix_file(disk_clusters(disk, (cluster,)))
            assert struct.unpack_from('<H', metadata, 90)[0] == dirty
    output = run_shell_fixture(art / 'reopen', bin_dir, boot, (('fault', fault),),
                               'ntpreop.shs', done_path='/REOPEN.OK')
    step, status = struct.unpack('<Bq', output.read('/NTPREOP.OK'))
    assert step == 0, f'index promotion reopen returned {status} at step {step}'
    assert output.read('/AFTER.BIN') == NESTED
    assert fault.read_bytes() == failed
    if cascade:
        print('NTFS cascaded through two full external branches and raised the root')
    elif external_path:
        print('NTFS split a leaf below two external ancestors and kept the original path after a write failure')
    elif raise_root:
        print('NTFS raised a full index root and kept the original tree readable after a branch write failure')
    elif recycled_slots:
        print(f'NTFS reused {recycled_slots} index slots during a split and preserved the live sibling')
    elif split:
        print('NTFS split a full leaf across two new blocks and preserved the original leaf on failure')
    else:
        print('NTFS promoted a full resident root to a fragmented external leaf and preserved the old root on failure')


def check_deletion(art, bin_dir):
    check_delete(art / 'delete', bin_dir)
    for group in range(1, 4):
        check_empty_index_delete(art / f'delete-empty-index-{group}', bin_dir, group)
    for group in range(1, 3):
        check_stream_delete(art / f'delete-streams-{group}', bin_dir, group)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path, nargs='?')
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    scope = parser.add_mutually_exclusive_group()
    scope.add_argument('--write-only', action='store_true')
    scope.add_argument('--delete-only', action='store_true', help='run the NTFS deletion regression')
    args = parser.parse_args()

    def run(art):
        if args.delete_only:
            check_deletion(art, args.bin_dir.resolve())
            return
        if not args.write_only:
            check(art / 'read', args.bin_dir.resolve())
        check_write(art / 'write', args.bin_dir.resolve(), ('clean', 'dirty', 'hibernated'))
        check_write(art / 'empty-log', args.bin_dir.resolve(), ('empty', 'partial', 'mirror-dirty'))
        check_write_fault(art / 'write-fault', args.bin_dir.resolve())
        check_resize(art / 'resize', args.bin_dir.resolve())
        check_resize_fault(art / 'resize-fault', args.bin_dir.resolve())
        check_resize_fault(art / 'release-fault', args.bin_dir.resolve(), truncate=True)
        check_conversion(art / 'convert', args.bin_dir.resolve())
        check_conversion(art / 'convert-fault', args.bin_dir.resolve(), inject_fault=True)
        check_extend_write(art / 'extend', args.bin_dir.resolve())
        check_extend_write(art / 'extend-fault', args.bin_dir.resolve(), inject_fault=True)
        check_resize(art / 'index-root-extension', args.bin_dir.resolve(), index_layout='root-extension')
        check_resize(art / 'index-block', args.bin_dir.resolve(), index_layout='allocated')
        check_extend_write(art / 'index-fault', args.bin_dir.resolve(), inject_fault=True, index_layout='allocated')
        check_multi_name(art / 'multi-name', args.bin_dir.resolve())
        check_create(art / 'create', args.bin_dir.resolve())
        check_replace(art / 'replace', args.bin_dir.resolve())
        check_deletion(art, args.bin_dir.resolve())
        check_info(art / 'info', args.bin_dir.resolve())
        check_index_insert(art / 'index-insert', args.bin_dir.resolve())
        check_index_promotion(art / 'index-promotion', args.bin_dir.resolve())
        check_index_promotion(art / 'index-split', args.bin_dir.resolve(), split=True)
        for recycled_slots in (1, 2):
            check_index_promotion(art / f'index-reuse-{recycled_slots}', args.bin_dir.resolve(),
                                  split=True, recycled_slots=recycled_slots)
        check_index_promotion(art / 'index-height', args.bin_dir.resolve(), split=True, raise_root=True)
        check_index_promotion(art / 'index-height-retry', args.bin_dir.resolve(), split=True,
                              raise_root=True, retry_height=True)
        check_index_promotion(art / 'index-external-path', args.bin_dir.resolve(), split=True,
                              external_path=True)
        check_index_promotion(art / 'index-cascade', args.bin_dir.resolve(), split=True, cascade=True)

    if args.art is None:
        with tempfile.TemporaryDirectory(prefix='k64-ntfs-', dir='/tmp') as directory:
            run(Path(directory))
    else:
        run(args.art.resolve())
