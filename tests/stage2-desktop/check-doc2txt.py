#!/usr/bin/env python3
"""Exercise the dynamically loaded WWORD.K64 library and Word 97/2000 text extraction."""
import argparse
import struct
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']


def document(mini):
    # A fragmented WordDocument and two character runs. The UTF-16 run
    # straddles two sectors, while a compressed Russian run lives earlier.
    data = bytearray(512*(13 if mini else 19))
    end = 0xfffffffe
    data[:8] = bytes.fromhex('D0CF11E0A1B11AE1')
    struct.pack_into('<HHHHH', data, 24, 0x3e, 3, 0xfffe, 9, 6)
    struct.pack_into('<9I', data, 40, 0, 1, 1, 0, 4096, 10 if mini else end, int(mini), end, 0)
    struct.pack_into('<109I', data, 76, 0, *([0xffffffff]*108))
    fat = [0xfffffffd, end] + [0xffffffff]*126
    ids = [2, 4, 8, 3, 7, 5, 6, 9]
    for i, j in zip(ids, ids[1:]+[end]):
        fat[i] = j
    fat[10:18] = [end, end] + [0xffffffff]*6 if mini else list(range(11,18))+[end]
    struct.pack_into('<128I', data, 512, *fat)

    def entry(index, name, start, size, child=0xffffffff, right=0xffffffff):
        pos = 1024+128*index
        encoded = (name+'\0').encode('utf-16le')
        data[pos:pos+len(encoded)] = encoded
        struct.pack_into('<HBBIII', data, pos+64, len(encoded), 2 if index else 5, 1, 0xffffffff, right, child)
        struct.pack_into('<IQ', data, pos+116, start, size)

    entry(0, 'Root Entry', 11 if mini else end, 256 if mini else 0, child=3)
    # A stale entry, never reachable through the root, must be ignored.
    entry(1, 'WordDocument', end, 4096)
    entry(3, 'WordDocument', ids[0], 4096, right=2)
    entry(2, '1Table', 0 if mini else 10, 128 if mini else 4096)
    first = 'A𐀀Ёж\r'.encode('utf-16le')
    last = 'Привет'.encode('cp1251')
    word = bytearray(4096)
    struct.pack_into('<HH', word, 0, 0xa5ec, 0xc1)
    struct.pack_into('<H', word, 6, 0x419)
    struct.pack_into('<H', word, 10, 0x200)
    n = len(first)//2
    struct.pack_into('<I', word, 0x4c, n+len(last))
    word[1532:1532+len(first)] = first
    word[1024:1024+len(last)] = last
    table = (b'\x01\x02\0xx\x02'+struct.pack('<4I', 28, 0, n, n+len(last))
             +struct.pack('<HIHHIH', 0, 1532, 0, 0, 0x40000800, 0))
    off = 60 if mini else 510
    struct.pack_into('<II', word, 0x1a2, off, len(table))
    for i, j in enumerate(ids):
        data[(j+1)*512:(j+2)*512] = word[i*512:(i+1)*512]
    if mini:
        struct.pack_into('<128I', data, 11*512, 1, end, *([0xffffffff]*126))
    pos = (12 if mini else 11)*512+off
    data[pos:pos+len(table)] = table
    return data


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/DOC2TXT.BIN', '/LIB/WWORD.K64', '/PROGRAMS/TERM.BIN')}
    bad = document(True)
    struct.pack_into('<I', bad, 1536+0x1a2, 0xfffffffc)
    raw = bytes(0x600) + 'АзЯё\rEnd\0'.encode('utf-16le')
    cases = {'A': document(True), 'B': document(False), 'C': bad, 'Z': b'keep', 'D': raw}
    for name, data in cases.items():
        path = work / name
        path.write_bytes(data)
        manifest['/' + name] = path
    originals = ROOT.parent / 'kolibrios/programs/media/zsea/Docs'
    manuals = [originals / 'RAW/RAW_format.doc', originals / 'RAW1/raw1.doc']
    if all(p.exists() for p in manuals):
        manifest['/R'], manifest['/S'] = manuals
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def run(args):
            ui.click(32, 754)
            ui.click(100, 699)
            for ch in 'doc2txt ' + args:
                ui.key({' ': 'spc', '/': 'slash', '.': 'dot', '-': 'minus', 'O': 'shift-o'}.get(ch, ch))
            ui.key('ret')

        def line(text):
            glyphs = HW['runtime']['glyph_line'](text, bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))
            width = len(text)*24

            def visible(frame):
                for x, y in ((204, 234), (332, 354), (332, 350)):
                    for i in range(17):
                        at = ((y+16*i)*1024+x)*3
                        if all(frame[at+3072*r:at+3072*r+width] == glyphs[r*width:(r+1)*width]
                               for r in range(16)):
                            return True
                return False
            ui.wait(text, visible)

        def convert(args, output):
            run(args)
            line('Saved /' + output)
            line('[Program exited] Status 0')
            ui.key('esc')

        convert('-u /a /e', 'e')
        convert('/b /f', 'f')
        convert('-r /d /g', 'g')
        run('/c /z')
        line('Cannot read Word document')
        line('[Program exited] Status 1')
        ui.key('esc')
        if '/R' in manifest:
            convert('-u /r /h', 'h')
            convert('-u /s /i', 'i')
    fs = Fat32(disk.read_bytes(), long_names=True)
    result = 'A𐀀Ёж\r\n    Привет'
    assert fs.read('/E') == result.encode(), fs.read('/E')
    assert fs.read('/F') == result.encode('cp866', errors='replace'), fs.read('/F')
    assert fs.read('/G') == 'АзЯё\r\n    End'.encode('cp866')
    assert fs.read('/Z') == b'keep'
    if '/R' in manifest:
        for file in ('/H', '/I'):
            assert fs.read(file).decode().startswith('Спецификация RAW'), fs.read(file)[:64]
    print('PASS WWORD.K64 fragmented WordDocument, mini and regular tables, UTF-8, CP866 and rollback')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-doc2txt-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
