#!/usr/bin/env python3
"""Launch the native ABI probe through Files and verify its FAT32 writes."""

import argparse
from pathlib import Path
import re
import runpy
import struct
import tempfile
import time

REPO = Path(__file__).resolve().parents[2]
monitor = runpy.run_path(str(REPO / 'tools/run-qemu-debug.py'))['monitor_command']


fat_model = runpy.run_path(str(REPO / 'tests/stage2-fs/fat32_model.py'))
Fat32 = fat_model['Fat32']
Fat32Error = fat_model['Fat32Error']
LFN_UNITS = (1, 3, 5, 7, 9, 14, 16, 18, 20, 22, 24, 28, 30)


def allocated(volume):
    return {cluster for cluster in range(2, volume.clusters + 2)
            if volume.fat_entry(cluster)}


def check_new_chains(volume, original_clusters):
    # Account for every newly allocated chain, including any growth
    # of an existing directory. Cancelled jobs must leave none behind.
    unowned = allocated(volume) - original_clusters
    pending = ['/']
    seen = set()
    while pending:
        folder = pending.pop()
        head = volume.root_cluster if folder == '/' else volume.resolve(folder).cluster
        if head in seen:
            raise ValueError('directory cycle or shared directory after staged copy')
        seen.add(head)
        unowned.difference_update(volume.cluster_chain(head))
        for entry in volume.readdir(folder):
            if entry.name in ('.', '..'):
                continue
            if entry.is_dir:
                pending.append(folder.rstrip('/') + '/' + entry.name)
            else:
                unowned.difference_update(volume.cluster_chain(entry.cluster))
    if unowned:
        raise ValueError(f'filesystem operation leaked {len(unowned)} clusters')


def check_mirrors(volume):
    size = volume.spf * volume.bps
    mirrors = [volume.data[start:start + size] for start in
               range(volume.fat_start, volume.fat_start + volume.nfats * size, size)]
    if any(mirror != mirrors[0] for mirror in mirrors[1:]):
        raise ValueError('FAT mirrors disagree')


def prepare_near_full(disk):
    builder = runpy.run_path(str(REPO / 'tools/build-fat32-image.py'))
    manifest = builder['load_manifest'](REPO / 'tests/stage2-desktop/native-manifest.json')
    image, _ = builder['build_image'](manifest=manifest)
    volume = Fat32(image)
    free = volume.clusters - len(allocated(volume))
    with tempfile.TemporaryDirectory() as directory:
        filler = Path(directory) / 'filler.bin'
        with filler.open('wb') as stream:
            stream.truncate((free - 24) * volume.cluster_bytes)
        manifest['/FILLER.BIN'] = str(filler)
        empty = Path(directory) / 'empty.bin'
        empty.touch()
        # Include the volume label and FILLER in the physical slot count.
        padding = volume.bps // 32 - 1 - (len(volume.root()) + 2)
        for index in range(padding + 2):
            manifest[f'/PAD{index:02}.TXT'] = str(empty)
        image, _ = builder['build_image'](manifest=manifest)
    boundary = volume.root_start + volume.bps
    image = bytearray(image)
    image[boundary - 32:boundary] = bytes(32)
    if image[boundary - 64] == 0:
        raise ValueError('the root terminator is not in the final slot of its sector')
    # Bytes after a directory terminator may contain stale entries.
    image = bytearray(image)
    image[boundary:boundary + 11] = b'STALE   TXT'
    filler_slot = next(offset for offset in range(volume.root_start, boundary, 32)
                       if image[offset:offset + 11] == b'FILLER  BIN')
    image[filler_slot + 11] &= ~builder['ATTR_READ_ONLY']
    disk.write_bytes(image)


def prepare_long_names(disk):
    builder = runpy.run_path(str(REPO / 'tools/build-fat32-image.py'))
    manifest = builder['load_manifest'](REPO / 'tests/stage2-desktop/native-manifest.json')
    image, _ = builder['build_image'](manifest=manifest)
    initial_root = Fat32(image).root()
    cases = [
        ('LONGDI~1', 'Long directory name', '/LONGDI~1/OKAY.TXT', None),
        ('UNICOD~1.TXT', 'Привет 😀.txt', '/UNICOD~1.TXT', None),
        ('GHOST~1.TXT', 'Ghost filename.txt', '/GHOST~1.TXT', 'checksum'),
        ('WRONG~1.TXT', 'Wrong sequence.txt', '/WRONG~1.TXT', 'sequence'),
    ]
    with tempfile.TemporaryDirectory() as directory:
        empty = Path(directory) / 'empty'
        empty.touch()
        payload = Path(directory) / 'payload'
        payload.write_bytes(b'Native long filename')
        # Put the first LFN slot at the end of the first root cluster.
        for index in range(15 - (len(initial_root) + 1)):
            manifest[f'/PAD{index:02}.TXT'] = str(empty)
        prepared = []
        for index, (alias, name, path, defect) in enumerate(cases):
            encoded = name.encode('utf-16le')
            remainder = len(encoded) % 26
            if remainder:
                encoded += b'\x00\x00' + b'\xff\xff' * ((24 - remainder) // 2)
            parts = [encoded[off:off + 26] for off in range(0, len(encoded), 26)]
            for ordinal in range(len(parts)):
                manifest[f'/LFN{index}{ordinal}.TXT'] = str(empty)
            manifest[path] = str(payload)
            prepared.append((alias, parts, defect))
        manifest['/LONGDI~1/PROBE.BIN'] = manifest['/PROGRAMS/PROBE.BIN']
        manifest['/K64~0001.TXT'] = str(payload)
        # Place the next end marker in the last slot of root cluster two.
        occupied = 16 + sum(len(parts) + 1 for _, parts, _ in prepared)
        for index in range(31 - occupied):
            manifest[f'/TAIL{index:02}.TXT'] = str(empty)
        image, _ = builder['build_image'](manifest=manifest)

    fs = Fat32(image)
    image = bytearray(image)
    slots = [fs.cluster_off(cluster) + pos
             for cluster in fs.cluster_chain(fs.root_cluster)
             for pos in range(0, fs.cluster_bytes, 32)]
    for alias, parts, defect in prepared:
        short = builder['encode_83'](alias)
        target = next(i for i, off in enumerate(slots) if image[off:off + 11] == short)
        checksum = 0
        for byte in short:
            checksum = (((checksum & 1) << 7) + (checksum >> 1) + byte) & 255
        if defect == 'checksum':
            checksum ^= 1
        for ordinal, part in enumerate(parts, 1):
            slot = bytearray(32)
            slot[0] = ordinal | (0x40 if ordinal == len(parts) else 0)
            slot[11] = 0x0f
            slot[13] = checksum
            for unit, pos in enumerate(LFN_UNITS):
                slot[pos:pos + 2] = part[unit * 2:unit * 2 + 2]
            if defect == 'sequence' and ordinal == 1:
                slot[0] = 2
            offset = slots[target - ordinal]
            image[offset:offset + 32] = slot
    disk.write_bytes(image)


def check_long_record(volume, parent, alias, expected, content=b'NEW!'):
    cluster = volume.resolve(parent).cluster or volume.root_cluster
    raw = b''.join(volume.data[offset:offset + volume.cluster_bytes]
                   for offset in map(volume.cluster_off, volume.cluster_chain(cluster)))
    slots = [raw[i:i + 32] for i in range(0, len(raw), 32)]
    base, ext = alias.split('.')
    short = (base.ljust(8) + ext.ljust(3)).encode('ascii')
    index = next(i for i, slot in enumerate(slots) if slot[:11] == short)
    checksum = 0
    for byte in short:
        checksum = ((checksum >> 1) + ((checksum & 1) << 7) + byte) & 255
    units = expected.encode('utf-16le')
    count = (len(units) + 25) // 26
    if len(units) % 26:
        units += b'\0\0' + b'\xff\xff' * ((26 * count - len(units) - 2) // 2)
    for ordinal in range(1, count + 1):
        slot = slots[index - ordinal]
        if (slot[0] != (ordinal | (0x40 if ordinal == count else 0))
                or slot[11:14] != bytes((0x0f, 0, checksum))
                or slot[26:28] != b'\0\0'
                or b''.join(slot[pos:pos + 2] for pos in LFN_UNITS)
                != units[26 * (ordinal - 1):26 * ordinal]):
            raise ValueError(f'{parent}/{expected} has a malformed VFAT record')
    if volume.read(parent.rstrip('/') + '/' + alias) != content:
        raise ValueError(f'{parent}/{expected} lost its contents')


def check_directory_move(volume, fault, moved_back=False):
    source = {entry.name for entry in volume.readdir('/FROM')}
    target = {entry.name for entry in volume.readdir('/TO')}
    if fault or moved_back:
        if source != {'A.TXT', 'K64~0001'} or target != {'B.TXT'}:
            raise ValueError('the directory is missing from its original parent')
        base = '/FROM'
        target_lba = volume.cluster_off(volume.resolve('/TO').cluster)
        slots = volume.data[target_lba:target_lba + volume.cluster_bytes]
        if any(slots[off] not in (0, 0xe5) and slots[off + 11] == 0x0f
               for off in range(0, len(slots), 32)):
            raise ValueError('the previous parent contains unclaimed long slots')
    else:
        if source != {'A.TXT'} or target != {'B.TXT', 'K64~0001'}:
            raise ValueError('directory move left the wrong source or target entries')
        base = '/TO'

    moved = base + '/K64~0001'
    for path, parent in ((moved, base), (moved + '/CHILD', moved)):
        cluster = volume.resolve(path).cluster
        offset = volume.cluster_off(cluster) + 32
        dotdot = volume.data[offset:offset + 32]
        parent_cluster = int.from_bytes(dotdot[20:22], 'little') << 16
        parent_cluster |= int.from_bytes(dotdot[26:28], 'little')
        if dotdot[:11] != b'..         ' or parent_cluster != volume.resolve(parent).cluster:
            raise ValueError(f'{path}: wrong on-disk parent')
    if volume.read(moved + '/CHILD/KEEP.TXT') != b'DATA':
        raise ValueError('directory move lost a descendant file')
    if not fault:
        root_mover = volume.resolve('/K64~0001').cluster
        offset = volume.cluster_off(root_mover) + 32
        if volume.data[offset + 20:offset + 22] != b'\0\0' or volume.data[offset + 26:offset + 28] != b'\0\0':
            raise ValueError('moving a directory back to root did not encode its parent as zero')
    check_mirrors(volume)
    if fault:
        print('PASS: a failed directory move restores the old name and .. entry')
    elif moved_back:
        print('PASS: Files moves a long-name folder back to its original parent')
    else:
        print('PASS: nonempty directories move between parents and through root, and reject self/descendant moves')


def check_copied_root_metadata(volume):
    expected = struct.pack('<BBIHI', 0x16, 145, 0x4aa35200, 0x4aa2, 0x4aa15564)
    entries = {}
    for cluster in volume.cluster_chain(volume.root_cluster):
        start = volume.cluster_off(cluster)
        for offset in range(start, start + volume.cluster_bytes, 32):
            entry = volume.data[offset:offset + 32]
            entries[entry[:11]] = entry[11:12] + entry[13:20] + entry[22:26]
    for name in (b'K64~0001   ', b'K64~0002   '):
        if entries.get(name) != expected:
            raise ValueError(f'{name!r}: FAT32 directory metadata differs from the fixture')


def check_library_ptes(art, high_memory):
    """Read the real QEMU page tables of both ring-3 probe processes."""
    markers = (0x4c494201, 0x4c494202)
    registers = {}
    deadline = time.monotonic() + 15
    while time.monotonic() < deadline:
        blocks = re.split(r'CPU#\d+\r?\n', monitor(art, 'info registers -a'))
        for block in blocks:
            if 'CPL=3' not in block:
                continue
            snapshot = {key: int(value, 16) for key, value in re.findall(
                r'\b(R12|R13|R14|R15|RBP|RSP|RIP|CR3)=([0-9a-fA-F]+)', block)}
            marker = snapshot.get('R15')
            if marker in markers and len(snapshot) == 8:
                registers[marker] = snapshot
        if len(registers) == 2:
            break
        time.sleep(.1)
    else:
        raise ValueError('library sharing probes did not reach the comparison gate')

    frame_mask = 0x000ffffffffff000

    def leaf(root, address):
        table = root & frame_mask
        for shift in (39, 30, 21, 12):
            slot = table + 8 * ((address >> shift) & 511)
            output = monitor(art, f'xp /1gx {slot:#x}')
            value = re.search(r':\s+(0x[0-9a-fA-F]+)', output)
            if not value:
                raise ValueError(f'cannot read page table entry at {slot:#x}')
            entry = int(value.group(1), 16)
            if entry & 5 != 5 or (shift != 12 and entry & 128):
                raise ValueError(f'{address:#x} is not a 4 KiB user mapping')
            table = entry & frame_mask
        return entry

    parent, child = (registers[marker] for marker in markers)
    if parent['CR3'] == child['CR3'] or parent['R12'] == child['R12']:
        raise ValueError('sharing probes did not use different address spaces and slots')
    mask = 2 | (1 << 63)
    # RBP holds a shared synchronization page. Sample the active code,
    # fixed data and user stack in the same two address spaces.
    for snapshot in (parent, child):
        snapshot['data'] = 0x100600000
    for register, flags, shared in (('R12', 0, True), ('R13', mask, False), ('R14', 0, False),
                                    ('RBP', mask, True), ('RSP', mask, False),
                                    ('RIP', 0, False), ('data', mask, False)):
        first = leaf(parent['CR3'], parent[register])
        second = leaf(child['CR3'], child[register])
        if high_memory and min(first & frame_mask, second & frame_mask) < 1 << 32:
            raise ValueError(f'expected high physical frames for {register}: {first:#x}, {second:#x}')
        if first & mask != flags or second & mask != flags:
            raise ValueError(f'unexpected library page permissions for {register}')
        if ((first & frame_mask) == (second & frame_mask)) != shared:
            raise ValueError(f'unexpected physical frame sharing for {register}')
    if high_memory:
        print('PASS: both processes use physical memory above 4 GiB for image, data, stack, shared page and libraries')
    print('PASS: distinct process slots share identical RX pages, with private RW/NX and relocated RX frames')


def check_native(art, disk, near_full=False, long_names=False, rename_fault=False,
                 directory_move=False, directory_copy=False, smp_parallel=False, ymm=False, library_sharing=False, high_memory=False):
    original_clusters = allocated(Fat32(disk.read_bytes())) if directory_copy else set()
    before = Fat32(disk.read_bytes()) if near_full or (rename_fault and not directory_move) else None
    serial = art / 'serial.log'
    deadline = time.monotonic() + 30
    while time.monotonic() < deadline:
        if serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text():
            break
        time.sleep(0.15)
    else:
        raise ValueError('normal desktop did not boot')

    def command(text, delay=0.15):
        monitor(art, text)
        time.sleep(delay)

    x, y = 517, 387
    files_clicks = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))['FILES_CLICKS']
    for target_x, target_y in files_clicks:
        while (x, y) != (target_x, target_y):
            dx = min(127, max(-127, target_x - x))
            dy = min(127, max(-127, target_y - y))
            command(f'mouse_move {dx} {dy}', 0.06)
            x += dx
            y += dy
        command('mouse_button 1')
        command('mouse_button 0')

    def keys(*names, delay=0.15):
        for name in names:
            command(f'sendkey {name} 30', delay)

    def wait_disk(label, ready):
        deadline = time.monotonic() + 15
        while time.monotonic() < deadline:
            try:
                current = Fat32(disk.read_bytes())
                if ready(current):
                    return current
            except Fat32Error:
                pass                     # a directory entry may not be visible yet
            time.sleep(.15)
        raise ValueError(label)

    # Programs is the second root directory. PROBE.BIN is third.
    keys('down', 'ret', 'down', 'down', 'f9', delay=0.25)
    if library_sharing:
        keys('shift-m')
    elif smp_parallel:
        keys('shift-s' if ymm else 's')
    elif near_full:
        keys('l')
    elif long_names:
        keys('u')
    elif directory_copy:
        keys('q')
    elif directory_move:
        keys('b' if rename_fault else 'd')
    elif rename_fault:
        keys('e')
    keys('ret', delay=0.25)

    if library_sharing:
        check_library_ptes(art, high_memory)
        keys('spc')

    if smp_parallel:
        markers = ('00000000534d5001', '00000000534d5002')
        deadline = time.monotonic() + 15
        while time.monotonic() < deadline:
            blocks = re.split(r'CPU#(\d+)\r?\n', monitor(art, 'info registers -a'))
            seen = {}
            require_two_aps = len(blocks[1::2]) > 2
            for cpu, registers in zip(blocks[1::2], blocks[2::2]):
                if (require_two_aps and cpu == '0') or 'CPL=3' not in registers:
                    continue
                root = re.search(r'\bCR3=([a-f0-9]+)', registers)
                value = re.search(r'\bR15=([a-f0-9]+)', registers)
                if root and value and value[1] in markers:
                    seen[value[1]] = root[1]
            if len(seen) == 2 and len(set(seen.values())) == 1:
                print('PASS: two ordinary threads of one process ran in ring 3 on distinct CPUs')
                keys('spc')
                break
            time.sleep(.1)
        else:
            raise ValueError('the two user threads were not observed together on separate CPUs')

    deadline = time.monotonic() + 25
    while time.monotonic() < deadline:
        volume = Fat32(disk.read_bytes())
        names = {entry.name for entry in volume.root()}
        if 'FAIL.TXT' in names:
            raise ValueError(f'native probe failed at {volume.read("/FAIL.TXT")!r}')
        if 'PASS.TXT' in names and volume.read('/PASS.TXT') == b'DATA':
            break
        time.sleep(0.20)
    else:
        raise ValueError('probe did not complete after launching through Files')

    if library_sharing:
        print('PASS: surviving library mappings work after the other process unloads and exits')
        return

    if smp_parallel:
        if ymm:
            print('PASS: clean worker state, AVX2 and two independent 512-byte YMM contexts')
        print('PASS: a sibling AP read the replacement mapping')
        return

    if long_names:
        print('PASS: native UTF-8 enumeration, open, stat and spawn, alias fallback and malformed VFAT records')
        check_long_record(volume, '/', 'K64~0003.TXT', 'RENAMED with spaces.TXT')
        check_long_record(volume, '/LONGDI~1', 'K64~0001.TXT', 'Copy with spaces.txt')
        check_long_record(volume, '/LONGDI~1', 'K64~0002.TXT', 'Note,1.txt')
        check_long_record(volume, '/LONGDI~1', 'CASE.TXT', 'Case.txt')
        root_chain = volume.cluster_chain(volume.root_cluster)
        if len(root_chain) != 3:
            raise ValueError('long-name creation did not grow the root chain once')
        retired = volume.cluster_off(root_chain[2])
        if any(volume.data[retired + offset] != 0xe5 for offset in (0, 32, 64)):
            raise ValueError('deleting the source left live long-name slots')
        if volume.read('/K64~0001.TXT') != b'Native long filename':
            raise ValueError('long-name alias allocation overwrote a short file')
        check_mirrors(volume)
        print('PASS: long-name creation, overwrite, copy, rename and deletion persist with valid FAT mirrors')
        visuals = runpy.run_path(str(Path(__file__).with_name('check-hardware-boot.py')))
        row = [entry.name for entry in volume.root()].index('LONGDI~1') - 11
        keys('backspace', 'right', *(['down'] * row))
        visuals['text'](art, 'long-directory-row', 268, 265 + 20 * row,
                        'Long directory name', 'e9edf2', '304b65')
        font = (REPO / 'user/charsets/fonts/Unicode-8x16.raw').read_bytes()
        cyrillic = 'Привет'
        ink, background = bytes.fromhex('e9edf2'), bytes.fromhex('182532')
        expected = b''.join(ink if font[ord(ch) * 16 + y] & (1 << bit) else background
                            for y in range(16) for ch in cyrillic for bit in range(8))
        y = 265 + 20 * (row + 1)
        visuals['wait_frame'](art, 'long-cyrillic-row', lambda frame:
                              visuals['crop'](frame, 268, y, len(cyrillic) * 8, 16) == expected)
        visuals['text'](art, 'unicode-placeholder', 268 + 7 * 8, y,
                        '?.txt', 'e9edf2', '182532')
        keys('ret')
        visuals['text'](art, 'long-directory-open', 204, 232,
                        '/Long directory name ', 'ade8f4', '182532')
        keys('f3')
        visuals['text'](art, 'long-directory-preview', 204, 232,
                        '/Long directory name/OKAY.TXT ', 'ade8f4', '182532')
        print('PASS: Files renders long and Cyrillic names, opens the long directory and previews its file')
        keys('backspace', 'f4', *'ui', 'spc', *'long', 'dot', *'txt',
             'ret', 'o', 'k', 'ret')
        parent = '/LONGDI~1'
        volume = Fat32(disk.read_bytes())
        check_long_record(volume, parent, 'K64~0003.TXT', 'ui long.txt', b'ok')
        names = [entry.name for entry in volume.readdir(parent)]
        keys(*(['down'] * names.index('K64~0003.TXT')), 'f2',
             *'ui', 'spc', *'moved', 'dot', *'txt', 'ret')
        volume = Fat32(disk.read_bytes())
        check_long_record(volume, parent, 'K64~0004.TXT', 'ui moved.txt', b'ok')
        names = [entry.name for entry in volume.readdir(parent)]
        keys(*(['down'] * names.index('K64~0004.TXT')), 'delete', 'ret')
        volume = Fat32(disk.read_bytes())
        if {'K64~0003.TXT', 'K64~0004.TXT'} & {entry.name for entry in volume.readdir(parent)}:
            raise ValueError('Files left a long-name alias behind after rename or deletion')
        check_mirrors(volume)
        print('PASS: Files creates, renames and deletes a long name in a long-name folder')
    elif directory_copy:
        source, target = '/K64~0001', '/K64~0002'
        for parent in (source, target):
            child = parent + '/K64~0001'
            if volume.read(child + '/LARGE.BIN') != b'Z' * 98317 or volume.read(parent + '/CHANGED.TXT') != b'DATA':
                raise ValueError('resumed directory copy lost a block, tail or intervening update')
            if volume.read(child + '/K64~0001.TXT') != b'DATA':
                raise ValueError('directory copy lost the nested file')
            if volume.read(parent + '/ZERO.TXT') or volume.readdir(parent + '/EMPTY'):
                raise ValueError('directory copy changed an empty file or directory')
            check_long_record(volume, child, 'K64~0001.TXT', 'File with spaces.txt', b'DATA')
            for index in range(20):
                if volume.read(f'{parent}/PAD{index:02}.TXT') != b'DATA':
                    raise ValueError('directory copy missed a file in a multi-cluster directory')
        for suffix in ('', '/EMPTY', '/K64~0001', '/K64~0001/K64~0001.TXT'):
            if volume.resolve(source + suffix).cluster == volume.resolve(target + suffix).cluster:
                raise ValueError('directory copy shares data clusters with the source')
        check_new_chains(volume, original_clusters)
        check_copied_root_metadata(volume)
        check_mirrors(volume)
        print('PASS: recursive copy preserves metadata, long names, empty entries and independent chains')
        if volume.read('/ROMS/IBM.CH8') != (REPO / 'user/chip8/roms/ibm.ch8').read_bytes():
            raise ValueError('denied recursive deletion changed a read-only file')
        print('PASS: recursive delete refuses root, read-only descendants and open directory aliases')
        before_copy = allocated(volume)
        root_names = [entry.name for entry in volume.readdir()]
        keys('backspace', *(['down'] * root_names.index('K64~0001')), 'f5',
             'slash', *'files', 'spc', *'tree', 'spc', *'copy', 'ret')
        volume = wait_disk('Files F5 did not copy the selected directory',
                           lambda current: current.read('/K64~0003/K64~0001/K64~0001.TXT') == b'DATA')
        print('PASS: Files F5 copies a long-name directory tree')
        root_names = [entry.name for entry in volume.readdir()]
        keys(*(['down'] * root_names.index('K64~0003')), 'delete')
        visuals = runpy.run_path(str(Path(__file__).with_name('check-hardware-boot.py')))
        visuals['text'](art, 'delete-tree-confirm', 204, 268,
                        'Delete the selected folder and all its contents?', 'ade8f4', '182532')
        keys('esc')
        if allocated(Fat32(disk.read_bytes())) != allocated(volume):
            raise ValueError('cancelling recursive deletion changed FAT allocation')
        keys('delete', 'ret')
        volume = wait_disk('Files recursive deletion did not release the tree and its clusters',
                           lambda current: 'K64~0003' not in {entry.name for entry in current.root()}
                           and allocated(current) == before_copy)
        for parent in (source, target):
            if volume.read(parent + '/K64~0001/K64~0001.TXT') != b'DATA':
                raise ValueError('Files recursive deletion changed another copy')
        check_mirrors(volume)
        print('PASS: Files cancel and confirm recursive deletion preserve unrelated trees and FAT mirrors')
    elif directory_move:
        check_directory_move(volume, rename_fault)
        if not rename_fault:
            root_names = [entry.name for entry in volume.readdir()]
            keys('backspace', *(['down'] * root_names.index('TO')), 'ret')
            target_names = [entry.name for entry in volume.readdir('/TO')]
            keys(*(['down'] * target_names.index('K64~0001')), 'f2',
                 'slash', *'from', 'slash', *'desktop', 'spc', *'moved', 'spc', *'dir', 'ret')
            check_directory_move(Fat32(disk.read_bytes()), False, moved_back=True)
    elif rename_fault:
        check_mirrors(volume)
        if names != {entry.name for entry in before.root()} | {'PASS.TXT'}:
            raise ValueError('a failed rename changed visible directory entries')
        for cluster in volume.cluster_chain(volume.root_cluster):
            start = volume.cluster_off(cluster)
            for offset in range(start, start + volume.cluster_bytes, 32):
                slot = volume.data[offset:offset + 32]
                if slot[0] not in (0, 0xe5) and slot[11] == 0x0f:
                    raise ValueError('a failed rename left a staged long slot live')
        if (volume.resolve('/FILLER.BIN').cluster != before.resolve('/FILLER.BIN').cluster
                or volume.read('/FILLER.BIN') != before.read('/FILLER.BIN')):
            raise ValueError('a failed rename moved or changed the original data')
        print('PASS: a failed destination write restores the source and retires staged long slots')
    elif near_full:
        check_mirrors(volume)
        if volume.read('/ORIG.TXT') != b'DATA':
            raise ValueError('disk-full rollback changed the original')
        boundary = volume.root_start + volume.bps
        if (volume.data[boundary - 32:boundary - 21] != b'ORIG    TXT'
                or volume.data[boundary:boundary + 11] != b'PASS    TXT'
                or 'STALE.TXT' in names):
            raise ValueError('creation at a sector boundary exposed a stale root entry')
        old_clusters = allocated(before)
        expected = old_clusters | {volume.resolve(path).cluster
                                   for path in ('/ORIG.TXT', '/PASS.TXT')}
        if allocated(volume) != expected:
            raise ValueError('disk-full rollback leaked or removed clusters')
        if volume.read('/FILLER.BIN') != before.read('/FILLER.BIN'):
            raise ValueError('disk-full rollback affected an unrelated file')
        if volume.resolve('/FILLER.BIN').cluster != before.resolve('/FILLER.BIN').cluster:
            raise ValueError('renaming a large file changed its first cluster')
        print('PASS: root terminator crosses sectors without exposing stale entries')
        print('PASS: disk-full rollback preserves previous data and reclaims the pending chain')
        print('PASS: a file larger than the remaining free space can be renamed twice')
        print('PASS: an incomplete directory copy is hidden and its detached chains are freed')
    else:
        print('PASS: checked spawn, process and thread capacity, reaping, sparse block relocation and zero-fill, NX faults, preemption, x87/SSE, IPC, private and shared futexes, shared pages and read-only multi-page regions, pipes, local socket pairs, native libraries, clipboard and system snapshot validation')
        print('PASS: K64LIB02 named exports, relocations, 64 KiB boundary and oversized span rejection, private data, slot reuse and W^X')
        print('PASS: two relocated TinyGL instances retain distinct clear colors across unload')
        print('PASS: K64LIB03 recursive imports, shared dependencies, cycle rejection and rollback')
        print('PASS: executable startup links functions and BSS, rejects bad imports and starts with fresh BSS')
        print('PASS: libunicode exports count codepoints and graphemes and reject malformed UTF-8')
        print('PASS: temporary FAT32 mount, cross-volume copy, busy handles and streams, detach and empty slot reuse')
        print('PASS: path reads and indexed directory listings with all eight descriptors occupied')
        print('PASS: FAT32 attributes and timestamps, handle pinning scoped to the same volume')
        visuals = runpy.run_path(str(Path(__file__).with_name('check-hardware-boot.py')))
        keys('backspace', 'f7')
        visuals['text'](art, 'new-folder-prompt', 204, 268, 'New folder path', 'ade8f4', '182532')
        keys('u', 'i', 'ret')
        wait_disk('Files F7 did not create /UI', lambda current: current.resolve('/UI').is_dir)
        keys('f4')
        visuals['text'](art, 'new-file-prompt', 204, 268, 'New file path', 'ade8f4', '182532')
        keys('u', 'i', 'slash', 'n', 'o', 't', 'e', 'dot', 't', 'x', 't', 'ret')
        visuals['text'](art, 'new-file-contents', 204, 268, 'File contents (one line)', 'ade8f4', '182532')
        keys('h', 'i', 'ret')
        volume = wait_disk('Files F4 did not write /UI/NOTE.TXT',
                           lambda current: current.read('/UI/NOTE.TXT') == b'hi')
        root_names = [entry.name for entry in volume.readdir()]
        keys(*(['down'] * root_names.index('UI')), 'ret')
        keys('f10', 'r', 'ret')
        if not Fat32(disk.read_bytes()).resolve('/UI/NOTE.TXT').attr & 1:
            raise ValueError('Files F10 failed to set the read-only attribute')
        keys('f10', 'r', 'esc')
        if not Fat32(disk.read_bytes()).resolve('/UI/NOTE.TXT').attr & 1:
            raise ValueError('Files saved a canceled attribute edit')
        keys('f10', 'r', 'ret')
        if Fat32(disk.read_bytes()).resolve('/UI/NOTE.TXT').attr & 1:
            raise ValueError('Files F10 failed to clear the read-only attribute')
        keys('f5', 'c', 'o', 'p', 'y', 'dot', 't', 'x', 't', 'ret')
        volume = Fat32(disk.read_bytes())
        if volume.read('/UI/COPY.TXT') != b'hi':
            raise ValueError('Files F5 did not copy the file')
        keys('f2', 'n', 'e', 'w', 'dot', 't', 'x', 't', 'ret')
        keys('delete', 'esc')
        volume = Fat32(disk.read_bytes())
        if volume.read('/UI/NEW.TXT') != b'hi' or 'NOTE.TXT' in {
                entry.name for entry in volume.readdir('/UI')}:
            raise ValueError('Files F2 or Delete cancellation lost the renamed file')
        keys('delete', 'ret')
        volume = Fat32(disk.read_bytes())
        if [entry.name for entry in volume.readdir('/UI')] != ['COPY.TXT']:
            raise ValueError('Files Delete did not remove the selected file')
        print('PASS: Files creates, copies, renames, cancels and confirms deletion')

        expected = b'K' + bytes(1023) + b'L' + bytes(98317 - 1026) + b'Z'
        if volume.read('/MOVED.TXT') != expected:
            raise ValueError('copy/move did not persist the entire large file')
        if volume.read('/STREAM.TXT') != b'DATA' + expected * 3:
            raise ValueError('the staged write did not preserve unaligned chunks')
        if {'CANCEL.TXT', 'ABANDON.TXT', 'TEMP'} & {e.name for e in volume.root()}:
            raise ValueError('cancelled, abandoned or deleted paths are still visible')
        check_mirrors(volume)
        print('PASS: large write/copy/move, staged writes, commit retry, cancel, exit cleanup and FAT mirrors')

    try:
        monitor(art, 'quit')
    except OSError:
        pass


def check_rename_fault(art, disk, bin_dir, directory_move=False, parent_write=False):
    if directory_move:
        builder = runpy.run_path(str(REPO / 'tools/build-fat32-image.py'))
        manifest = builder['load_manifest'](REPO / 'tests/stage2-desktop/native-manifest.json')
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    else:
        prepare_near_full(disk)
    hardware = runpy.run_path(str(Path(__file__).with_name('check-hardware-boot.py')))
    if parent_write:
        before = '        lea     r8, [fs_move_parent_new]\n        call    fs_write_dir_slot\n'
        after = before + '        mov     eax, FS_EIO\n'
    else:
        before = '        call    fs_publish_short_entry\n        test    eax, eax\n        jz      .out\n'
        after = before.replace('call    fs_publish_short_entry', 'mov     eax, FS_EIO')
    fault = hardware['fixture_kernel'](art, bin_dir, [
        ('fs/lfn-write.inc', before, after),
    ])
    qemu = art / 'qemu'
    with hardware['machine'](qemu, fault, serial=f'file:{qemu / "serial.log"}',
                             drives=(f'if=none,id=blk0,file={disk},format=raw',),
                             devices=('virtio-blk-pci-transitional,drive=blk0',)):
        check_native(qemu, disk, rename_fault=True, directory_move=directory_move)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('artifact_dir', type=Path, nargs='?')
    parser.add_argument('disk', type=Path)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--prepare-near-full', action='store_true',
                      help='create a disposable fixture at disk before booting the guest')
    mode.add_argument('--near-full', action='store_true',
                      help='run the probe against a fixture from --prepare-near-full')
    mode.add_argument('--prepare-long-names', action='store_true',
                      help='create a fixture with UTF-16 long names')
    mode.add_argument('--long-names', action='store_true',
                      help='run the UTF-8 lookup probe')
    mode.add_argument('--rename-fault-bin', type=Path,
                      help='use this boot build to test a failed rename commit')
    mode.add_argument('--directory-move', action='store_true',
                      help='verify native directory moves on the ordinary native image')
    mode.add_argument('--directory-copy', action='store_true',
                      help='verify native recursive copying on the ordinary native image')
    mode.add_argument('--smp-parallel', action='store_true',
                      help='observe two threads of one process running on different APs')
    mode.add_argument('--ymm', action='store_true',
                      help='verify all YMM registers across parallel execution, preemption and syscalls')
    mode.add_argument('--library-sharing', action='store_true',
                      help='inspect two processes sharing immutable native library frames')
    mode.add_argument('--directory-move-fault-bin', type=Path,
                      help='use this boot build to test a failed directory move')
    mode.add_argument('--directory-parent-fault-bin', type=Path,
                      help='test an I/O error reported after updating the parent link')
    parser.add_argument('--boot-bin-dir', type=Path,
                        help='boot this build with a disposable native test disk')
    parser.add_argument('--cpus', type=int, default=1)
    parser.add_argument('--memory-mib', type=int, help='RAM size for a fresh native guest')
    args = parser.parse_args()
    if args.boot_bin_dir and (args.rename_fault_bin or args.directory_move_fault_bin
                              or args.directory_parent_fault_bin):
        parser.error('fault modes supply their own boot build')
    try:
        if args.prepare_near_full:
            prepare_near_full(args.disk.resolve())
        elif args.prepare_long_names:
            prepare_long_names(args.disk.resolve())
        elif args.artifact_dir is None:
            parser.error('artifact_dir is required for a running guest')
        elif args.boot_bin_dir:
            hardware = runpy.run_path(str(Path(__file__).with_name('check-hardware-boot.py')))
            art, disk = args.artifact_dir.resolve(), args.disk.resolve()
            machine = 'q35' if args.cpus > 255 else 'pc'
            with hardware['machine'](art, args.boot_bin_dir.resolve(), machine=machine, memory=args.memory_mib,
                                     serial=f'file:{art / "serial.log"}', cpus=args.cpus,
                                     cpu='max' if args.ymm else 'qemu64,+popcnt',
                                     drives=(f'if=none,id=blk0,file={disk},format=raw',),
                                     devices=('virtio-blk-pci-transitional,drive=blk0',)):
                check_native(art, disk, near_full=args.near_full, long_names=args.long_names,
                             directory_move=args.directory_move, directory_copy=args.directory_copy,
                             smp_parallel=args.smp_parallel or args.ymm, ymm=args.ymm,
                             library_sharing=args.library_sharing,
                             high_memory=(args.memory_mib or 0) > 4096)
        elif args.rename_fault_bin:
            check_rename_fault(args.artifact_dir.resolve(), args.disk.resolve(),
                               args.rename_fault_bin.resolve())
        elif args.directory_move_fault_bin:
            check_rename_fault(args.artifact_dir.resolve(), args.disk.resolve(),
                               args.directory_move_fault_bin.resolve(), directory_move=True)
        elif args.directory_parent_fault_bin:
            check_rename_fault(args.artifact_dir.resolve(), args.disk.resolve(),
                               args.directory_parent_fault_bin.resolve(), directory_move=True,
                               parent_write=True)
        else:
            check_native(args.artifact_dir.resolve(), args.disk.resolve(),
                         args.near_full, args.long_names,
                         directory_move=args.directory_move, directory_copy=args.directory_copy,
                         library_sharing=args.library_sharing)
    except (OSError, ValueError, Fat32Error) as exc:
        parser.exit(1, f'FAIL: {exc}\n')
