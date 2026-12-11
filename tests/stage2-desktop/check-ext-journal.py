#!/usr/bin/env python3
"""Boot with dirty EXT4 volumes and compare recovered images byte for byte."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import struct
import tempfile
import time

HERE = Path(__file__).resolve().parent
ext = runpy.run_path(str(HERE / 'check-ext.py'))
hw = ext['hw']
ROOT = ext['ROOT']
BLOCK = 4096
JOURNAL_BLOCK = 44
LENGTH = 16
MAGIC = 0xc03b3998


def crc32_be(seed, data):
    for byte in data:
        seed ^= byte << 24
        for _ in range(8):
            seed = ((seed << 1) & 0xffffffff) ^ (0x04c11db7 if seed >> 31 else 0)
    return seed


def fixture(*, checksum_version=3, damage=None, empty=False, asynchronous=False):
    image, name, original = ext['make_ext'](True)
    crc = ext['crc']
    uuid = image[1024 + 0x68:1024 + 0x78]
    seed = crc(0xffffffff, uuid)
    sb = 1024
    struct.pack_into('<II', image, sb + 0x5c, 4, 0xc6)
    struct.pack_into('<I', image, sb + 0xe0, 8)
    ext['seal_super'](image)
    inode = 5 * BLOCK + 7 * 256
    image[inode:inode + 256] = bytes(256)
    struct.pack_into('<H2xI', image, inode, 0x8180, LENGTH * BLOCK)
    struct.pack_into('<HII', image, inode + 26, 1, LENGTH * (BLOCK // 512), 0x80000)
    struct.pack_into('<HHHHIIHHI', image, inode + 40, 0xf30a, 1, 4, 0, 0,
                     0, LENGTH, 0, JOURNAL_BLOCK)
    struct.pack_into('<H', image, inode + 128, 32)
    check = crc(crc(seed, struct.pack('<II', 8, 0)), image[inode:inode + 256])
    struct.pack_into('<H', image, inode + 124, check & 0xffff)
    struct.pack_into('<H', image, inode + 130, check >> 16)

    def store(target, data):
        image[target * BLOCK:(target + 1) * BLOCK] = data

    def journal_super(start, sequence, head=0):
        data = bytearray(BLOCK)
        struct.pack_into('>8I', data, 0, MAGIC, 4, 0, BLOCK, LENGTH, 1, sequence, start)
        features = {0: 1, 1: 1, 2: 0xb, 3: 0x13}[checksum_version]
        struct.pack_into('>I', data, 0x28, features | (4 if asynchronous else 0))
        data[0x30:0x40] = uuid
        struct.pack_into('>I', data, 0x40, 1)
        struct.pack_into('>I', data, 0x58, head)
        if checksum_version == 1:
            struct.pack_into('>I', data, 0x24, 1)
        if checksum_version >= 2:
            data[0x50] = 4
            struct.pack_into('>I', data, 0xfc, crc(0xffffffff, data[:1024]))
        return data

    def header(kind, sequence):
        data = bytearray(BLOCK)
        struct.pack_into('>III', data, 0, MAGIC, kind, sequence)
        return data

    def seal(data, offset):
        if checksum_version >= 2:
            struct.pack_into('>I', data, offset, crc(seed, data))
        return data

    def commit(sequence, blocks=()):
        data = header(2, sequence)
        if checksum_version == 1:
            checksum = 0xffffffff
            for block in blocks:
                checksum = crc32_be(checksum, block)
            struct.pack_into('>BB2xI', data, 12, 1, 4, checksum)
        return seal(data, 16)

    def descriptor(sequence, records):
        data = header(1, sequence)
        offset = 12
        for index, (target, block, flags) in enumerate(records):
            flags |= (2 if index else 0) | (8 if index == len(records) - 1 else 0)
            if checksum_version == 3:
                checksum = crc(crc(seed, struct.pack('>I', sequence)), block)
                struct.pack_into('>4I', data, offset, target, flags, 0, checksum)
                offset += 16
            elif checksum_version == 2:
                checksum = crc(crc(seed, struct.pack('>I', sequence)), block) & 0xffff
                struct.pack_into('>IHHI2x', data, offset, target, checksum, flags, 0)
                offset += 14
            else:
                struct.pack_into('>IHH', data, offset, target, 0, flags)
                offset += 8
            if index == 0:
                data[offset:offset + len(uuid)] = uuid
                offset += len(uuid)
        return seal(data, BLOCK - 4)

    if empty:
        store(JOURNAL_BLOCK, journal_super(0, 9))
        expected = bytearray(image)
        struct.pack_into('<I', expected, sb + 0x60, 0xc2)
        ext['seal_super'](expected)
        return image, expected, name, original

    first = 0xffffffff
    store(JOURNAL_BLOCK, journal_super(14, first))
    payload = b'R' * BLOCK
    escaped = bytes(4) + b'E' * (BLOCK - 4)
    logged_sb = bytearray(image[:BLOCK])
    struct.pack_into('<I', logged_sb, sb + 0x30, 123456)
    struct.pack_into('<I', logged_sb, sb + 0x60, 0xc2)
    ext['seal_super'](logged_sb)
    records = ((11, payload, 0), (12, b'V' * BLOCK, 0), (35, escaped, 1),
               (0, logged_sb, 0))
    first_descriptor = descriptor(first, records)
    store(JOURNAL_BLOCK + 14, first_descriptor)
    for offset, (_, data, _) in zip((15, 1, 2, 3), records):
        store(JOURNAL_BLOCK + offset, data)
    store(JOURNAL_BLOCK + 4, commit(first, (first_descriptor, *(data for _, data, _ in records))))
    revokes = header(5, 0)
    struct.pack_into('>I', revokes, 12, 24 if checksum_version >= 2 else 20)
    struct.pack_into('>Q' if checksum_version >= 2 else '>I', revokes, 16, 12)
    store(JOURNAL_BLOCK + 5, seal(revokes, BLOCK - 4))
    store(JOURNAL_BLOCK + 6, commit(0))
    tail = b'T' * BLOCK
    tail_target = JOURNAL_BLOCK if damage == 'journal-target' else 11
    last_descriptor = descriptor(1, ((tail_target, tail, 0),))
    store(JOURNAL_BLOCK + 7, last_descriptor)
    store(JOURNAL_BLOCK + 8, tail)

    if damage in ('tail-commit', 'tail-data'):
        store(JOURNAL_BLOCK + 9, commit(1, (last_descriptor, tail)))
    offsets = {'commit': 6 * BLOCK + 16, 'data': 15 * BLOCK + 32,
               'tail-commit': 9 * BLOCK + 16, 'tail-data': 8 * BLOCK + 32,
               'partial-commit': 4 * BLOCK + 512}
    if damage in offsets:
        image[JOURNAL_BLOCK * BLOCK + offsets[damage]] ^= 1
    if damage in ('commit', 'data', 'journal-target') or (asynchronous and checksum_version == 0):
        return image, bytearray(image), name, None

    expected = bytearray(image)
    expected[:BLOCK] = logged_sb
    expected[11 * BLOCK:12 * BLOCK] = payload
    expected[35 * BLOCK:36 * BLOCK] = struct.pack('>I', MAGIC) + escaped[4:]
    expected[JOURNAL_BLOCK * BLOCK:(JOURNAL_BLOCK + 1) * BLOCK] = journal_super(0, 2, 7)
    return image, expected, name, payload + original[BLOCK:]


def check_case(art, bin_dir, cases, reference):
    art.mkdir(parents=True, exist_ok=True)
    devices = ['virtio-blk-pci,drive=boot']
    drives = [f'if=none,id=boot,format=raw,file={art / "boot.img"}']
    images = {}
    def attach(name, fixtures, transport='', readonly=False):
        incoming, expected = bytearray(), bytearray()
        if len(fixtures) > 1:
            incoming = bytearray(512)
            incoming[510:512] = b'\x55\xaa'
            for slot, (original, recovered, _, _) in enumerate(fixtures):
                offset = len(incoming) // 512
                struct.pack_into('<B3xB3xII', incoming, 446 + slot * 16,
                                 0, 0x83, offset, len(original) // 512)
                incoming.extend(original)
                expected.extend(recovered)
            expected = incoming[:512] + expected
        else:
            incoming, expected, _, _ = fixtures[0]
        path = art / f'{name}.img'
        path.write_bytes(incoming)
        drives.append(f'if=none,id={name},format=raw,file={path}'
                      + (',readonly=on' if readonly else ''))
        if transport == 'usb':
            devices.extend(('qemu-xhci,id=xhci', f'usb-storage,bus=xhci.0,drive={name}'))
        else:
            devices.append(f'virtio-blk-pci,drive={name}' + (f',{transport}' if transport else ''))
        images[name] = (path, incoming if readonly else expected)

    for name, fixtures, transport, readonly in cases:
        attach(name, fixtures, transport, readonly)
    _, _, filename, replayed = reference

    image_test = ext['image_test']
    builder = image_test['builder']
    manifest = image_test['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    script = art / 'journal.shs'
    script.write_text(f'#SHS\ncp 1:/sample/{filename} 0:/REPLAY.BIN\ntouch 0:/DONE.OK\n')
    manifest['/JOURNAL.SHS'] = script
    boot = art / 'boot.img'
    boot.write_bytes(builder['build_image'](manifest=manifest)[0])
    launch = art / 'q'
    serial = launch / 'serial.log'
    with hw['machine'](launch, bin_dir, memory=256, serial=f'file:{serial}',
                       devices=devices, drives=drives):
        deadline = time.monotonic() + 45
        while not serial.exists() or b'K64-FOUNDATION-OK' not in serial.read_bytes():
            if time.monotonic() >= deadline:
                raise AssertionError(f'boot did not reach the desktop, see {serial}')
            time.sleep(0.1)
        wallpaper = (ROOT / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
        x, y = 500, 300
        offset = (1024 * y + x) * 4
        hw['wait_frame'](launch, 'desktop', lambda ppm:
                         hw['crop'](ppm, x, y, 1, 1) == wallpaper[offset:offset + 3][::-1])
        ui = image_test['ImageDesktop'](launch)
        ui.click(32, 754)
        ui.click(100, 699)
        ui.type_line('term /journal.shs')
        ui.keys('ret')

        def done(_):
            try:
                return image_test['Fat32'](boot.read_bytes()).read('/DONE.OK') == b''
            except image_test['Fat32Error']:
                return False

        ui.wait('journal replay boot completed', done, timeout=60)

    for name, (path, expected) in images.items():
        actual = path.read_bytes()
        assert len(actual) == len(expected), f'{name} image size changed'
        if actual != expected:
            mismatch = next(i for i, (a, b) in enumerate(zip(actual, expected)) if a != b)
            raise AssertionError(f'{name} journal image first differs at {mismatch:#x}')
    assert image_test['Fat32'](boot.read_bytes()).read('/REPLAY.BIN') == replayed



def check(art, bin_dir):
    modern = fixture()
    legacy = fixture(checksum_version=0)
    v1 = fixture(checksum_version=1)
    async_tail = fixture(damage='tail-data', asynchronous=True)
    cases = (
        ('checksummed', (
            ('damaged', [fixture(damage='commit'), fixture(damage='data'),
                         fixture(damage='journal-target')], '', False),
            ('readonly', [modern], '', True),
            ('modern', [modern, fixture(checksum_version=2)], 'disable-legacy=on', False),
        ), modern),
        ('legacy', (
            ('legacy', [legacy, fixture(empty=True)], 'disable-modern=on', False),
        ), legacy),
        ('usb', (
            ('usb', [v1, fixture(checksum_version=1, damage='data'), modern], 'usb', False),
        ), v1),
        ('async', (
            ('bad-async', [fixture(damage='data', asynchronous=True),
                           fixture(asynchronous=True, checksum_version=0)], '', False),
            ('async', [async_tail,
                       fixture(asynchronous=True, checksum_version=1, damage='tail-commit'),
                       fixture(damage='partial-commit')], 'disable-legacy=on', False),
        ), async_tail),
    )
    with ThreadPoolExecutor(max_workers=2) as pool:
        jobs = [pool.submit(check_case, art / name, bin_dir, media, reference)
                for name, media, reference in cases]
        for job in jobs:
            job.result()
    print('EXT JBD2 replay: checksum v1/v2/v3, VirtIO PCI, USB BOT, async and partial commits, ring wrap and refusal passed')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path, nargs='?')
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    if args.art is None:
        with tempfile.TemporaryDirectory(prefix='k64-jbd2-') as directory:
            check(Path(directory), args.bin_dir.resolve())
    else:
        check(args.art.resolve(), args.bin_dir.resolve())
