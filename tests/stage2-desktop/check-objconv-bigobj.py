#!/usr/bin/env python3
"""Convert AMD64 BigObj to extended ELF64, cross-check with LLVM and run KTCC clients."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
legacy = runpy.run_path(str(HERE/'check-objconv-large.py'))
coff = runpy.run_path(str(HERE/'check-ar-coff.py'))
ROOT, CONV, suite = (legacy[k] for k in ('ROOT', 'CONV', 'suite'))
UUID, SECTION, SYM = (coff[k] for k in ('BIG_UUID', 'SECTION', 'BIG_SYMBOL'))
BIG = struct.Struct('<HHHHI16s16xIII')
PAD = SECTION.pack(b'.pad', 0, 0, 0, 0, 0, 0, 0, 0, 0xc0100080)
SH = struct.Struct('<IIQQQQIIQQ')


def clang_bigobj():
    # Force LLVM to emit a real BigObj. The C function uses no arguments
    # or external calls so that both x64 ABIs agree on its return value.
    padding = ''.join(f'.section .b{i},"b"\n' for i in range(65536))+'.text\n'
    padding = padding.replace('"', '\\"').replace('\n', '\\n')
    source = f'__asm__("{padding}");'.encode()+br'''
    volatile long long wide_data __attribute__((section(".late_data"))) = 42;
    volatile long long *pointer __attribute__((section(".refs"))) = &wide_data;
    int answer(void) {return (int)wide_data;}
    '''
    obj = subprocess.check_output([os.getenv('CLANG', 'clang'), '-target', 'x86_64-pc-windows-msvc',
                                   '-O1', '-ffreestanding', '-fno-addrsig', '-fno-asynchronous-unwind-tables',
                                   '-x', 'c', '-c', '-', '-o', '-'], input=source)
    sig1, sig2, version, cpu, _, uuid, n, _, _ = BIG.unpack_from(obj)
    assert (sig1, sig2, version, cpu, uuid) == (0, 65535, 2, 0x8664, UUID) and n > 65536
    return obj


def ordinary(n=40000):
    end = 20+40*n
    sym = struct.pack('<8sIHHBB', b'upper', 0, n, 0, 2, 0)
    sec = SECTION.pack(b'.data', 0, 0, 8, end, 0, 0, 0, 0, 0xc0400040)
    return (coff['HEADER'].pack(0x8664, n, 0, end+8, 1, 0, 0)
            + PAD*(n-1)+sec+struct.pack('<Q', 42)+sym+struct.pack('<I', 4))


def synthetic(n):
    end = 56+40*n
    refs = struct.pack('<Q6i', 8, *range(-3, 3))
    rel = struct.pack('<IIH', 0, 2, 1)
    rel += b''.join(struct.pack('<IIH', 8+i*4, 2, 4+i) for i in range(6))
    data = SECTION.pack(b'.data', 0, 0, 16, end, 0, 0, 0, 0, 0xc0400040)
    ptrs = SECTION.pack(b'.refs', 0, 0, 32, end+16, end+48, 0, 7, 0, 0xc0400040)
    syms = [SYM.pack(b'.data', 0, n-1, 0, 3, 1), struct.pack('<I16x', 16),
            SYM.pack(b'source', 0, n-1, 0, 2, 0), SYM.pack(b'linkptr', 0, n, 0, 2, 0),
            SYM.pack(b'absolute', 37, -1, 0, 2, 0), SYM.pack(b'common', 4, 0, 0, 2, 0)]
    if n > 65535:
        # These real section indices will coincide with ABS and COMMON
        # after insertion of the three leading ELF metadata sections.
        syms += [SYM.pack(b'realabs', 0, 0xfff1-3, 0, 2, 0), SYM.pack(b'realcom', 0, 0xfff2-3, 0, 2, 0)]
    return (BIG.pack(0, 65535, 2, 0x8664, 0, UUID, n, end+48+len(rel), len(syms))
            + PAD*(n-2)+data+ptrs+struct.pack('<QQ', 10, 42)+refs+rel+b''.join(syms)+struct.pack('<I', 4))


def malformed():
    n = 32768
    obj = synthetic(n)
    base = 56+40*n
    sym, rel = BIG.unpack_from(obj)[-2], base+48
    yield obj[:-1]
    for pos, fmt, val in [
        (4, 'H', 3), (12, 'I', 0), (40, 'I', 7), (44, 'I', 0xffffffff),
        (base-20, 'I', base), (base-16, 'I', base+16), (sym+52, 'I', n+1),
        (sym+19, 'B', 6), (rel, 'I', 25), (rel+4, 'I', 1), (rel+8, 'H', 10),
        (rel+10, 'I', 7), (rel+14, 'I', 6), (sym+34, 'B', 5),
    ]:
        bad = bytearray(obj)
        struct.pack_into('<'+fmt, bad, pos, val)
        yield bad


def inspect(data, extended=True):
    assert data[:7] == b'\177ELF\2\1\1'
    start, = struct.unpack_from('<Q', data, 40)
    count, shstr = struct.unpack_from('<HH', data, 60)
    assert bool(count) != extended
    hdr = lambda i: SH.unpack_from(data, start+64*i)
    count = count or hdr(0)[5]
    assert start+64*count == len(data)
    shnames = hdr(shstr)[4]

    def string(offset):
        return data[offset:data.index(b'\0', offset)].decode()

    sections = {}
    for i in range(1, count):
        sh = hdr(i)
        sections[string(shnames+sh[0])] = i, sh
    si, sym = sections['.symtab']
    strings = hdr(sym[6])[4]
    if extended:
        _, ext = sections['.symtab_shndx']
        assert ext[1] == 18 and ext[6] == si and ext[5]*6 == sym[5] and ext[9] == 4
    else:
        assert '.symtab_shndx' not in sections
    names, symbols = [], {}
    for i in range(sym[5]//24):
        name, info, _, section, value, size = struct.unpack_from('<IBBHQQ', data, sym[4]+24*i)
        more = struct.unpack_from('<I', data, ext[4]+4*i)[0] if extended else 0
        assert (section == 65535) == bool(more) and (not more or more >= 0xff00 and more < count)
        assert (info >> 4 == 0) == (i < sym[7])
        names.append(string(strings+name))
        symbols[names[-1]] = section, more, info, value, size
    relas = {}
    for label, (_, sh) in sections.items():
        if sh[1] == 4:
            assert sh[6] == si and sh[7] == sections[label[5:]][0]
            records = struct.iter_unpack('<QQq', data[sh[4]:sh[4]+sh[5]])
            relas[label] = [(pos, names[info >> 32], info & 0xffffffff, value) for pos, info, value in records]
    return sections, names, symbols, relas


def verify(read, llvm, work):
    obj = read('/clang.o')
    sections, _, symbols, relas = inspect(obj)
    assert symbols['wide_data'][:2] == (65535, sections['.late_data'][0]) and sections['.late_data'][0] > 65535
    assert relas['.rela.refs'] == [(0, 'wide_data', 1, 0)]
    assert relas['.rela.text'][0][1:] == ('wide_data', 2, -4)
    if llvm:
        path = work/'converted.o'
        path.write_bytes(obj)
        result = subprocess.run([llvm/'llvm-readelf', '-hWr', path], capture_output=True, check=True)
        assert not result.stderr and all(k in result.stdout for k in (b'R_X86_64_PC32', b'R_X86_64_64', b'wide_data'))
        result = subprocess.run([llvm/'llvm-nm', '--defined-only', path], capture_output=True, check=True)
        assert not result.stderr and b' D wide_data' in result.stdout and b' T answer' in result.stdout
        print('PASS llvm-readelf and llvm-nm on guest-generated ELF64')
    obj = read('/high.o')
    sections, names, symbols, relas = inspect(obj)
    assert symbols['absolute'][:2] == (0xfff1, 0) and symbols['common'][:2] == (0xfff2, 0)
    assert symbols['realabs'][:2] == (65535, 0xfff1) and symbols['realcom'][:2] == (65535, 0xfff2)
    assert symbols['renamed'][:2] == (65535, sections['.data'][0]) and 'source' not in names
    assert relas['.rela.refs'] == [(0, 'renamed', 1, 8)]+[(8+i*4, 'renamed', 2, -7) for i in range(6)]
    assert obj[sections['.refs'][1][4]:][:32] == bytes(32)
    obj = read('/group.o')
    sections, names, symbols, _ = inspect(obj)
    group = sections['.group'][1]
    assert group[1] == 17 and names[group[7]] == 'high'
    assert struct.unpack_from('<III', obj, group[4]) == (1, sections['.data'][0], sections['.meta'][0])
    assert symbols['weakref'][1] == symbols['high'][1] == sections['.data'][0] and symbols['weakref'][2] >> 4 == 2
    sections, _, symbols, _ = inspect(read('/normal.o'), extended=False)
    assert symbols['upper'][:2] == (40003, 0) and sections['.data'][0] == 40003
    print('PASS high section symbols, ABS/COMMON, associative groups, weak aliases and REL32_0..5')


def check(work, bin_dir, require):
    llvm = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if require and not llvm:
        raise RuntimeError('LLVM tools not found')
    manifest = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {'/PROGRAMS/OBJCONV.BIN': manifest['/PROGRAMS/OBJCONV.BIN']}
    inputs = {'clang.obj': clang_bigobj(), 'high.obj': synthetic(65537), 'normal.obj': ordinary(),
              'group.obj': coff['bigobj'](65538), 'keep.o': b'preserve',
              'main.c': b'extern long long wide_data,*pointer; extern int answer(void);'
                        b'int main(void){return pointer==&wide_data && *pointer==42?answer():1;}',
              'high.c': b'extern long long renamed[2],*linkptr;'
                        b'int main(void){return linkptr==renamed+1?*linkptr:1;}'}
    cases = [(CONV+'-felf64 /clang.obj /clang.o', 0), ('/main.c /clang.o -o /go.bin', 0), ('!/go.bin', 42),
             (CONV+'-felf64 -nr:source:renamed /high.obj /high.o', 0),
             ('/high.c /high.o -o /high.bin', 0), ('!/high.bin', 42),
             (CONV+'-felf64 /normal.obj /normal.o', 0), (CONV+'-felf64 /group.obj /group.o', 0)]
    for i, bad in enumerate(malformed()):
        inputs[f'bad{i}.obj'] = bad
        cases.append((CONV+f'-felf64 /bad{i}.obj /keep.o', None))
    for name, data in inputs.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=512, disk_mib=96)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        ok = status and b'Error ' in log if expected is None else status == expected
        assert ok, (cmd, status, log[:400])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/keep.o') == b'preserve' and read('/clang.obj') == inputs['clang.obj']
    print('PASS Clang BigObj and synthetic high sections converted, linked and run with KTCC')
    print(f'PASS {len(cases)-8} malformed objects refused without overwriting output')
    verify(read, llvm, work)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objconv-bigobj.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.require_llvm)
