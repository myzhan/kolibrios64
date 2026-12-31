#!/usr/bin/env python3
"""Compile the Kolibri port of UnZip 6.0 inside K64 and cross-check its CLI."""
import argparse
from io import BytesIO
from pathlib import Path
import random
import runpy
import struct
import tempfile
from zipfile import ZIP_DEFLATED, ZIP_STORED, ZipFile, ZipInfo

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
SDK = suite['SDK']
PROJECT = SDK+'UNZIP60/'
RECIPE = SDK+'BUILD/UNZIP60.RSP'
MINIZIP = '/KOLIBRIOS/UTILS/MINIZIP/MINIZIP'
DATE = (2040, 2, 29, 13, 57, 48)
FAT_DATE = ((2040-1980)<<25) | (2<<21) | (29<<16) | (13<<11) | (57<<5) | 24


def archive(entries, *, zip64=False):
    stream = BytesIO()
    with ZipFile(stream, 'w') as z:
        for name, (content, method) in entries.items():
            info = ZipInfo(name, DATE)
            info.compress_type = method
            with z.open(info, 'w', force_zip64=zip64) as dst:
                dst.write(content)
        if not zip64:
            z.comment = b'K64 archive'
    raw = stream.getvalue()
    if zip64:
        # force_zip64 writes the extended local header. Also require the
        # reader to follow a real Zip64 EOCD locator on this small volume.
        offset = len(raw)-22
        magic, _, _, n, count, size, pos, comment = struct.unpack_from('<I4H2IH', raw, offset)
        assert (magic, n, comment) == (0x06054b50, count, 0)
        raw = (raw[:offset] + struct.pack('<IQ2H2I4Q', 0x06064b50, 44, 45, 45, 0, 0, n, n, size, pos)
               + struct.pack('<IIQI', 0x07064b50, 0, offset, 1)
               + struct.pack('<I4H2IH', magic, 0, 0, 65535, 65535, 0xffffffff, 0xffffffff, 0))
    with ZipFile(BytesIO(raw)) as z:
        assert {name: z.read(name) for name in z.namelist()} == {k: v[0] for k, v in entries.items()}
    return raw


def check(work, bin_dir):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    files = {p.upper(): v for p, v in manifest.items()}
    extra = {p: files[p] for p in (MINIZIP, RECIPE, PROJECT+'LICENSE')}
    project = ROOT/'user/unzip60'
    sources = {}
    for base in ('upstream', 'k64'):
        for path in (project/base).rglob('*.[ch]'):
            name = path.relative_to(project/base if base == 'upstream' else project)
            key = PROJECT+str(name).upper()
            sources[key] = files[key]
            assert Path(files[key]).read_bytes() == path.read_bytes(), key
    assert sum(p.endswith('.C') for p in sources) == 16 and len(sources) == 33
    extra.update(sources)
    blob = random.Random(1412).randbytes(75123)
    text = b'From Python\nAnother line\n'
    entries = {
        'readme.txt': (text, ZIP_STORED),
        'src/deep/data.bin': (blob, ZIP_DEFLATED),
        'src/long name.dat': ((bytes(range(256))+b'\x00')*580, ZIP_DEFLATED),
        'src/目录/示例.txt': ('文本\n'.encode(), ZIP_DEFLATED),
        'empty.txt': (b'', ZIP_STORED),
    }
    raw = archive(entries)
    bad = raw.replace(text, b'X'+text[1:], 1)
    inputs = {
        '/demo.zip': raw, '/bad.zip': bad, '/invalid.zip': b'not a ZIP',
        '/large.zip': archive({'extended.bin': (blob, ZIP_DEFLATED)}, zip64=True),
        '/next.zip': archive({'readme.txt': (b'replaced', ZIP_DEFLATED)}),
        '/data.bin': blob, '/note.txt': text,
    }
    for i, (name, content) in enumerate(inputs.items()):
        path = work/f'file{i}'
        path.write_bytes(content)
        extra[name] = path

    cases = [
        ('@'+RECIPE.lower()+' -MD -o /uz', 0, b'TCC: /uz'),
        ('!/uz -v', 0, b'KolibriOS64 x86-64 port'),
        ('!/uz -l /demo', 0, b'src/deep/data.bin'),
        ('!/uz -Z1 /demo.zip', 0, b'empty.txt'),
        ('!/uz -z /demo.zip', 0, b'K64 archive'),
        ('!/uz -t /demo.zip', 0, b'No errors detected'),
        ('!/uz -p /demo.zip readme.txt', 0, text),
        ('!/uz /demo.zip -d /out', 0, b'data.bin'),
        ('!/uz -j /demo.zip *.dat -d /flat', 0, b'long_name.dat'),
        ('!/uz /demo.zip -d /only -x src/*', 0, b'readme.txt'),
        ('!/uz -aa /demo.zip readme.txt -d /dos', 0, b'readme.txt'),
        ('!/uz -n /next.zip -d /only', 0, b'Archive:'),
        ('!/uz -o /next.zip -d /dos', 0, b'readme.txt'),
        ('!/uz -aa /demo.zip readme.txt -d /translated', 0, b'readme.txt'),
        ('!/uz -C /demo.zip README.TXT -d /caseless', 0, b'readme.txt'),
        ('!/uz -t /large.zip', 0, b'No errors detected'),
        ('!/uz /large.zip -d /big', 0, b'extended.bin'),
        ('!'+MINIZIP+' -o9 /native.zip /data.bin /note.txt', 0, b'archive written.'),
        ('!/uz /native.zip -d /native', 0, b'note.txt'),
        ('!/uz -t /bad.zip', 2, b'bad CRC'),
        ('!/uz /demo.zip no-such-file', 11, b'not matched'),
        ('!/uz -t /invalid.zip', 9, b'cannot find zipfile directory'),
        ('!/uz /absent.zip', 9, b'cannot find'),
    ]
    results = suite['run_batch'](work, bin_dir, extra, [item[0] for item in cases], memory=256)
    for (cmd, code, marker), (status, output) in zip(cases, results, strict=True):
        assert status == code and marker in output, (cmd, status, output[-850:])
        if cmd == '!/uz -v':
            assert b'UnZip 6.00' in output and b'ZIP64_SUPPORT' in output, output
        if cmd in ('!/uz -l /demo', '!/uz -t /demo.zip'):
            assert all(name.encode() in output for name in entries), output
        if cmd == '!/uz -l /demo':
            assert b'02-29-2040 13:57' in output
        if cmd == '!/uz -Z1 /demo.zip':
            assert output.splitlines() == [name.encode() for name in entries], output
        if cmd == '!/uz -p /demo.zip readme.txt':
            assert output == text, output

    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    image = fs.read('/uz')
    assert image.startswith(b'K64APP01')
    deps = fs.read('/uz.d').upper()
    for name in (RECIPE, *sources):
        assert name.encode() in deps, name
    print('PASS guest KTCC @unzip60.rsp, 15 original C modules including kolibri/kos32.c,', len(image), 'bytes')
    for name, (data, _) in entries.items():
        # kolibri/kos32.c maps spaces to underscores on extraction only.
        path = '/out/'+name.replace(' ', '_')
        assert fs.read(path) == data, name
        assert fs.resolve(path).modified == FAT_DATE, (path, hex(fs.resolve(path).modified))
    assert fs.read('/flat/long_name.dat') == entries['src/long name.dat'][0]
    assert {item.name.lower() for item in fs.readdir('/only')} == {'empty.txt', 'readme.txt'}
    assert fs.read('/only/readme.txt') == fs.read('/caseless/readme.txt') == text
    assert fs.read('/dos/readme.txt') == b'replaced'
    assert fs.read('/translated/readme.txt') == text.replace(b'\n', b'\r\n')
    assert fs.read('/big/extended.bin') == fs.read('/native/data.bin') == blob
    assert fs.read('/native/note.txt') == text
    for name, data in inputs.items():
        assert fs.read(name) == data, name
    print('PASS list, ZipInfo, comments, integrity, stdout, stored/deflate, Zip64 EOCD and MiniZip')
    print('PASS UTF-8 directories, spaces, empty file, 2040 timestamp, filters, overwrite, text mode and errors')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-unzip60.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
