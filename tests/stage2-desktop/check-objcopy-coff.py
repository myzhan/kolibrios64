#!/usr/bin/env python3
"""Exercise standard COFF, BigObj and PE section-count boundaries under QEMU."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ar = runpy.run_path(str(HERE/'check-objcopy-archive.py'))
coff = runpy.run_path(str(HERE/'check-ar-coff.py'))
HEADER, SECTION, UUID = (coff[k] for k in ('HEADER', 'SECTION', 'BIG_UUID'))
COPY = '!/PROGRAMS/OBJCOPY.BIN '
STRIP = '!/PROGRAMS/STRIP.BIN '
MAX = 0xfeff
BIG = 104865
NAME = b'.new.data.segment'
DATA = b'COFFtest'


def clang_object():
    source = '\n'.join(f'volatile int v{i}={i}; int f{i}(void) {{return v{i};}}'
                       for i in range(1, 550))
    return subprocess.check_output([os.environ.get('CLANG', 'clang'),
        '-target', 'x86_64-pc-windows-msvc', '-ffreestanding', '-O1',
        '-ffunction-sections', '-fdata-sections', '-fno-addrsig',
        '-fno-asynchronous-unwind-tables', '-x', 'c', '-c', '-', '-o', '-'],
        input=source.encode())


def obj(n, big, *, parent=None, reference=8, weak=8):
    """Associative .meta references the final section via a relocation and an auxiliary."""
    width = 20 if big else 18
    start = (56 if big else 20)+40*n
    raw = bytes(8)+DATA+struct.pack('<IIH', 0, reference, 1)
    if big:
        head = struct.pack('<HHHHI16s16xIII', 0, 65535, 2, 0x8664, 0, UUID,
                           n, start+len(raw), 11)
    else:
        head = HEADER.pack(0x8664, n, 0, start+len(raw), 11, 0, 0)
    debug = SECTION.pack(b'.debug$S', 0, 0, 0, 0, 0, 0, 0, 0, 0x42100040)
    meta = SECTION.pack(b'.meta', 0, 0, 8, start, start+16, 0, 1, 0, 0x40101040)
    fill = SECTION.pack(b'.fill', 0, 0, 0, 0, 0, 0, 0, 0, 0x40100040)
    last = SECTION.pack(b'.data', 0, 0, 8, start+8, 0, 0, 0, 0, 0xc0101040)

    def sym(label, sec, storage, aux=0, value=0):
        return struct.pack('<8sIiHBB' if big else '<8sIHHBB', label, value,
                           sec if big else sec & 65535, 0, storage, aux)

    def definition(sec, selection):
        return struct.pack('<IHHIHBBH', 8, int(selection == 5), 0, 0,
                           sec & 65535, selection, 0, sec >> 16).ljust(width, b'\0')

    symbols = (sym(b'.file', -2, 103, 1)+b'source.c'.ljust(width, b'\0')
               + sym(b'.meta', 2, 3, 1)+definition(n if parent is None else parent, 5)
               + sym(b'.data', n, 3, 1)+definition(n, 2)
               + sym(b'weak', 0, 105, 1)+struct.pack('<II', weak, 3).ljust(width, b'\0')
               + sym(b'answer', n, 2)+sym(b'fixed', -1, 2, value=3)
               + sym(b'common', 0, 2, value=8))
    return head+debug+meta+fill*(n-3)+last+raw+symbols+struct.pack('<I', 4)


def pe(n, is64):
    """PE flattening uses RVAs, not the order of headers or alignment padding."""
    dos = b'MZ'+bytes(58)+struct.pack('<I', 64)
    opt = 240 if is64 else 224
    head = HEADER.pack(0x8664 if is64 else 0x14c, n, 0, 0, 0, opt, 2)
    option = struct.pack('<H', 0x20b if is64 else 0x10b)+bytes(opt-2)
    start = len(dos)+4+len(head)+opt+40*n
    first = SECTION.pack(b'.hi', 3, 0x1010, 8, start, 0, 0, 0, 0, 0x40000040)
    filler = SECTION.pack(b'.empty', 0, 0, 0, 0, 0, 0, 0, 0, 0)
    last = SECTION.pack(b'.lo', 3, 0x1000, 8, start+8, 0, 0, 0, 0, 0x40000040)
    return (dos+b'PE\0\0'+head+option+first+filler*(n-2)+last+b'end.....beg.....')


def verify(data, n, big, name):
    if big:
        assert data[12:28] == UUID
        count, at, symbols = struct.unpack_from('<III', data, 44)
        head, width = 56, 20
    else:
        _, count, _, at, symbols, _, _ = HEADER.unpack_from(data)
        head, width = 20, 18
    assert (count, symbols) == (n, 9)
    strings = data[at+width*symbols:]
    assert struct.unpack_from('<I', strings)[0] == len(strings)

    def spelling(field):
        if field.startswith(b'/'):
            off = int(field[1:].rstrip(b'\0'))
        elif field[:4] == bytes(4):
            off, = struct.unpack_from('<I', field, 4)
        else:
            return field.rstrip(b'\0')
        return strings[off:strings.index(0, off)]

    meta = SECTION.unpack_from(data, head)
    last = SECTION.unpack_from(data, head+40*(count-1))
    assert spelling(meta[0]) == b'.meta' and spelling(last[0]) == name
    assert data[last[4]:last[4]+8] == DATA and meta[7] == 1
    assert struct.unpack_from('<IIH', data, meta[5]) == (0, 6, 1)
    for index, label, sec in ((0, b'.meta', 1), (2, name, n), (4, b'weak', 0),
                              (6, b'answer', n), (7, b'fixed', -1), (8, b'common', 0)):
        pos = at+width*index
        assert spelling(data[pos:pos+8]) == label
        number, = struct.unpack_from('<I' if big else '<H', data, pos+12)
        assert number == sec % (1 << (32 if big else 16))
    for index, kind in ((1, 5), (3, 2)):
        lo, select, _, hi = struct.unpack_from('<HBBH', data, at+width*index+12)
        assert select == kind and (hi << 16 | lo) == n
    assert struct.unpack_from('<II', data, at+5*width) == (6, 3)


def check(work, bin_dir, tools):
    manifest = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra = {p: manifest[p] for p in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    member = ar['member']
    plain = obj(MAX, False)
    big = obj(BIG, True)
    unit = clang_object()
    small = obj(4, True)
    mixed = (ar['MAGIC']+member('/', bytes(4))+member('big.obj/', obj(65537, True))
             + member('tiny.o/', ar['symbols']['fixture']())+member('plain.obj/', obj(512, False))
             + member('again.obj/', small))
    corrupt = bytearray(small)
    corrupt[12] ^= 1
    huge = bytearray(small)
    struct.pack_into('<I', huge, 44, 0xffffffff)
    bad_sec = bytearray(small)
    table, = struct.unpack_from('<I', small, 48)
    struct.pack_into('<I', bad_sec, table+8*20+12, 5)
    bad = [obj(MAX+1, False), small[:55], corrupt, huge, bad_sec, small[:-1],
           obj(4, True, parent=0x10004), obj(4, True, parent=2),
           obj(4, True, reference=3), obj(4, True, weak=1), obj(4, True, weak=11)]
    inputs = {'unit.obj': unit, 'max.obj': plain, 'big.obj': big, 'mix.a': mixed,
              'wide.exe': pe(65535, True), 'x86.exe': pe(512, False),
              'short.exe': pe(512, True)[:-1],
              **{f'err{i}.obj': data for i, data in enumerate(bad)}}
    for name, data in inputs.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    cases = [
        (COPY+'--redefine-sym f549=renamed_function /unit.obj /clang.obj', 0),
        (STRIP+'-S -o /lean.obj /clang.obj', 0),
        (COPY+'-O binary -j .data /max.obj /guard', 0),
        (COPY+'-O binary /wide.exe /wide.raw', 0),
        (COPY+'-O binary -j .lo /x86.exe /x86.raw', 0),
        (COPY+'-O binary /short.exe /guard', 1),
        (COPY+'-g --rename-section .data='+NAME.decode()+' /max.obj /name.obj', 0),
        (STRIP+'-S -o /wide.obj /big.obj', 0),
        (COPY+'-O binary -j .data /wide.obj /data', 0),
        (STRIP+'-S -R .fill -o /tiny.obj /wide.obj', 0),
        (STRIP+'-S -R .fill -o /out.a /mix.a', 0),
        (COPY+'-R .data /tiny.obj /guard', 1),
        *((COPY+f'/err{i}.obj /guard', 1) for i in range(len(bad))),
    ]
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=128)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status == expected, (cmd, expected, status, log[:200])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/guard') == read('/data') == DATA
    assert read('/wide.raw') == b'beg'+bytes(13)+b'end' and read('/x86.raw') == b'beg'
    assert read('/max.obj') == plain and read('/big.obj') == big
    verify(read('/name.obj'), MAX-1, False, NAME)
    verify(read('/wide.obj'), BIG-1, True, b'.data')
    verify(read('/tiny.obj'), 2, True, b'.data')
    entries, exports = ar['inspect'](read('/out.a'))
    assert [n for n, _ in entries] == ['big.obj', 'tiny.o', 'plain.obj', 'again.obj']
    for i in (0, 2, 3):
        verify(entries[i][1], 2, i != 2, b'.data')
        assert [s for s, name in exports if name == entries[i][0]] == ['answer', 'fixed', 'common']
    assert ('visible', 'tiny.o') in exports
    lean = read('/lean.obj')
    assert HEADER.unpack_from(lean)[1] == HEADER.unpack_from(unit)[1] > 1024
    assert b'renamed_function\0' in lean
    print(f'PASS {len(cases)} commands, Clang COFF, {MAX} sections, {BIG}-section BigObj, PE32/PE32+, mixed archive and rollback')
    if tools:
        for file in ('name.obj', 'wide.obj', 'tiny.obj', 'lean.obj'):
            path = work/file
            path.write_bytes(read('/'+file))
            report = subprocess.check_output([tools/'llvm-readobj', '--file-headers', '--relocations',
                                              '--symbols', path], text=True)
            if file == 'lean.obj':
                assert 'renamed_function' in report and 'IMAGE_REL_AMD64_REL32 v549' in report
            else:
                assert 'IMAGE_REL_AMD64_ADDR64 answer' in report and 'Associative' in report
        print('PASS LLVM reads rewritten symbols, COMDAT records and relocations')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT']/'build/fasm2')
    group = parser.add_mutually_exclusive_group()
    group.add_argument('--require-llvm', action='store_true')
    group.add_argument('--no-llvm', action='store_true')
    args = parser.parse_args()
    tools = None if args.no_llvm else runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if tools and not (tools/'llvm-readobj').is_file():
        tools = None
    if args.require_llvm and not tools:
        parser.error('Set LLVM_BIN to the directory containing llvm-readobj')
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-coff.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
