#!/usr/bin/env python3
"""Compile FunZip with KTCC and guest-built TinyCC and check binary filter I/O."""
import argparse
import gzip
from io import BytesIO
from pathlib import Path
import runpy
import struct
import tempfile
from zipfile import ZIP_DEFLATED, ZIP_STORED, ZipFile, ZipInfo

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
UZ, BUILD = SDK+'UNZIP60/', SDK+'BUILD/'
RECIPE = BUILD+'FUNZIP.RSP'
REFERENCE = suite['REFERENCE'].parents[1]/'fs/unzip60'
UNITS = ('funzip.c', 'crc32.c', 'globals.c', 'inflate.c')
WARNING = b'funzip warning: zipfile has more than one entry--rest ignored\n'


class Pipe(BytesIO):
    def seek(self, *args):
        raise OSError('unseekable')


def archive(content, mode=ZIP_DEFLATED, *, stream=False, second=False):
    dest = Pipe() if stream else BytesIO()
    with ZipFile(dest, 'w') as z:
        entry = ZipInfo('input/data.bin')
        entry.extra = b'K6\x04\x00test'
        z.writestr(entry, content, compress_type=mode)
        if second:
            z.writestr('ignored.txt', b'not the first member')
    raw = dest.getvalue()
    if stream:
        assert raw[6]&8 and b'PK\x07\x08' in raw
    return raw


def fixtures(require):
    binary = bytes(range(256))*37 + b'\x00\xff\r\nend\x1a'
    large = binary*15
    gz = gzip.compress(binary, mtime=0)
    # GZIP FEXTRA, FNAME and FCOMMENT (no optional header CRC).
    gz = gz[:3]+b'\x1c'+gz[4:10]+b'\x04\x00K6\x00\x00data.bin\x00K64\x00'+gz[10:]
    assert gzip.decompress(gz)==binary
    stock = REFERENCE/'testmake.zip'
    if require or stock.is_file():
        multi = stock.read_bytes()
        with ZipFile(BytesIO(multi)) as z:
            assert z.namelist()==['notes', 'testmake.zipinfo']
            first = z.read('notes')
    else:
        first = b'first member\n'
        multi = archive(first, second=True)
    badcrc = bytearray(gzip.compress(large, mtime=0))
    badcrc[-8] ^= 1
    stored = archive(binary, ZIP_STORED)
    size = 30 + sum(struct.unpack_from('<HH', stored, 26))
    files = {
        'stored.zip': stored, 'normal.zip': archive(binary), 'stream.zip': archive(binary, stream=True),
        'flags.gz': gz, 'empty.gz': gzip.compress(b'', mtime=0),
        'large.gz': gzip.compress(large, mtime=0), 'large.zip': archive(large, ZIP_STORED),
        'multi.zip': multi, 'bad.gz': badcrc, 'short.zip': stored[:size+19],
        'wrong.gz': gz[:-4]+struct.pack('<I',len(binary)+1),
        'bad.zip': b'not an archive', 'keep': b'preserve this file',
    }
    return files, binary, large, first


def check(work, bin_dir, require=False):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: file for p,file in manifest.items() if p.startswith((UZ,SDK+'TINYCC/')) or
             p in (RECIPE, BUILD+'TINYCC.RSP', SDK+'LIB/LIBC.A')}
    project = ROOT/'user/unzip60'
    for unit in UNITS:
        packaged = Path(extra[UZ+unit.upper()]).read_bytes()
        source = project/'funzip' if unit=='funzip.c' else project
        assert packaged==(source/'upstream'/unit).read_bytes(), unit
        if require or (REFERENCE/unit).is_file():
            assert packaged==(REFERENCE/unit).read_bytes(), unit
    recipe = Path(extra[RECIPE]).read_text().splitlines()
    assert '-Werror' in recipe and '-DFUNZIP' in recipe and '-DNO_CRYPT' in recipe
    files, binary, large, first = fixtures(require)
    for name, data in files.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path

    cases = []
    def add(command, status=0, output=None, stream=b''):
        cases.append((command, status, output, stream))

    add('@'+BUILD.lower()+'tinycc.rsp -o /cc')
    for tool, prefix in [('kc',''), ('tc','!/cc ')]:
        add(prefix+'@'+RECIPE.lower()+' -MD -o /'+tool)
        cmd = '!/'+tool+' '
        add(cmd.rstrip(), 3)
        for path in ('stored.zip', 'normal.zip', 'stream.zip', 'flags.gz'):
            add(cmd+'/'+path, 0, binary)
        add(cmd+'/empty.gz', 0, b'')
        add(cmd+'-', 0, binary, files['flags.gz'])
        add(cmd+'-', 0, binary, files['stream.zip'])
        add(cmd+'/multi.zip', 0, first+WARNING)
        add(cmd+'-o /'+tool+'.first /multi.zip', 0, WARNING)
        add(cmd+'-o /'+tool+'.raw /large.zip', 0, b'')
        add(cmd+'-o /'+tool+'.out /large.gz', 0, b'')
        add(cmd+'-o /keep /normal.zip', 9, b'funzip error: cannot create new output file\n')
        add(cmd+'-o /'+tool+'.bad /bad.gz', 4, b'funzip error: invalid compressed data--crc error\n')
        add(cmd+'-o /'+tool+'.len /wrong.gz', 4, b'funzip error: invalid compressed data--length error\n')
        add(cmd+'/short.zip', 3, b'funzip error: input ended prematurely\n')
        add(cmd+'/bad.zip', 3, b'funzip error: input not a zip or gzip file\n')
        add(cmd+'/absent', 2, b'funzip error: cannot find input file\n')

    results = suite['run_batch'](work, bin_dir, extra, [c[0] for c in cases], memory=256,
                                 stdin=[c[3] for c in cases])
    for (cmd, status, expected, _), (rc, log) in zip(cases, results, strict=True):
        assert rc==status, (cmd, rc, log[-400:])
        if expected is not None:
            assert log==expected, (cmd, len(log), len(expected), log[-100:])
        elif status==3:
            assert b'KolibriOS64 x86-64 port' in log and b'3.95' in log and b'usage:' in log
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    entries = {f.name.lower() for f in fs.readdir('/')}
    for tool, label in [('kc','KTCC'), ('tc','TinyCC')]:
        assert fs.read('/'+tool).startswith(b'K64APP01')
        deps = set(fs.read('/'+tool+'.d').upper().split())
        for name in (*UNITS, 'k64/filter.c', 'kolibri/config.h', 'inflate.h', 'crc32.h'):
            assert (UZ+name.upper()).encode() in deps, (tool, name, deps)
        assert fs.read('/'+tool+'.first')==first
        assert fs.read('/'+tool+'.out')==fs.read('/'+tool+'.raw')==large
        assert not {tool+'.bad', tool+'.len'} & entries
        print('PASS', label, 'FunZip stdout, stdin, ZIP stored, Deflate and descriptor, GZIP flags,',
              len(large), 'byte output, CRC and length errors')
    assert all(fs.read('/'+name)==value for name, value in files.items())
    print('PASS first member, separate warnings, exclusive creation, failure cleanup and input preservation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-funzip.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve(),args.require_upstream)
