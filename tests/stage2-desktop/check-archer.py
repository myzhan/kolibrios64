#!/usr/bin/env python3
"""@RCHER archive selection, raw offsets, checksums and PNG display."""
import argparse
import gzip
from io import BytesIO
from pathlib import Path
import runpy
import struct
import tarfile
import tempfile
import zipfile
import zlib

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
SETUP = runpy.run_path(str(HERE/'check-setup.py'))
SESSION = runpy.run_path(str(HERE/'check-ktcc.py'))
ROOT = SETUP['ROOT']


def png():
    def chunk(tag, data):
        return struct.pack('>I', len(data))+tag+data+struct.pack('>I', zlib.crc32(tag+data))
    header = struct.pack('>IIBBBBB', 128, 64, 8, 2, 0, 0, 0)
    data = (b'\0'+bytes.fromhex('4a19f2')*128)*64
    return (b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR', header)
            +chunk(b'IDAT', zlib.compress(data))+chunk(b'IEND', b''))


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    # Omit TinyPad to observe automatic exit after publication.
    manifest = {p: files[p] for p in ('/PROGRAMS/ARCHER.BIN', '/PROGRAMS/RUN.BIN')}
    archive = BytesIO()
    second = bytes(range(256))*64+b'PK\x05\x06'
    with zipfile.ZipFile(archive, 'w') as z:
        z.writestr('first', b'stored')
        z.writestr('second', second, zipfile.ZIP_DEFLATED)
    tar = BytesIO()
    with tarfile.open(fileobj=tar, mode='w') as t:
        for name, data in [('first', b'plain tar'), ('second', b'tar in gzip')]:
            entry = tarfile.TarInfo(name)
            entry.size = len(data)
            t.addfile(entry, BytesIO(data))
    plain = b'more than one window'*5000
    raw = zlib.compressobj(wbits=-15, strategy=zlib.Z_FIXED)
    bad = bytearray(gzip.compress(b'never publish'))
    bad[-8] ^= 1
    for name, data in [('z', b'SFX'+archive.getvalue()), ('t', tar.getvalue()),
                       ('g', gzip.compress(tar.getvalue())), ('a', gzip.compress(plain)),
                       ('r', b'offset'+raw.compress(b'raw deflate')+raw.flush()),
                       ('b', bad), ('p', png())]:
        path = work/name
        path.write_bytes(data)
        manifest['/'+name.upper()] = path
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    with SETUP['machine'](art, bin_dir, disk):
        ui, run, _, _ = SESSION['compiler_session'](art, disk)

        def matches(expected):
            try:
                return SETUP['FAT'](disk.read_bytes(), long_names=True).read('/OUT.TXT') == expected
            except (AssertionError, KeyError, FileNotFoundError):
                return False

        for arg, expected in [('/z', b'stored'), ('N000001/z', second), ('/t', b'plain tar'),
                              ('N000001/g', b'tar in gzip'), ('/a', plain),
                              ('RQ000006/r', b'raw deflate')]:
            run('archer '+arg)
            ui.wait('extract '+arg, lambda _: matches(expected), timeout=12)
        run('archer s/b')
        ui.wait('bad CRC', lambda rgb: bytes.fromhex('993333')*15 in rgb)
        assert matches(b'raw deflate')
        ui.key('esc')
        run('archer /p')
        ui.wait('PNG', lambda rgb: bytes.fromhex('4a19f2')*128 in rgb)
        ui.key('esc')
    print('PASS @RCHER ZIP/SFX, TAR, GZIP, TGZ, raw DEFLATE, CRC rejection and PNG')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-archer.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
