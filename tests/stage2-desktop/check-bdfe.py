#!/usr/bin/env python3
"""Verify native 70.1, 70.5 and 70.6 BDFE records and Files properties."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))


def timestamp(value, odd=0):
    if not value >> 16:
        return bytes(8)
    return struct.pack('<BBBxBBH', (value & 31)*2 + odd, (value >> 5) & 63,
                       (value >> 11) & 31, (value >> 16) & 31,
                       (value >> 21) & 15, 1980 + (value >> 25))


def record(entry, encoding):
    if encoding < 2:
        name = b''.join(ch.encode('cp866', 'replace') if ch == '?' else
                        ch.encode('cp866', 'replace').replace(b'?', b'_') for ch in entry.name)
    else:
        name = entry.name.encode('utf-16le' if encoding == 2 else 'utf-8')
    return (struct.pack('<II', entry.attr, encoding) +
            timestamp(entry.created, entry.name == 'A.TXT') +
            timestamp(entry.accessed << 16) + timestamp(entry.modified) +
            struct.pack('<Q', entry.size) + name.ljust(264 if encoding < 2 else 520, b'\0'))


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'probe.bin'
    files = work / 'files.bin'
    for source, target in ((HERE / 'bdfe-probe.asm', probe), (ROOT / 'user/files/files.asm', files)):
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", source, target],
                       env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    sample = work / 'sample.bin'
    sample.write_bytes(bytes(range(251))*4)
    manifest = {'/PROGRAMS/RUN.BIN': probe, '/PROGRAMS/FILES.BIN': files,
                '/UI.TXT': sample, '/LONG/'+'雪'*255: sample}
    for name in ('A.TXT', 'Тест.txt', 'Внедрение.bin', '文😀.txt', 'README', 'FOLDER/B.TXT'):
        manifest['/LIST/'+name] = sample
    raw = bytearray(builder['build_image'](manifest=manifest)[0])
    initial = FAT['Fat32'](raw, long_names=True)
    offset = initial.cluster_off(initial.resolve('/LIST').cluster) + 64
    assert raw[offset:offset+11] == b'A       TXT'
    date = ((2026 - 1980) << 9) | (12 << 5) | 17
    struct.pack_into('<BHHH', raw, offset+13, 150, (23 << 11) | (59 << 5) | 29, date, date+1)
    struct.pack_into('<HH', raw, offset+22, (12 << 11) | (15 << 5) | 11, date+2)
    entry = offset
    ui_entry = raw.index(b'UI      TXT')
    raw[ui_entry+13:ui_entry+20] = raw[entry+13:entry+20]
    initial = FAT['Fat32'](raw, long_names=True)
    disk = work / 'test.img'
    disk.write_bytes(raw)
    # A second real disk separates the partition's size from the whole disk.
    label = 'Тест'
    lba = 2048
    partition = bytearray(builder['build_image'](manifest={}, hidden_sectors=lba)[0])
    for sector in (0, 6):
        offset = 512*sector+71
        partition[offset:offset+11] = label.encode('cp866').ljust(11)
    prefix = bytearray(512*lba)
    prefix[510:512] = b'\x55\xaa'
    struct.pack_into('<B3xB3xII', prefix, 446, 0, 0x0c, lba, len(partition)//512)
    data_disk = work / 'media.img'
    data_disk.write_bytes(prefix + partition)
    guest = work / 'guest'
    serial = guest / 'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'

    def done(_):
        try:
            status = FAT['Fat32'](disk.read_bytes()).read('/RESULT.TXT')
        except FAT['Fat32Error']:
            return False
        stage, result, count = struct.unpack('<cqq', status)
        if stage != b'0':
            raise ValueError(f'BDFE probe failed at stage {stage!r}, RAX={result}, RDX={count}')
        return True

    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2,
                       devices=('virtio-blk-pci,drive=desktop', 'ide-hd,bus=ide.0,unit=1,drive=data'),
                       drives=(drive, f'if=none,id=data,format=raw,file={data_disk}')):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = Desktop(guest)
        ui.key('meta_l-r')
        HW['wait_frame'](guest, 'bdfe', done)
        ui.launch_files()
        HW['text'](guest, 'root', 204, 232, '0:/', 'ade8f4', '182532')
        names = [item.name for item in FAT['Fat32'](disk.read_bytes()).root()]
        index = names.index('UI.TXT')
        for _ in range(index//11):
            ui.key('right')
        for _ in range(index%11):
            ui.key('down')
        ui.key('f10')
        HW['text'](guest, 'size', 344, 432, '1004', 'acbccd', '182532')
        HW['text'](guest, 'odd-second', 344, 372, '2026-12-17 23:59:59', 'acbccd', '182532')
        ui.key('r')
        ui.key('esc')
        ui.key('f10')
        HW['text'](guest, 'reopened', 204, 232, '0:/UI.TXT', 'ade8f4', '182532')
        assert disk.read_bytes()[ui_entry+11] == raw[ui_entry+11]
        ui.key('r')
        ui.key('ret')
        HW['wait_frame'](guest, 'saved', lambda _: disk.read_bytes()[ui_entry+11] ==
                         (raw[ui_entry+11] ^ 1))
    final = disk.read_bytes()
    assert final[ui_entry+12:ui_entry+32] == raw[ui_entry+12:ui_entry+32]
    disk_result = FAT['Fat32'](final)
    updated = disk_result.resolve('/LIST/A.TXT')
    assert updated.attr == 0x27 and disk_result.read('/LIST/A.TXT') == sample.read_bytes()
    assert final[entry+13] == 100
    assert timestamp(updated.created, 1) == struct.pack('<BBBxBBH', 59, 58, 23, 29, 2, 2024)
    assert timestamp(updated.accessed << 16) == struct.pack('<BBBxBBH', 0, 0, 0, 1, 3, 2024)
    assert timestamp(updated.modified) == struct.pack('<BBBxBBH', 16, 15, 12, 2, 3, 2024)
    assert disk_result.resolve('/LIST/FOLDER').attr == 0x30
    for name, encoding, first, count in [('UTF8', 3, 0, 6), ('UTF16', 2, 0, 6),
                                         ('OEM', 1, 0, 6), ('MIDDLE', 0, 2, 3),
                                         ('QUERY', 3, 4, 0), ('PAST', 2, 9, 0),
                                         ('LARGE', 2, 0, 1)]:
        directory = '/LONG' if name == 'LARGE' else '/LIST'
        entries = [item for item in initial.readdir(directory) if item.name not in ('.', '..')]
        expected = struct.pack('<III20x', 1, count, len(entries))
        expected += b''.join(record(e, encoding) for e in entries[first:first+count])
        got = disk_result.read(f'/{name}.BIN')
        if got != expected:
            pos = next((i for i, a in enumerate(zip(got, expected)) if a[0] != a[1]), len(got))
            raise ValueError(f'{name} differs at byte {pos}, got {got[pos:pos+16]!r}, '
                             f'expected {expected[pos:pos+16]!r}')
    # The original namespace adds navigation entries before the same
    # native records. Check complete pages, including all reserved bytes.
    def special(name, encoding):
        codec = ('cp866', 'cp866', 'utf-16le', 'utf-8')[encoding]
        return struct.pack('<II32x', 16, encoding) + name.encode(codec).ljust(
            264 if encoding < 2 else 520, b'\0')

    def page(total, *records):
        return struct.pack('<III20x', 1, len(records), total) + b''.join(records)

    devices = disk_result.read('/DEVICES.BIN')
    assert devices in (page(2, special('vblk0', 3), special('hd1', 3)),
                       page(2, special('hd1', 3), special('vblk0', 3)))
    assert disk_result.read('/PARTS.BIN') == page(1, special('1', 1))
    roots = FAT['Fat32'](partition, long_names=True).root()
    assert disk_result.read('/VOLROOT.BIN') == page(2, *(record(e, 3) for e in roots))
    listed = [e for e in initial.readdir('/LIST') if e.name not in ('.', '..')]
    assert disk_result.read('/DOTS.BIN') == page(
        8, special('.', 3), special('..', 3), *(record(e, 3) for e in listed))
    assert disk_result.read('/PARENT.BIN') == page(8, special('..', 2), record(listed[0], 2))
    assert disk_result.read('/COUNT.BIN') == page(3)
    assert disk_result.read('/FIRST.BIN') == page(8, record(listed[0], 1))
    expected = record(initial.resolve('/LIST/A.TXT'), 0)[:40]
    expected += record(initial.resolve('/LIST/FOLDER'), 0)[:40]
    device = struct.pack('<I28xQ', 16, data_disk.stat().st_size)
    expected += device
    for code, charset in enumerate((None, 'cp866', 'utf-16le', 'utf-8')):
        expected += struct.pack('<II24xQ', 8, code, len(partition))
        if charset:
            expected += (label+'\0').encode(charset)
    expected += device
    assert disk_result.read('/INFO.BIN') == expected
    print('PASS: 70.1/70.5/70.6 BDFE records, legacy namespace, paging, Files properties, disk size and labels')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-bdfe.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
