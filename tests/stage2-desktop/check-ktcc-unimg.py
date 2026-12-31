#!/usr/bin/env python3
"""Build original UnImg on K64, then compare FAT12 extraction on a FAT32 volume."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
SDK = suite['SDK']
SOURCE = SDK+'UNIMG/'
RECIPE = SDK+'BUILD/UNIMG.RSP'
APP = '/SYS/UNIMG'
CONSOLE = SDK+'LIB/LIBCONSOLE.A'
LONG = 'Long source file.c'
PARTIAL = bytes(range(256))*4 + b'fragmented\0payload'
EXACT = bytes(reversed(range(256)))*4
ONE = b'int main(void) { return 42; }\n'


def floppy(problem=None):
    # Standard 1.44 MiB volume, two FATs. Also test a short root table
    # that needs padding to a sector boundary before the first cluster.
    raw = bytearray(2880*512)
    raw[0:11] = b'\xeb\x3c\x90KOLIBRI '
    roots = 17 if problem == 'partial-root' else 224
    struct.pack_into('<HBHBHHBHHH', raw, 11, 512, 1, 1, 2, roots, 2880, 0xf0, 9, 18, 2)
    raw[510:512] = b'\x55\xaa'
    root = 19*512
    first = root + ((roots+15)//16)*512

    def cluster(n):
        return first + (n-2)*512

    for sector in (1, 10):
        fat = [(0, 0xff0), (1, 4095), (2, 4095), (3, 700), (700, 4095),
               (4, 1181), (1181, 4 if problem == 'cycle' else 7),
               (7, 4095), (8, 4095)]
        for n, link in fat:
            off = sector*512 + n*3//2
            shift = (n&1)*4
            old, = struct.unpack_from('<H', raw, off)
            struct.pack_into('<H', raw, off, (old & ~(4095<<shift)) | (link<<shift))

    def entry(off, alias, attr=32, head=0, size=0):
        struct.pack_into('<11sB14xHI', raw, off, alias.ljust(11), attr, head, size)

    entry(root, b'KOLIBRI', 8)
    entry(root+32, b'EMPTY   TXT')
    entry(root+64, b'SRC', 16, 2)
    entry(root+96, b'EXACT   BIN', 32, 3, len(EXACT))
    entry(root+128, b'\xe5EL     BIN', 32, 3, len(EXACT))
    if problem == 'shared':
        entry(root+160, b'OTHER   BIN', 32, 7, 1)
    sub = cluster(2)
    entry(sub, b'.', 16, 2)
    entry(sub+32, b'..', 16)
    entry(sub+64, b'MAIN    C  ', 32, 8, len(ONE))
    alias = b'LONGSO~1C  '
    checksum = 0
    for ch in alias:
        checksum = (((checksum&1)<<7)+(checksum>>1)+ch)&255
    name = '../invalid path.c' if problem == 'name' else LONG
    text = (name+'\0').encode('utf-16le').ljust(52, b'\xff')
    for off, seq in ((sub+96, 0x42), (sub+128, 1)):
        part = text[26*((seq&63)-1):][:26]
        struct.pack_into('<B10sBBB12sH4s', raw, off, seq, part[:10], 15, 0,
                         checksum, part[10:22], 0, part[22:])
    entry(sub+160, alias, 32, 4, len(PARTIAL))
    for numbers, content in (((3, 700), EXACT), ((4, 1181, 7), PARTIAL), ((8,), ONE)):
        for i, number in enumerate(numbers):
            chunk = content[i*512:(i+1)*512]
            off = cluster(number)
            raw[off:off+len(chunk)] = chunk
    return bytes(raw[:1024] if problem == 'truncated' else raw)


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    files = {name.upper(): data for name, data in files.items()}
    extra = {key: files[key] for key in (APP, SOURCE+'FAT12.C', SOURCE+'K64.C', CONSOLE, RECIPE)}
    assert Path(extra[SOURCE+'FAT12.C']).read_bytes() == (ROOT/'user/unimg/upstream/fat12.c').read_bytes()
    inputs = {'/Sample Disk.img': floppy(), '/pad.img': floppy('partial-root'),
              '/blocked/EMPTY.TXT': b'keep this existing file'}
    for problem in ('cycle', 'shared', 'name', 'truncated'):
        inputs['/'+problem+'.img'] = floppy(problem)
    for i, (key, data) in enumerate(inputs.items()):
        path = work/f'input{i}'
        path.write_bytes(data)
        extra[key] = path

    commands = [
        ('@'+RECIPE.lower()+' -MD -o /unpack', 0, b'TCC: /unpack'),
        ('!/unpack', 1, b'Usage:'),
        ('!/unpack "/Sample Disk.img" "/New folder/sub" -e', 0, b'DONE!'),
        ('!/unpack /pad.img /padded', 0, b'DONE!'),
        ('!'+APP+' "/Sample Disk.img" /native', 0, b'Unpacked to /native'),
        # Compile the extracted program where the default output actually lives.
        ('!/unpack pad.img', 0, b'Extracting /tmp0/1/pad.img/SRC/MAIN.C'),
        ('-run /tmp0/1/pad.img/src/main.c', 42, b''),
        ('!/unpack /pad.img /blocked -e', 1, b'Cannot write file'),
        ('!/unpack /missing.img /missing', 1, b'Error in Fat12:'),
        ('!/unpack /cycle.img /cycle -e', 1, b'Invalid or shared cluster'),
        ('!/unpack /shared.img /shared', 1, b'Invalid or shared cluster'),
        ('!/unpack /name.img /badname', 1, b'Invalid long name'),
        ('!/unpack /truncated.img /short', 1, b'Invalid boot sector'),
        ('!'+APP+' /cycle.img /loop', 1, b'Invalid or shared cluster'),
    ]
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _, _ in commands], memory=256)
    for (cmd, code, marker), (status, output) in zip(commands, results, strict=True):
        assert status == code and marker in output, (cmd, status, output[-500:])
    assert b'Root directory: 9728' in results[2][1] and b'Data region: 16896' in results[2][1]
    assert b'\x1b[3;2z' in results[2][1] and b'\x1b[3;1z' in results[3][1]
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    app = fs.read('/unpack')
    assert app.startswith(b'K64APP01') and app != fs.read(APP)
    deps = fs.read('/unpack.d').upper()
    for key in (CONSOLE, SOURCE+'K64.C', SOURCE+'FAT12.C'):
        assert key.encode() in deps, (key, deps)
    print('PASS guest KTCC @unimg.rsp, original FAT12.C, console library and -e,', len(app), 'bytes')
    for directory in ('/New folder/sub', '/padded', '/native'):
        assert {item.name.upper() for item in fs.readdir(directory)} == {'SRC', 'EMPTY.TXT', 'EXACT.BIN'}
        assert fs.read(directory+'/src/main.c') == ONE
        assert fs.read(directory+'/src/'+LONG) == PARTIAL
        assert fs.read(directory+'/exact.bin') == EXACT
        assert fs.read(directory+'/empty.txt') == b''
    print('PASS 1.44 MiB FAT12, native /SYS/UNIMG, fragmented chains, exact and empty sizes, LFN')
    assert not {item.name.lower() for item in fs.root()} & {'missing','cycle','shared','badname','short','loop'}
    assert all(fs.read(key) == data for key, data in inputs.items())
    print('PASS default /tmp0/1 output executes via -run, read-only output preserved')
    print('PASS missing, truncated and invalid images rejected before extraction')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-unimg.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
