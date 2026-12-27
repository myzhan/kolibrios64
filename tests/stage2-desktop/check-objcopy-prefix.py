#!/usr/bin/env python3
"""Verify GNU objcopy section prefixes on Clang, binary, COFF and ar inputs."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
group = runpy.run_path(str(HERE / 'check-objcopy-group.py'))
Object = group['Object']
COPY = '!/PROGRAMS/OBJCOPY.BIN '
STRIP = '!/PROGRAMS/STRIP.BIN '
BOTH = '--prefix-alloc-sections .run --prefix-sections=.meta '


def coff():
    # Sections have real definition auxiliaries. A separate external called
    # .text must keep its spelling even when section .text changes name.
    sections = [(b'.text', 0x20), (b'.bss', 0x80), (b'.data', 0x40),
                (b'.debug$S', 0x40), (b'.drectve', 0xa00)]
    count = len(sections)
    head = struct.pack('<HHIIIHH', 0x8664, count, 0, 20+40*count, 2*count+1, 0, 0)
    names = b''.join(struct.pack('<8s28xI', name, flags) for name, flags in sections)
    symbols = b''.join(struct.pack('<8s4xH2xBB18x', name, i, 3, 1)
                       for i, (name, _) in enumerate(sections, 1))
    return head+names+symbols+struct.pack('<8s4xH2xBBI', b'.text', 1, 2, 0, 4)


def overflow():
    # Each section references one shared long name. With a 5-byte prefix the
    # last name's output offset needs eight decimal digits in a /nnnnnnn field.
    head = struct.pack('<HHIIIHH', 0x8664, 501, 0, 20+40*501, 0, 0, 0)
    section = struct.pack('<8s28xI', b'/4', 0x40)
    string = b'.'+b'a'*19996+b'\0'
    assert 4+500*len(string) <= 9999999 < 4+500*(len(string)+5)
    return head+section*501+struct.pack('<I', len(string)+4)+string


def check_coff(raw):
    pos, count = struct.unpack_from('<II', raw, 8)
    base = pos+18*count
    assert count == 11 and struct.unpack_from('<I', raw, base)[0] == len(raw)-base

    def spelling(field):
        if field[0] == ord('/'):
            at = int(field[1:].rstrip(b'\0'))
        elif field[:4] == bytes(4):
            at, = struct.unpack_from('<I', field, 4)
        else:
            return field.rstrip(b'\0')
        return raw[base+at:raw.index(0, base+at)]

    expected = [b'.run.code', b'.run.bss', b'.run.data', b'.meta.debug$S', b'.meta.drectve']
    for i, name in enumerate(expected):
        assert spelling(raw[20+i*40:28+i*40]) == name
        at = pos+36*i
        assert spelling(raw[at:at+8]) == name
        assert struct.unpack_from('<H2xBB', raw, at+12) == (i+1, 3, 1)
    assert spelling(raw[base-18:base-10]) == b'.text'


def renamed(obj, alloc, other, changes=None):
    def section(i):
        h = obj.headers[i]
        if h[1] == 4:
            return '.rela'+section(h[7])
        name = obj.names[i]
        if h[1] in (0, 2, 3):
            return name
        return (alloc if h[2] & 2 else other)+(changes or {}).get(name, name)
    return [section(i) for i in range(len(obj.names))]


def check(work, bin_dir, tools):
    files = suite['fixture_manifest'](suite['builder'], suite['ROOT'] / 'user/desktop-manifest.json')
    extra = {p: files[p] for p in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    sources, unit, guard, _ = group['fixtures'](work)
    link = subprocess.check_output([os.environ.get('CLANG', 'clang'),
        '-target', 'x86_64-unknown-linux-gnu', '-ffreestanding', '-O1',
        '-fno-asynchronous-unwind-tables', '-fno-addrsig', '-x', 'c', '-c', '-', '-o', '-'],
        input=b'volatile int value=40, zero; int answer(void) {return value+zero+2;}')
    for name in ('/UNIT.O', '/UNITS.A', '/LATE.A'):
        extra[name] = work/name[1:]
        extra[name].write_bytes(sources[name])
    for name, data in {'link.o': link, 'test.obj': coff(), 'huge.obj': overflow(),
                       'note': b'original', 'main.c': b'int api_answer(void); int main(void) {return api_answer();}'}.items():
        extra['/'+name] = work/name
        extra['/'+name].write_bytes(data)
    cases = [
        (COPY+'--prefix-alloc-sections=.run /unit.o /alloc.o', 0),
        (COPY+BOTH+'--rename-section __llvm_prf_data=.metrics /unit.o /mix.o', 0),
        (COPY+'--prefix-sections=.all --prefix-alloc-sections= /unit.o /other.o', 0),
        (COPY+'--prefix-sections=.all /units.a /all.a', 0),
        (STRIP+'-S -o /slim.o /alloc.o', 0),
        (STRIP+'-s -o /bare.o /mix.o', 0),
        (COPY+BOTH+'--rename-section .text=.code /test.obj /out.obj', 0),
        (COPY+BOTH+'--rename-section .text=.code,readonly --set-section-flags .comment=alloc '
              '--add-section .new=/note /link.o /flags.o', 0),
        (COPY+'--prefix-alloc-sections .ignored --prefix-alloc-sections=.run '
              '--rename-section .text=.code --prefix-symbols=api_ /link.o /api.o', 0),
        ('/main.c /api.o -o /test.bin', 0), ('!/test.bin', 42),
        (COPY+'-I binary -O elf64-x86-64 --prefix-sections /.asset /note /raw.o', 0),
        (COPY+'--dump-section /.asset.data=/safe --prefix-sections=.v /raw.o /second.o', 0),
        (COPY+'--prefix-sections=.run --add-section .run.data=/note /link.o /safe', 1),
        (COPY+'--prefix-sections=.x --add-section .rela.x.text=/note /link.o /safe', 1),
        (COPY+'--prefix-sections=.more /huge.obj /safe', 1),
        (COPY+BOTH+'/late.a /safe', 1),
        (COPY+'/safe --prefix-sections', 1),
        (STRIP+'--prefix-sections=.bad -o /safe /link.o', 1),
        (STRIP+'--prefix-alloc-sections=.bad -o /safe /link.o', 1),
    ]
    results = suite['run_batch'](work, bin_dir, extra, [c for c, _ in cases])
    for (cmd, expected), (status, log) in zip(cases, results):
        assert status == expected and (log or status != 1), (cmd, status, log[:300])
        if '/huge.obj' in cmd:
            assert b'invalid or unsupported COFF object' in log
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/safe') == b'original' and read('/unit.o') == unit.data and read('/link.o') == link
    alloc, mix, other = [Object(read('/'+name+'.o')) for name in ('alloc', 'mix', 'other')]
    assert alloc.names == renamed(unit, '.run', '')
    assert mix.names == renamed(unit, '.run', '.meta', {'__llvm_prf_data': '.metrics'})
    assert other.names == renamed(unit, '', '.all')
    for obj in (alloc, mix, other):
        assert obj.groups == unit.groups and obj.syms == unit.syms
        for i, h in enumerate(unit.headers):
            if h[1] not in (2, 3, 8):
                assert obj.payload(i) == unit.payload(i), obj.names[i]
    slim, bare = Object(read('/slim.o')), Object(read('/bare.o'))
    assert slim.description() == alloc.description() and '.debug_info' not in slim.names
    assert not bare.syms and not bare.groups and '.run.metrics' in bare.names
    entries, index = group['archive'](read('/all.a'))
    assert [n for n, _ in entries] == ['unit.o', 'guard.o'] and ('triple', 'unit.o') in index
    for (_, raw), src in zip(entries, (unit, guard)):
        obj = Object(raw)
        assert obj.names == renamed(src, '.all', '.all') and obj.syms == src.syms and obj.groups == src.groups
    print('PASS allocated and general section prefixes, RELA targets, Clang groups, archive map and strip')

    flags = Object(read('/flags.o'))
    assert not flags.headers[flags.names.index('.run.code')][2] & 2
    assert flags.headers[flags.names.index('.meta.comment')][2] & 2
    assert flags.payload(flags.names.index('.new')) == b'original'
    api = Object(read('/api.o'))
    symbols = {s[0]: api.names[s[4]] for s in api.syms if 0 < s[4] < len(api.names)}
    assert symbols['api_answer'] == '.run.code' and symbols['api_zero'] == '.run.bss'
    assert symbols['api_value'] == '.run.data' and read('/test.bin')[:8] == b'K64APP01'
    raw = Object(read('/second.o'))
    assert raw.payload(raw.names.index('.v/.asset.data')) == b'original'
    assert ('_binary__note_start', 1) in [(s[0], s[4]) for s in raw.syms]
    check_coff(read('/out.obj'))
    print('PASS input flags, symbol association, KTCC execution, COFF auxiliaries, overflow and error protection')

    if tools:
        subprocess.run([tools/'llvm-objcopy', '--prefix-alloc-sections=.run', work/'UNIT.O', work/'ref.o'], check=True)
        assert Object((work/'ref.o').read_bytes()).names == alloc.names
        for name in ('mix.o', 'all.a', 'api.o'):
            (work/name).write_bytes(read('/'+name))
            result = subprocess.run([tools/'llvm-readelf', '-WgSr', work/name], check=True, capture_output=True)
            assert not result.stderr, result.stderr
        print('PASS LLVM objcopy allocated names and GNU-style readelf group and relocation checks')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT'] / 'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = group['suite']['llvm_tools']()
    if tools and not all((tools / name).is_file() for name in ('llvm-readelf', 'llvm-objcopy')):
        tools = None
    if args.require_llvm and not tools:
        parser.error('set LLVM_BIN to the LLVM tools directory')
    with tempfile.TemporaryDirectory(prefix='k64-obj-prefix.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
