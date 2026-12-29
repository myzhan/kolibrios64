#!/usr/bin/env python3
"""Rewrite i386 objects, reindex mixed archives and run their native member."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
import zlib

HERE = Path(__file__).resolve().parent
ran = runpy.run_path(str(HERE/'check-ranlib.py'))
suite, bsd, ROOT, AR, RANLIB, inspect = (ran[key] for key in (
    'suite', 'bsd', 'ROOT', 'AR', 'RANLIB', 'inspect'))
COPY = '!/PROGRAMS/OBJCOPY.BIN '
STRIP = '!/PROGRAMS/STRIP.BIN '
HEADER = struct.Struct('<16sHHIIIIIHHHHHH')
SECTION = struct.Struct('<10I')
SYMBOL = struct.Struct('<IIIBBH')


def clang_object():
    source = b'''extern int external32(int);
        int payload32 = 40;
        int legacy32(void) {return external32(payload32) + 2;}
    '''
    return subprocess.check_output([os.environ.get('CLANG', 'clang'), '-target',
        'i386-unknown-linux-gnu', '-ffreestanding', '-g', '-gdwarf-4', '-fno-pic',
        '-x', 'c', '-c', '-', '-o', '-'], input=source)


def string(data, at):
    return data[at:data.index(0, at)].decode()


class Object:
    def __init__(self, data):
        self.data = data
        h = HEADER.unpack_from(data)
        assert h[0][:7] == b'\x7fELF\1\1\1' and h[1:4] == (1, 3, 1)
        assert h[8] == 52 and h[-3] == 40
        self.pos = h[6]
        self.table = [SECTION.unpack_from(data, self.pos+40*i) for i in range(h[-2])]
        labels = self.payload(h[-1])
        self.names = [string(labels, s[0]) for s in self.table]
        self.symbols = []
        if '.symtab' in self.names:
            idx = self.names.index('.symtab')
            sym = self.table[idx]
            assert sym[-1] == 16
            names = self.payload(sym[6])
            for at, value, size, info, other, section in SYMBOL.iter_unpack(self.payload(idx)):
                self.symbols.append((string(names, at), value, size, info, other, section))
            assert all((i < sym[7]) == (s[3] < 16) for i, s in enumerate(self.symbols))

    def payload(self, i):
        at, size = self.table[i][4:6]
        return self.data[at:at+size]

    def section(self, name):
        return self.payload(self.names.index(name))

    def relocs(self, name):
        idx = self.names.index(name)
        s = self.table[idx]
        assert s[1] in (4, 9) and self.names[s[6]] == '.symtab'
        assert self.names[s[7]] == name[5 if s[1] == 4 else 4:]
        fmt = struct.Struct('<IIi' if s[1] == 4 else '<II')
        assert s[-1] == fmt.size
        return [(off, info & 255, self.symbols[info >> 8][0], *addend)
                for off, info, *addend in fmt.iter_unpack(self.payload(idx))]


def inputs(obj):
    start = obj.pos+40*obj.names.index('.rel.text')
    at = obj.table[obj.names.index('.rel.text')][4]
    for off, fmt, value in [(5, 'B', 2), (16, 'H', 2), (18, 'H', 62), (32, 'I', 0xfffffff0),
                            (start+36, 'I', 24), (start+28, 'I', len(obj.table)),
                            (at+4, 'I', 0xfffffe01), (at, 'I', len(obj.section('.text'))-1)]:
        bad = bytearray(obj.data)
        struct.pack_into('<'+fmt, bad, off, value)
        yield bytes(bad)


def with_addends(obj):
    # Convert just the text relocation table into RELA. Keep the debug REL
    # tables, so the same input exercises both entry sizes.
    start = obj.pos+40*obj.names.index('.rel.text')
    data = bytearray(obj.data)
    new = b''.join(struct.pack('<IIi', off, info, -4)
                   for off, info in struct.iter_unpack('<II', obj.section('.rel.text')))
    struct.pack_into('<I', data, start+4, 4)
    struct.pack_into('<II', data, start+16, len(data), len(new))
    struct.pack_into('<I', data, start+36, 12)
    return bytes(data)+new


def check(work, kernel, llvm):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {key: manifest[key] for key in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN',
                                           '/PROGRAMS/AR.BIN', '/PROGRAMS/RANLIB.BIN')}
    obj = Object(clang_object())
    broken = list(inputs(obj))
    files = {'old.o': obj.data, 'rela.o': with_addends(obj), 'asset': bytes(range(17)),
             'answer.c': b'int answer(void) { return 42; }',
             'main.c': b'int answer(void); int main(void) { return answer(); }',
             **{f'bad{i}.o': data for i, data in enumerate(broken)}}
    for name, data in files.items():
        extra['/'+name] = work/name
        (work/name).write_bytes(data)
    edit = '-g --rename-section .text=.code --redefine-sym external32=callee32 -L payload32 '
    cases = [
        (COPY+'--info', 0), (STRIP+'--info', 0),
        (COPY+'-I binary -B i386 -O elf32-i386 /asset /blob.o', 0),
        (COPY+'-I elf32-i386 -O binary -j .data /blob.o /guard', 0),
        (COPY+'-F elf32-i386 '+edit+'/old.o /edit.o', 0), (COPY+edit+'/rela.o /explicit.o', 0),
        (STRIP+'-S -o /lean.o /old.o', 0), (STRIP+'-Felf32-i386 -o /none.o /old.o', 0),
        (COPY+'--add-symbol stamp=0xffffffff /none.o /new.o', 0),
        (COPY+'--compress-debug-sections /old.o /pack.o', 0),
        (COPY+'--decompress-debug-sections /pack.o /plain.o', 0),
        ('-c /answer.c -o /answer.o', 0),
        (AR+'rcs /mix.a /old.o /answer.o /blob.o', 0),
        (COPY+'--redefine-sym legacy32=moved32 /mix.a /re.a', 0),
        (STRIP+'-g -o /slim.a /re.a', 0),
        (COPY+'/slim.a /index.a', 0), (RANLIB+'/index.a', 0),
        ('/main.c /index.a -o /client.bin', 0), ('!/client.bin', 42),
        (COPY+'-I binary -B i386 -O elf64-x86-64 /asset /guard', 1),
        (COPY+'-O elf64-x86-64 /old.o /guard', 1), (COPY+'-O elf32-i386 /answer.o /guard', 1),
        (STRIP+'-g -Felf32-i386 -o /guard /mix.a', 1),
        (STRIP+'-N external32 -o /guard /old.o', 1),
        (COPY+'--set-start 0x100000000 /old.o /guard', 1),
        (COPY+'--change-section-vma .text=0x100000000 /old.o /guard', 1),
        (COPY+'--add-symbol overflow32=0x100000000 /old.o /guard', 1),
        *((STRIP+f'-g -o /guard /bad{i}.o', 1) for i in range(len(broken))),
    ]
    results = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases])
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status == expected and (status != 1 or log), (cmd, status, log[:240])
        if '--info' in cmd:
            assert b'elf32-i386' in log
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/guard') == files['asset']
    assert read('/old.o') == obj.data
    blob, lean = Object(read('/blob.o')), Object(read('/lean.o'))
    assert blob.section('.data') == files['asset']
    assert [(s[0], s[1]) for s in blob.symbols[1:]] == [
        ('_binary__asset_'+name, value) for name, value in [('start', 0), ('end', 17), ('size', 17)]]
    baseline = obj.relocs('.rel.text')
    assert {r[2] for r in baseline} == {'external32', 'payload32'}
    assert lean.relocs('.rel.text') == baseline
    assert not any('debug' in name for name in lean.names)
    assert Object(read('/none.o')).symbols == []
    assert Object(read('/new.o')).symbols[1][:2] == ('stamp', 0xffffffff)
    expected = [(off, kind, 'callee32' if name == 'external32' else name) for off, kind, name in baseline]
    for name, rel, add in [('edit.o', '.rel.code', ()), ('explicit.o', '.rela.code', (-4,))]:
        edited = Object(read('/'+name))
        assert edited.section('.code') == obj.section('.text')
        assert edited.relocs(rel) == [(*r, *add) for r in expected]
        assert next(s[3] for s in edited.symbols if s[0] == 'payload32') < 16
    packed, plain = Object(read('/pack.o')), Object(read('/plain.o'))
    compressed = 0
    for i, s in enumerate(packed.table):
        if not s[2] & 0x800:
            continue
        name = packed.names[i]
        assert struct.unpack_from('<III', packed.payload(i)) == (
            1, len(obj.section(name)), obj.table[obj.names.index(name)][8])
        assert zlib.decompress(packed.payload(i)[12:]) == plain.section(name) == obj.section(name)
        compressed += 1
    assert compressed
    members, symbols = inspect(read('/slim.a'))
    assert inspect(read('/index.a')) == (members, symbols)
    assert sorted(symbols) == sorted([('moved32', 'old.o'), ('payload32', 'old.o'),
        ('answer', 'answer.o'), *((s[0], 'blob.o') for s in blob.symbols[1:])])
    assert Object(members[0][1]).relocs('.rel.text') == baseline
    assert members[1][1][:5] == b'\x7fELF\2'
    print(f'PASS {len(cases)} guest commands, i386 REL/RELA, binary, zlib, overflow and output guards')
    print('PASS mixed ELF32/ELF64 ar, objcopy, strip, ranlib, KTCC selective link and execution')
    if llvm:
        def invoke(tool, *args):
            run = subprocess.run([llvm/tool, *args], cwd=work, capture_output=True, check=True)
            assert not run.stderr, run.stderr
            return run.stdout
        for name in ('blob.o', 'lean.o', 'edit.o', 'pack.o', 'plain.o', 'slim.a'):
            (work/name).write_bytes(read('/'+name))
            invoke('llvm-readobj', '--sections', '--symbols', '--relocations', name)
        invoke('llvm-objcopy', '-O', 'binary', '-j', '.data', 'blob.o', 'bytes')
        assert (work/'bytes').read_bytes() == files['asset']
        invoke('llvm-strip', '-g', '-o', 'ref.o', 'old.o')
        assert Object((work/'ref.o').read_bytes()).relocs('.rel.text') == baseline
        assert invoke('llvm-nm', '-g', 'lean.o') == invoke('llvm-nm', '-g', 'ref.o')
        assert b'moved32 in old.o' in invoke('llvm-nm', '--print-armap', 'slim.a')
        print('PASS LLVM readobj, objcopy, strip, nm and archive map interoperability')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = bsd['llvm_tools']()
    if tools and not all((tools/name).is_file() for name in ('llvm-readobj', 'llvm-strip', 'llvm-objcopy')):
        tools = None
    if not tools and args.require_llvm:
        parser.error('LLVM_BIN must contain llvm-readobj, llvm-nm, llvm-strip and llvm-objcopy')
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-elf32.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), tools)
