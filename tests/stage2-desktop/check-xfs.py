#!/usr/bin/env python3
"""Read XFS v4 and v5 through the native volume and directory interfaces."""
import argparse
from datetime import datetime, timezone
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
NTFS = runpy.run_path(str(HERE / 'check-ntfs.py'))
ROOT = NTFS['ROOT']
BLOCK = 4096
INODE = 512
AG_BLOCKS = 30
AG_SHIFT = 5
UUID = bytes.fromhex('bcb2a823d6574b43b8ea0e92d1dd4859')
HEAD = bytes(i % 251 for i in range(BLOCK))
TAIL = b'XFS extent in allocation group two\n'
FILE_SIZE = 5*BLOCK + len(TAIL)
INDEX_FSB = (1 << 35)//BLOCK
TIMES = {
    4: {'ATIME': (datetime(2020, 2, 29, tzinfo=timezone.utc), 125_000_000),
        'MTIME': (datetime(2023, 11, 14, 22, 13, 20, tzinfo=timezone.utc), 0),
        'BIRTH': (datetime(2022, 3, 4, 5, 6, 7, tzinfo=timezone.utc), 450_000_000)},
    5: {'ATIME': (datetime(2096, 2, 29, tzinfo=timezone.utc), 0),
        'MTIME': (datetime(2041, 6, 7, 12, 30, 59, tzinfo=timezone.utc), 997_000_000),
        'BIRTH': (datetime(2106, 3, 1, 11, 0, 1, tzinfo=timezone.utc), 875_000_000)},
}


def pack_fat_time(value):
    date = ((value.year - 1980) << 9) | (value.month << 5) | value.day
    time = (value.hour << 11) | (value.minute << 5) | (value.second // 2)
    return (date << 16) | time


def set_inode_times(record, version):
    modern = version == 5
    for name, offset in [('ATIME', 32), ('MTIME', 40), ('BIRTH', 144 if modern else 48)]:
        value, nanoseconds = TIMES[version][name]
        seconds = int(value.timestamp())
        if modern:
            struct.pack_into('>Q', record, offset, (seconds + (1 << 31)) * 1_000_000_000 + nanoseconds)
        else:
            struct.pack_into('>iI', record, offset, seconds, nanoseconds)
    if modern:
        struct.pack_into('>Q', record, 120, 8)
        checksum(record, 100)


def checksum(record, offset):
    struct.pack_into('<I', record, offset, 0)
    value = 0xffffffff
    for byte in record:
        value ^= byte
        for _ in range(8):
            value = (value >> 1) ^ (0x82f63b78 if value & 1 else 0)
    struct.pack_into('<I', record, offset, value ^ 0xffffffff)


def inode_number(group, block, slot):
    return (((group << AG_SHIFT) | block) * (BLOCK // INODE)) + slot


def extent(logical, physical, blocks, unwritten=False):
    return struct.pack('>QQ', (int(unwritten) << 63) | (logical << 9) | (physical >> 43),
                       ((physical & ((1 << 43) - 1)) << 21) | blocks)


def inode(version, number, mode, fmt, data, size, extents=0):
    output = bytearray(INODE)
    struct.pack_into('>2sHBB', output, 0, b'IN', mode, 3 if version == 5 else 2, fmt)
    struct.pack_into('>I', output, 16, 1)
    struct.pack_into('>I', output, 40, 1700000000)
    struct.pack_into('>Q', output, 56, size)
    struct.pack_into('>I', output, 76, extents)
    struct.pack_into('>I', output, 96, 0xffffffff)
    start = 176 if version == 5 else 100
    output[start:start+len(data)] = data
    if version == 5:
        struct.pack_into('>Q16s', output, 152, number, UUID)
        checksum(output, 100)
    return output


def bmap_keys(output, start, children):
    pointers = start + ((len(output)-start)//16)*8
    for i, (key, fsb) in enumerate(children):
        struct.pack_into('>Q', output, start+8*i, key)
        struct.pack_into('>Q', output, pointers+8*i, fsb)


def bmap_root(version, level, children):
    output = bytearray(INODE-(176 if version == 5 else 100))
    struct.pack_into('>HH', output, 0, level, len(children))
    bmap_keys(output, 4, children)
    return output


def bmap_block(version, owner, fsb, level, records, left=-1, right=-1):
    output = bytearray(BLOCK)
    mask = (1 << 64)-1
    struct.pack_into('>4sHHQQ', output, 0, b'BMA3' if version == 5 else b'BMAP',
                     level, len(records), left & mask, right & mask)
    start = 72 if version == 5 else 24
    if level:
        bmap_keys(output, start, records)
    else:
        output[start:start+16*len(records)] = b''.join(records)
    if version == 5:
        group, block = divmod(fsb, 1 << AG_SHIFT)
        lba = (group*AG_BLOCKS+block)*(BLOCK//512)
        struct.pack_into('>QQ16sQ', output, 24, lba, 0, UUID, owner)
        checksum(output, 64)
    return output


def short_directory(parent, entries):
    # An eight-byte parent or entry causes every inode number to use eight bytes.
    wide = sum(number > 0xffffffff for number, _, _ in entries) + (parent > 0xffffffff)
    width = 'Q' if wide else 'I'
    header = struct.pack('>BB'+width, len(entries), wide, parent)
    return header + b''.join(struct.pack('>BH', len(name), 64+24*i) + name + bytes((kind,)) +
                             struct.pack('>'+width, number)
                             for i, (number, name, kind) in enumerate(entries))


def name_hash(name):
    value = 0
    for byte in name:
        value = (((value << 7) | (value >> 25)) & 0xffffffff) ^ byte
    return value


def directory_block(version, owner, parent, lba, entries, *,
                    embedded=False, block_number=0):
    data = bytearray(BLOCK)
    start = 64 if version == 5 else 16
    magic = b'XDB3' if version == 5 else b'XD2B'
    data[:4] = magic if embedded else magic.replace(b'B', b'D')
    if version == 5:
        struct.pack_into('>QQ16sQ', data, 8, lba, 0, UUID, owner)
    if not block_number:
        entries = ((owner, b'.', 2), (parent, b'..', 2), *entries)
    hashes = []
    for number, name, kind in entries:
        record_len = (len(name)+19) & ~7
        struct.pack_into('>QB', data, start, number, len(name))
        data[start+9:start+9+len(name)] = name
        data[start+9+len(name)] = kind
        struct.pack_into('>H', data, start+record_len-2, start)
        hashes.append((name_hash(name), (block_number*BLOCK+start)//8))
        start += record_len
    tail = BLOCK-8*len(entries)-8 if embedded else BLOCK
    struct.pack_into('>HH', data, start, 0xffff, tail-start)
    struct.pack_into('>H', data, tail-2, start)
    if embedded:
        for i, record in enumerate(sorted(hashes)):
            struct.pack_into('>II', data, tail+8*i, *record)
        struct.pack_into('>II', data, BLOCK-8, len(entries), 0)
    if version == 5:
        checksum(data, 4)
    return data, hashes


def directory_index(version, owner, fsb, kind, entries, *, level=0, prev=0, next_=0):
    magic = {'leaf1': 0x3df1, 'leafn': 0x3dff, 'node': 0x3ebe} if version == 5 else {
        'leaf1': 0xd2f1, 'leafn': 0xd2ff, 'node': 0xfebe}
    data = bytearray(BLOCK)
    struct.pack_into('>IIH', data, 0, next_, prev, magic[kind])
    if version == 5:
        struct.pack_into('>QQ16sQ', data, 16, fsb*(BLOCK//512), 0, UUID, owner)
    count, start = (56, 64) if version == 5 else (12, 16)
    second = level if kind == 'node' else sum(not address for _, address in entries)
    struct.pack_into('>HH', data, count, len(entries), second)
    for i, record in enumerate(entries):
        struct.pack_into('>II', data, start+8*i, *record)
    if kind == 'leaf1':
        struct.pack_into('>HI', data, BLOCK-6, 0, 1)  # bests array and bestcount
    if version == 5:
        checksum(data, 12)
    return data


def make_volume(version):
    # The second AG is physically at block 30, encoded at block 32.
    # Leave ample filesystem space between the root and readable file data.
    image = bytearray(2*AG_BLOCKS*BLOCK)
    root = inode_number(0, 4, 0)
    subdir = inode_number(0, 4, 1)
    file = inode_number(1, 3, 1)
    bad = inode_number(1, 3, 2)
    inline = inode_number(1, 3, 3)
    bad_crc = inode_number(1, 3, 4)
    bad_owner = inode_number(1, 3, 5)
    bad_key = inode_number(1, 3, 6)
    other = inode_number(1, 3, 7)
    extra_dir = inode_number(0, 4, 2)

    def write_block(fsb, data):
        group, block = divmod(fsb, 1 << AG_SHIFT)
        at = (group*AG_BLOCKS+block)*BLOCK
        image[at:at+BLOCK] = data

    def write_inode(number, record):
        encoded_block, slot = divmod(number, BLOCK//INODE)
        group, block = divmod(encoded_block, 1 << AG_SHIFT)
        at = (group*AG_BLOCKS+block)*BLOCK + slot*INODE
        image[at:at+INODE] = record

    superblock = bytearray(512)
    struct.pack_into('>4sIQQQ16sQQ', superblock, 0, b'XFSB', BLOCK, 2*AG_BLOCKS,
                     0, 0, UUID, 8, root)
    struct.pack_into('>II', superblock, 84, AG_BLOCKS, 2)
    struct.pack_into('>HHHH', superblock, 100, 0xb000 | version, 512, INODE, BLOCK//INODE)
    superblock[120:125] = bytes((12, 9, 9, 3, AG_SHIFT))
    struct.pack_into('>II', superblock, 200, 0x200, 0x200)
    if version == 5:
        struct.pack_into('>I', superblock, 216, 1 | 8)   # file type and bigtime
        checksum(superblock, 224)
    image[:512] = superblock

    # Put the shortform root on v4. On v5 the root is a dir3 block whose
    # first live child opens a v5 shortform directory.
    name = 'Résumé.bin'.encode()
    if version == 4:
        data = short_directory(root, ((subdir, b'Media', 2), (inline, b'Inline.bin', 1),
                                      (extra_dir, b'Leaf', 2)))
        write_inode(root, inode(4, root, 0x41ed, 1, data, len(data)))
        write_inode(inline, inode(4, inline, 0x81a4, 2, extent(0, 10, 1), BLOCK, 1))
        data, _ = directory_block(4, subdir, root, 0, ((file, name, 1),), embedded=True)
        write_inode(subdir, inode(4, subdir, 0x41ed, 2, extent(0, 7, 1), BLOCK, 1))
        image[7*BLOCK:8*BLOCK] = data
        data, hashes = directory_block(4, extra_dir, root, 0, ((other, b'Payload.bin', 1),))
        write_block(12, data)
        write_block(20, directory_index(4, extra_dir, 20, 'leaf1', sorted(hashes)))
        extents = extent(0, 12, 1) + extent(INDEX_FSB, 20, 1)
        write_inode(extra_dir, inode(4, extra_dir, 0x41ed, 2, extents, BLOCK, 2))
        write_inode(other, inode(4, other, 0x81a4, 2, extent(0, 37, 1), len(TAIL), 1))
    else:
        # Small inode numbers use the four-byte shortform layout even on v5.
        data = short_directory(root, ((file, name, 1),))
        write_inode(subdir, inode(5, subdir, 0x41ed, 1, data, len(data)))
        first, second = b'Alphb.bin', b'Qlphc.bin'
        collision = name_hash(first)
        assert name_hash(second) == collision
        data, left = directory_block(5, root, root, 7*(BLOCK//512),
                                     ((subdir, b'Media', 2), (bad, b'Damaged.bin', 1),
                                      (inline, first, 1), (extra_dir, b'Corrupt', 2)))
        write_block(7, data)
        data, right = directory_block(5, root, root, 8*(BLOCK//512),
                                      ((other, second, 1), (bad_crc, b'BadCRC.bin', 1),
                                       (bad_owner, b'BadOwner.bin', 1), (bad_key, b'BadKey.bin', 1)),
                                      block_number=1)
        write_block(8, data)
        left_entry = next(entry for entry in left if entry[0] == collision)
        hashes = sorted(entry for entry in (*left, *right) if entry != left_entry)
        cut = next(i for i, (hashval, _) in enumerate(hashes) if hashval == collision)
        left = [*hashes[:cut], left_entry]
        right = [(collision, 0), *hashes[cut:]]
        nodes = ((left[-1][0], INDEX_FSB+1), (right[-1][0], INDEX_FSB+2))
        write_block(20, directory_index(5, root, 20, 'node', nodes, level=1))
        write_block(21, directory_index(5, root, 21, 'leafn', left, next_=INDEX_FSB+2))
        write_block(22, directory_index(5, root, 22, 'leafn', right, prev=INDEX_FSB+1))
        directory_tree = bmap_root(5, 1, ((0, 13),))
        write_inode(root, inode(5, root, 0x41ed, 3, directory_tree, 2*BLOCK, 2))
        write_block(13, bmap_block(5, root, 13, 0, (extent(0, 7, 2), extent(INDEX_FSB, 20, 3))))
        legacy = inode(5, inline, 0x81a4, 2, extent(0, 10, 1), BLOCK, 1)
        struct.pack_into('>iI', legacy, 32, int(TIMES[4]['ATIME'][0].timestamp()), 1_000_000_000)
        checksum(legacy, 100)
        write_inode(inline, legacy)
        write_inode(other, inode(5, other, 0x81a4, 2, extent(0, 37, 1), len(TAIL), 1))
        data, hashes = directory_block(5, extra_dir, root, 24*(BLOCK//512), ((other, b'Payload.bin', 1),))
        write_block(24, data)
        index = directory_index(5, extra_dir, 23, 'leaf1', sorted(hashes))
        index[12] ^= 1
        write_block(23, index)
        extents = extent(0, 24, 1) + extent(INDEX_FSB, 23, 1)
        write_inode(extra_dir, inode(5, extra_dir, 0x41ed, 2, extents, BLOCK, 2))
        damaged = inode(5, bad, 0x81a4, 2, extent(0, 10, 1), 1, 1)
        damaged[104] ^= 1
        write_inode(bad, damaged)
        for number, fsb in ((bad_crc, 17), (bad_owner, 19), (bad_key, 18)):
            tree = bmap_root(5, 1, ((0, fsb),))
            write_inode(number, inode(5, number, 0x81a4, 3, tree, 2*BLOCK, 1))
        block = bmap_block(5, bad_crc, 17, 0, (extent(0, 10, 1),))
        block[-1] ^= 1
        write_block(17, block)
        write_block(18, bmap_block(5, bad_key, 18, 0, (extent(1, 10, 1),)))
        write_block(19, bmap_block(5, file, 19, 0, (extent(0, 10, 1),)))

    children = ((1, 15), (5, 41))
    if version == 5:
        write_block(14, bmap_block(5, file, 14, 1, children))
        tree = bmap_root(5, 2, ((1, 14),))
    else:
        tree = bmap_root(4, 1, children)
    left = (extent(1, 10, 1), extent(3, 11, 1, unwritten=True))
    write_block(15, bmap_block(version, file, 15, 0, left, right=41))
    write_block(41, bmap_block(version, file, 41, 0, (extent(5, 37, 1),), left=15))
    record = inode(version, file, 0x81a4, 3, tree, FILE_SIZE, 3)
    set_inode_times(record, version)
    write_inode(file, record)
    image[10*BLOCK:11*BLOCK] = HEAD
    image[11*BLOCK:12*BLOCK] = b'!' * BLOCK
    image[35*BLOCK:35*BLOCK+len(TAIL)] = TAIL
    return bytes(image)


def partition(image):
    start = 2048
    disk = bytearray(start*512)
    struct.pack_into('<B3xB3xII', disk, 446, 0, 0x83, start, len(image)//512)
    disk[510:512] = b'\x55\xaa'
    return bytes(disk) + image


def check(work, bin_dir):
    v4, v5 = work/'v4.img', work/'v5.img'
    originals = make_volume(4), partition(make_volume(5))
    for disk, image in zip((v4, v5), originals):
        disk.write_bytes(image)
    image_test = NTFS['image_test']
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT/'user/desktop-manifest.json')
    probe = work/'xfsprobe.bin'
    definitions = {}
    for version, times in TIMES.items():
        for name, (value, ns) in times.items():
            timestamp = pack_fat_time(value)
            definitions[f'V{version}_{name}'] = timestamp >> 16 if name == 'ATIME' else timestamp
        value, ns = times['BIRTH']
        definitions[f'V{version}_FRACTION'] = (value.second % 2) * 100 + ns // 10_000_000
    NTFS['assemble_probe']('xfs-probe.asm', probe, f'-iFILE_SIZE = {FILE_SIZE}',
                           *(f'-i{name} = {value}' for name, value in definitions.items()))
    manifest['/PROGRAMS/XFSPROBE.BIN'] = probe
    script = work/'xfs.shs'
    script.write_text('#SHS\n'
                      'cp 1:/Media/Résumé.bin 0:/V4.BIN\n'
                      'cp 1:/Inline.bin 0:/INLINE.BIN\n'
                      'cp 1:/Leaf/Payload.bin 0:/LEAF.BIN\n'
                      'cp 2:/Media/Résumé.bin 0:/V5.BIN\n'
                      'cp 2:/Alphb.bin 0:/ALPHA.BIN\n'
                      'cp 2:/Qlphc.bin 0:/COLLIDE.BIN\n'
                      'cp 2:/Corrupt/Payload.bin 0:/CORRUPT.BIN\n'
                      'cp 2:/Media/../Media 0:/V5\n'
                      'cp 2:/Media/résumé.bin 0:/WRONG.BIN\n'
                      'cp 2:/Damaged.bin 0:/DAMAGED.BIN\n'
                      'touch 2:/Media/denied\n'
                      'run /programs/xfsprobe.bin\n'
                      'touch 0:/DONE.OK\n')
    manifest['/XFS.SHS'] = script
    boot = work/'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    NTFS['run_shell_fixture'](work, bin_dir, boot, (('xfs4', v4), ('xfs5', v5)), 'xfs.shs')
    result = image_test['Fat32'](boot.read_bytes(), long_names=True)
    expected = bytes(BLOCK) + HEAD + bytes(3*BLOCK) + TAIL
    assert result.read('/V4.BIN') == expected
    assert result.read('/INLINE.BIN') == HEAD
    assert result.read('/LEAF.BIN') == TAIL
    assert result.read('/ALPHA.BIN') == HEAD
    assert result.read('/COLLIDE.BIN') == TAIL
    assert result.read('/V5.BIN') == expected
    assert result.read('/V5/Résumé.bin') == expected
    assert [entry.name for entry in result.readdir('/V5')] == ['Résumé.bin']
    probe_result = result.read('/XFSPRB.OK')
    assert probe_result == b'1', f'XFS syscall probe returned {probe_result!r}'
    assert not {item.name for item in result.root()} & {'WRONG.BIN', 'DAMAGED.BIN', 'CORRUPT.BIN'}
    for disk, image in zip((v4, v5), originals):
        assert disk.read_bytes() == image
    print('PASS: XFS v4/v5 timestamps, directory and extent B-trees, hash collisions and corrupt metadata rejection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xfs-', dir='/tmp') as scratch:
        check(Path(scratch), args.bin_dir.resolve())
