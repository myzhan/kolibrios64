#!/usr/bin/env python3
"""Check objcopy and strip format options, COFF names and section flags."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
coff = runpy.run_path(str(HERE/'check-objcopy-coff.py'))
suite, COPY, STRIP, ar = (coff[k] for k in ('suite', 'COPY', 'STRIP', 'ar'))
group = runpy.run_path(str(HERE/'check-objcopy-group.py'))
LONG = '.very_long_data_section'
EXTERNAL = b'an_external_symbol_with_a_long_name'


def clang_object():
    return subprocess.check_output([os.environ.get('CLANG', 'clang'), '-target',
        'x86_64-pc-windows-msvc', '-ffreestanding', '-fno-addrsig', '-fno-common',
        '-fno-asynchronous-unwind-tables', '-x', 'c', '-c', '-', '-o', '-'],
        input=b'__attribute__((section(".payload.one"))) int '+EXTERNAL+b'=40;\n'
              b'__attribute__((section(".payload.two"))) int other=2;\n'
              b'int reserve[8]; int answer(void){return '+EXTERNAL+b'+other;}\n')


def headers(data):
    _, n, _, pos, count, _, _ = coff['HEADER'].unpack_from(data)
    strings = data[pos+18*count:]
    result = {}
    for i in range(n):
        h = coff['SECTION'].unpack_from(data, 20+40*i)
        name = h[0].rstrip(b'\0')
        if name.startswith(b'/'):
            start = int(name[1:])
            name = strings[start:strings.index(0, start)]
        result[name.decode()] = h
    return result


def verify_clang(data):
    _, n, _, pos, count, _, _ = coff['HEADER'].unpack_from(data)
    headers = [coff['SECTION'].unpack_from(data, 20+40*i) for i in range(n)]
    # Distinct input sections can acquire identical eight-byte names.
    # References and data stay attached to physical section numbers.
    assert all(not h[0].startswith(b'/') for h in headers)
    values = {i: struct.unpack_from('<I', data, h[4])[0]
              for i, h in enumerate(headers, 1) if h[0] == b'.payload'}
    assert sorted(values.values()) == [2, 40]
    strings = data[pos+18*count:]
    assert struct.unpack_from('<I', strings)[0] == len(strings)
    defs = {}
    i = 0
    while i < count:
        name, _, sec, _, storage, aux = struct.unpack_from('<8sIHHBB', data, pos+18*i)
        if name[:4] == bytes(4):
            start, = struct.unpack_from('<I', name, 4)
            name = strings[start:strings.index(0, start)]
        if storage == 2 and sec in values:
            defs[i] = (name.rstrip(b'\0'), values[sec])
        i += 1+aux
    assert sorted(defs.values()) == sorted([(EXTERNAL, 40), (b'other', 2)])
    reloc = [struct.unpack_from('<I', data, h[5]+10*j+4)[0] for h in headers for j in range(h[7])]
    assert sorted(reloc) == sorted(defs)


def check(work, kernel, tools):
    manifest = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra = {name: manifest[name] for name in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    normal, big = (coff['obj'](4, flag) for flag in (False, True))
    mixed = (ar['MAGIC'] + ar['member']('/', bytes(4)) + ar['member']('big.obj/', big)
             + ar['member']('ref.o/', ar['symbols']['fixture']()))
    clang = clang_object()
    files = {'normal.obj': normal, 'big.obj': big, 'mix.a': mixed,
             'data': struct.pack('<I', 42), 'clang.obj': clang,
             'main.c': b'extern unsigned answer; int main(void){return answer;}'}
    for name, data in files.items():
        extra['/'+name] = work/name
        extra['/'+name].write_bytes(data)
    long_names = '--long-section-names'
    rename = f'-g --rename-section .data={LONG} '
    flags = ['.text=alloc,load,code', '.bss=alloc,readonly',
             '.payload.one=alloc,load,data,readonly', '.payload.two=readonly,debug,noload']
    options = ['--set-section-flags='+f for f in flags]
    cases = [
        (COPY+'--info', 0), (STRIP+'--info', 0),
        (COPY+'-Fbinary /data /guard', 0),
        (COPY+'--target binary --output-format=elf64-x86-64 --add-symbol answer=.data:0 /data /unit.o', 0),
        (COPY+'--input-format binary --format=elf64-x86-64 /unit.o /copy.o', 0),
        (STRIP+'-gFelf64-x86-64 --output-file=/slim.o /copy.o', 0),
        ('/main.c /slim.o -o /test.bin', 0), ('!/test.bin', 42),
        (COPY+'-F elf64-x86-64 --output-target binary /slim.o /bytes', 0),
        (COPY+'--input-format binary --output-format binary /data /raw', 0),
        (COPY+'--target=pe-x86-64 '+rename+long_names+'=enable /normal.obj /long.obj', 0),
        (COPY+'--format pei-x86-64 '+long_names+' disable /long.obj /short.obj', 0),
        (COPY+'-Fpe-x86-64 '+rename+long_names+'=disable '+long_names+'=keep /big.obj /wide.obj', 0),
        (STRIP+'--target pe-x86-64 -g --output-file /kept.obj /wide.obj', 0),
        (COPY+long_names+'=disable /wide.obj /tiny.obj', 0),
        (COPY+long_names+' disable --prefix-alloc-sections=.payloadprefix /normal.obj /prefix.obj', 0),
        (COPY+long_names+'=disable /clang.obj /inline.obj', 0),
        (COPY+long_names+'=disable '+rename+'/mix.a /new.a', 0),
        (COPY+' '.join(options)+' /clang.obj /attr.obj', 0),
        (COPY+'-g --rename-section .data=.rodata,alloc,load,readonly,data '
         '--set-section-flags .m*=alloc,load,readonly,code /normal.obj /code.obj', 0),
        (STRIP+'-g --set-section-flags .data=alloc,load,data,share -o /share.obj /big.obj', 0),
        (COPY+'-g --set-section-flags .d*=alloc,load,data,readonly '
         '--rename-section .data=.final,alloc,load,code /mix.a /attr.a', 0),
        (COPY+'--set-section-flags .data=alloc /big.obj /guard', 1),
        (COPY+'--rename-section .bss=.buf,alloc,load,data /clang.obj /guard', 1),
        (COPY+'--set-section-flags .data=alloc,load,share,data /mix.a /guard', 1),
        (COPY+long_names+'=disable --rename-section .data=/123 /normal.obj /guard', 1),
        (COPY+long_names+' bad /normal.obj /guard', 1),
        (STRIP+long_names+'=disable -o /guard /normal.obj', 1),
        (STRIP+'--output-file /guard /unit.o /normal.obj', 1),
        (COPY+'--output-file /guard /unit.o', 1),
        (COPY+'--target=unknown /unit.o /guard', 1),
        (COPY+'-Felf64-x86-64 /normal.obj /guard', 1),
        (COPY+'-Fpe-x86-64 /unit.o /guard', 1),
        (COPY+'-Fpe-x86-64 /mix.a /guard', 1),
        (STRIP+'-Felf64-x86-64 -o /guard /big.obj', 1),
    ]
    results = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases])
    for (cmd, code), (status, log) in zip(cases, results, strict=True):
        assert status == code and (code != 1 or log), (cmd, status, log[:250])
        if '--info' in cmd:
            assert all(s in log for s in (b'elf64-x86-64', b'pe-x86-64', b'binary'))
            assert (b'ihex' in log) == cmd.startswith(COPY)
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/bytes') == read('/raw') == read('/guard') == files['data']
    assert read('/unit.o') == read('/copy.o')
    for name, data in files.items():
        assert read('/'+name) == data, name
    for name, is_big, short in (('long', False, False), ('short', False, True),
                                ('wide', True, False), ('kept', True, False), ('tiny', True, True)):
        data = read('/'+name+'.obj')
        coff['verify'](data, 3, is_big, LONG[:8].encode() if short else LONG.encode())
        off = (56 if is_big else 20)+80
        assert (data[off:off+1] == b'/') != short
        assert (LONG.encode() in data) != short
    assert read('/prefix.obj')[20+3*40:28+3*40] == b'.payload'
    verify_clang(read('/inline.obj'))
    entries, index = ar['inspect'](read('/new.a'))
    assert [n for n, _ in entries] == ['big.obj', 'ref.o'] and ('answer', 'big.obj') in index
    coff['verify'](entries[0][1], 3, True, LONG[:8].encode())
    assert LONG in group['Object'](entries[1][1]).names
    attrs = headers(read('/attr.obj'))
    old = headers(clang)
    for name, bits in (('.text', 0xe0000020), ('.bss', 0x40000080),
                       ('.payload.one', 0x40000040), ('.payload.two', 0x42000840)):
        assert attrs[name][-1] == bits | (old[name][-1] & 0xf00000)
        assert attrs[name][3] == old[name][3]
    assert attrs['.bss'][3:5] == (32, 0)
    assert attrs['.text'][7] == 2
    for name in ('.text', '.payload.one', '.payload.two'):
        size, a = old[name][3:5]
        b = attrs[name][4]
        assert read('/attr.obj')[b:b+size] == clang[a:a+size]
    code = read('/code.obj')
    coff['verify'](code, 3, False, b'.rodata')
    assert headers(code)['.rodata'][-1] == 0x40101040
    assert headers(code)['.meta'][-1] == 0x60101020
    shared = read('/share.obj')
    coff['verify'](shared, 3, True, b'.data')
    assert coff['SECTION'].unpack_from(shared, 56+80)[-1] == 0xd0101040
    entries, index = ar['inspect'](read('/attr.a'))
    assert ('answer', 'big.obj') in index
    coff['verify'](entries[0][1], 3, True, b'.final')
    assert coff['SECTION'].unpack_from(entries[0][1], 56+80)[-1] == 0x40101040
    elf = group['Object'](entries[1][1])
    assert elf.headers[elf.names.index('.final')][2] == 2
    print('PASS COFF section permissions, BSS storage, COMDAT, relocation and ELF archive flags')
    print(f'PASS {len(cases)} target and alias commands, KTCC execution, invalid formats and output guards')
    print('PASS COFF and BigObj name modes, auxiliaries, duplicate names, relocations and mixed archive')
    if tools:
        for name in ('inline.obj', 'short.obj', 'tiny.obj', 'kept.obj', 'new.a',
                     'attr.obj', 'share.obj', 'code.obj', 'attr.a'):
            (work/name).write_bytes(read('/'+name))
            result = subprocess.run([tools/'llvm-readobj', '--sections', '--symbols', '--relocations',
                                     work/name], check=True, capture_output=True)
            assert not result.stderr, result.stderr
        names = subprocess.check_output([tools/'llvm-nm', work/'inline.obj'])
        assert EXTERNAL in names
        subprocess.run([tools/'llvm-objcopy', *options, work/'clang.obj', work/'ref.obj'], check=True)
        reference = headers((work/'ref.obj').read_bytes())
        assert {k: v[-1] for k, v in attrs.items()} == {k: v[-1] for k, v in reference.items()}
        print('PASS LLVM objcopy COFF section flags')
        print('PASS LLVM readobj and nm')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT']/'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = group['suite']['llvm_tools']()
    if tools and not all((tools/name).is_file() for name in ('llvm-readobj', 'llvm-objcopy')):
        tools = None
    if args.require_llvm and not tools:
        parser.error('set LLVM_BIN to a directory containing llvm-readobj, llvm-objcopy, llvm-nm and llvm-ar')
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-target.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
