#!/usr/bin/env python3
"""Exercise K64 objcopy/strip on linked AMD64 ELF images without executing them."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
padding = runpy.run_path(str(HERE/'check-objcopy-padding.py'))
bsd = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))
ROOT = suite['ROOT']
COPY = '!/SYS/DEVELOP/OBJCOPY '
STRIP = '!/SYS/DEVELOP/STRIP '
HEADER = struct.Struct('<16sHHIQQQIHHHHHH')
PROGRAM = struct.Struct('<II6Q')
SECTION = struct.Struct('<II4QIIQQ')
SYMBOL = struct.Struct('<IBBHQQ')
RELA = struct.Struct('<QQq')
LINKED = ('high', 'pie', 'shared', 'import')


def edit(data, *changes):
    out = bytearray(data)
    for offset, fmt, value in changes:
        struct.pack_into('<'+fmt, out, offset, value)
    return bytes(out)


class Image:
    def __init__(self, data):
        self.data = data
        h = HEADER.unpack_from(data)
        assert h[0][:7] == b'\x7fELF\2\1\1' and h[1] in (2, 3) and h[2:4] == (62, 1)
        assert h[8:10] == (64, 56) and h[11] == 64
        self.offset = h[6]
        self.sections = list(SECTION.iter_unpack(data[h[6]:h[6]+h[12]*64]))
        count = self.sections[0][7] if h[10] == 65535 else h[10]
        self.segments = list(PROGRAM.iter_unpack(data[h[5]:h[5]+count*56]))
        self.end = max([h[5]+count*56] + [p[2]+p[5] for p in self.segments if p[0] and p[5]])
        strings = self.bytes(h[-1])
        self.names = [strings[s[0]:strings.index(0, s[0])].decode() for s in self.sections]
        assert len(self.names) == len(set(self.names))

    def bytes(self, index):
        s = self.sections[index]
        assert s[1] != 8
        return self.data[s[4]:s[4]+s[5]]

    def header(self, name):
        return self.sections[self.names.index(name)]

    def field(self, name, delta):
        return self.offset + 64*self.names.index(name) + delta

    def refs(self, section):
        rel = self.header(section)
        strings = self.bytes(self.sections[rel[6]][6])
        symbols = []
        for pos, info, other, sh, value, size in SYMBOL.iter_unpack(self.bytes(rel[6])):
            name = strings[pos:strings.index(0, pos)]
            symbols.append((name, info, other, self.names[sh] if sh < 0xff00 else sh, value, size))
        return [(site, info & 0xffffffff, symbols[info >> 32], addend)
                for site, info, addend in RELA.iter_unpack(self.bytes(self.names.index(section)))]


def compare(before, after, strip_all):
    a, b = Image(before), Image(after)
    # Only e_shoff, e_shnum and e_shstrndx can change in the loaded prefix.
    assert a.end == b.end and a.segments == b.segments
    assert after[:40] == before[:40] and after[48:60] == before[48:60]
    assert after[64:b.end] == before[64:a.end] and b.offset >= b.end
    assert not any(n.startswith(('.debug', '.rela.debug')) for n in b.names)
    assert ('.symtab' in b.names) == ('.symtab' in a.names and not strip_all)
    for name, s in zip(a.names, a.sections):
        if s[2] & 2:
            out = b.header(name)
            assert out[1:6] == s[1:6] and out[8:] == s[8:], name
            assert b.names[out[6]] == a.names[s[6]]
            if s[1] == 4 or s[2] & 64:
                assert b.names[out[7]] == a.names[s[7]]
            else:
                assert out[7] == s[7]
        elif s[1] == 4 and not name.startswith('.rela.debug'):
            if strip_all:
                assert name not in b.names
            else:
                assert b.refs(name) == a.refs(name), name


def fixtures(work, llvm):
    # High-address executable, PIE and a versioned library with PLT calls,
    # external data, packed local pointer relocations and a constructor.
    src = b'''static volatile int inner = 13;
    int answer = 42, scratch[32];
    volatile int *references[] = { &inner, &inner, &inner, &inner };
    __attribute__((constructor)) static void setup(void) { scratch[3] = inner; }
    #ifdef SHARED
    extern int external(void);
    int (*hook)(void) = external;
    int entry(void) {return *references[1] + answer + external() + hook();}
    #else
    int entry(void) {return *references[1] + answer + scratch[3];}
    #endif
    '''
    cc = [os.environ.get('CLANG', 'clang'), '-target', 'x86_64-linux-gnu', '-ffreestanding',
          '-fPIC', '-g', '-gdwarf-4', '-fasynchronous-unwind-tables', '-x', 'c', '-c', '-']
    ld = [llvm/'ld.lld', '-melf_x86_64', '--emit-relocs', '--build-id', '--hash-style=both']
    (work/'exports').write_text('LIB_1 { global: entry; answer; references; local: *; };\n')
    files = {}
    for name, flags in [('high', ['-static', '--image-base=0x100400000', '-e', 'entry']),
                        ('pie', ['-pie', '-e', 'entry']),
                        ('shared', ['-shared', '--version-script=exports', '--pack-dyn-relocs=relr'])]:
        defs = ['-DSHARED'] if name == 'shared' else []
        subprocess.run([*cc, *defs, '-o', name+'.o'], input=src, cwd=work, check=True)
        subprocess.run([*ld, *flags, name+'.o', '-o', name], cwd=work, check=True)
        files[name] = (work/name).read_bytes()
    # A direct PC-relative reference in the executable requires the loader to
    # copy a versioned symbol into BSS. Its address is also above 4 GiB.
    subprocess.run([*cc, '-fPIE', '-fdirect-access-external-data', '-o', 'import.o'], cwd=work, check=True,
                   input=b'extern int answer; int probe(void) {return answer;}')
    subprocess.run([*ld, '--image-base=0x100400000', '-e', 'probe', '--allow-shlib-undefined',
                    'import.o', 'shared', '-o', 'import'], cwd=work, check=True)
    files['import'] = (work/'import').read_bytes()
    return files


def check(work, kernel, llvm):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: manifest[p] for p in ('/SYS/DEVELOP/OBJCOPY', '/SYS/DEVELOP/STRIP')}
    rom = padding['linked'](vma=0x100405000)
    files = {'rom': rom, 'ext': edit(rom, (56, 'H', 65535), (256+44, 'I', 2)),
             'guard': b'unchanged'}
    cases = [(STRIP+'--info', 0), (COPY+'/rom /plain', 0),
             (STRIP+'-F elf64-x86-64 -g -o /rom.g /rom', 0),
             (COPY+'-S /ext /ext.s', 0)]
    bad = [
        edit(rom, (56, 'H', 0)), edit(rom, (54, 'H', 32)),
        edit(rom, (64, 'I', 0), (120, 'I', 0)), edit(rom, (64+48, 'Q', 3)),
        edit(rom, (120+16, 'Q', 2**64-8)), edit(rom, (120+24, 'Q', 2**64-2)),
        edit(rom, (120+16, 'Q', 0x400002)), edit(rom, (120+24, 'Q', 0x100000002)),
        edit(rom, (256+64+16, 'Q', 0x100405001)), edit(rom, (256+192+32, 'Q', 17)),
        edit(rom, (256+256+24, 'Q', 176)),
    ]
    for option in ('-R .boot', '--set-start 1', '--rename-section .boot=.test',
                   '--only-keep-debug', '--reverse-bytes=2', '-O pe-x86-64'):
        cases.append((COPY+option+' /rom /guard', 1))
    if llvm:
        files.update(fixtures(work, llvm))
        high, so = Image(files['high']), Image(files['shared'])
        assert min(r[0] for r in high.refs('.rela.text')) > 0xffffffff
        assert all(name in so.names for name in ('.dynsym', '.gnu.version', '.gnu.version_d',
                   '.rela.dyn', '.rela.plt', '.relr.dyn', '.init_array', '.eh_frame', '.debug_info'))
        assert so.header('.relr.dyn')[5] >= 16
        imported = Image(files['import'])
        assert '.gnu.version_r' in imported.names
        index, (site, _, sym, _) = next((i, r) for i, r in enumerate(imported.refs('.rela.dyn'))
                                       if r[1] == 5)
        assert site > 0xffffffff and sym[0] == b'answer' and sym[-1] == 4
        copy_reloc = imported.header('.rela.dyn')[4] + index*RELA.size
        copy_symbol = RELA.unpack_from(imported.data, copy_reloc)[1] >> 32
        copy_size = imported.header('.dynsym')[4] + copy_symbol*SYMBOL.size + 16
        for name in LINKED:
            cases += [(COPY+f'--strip-debug /{name} /{name}.g', 0),
                      (STRIP+f'-s -o /{name}.s /{name}.g', 0),
                      (COPY+f'-O binary /{name}.s /{name}.bin', 0)]
        cases += [(COPY+'-F binary /shared /inplace', 0), (STRIP+'/inplace', 0),
                  (STRIP+'-K entry -s -o /kept /high', 0),
                  (STRIP+'-N answer -o /guard /high', 1)]
        bad += [edit(high.data, (high.header('.rela.text')[4], 'Q', 0)),
                edit(imported.data, (copy_reloc, 'Q', site & 0xffffffff)),
                edit(imported.data, (copy_size, 'Q', 0x100000004)),
                edit(so.data, (so.header('.rela.dyn')[4]+12, 'I', 0xffffff)),
                edit(so.data, (so.header('.rela.plt')[4], 'Q', 2**32+so.header('.got.plt')[3])),
                edit(so.data, (so.header('.dynsym')[4]+24+6, 'H', so.names.index('.debug_info'))),
                edit(so.data, (so.header('.relr.dyn')[4], 'Q', 3)),
                edit(so.data, (so.header('.relr.dyn')[4], 'Q', 2**64-4)),
                edit(so.data, (so.header('.relr.dyn')[4], 'Q', so.header('.bss')[3]+so.header('.bss')[5]-8),
                     (so.header('.relr.dyn')[4]+8, 'Q', 3))]
        for name, size in (('.dynsym', 16), ('.dynamic', 8), ('.init_array', 4),
                           ('.rela.dyn', 12), ('.relr.dyn', 4)):
            bad.append(edit(so.data, (so.field(name, 56), 'Q', size)))
    for i, data in enumerate(bad):
        files[f'bad{i}'] = data
        cases.append((STRIP+f'-s -o /guard /bad{i}', 1))
    for name, data in files.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    results = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases])
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status == expected and (status != 1 or log), (cmd, status, log[:300])
    assert b'elf64-x86-64 linked image stripping' in results[0][1]
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/guard') == files['guard'] and read('/plain') == rom
    compare(rom, read('/rom.g'), False)
    compare(files['ext'], read('/ext.s'), True)
    if llvm:
        for name in LINKED:
            original = files[name]
            subprocess.run([llvm/'llvm-objcopy', '-O', 'binary', name, 'flat'], cwd=work, check=True)
            expected = (work/'flat').read_bytes()
            assert read('/'+name+'.bin') == expected
            for suffix in ('.g', '.s'):
                data = read('/'+name+suffix)
                compare(original, data, suffix == '.s')
                assert len(data) < len(original)
                output = work/(name+suffix)
                output.write_bytes(data)
                subprocess.run([llvm/'llvm-objcopy', '-O', 'binary', output, 'new'], cwd=work, check=True)
                assert (work/'new').read_bytes() == expected
                if name in ('shared', 'import'):
                    reports = [subprocess.check_output([llvm/'llvm-nm', '-D', '-P', f], cwd=work)
                               for f in (name, output)]
                    assert reports[0] == reports[1] and b'answer' in reports[0]
        assert read('/inplace') == read('/shared.s')
        (work/'kept').write_bytes(read('/kept'))
        names = subprocess.check_output([llvm/'llvm-nm', '-P', 'kept'], cwd=work).splitlines()
        assert len(names) == 1 and names[0].startswith(b'entry T '), names
        print('PASS LLVM high addresses, PIE, RELA, versioned symbols, PLT, RELR, COPY and flattened bytes')
    print(f'PASS {len(cases)} guest ELF64 image commands, preserved program segments and output guards')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    llvm = bsd['llvm_tools']()
    if llvm and not all((llvm/name).is_file() for name in ('ld.lld', 'llvm-objcopy', 'llvm-nm')):
        llvm = None
    if not llvm and args.require_llvm:
        parser.error('set LLVM_BIN to the directory containing ld.lld, llvm-objcopy and llvm-nm')
    with tempfile.TemporaryDirectory(prefix='elf64.') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), llvm)
