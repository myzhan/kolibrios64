#!/usr/bin/env python3
"""List KolibriOS COFF exports from the original cObj installation path."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
big = runpy.run_path(str(HERE/'check-obj2def-bigobj.py'))
suite, objects = big['suite'], big['objects']
ROOT = suite['ROOT']
SOURCE = suite['REFERENCE'].resolve().parents[2]
COBJ = '/SYS/DEVELOP/COBJ'
OBJCONV = '/KOLIBRIOS/DEVELOP/UTILS/OBJCONV'
FASM = '/SYS/DEVELOP/FASM'
API = b'utf8.count_codepoints\nutf8.count_graphemes\nutf8.is_valid_char\n'
ERROR = b'cObj: invalid COFF library or missing EXPORTS table.\n'


def ordinary():
    # Unsorted DIR32 records, an unrelocated integer value, an optional
    # null initializer, and just one sentinel DWORD followed by name data.
    data = struct.pack('<7I', 28, 0, 34, 42, 28, 123, 0)+b'START\0version\0'
    records = b''.join(struct.pack('<IIH', offset, 0, 6) for offset in (16, 0, 8))
    start = 60+len(data)
    header = struct.pack('<HHIIIHH', 0x14c, 1, 0, start+len(records), 3, 0, 0)
    section = big['SECTION'].pack(b'.flat', 0, 0, len(data), 60, start, 0, 3, 0, 0x60500020)
    symbols = (struct.pack('<8sIhHBB', b'.flat', 0, 1, 0, 3, 1)+bytes(18)
               +struct.pack('<8sIhHBB', b'EXPORTS', 0, 1, 0, 2, 0))
    return header+section+data+records+symbols+struct.pack('<I', 4)


def overflow(data):
    # Additional records after the terminator describe other section
    # contents. The first extended-count record includes itself.
    start, = struct.unpack_from('<I', data, 8)
    pos, = struct.unpack_from('<I', data, 44)
    out = bytearray(data[:pos])
    count = 65536-3
    out.extend(bytes(count*4))
    struct.pack_into('<II', out, 36, len(out)-60, 60)
    struct.pack_into('<I', out, 44, len(out))
    out.extend(struct.pack('<IIH', 65537, 0, 0))
    out.extend(data[pos:start])
    for i in range(count):
        out.extend(struct.pack('<IIH', pos-60+4*i, 0, 6))
    struct.pack_into('<I', out, 8, len(out))
    struct.pack_into('<H', out, 52, 65535)
    struct.pack_into('<I', out, 56, 0x61500020)
    return out+data[start:]


def malformed(data):
    start, = struct.unpack_from('<I', data, 8)
    pos, = struct.unpack_from('<I', data, 44)
    yield data[:17]
    yield data[:-1]
    for off, fmt, value in [
        (8, 'I', 1), (12, 'I', 0xffffffff), (36, 'I', 0xffffffff),
        (40, 'I', 0), (44, 'I', 0xffffffff), (52, 'H', 65535),
        (56, 'I', 0x61500020), (pos, 'I', 9), (pos+4, 'I', 1),
        (pos+4, 'I', 3), (pos+8, 'H', 20), (pos+20, 'I', 0),
        (60+16, 'I', 0xffffffff), (60+24, 'I', 1), (pos-1, 'B', 65),
        (start+17, 'B', 8), (start+36, 'B', 88), (start+48, 'H', 8)
    ]:
        bad = bytearray(data)
        struct.pack_into('<'+fmt, bad, off, value)
        yield bad


def check(work, bin_dir, tools, require):
    files = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
    keep = {COBJ, OBJCONV, FASM, '/LIB/UNICODE.K64', '/FASM', '/PROGRAMS/macros.inc',
            '/PROGRAMS/kglobals.inc', '/PROGRAMS/proc32.inc'}
    extra = {k: path for k, path in files.items() if k in keep or k.startswith('/FASM/')}
    if tools:
        extra[COBJ] = tools/'cobj.bin'

    def put(name, data):
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path

    raw = ordinary()
    put('aliases.obj', raw)
    put('overflow.obj', overflow(raw))
    put('high.obj', big['fixture'](65538))
    put('small.obj', runpy.run_path(str(HERE/'check-obj2def-i386.py'))['compact_big']())
    put('probe.asm', (HERE/'obj2def-probe.asm').read_bytes())
    put('ordinal.k64', struct.pack('<8sIII', b'K64LIB01', 21, 1, 20)+b'\xc3')
    cobj = '!'+COBJ+' '
    fasm = '!'+FASM+' '
    objconv = '!'+OBJCONV+' '
    alias = b'START\nversion\nSTART\n'
    short = ('\n'.join(big['API'])+'\n').encode()
    cases = [(cobj+'/LIB/UNICODE.K64', 0, API+b'utf8.validate\n'),
             (cobj+'/ordinal.k64', 0, b'ordinal 0\n'),
             (cobj+'/missing.obj', 1, b'cObj: could not load the native library.\n'),
             (cobj+'/aliases.obj', 0, alias), (cobj+'/overflow.obj', 0, alias),
             (cobj+'/high.obj', 0, short), (cobj+'/small.obj', 0, short),
             (fasm+'/probe.asm /probe.obj', 0, None),
             (cobj+'/probe.obj', 0, b'alpha\nbeta\n')]
    for i, bad in enumerate(malformed(raw)):
        put(f'bad{i}.obj', bad)
        cases.append((cobj+f'/bad{i}.obj', 1, ERROR))
    lib = 'develop/libraries/libunicode/libunicode.asm'
    paths = [SOURCE/'programs'/lib, SOURCE/'data/common/media/ImgF/dither.obj']
    paths += [SOURCE/f'data/common/lib/{name}.obj' for name in objects['LEGACY']]
    missing = [p for p in paths if not p.is_file()]
    if missing and require:
        raise FileNotFoundError(missing)
    if not missing:
        extra['/PROGRAMS/'+lib] = paths[0]
        extra['/Dither test.obj'] = paths[1]
        cases.extend([(cobj+'"/Dither test.obj"', 0, b'run\n'),
                      (fasm+'/PROGRAMS/'+lib+' /unicode.obj', 0, None),
                      (objconv+'-dsr /unicode.obj', 0, None),
                      (cobj+'/unicode.obj', 0, API)])
        for path, names in zip(paths[2:], objects['LEGACY'].values(), strict=True):
            extra['/'+path.name] = path
            cases.append((cobj+'/'+path.name, 0, (names.replace(' ', '\n')+'\n').encode()))
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _, _ in cases], memory=256)
    for (cmd, status, expected), (rc, output) in zip(cases, results, strict=True):
        assert rc == status, (cmd, rc, output[:400])
        if expected is not None:
            assert output == expected, (cmd, expected, output[:600])
        if cmd.startswith(objconv):
            assert b'EXPORTS' in output and b'.flat' in output and output.count(b'type: Direct32') == 6, output[:1200]
    print(f'PASS {len(cases)} guest commands from original paths, native exports, COFF and BigObj, invalid tables')
    if missing:
        print('SKIP original KolibriOS libraries unavailable')
    else:
        print('PASS unmodified dither, KPCK iconv/kmenu/pixlib/string, guest FASM libunicode and Objconv symbol dump')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='private directory containing cobj.bin')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cobj-coff.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools.resolve() if args.tools else None,
              args.require_upstream)
