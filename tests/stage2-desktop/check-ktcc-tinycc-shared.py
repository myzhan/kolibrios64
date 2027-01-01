#!/usr/bin/env python3
"""Produce and consume K64LIB03 with the SDK build of the original TinyCC driver."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
shared = runpy.run_path(str(HERE/'check-ktcc-shared.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: v for p, v in files.items() if p.startswith((SDK+'TINYCC/', SDK+'MODULE/')) or p in
             (SDK+'LIB/LIBC.A', SDK+'BUILD/TINYCC.RSP', '/LIB/UNICODE.K64', SDK+'LIB/UNICODE.DEF')}
    extra['/x.c'] = HERE/'ktcc-shared-math.c'
    extra['/main.c'] = HERE/'ktcc-shared-main.c'
    for name, body in {
        'data.c': 'long value = 0x100000003L; long *ptr = &value;\n',
        'use.c': 'extern long value, *ptr; int main(void){return ptr!=&value || *ptr!=0x100000003L;}\n',
        'libtest.def': 'LIBRARY /data.k64\nEXPORTS\nvalue\nptr\n',
        'empty.c': 'static int local(void){ return 123; }\n',
        'bad.c': 'extern int missing(void); int test(void){ return missing(); }\n',
        'block.k64/leaf': 'directory marker',
        'keep.def': 'original definition\n',
    }.items():
        path = work/Path(name).name
        path.write_text(body)
        extra['/'+name] = path
    boundaries = runpy.run_path(str(HERE/'check-ktcc-boundaries.py'))
    attrs = runpy.run_path(str(HERE/'check-ktcc-attributes.py'))
    clang = boundaries['clang']
    invalid = [
        b'void f(void) __attribute__((constructor(-1))) {}',
        b'void f(void) __attribute__((destructor(65536))) {}',
        b'void f(void) __attribute__((constructor(1ULL<<32))) {}',
        b'void f(void) __attribute__((constructor(3.5))) {}',
        b'void f(void) __attribute__((destructor(1,2))) {}',
        b'extern int n; void f(void) __attribute__((constructor(n))) {}',
        b'static int x __attribute__((constructor));',
        b'int f(void) __attribute__((destructor)) {return 1;}',
        b'void f(int n) __attribute__((constructor)) {}',
        b'int main(void) {int x __attribute__((destructor)); return 0;}',
        b'void f(void) __attribute__((constructor(1),constructor(2)));',
        b'void f(void) __attribute__((destructor(20)));'
        b'void f(void) __attribute__((__destructor__(21))) {}',
    ]
    for name, data in {
        **{f'attr{i}.c':source for i,source in enumerate(invalid)},
        'common.h': attrs['HEADER'], 'proto.c': attrs['HEADER'],
        'left.c': attrs['LEFT'], 'right.c': attrs['RIGHT'], 'plain.c': attrs['PLAIN'],
        'hooks.c': attrs['MODULE'], 'caller.c': boundaries['ENTRY'],
        'tail.c': b'''
            void mark(char);
            static void tagged(void) __asm__("renamed") __attribute__((__constructor__(101)));
            static void tagged(void) {mark('R');}
            static void a(void) __attribute__((constructor(120))), plain(void);
            __attribute__((constructor(120))) static void b(void), c(void);
            static void c(void) {mark('3');}
            static void a(void) {mark('1');}
            static void plain(void) {mark('?');}
            static void b(void) {mark('2');}
            static void z(void) __attribute__((constructor(65535))) {mark('Z');}
            static void last(void) __attribute__((constructor())) {mark('T');}
        ''',
        'other.o': clang(b'''
            void mark(char);
            static void __attribute__((constructor(110))) op(void) {mark('X');}
            static void __attribute__((destructor(120))) cl(void) {mark('Z');}
        '''),
        'trace.o': clang(boundaries['TRACE']),
        'cb.o': clang(boundaries['CALLBACKS']),
        'arrays.c': boundaries['ARRAYS'],
        'registry.c': boundaries['REGISTRY'] + boundaries['SINGLE'] + boundaries['ENTRY'],
        'auto.c': boundaries['AUTO'],
        'mix.c': boundaries['MIXED'],
        'early.o': clang(boundaries['priority_unit']('a','.120',True)),
        'late.o': clang(boundaries['priority_unit']('b','.301',True)),
        'badarray.c': b'int entry __attribute__((section(".init_array.65536")))=7;',
        'huge.c': b'volatile char bytes[3<<20]; void set(void) {bytes[sizeof(bytes)-1]=42;}'
                  b'void (*init)(void) __attribute__((section(".init_array")))=set;'
                  b'int main(void){return bytes[sizeof(bytes)-1];}',
    }.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    cases = []
    def add(cmd, marker=b'', status=0):
        cases.append((cmd, marker, status))

    add('@'+SDK.lower()+'build/tinycc.rsp -o /cc')
    add('!/cc -shared -MD -o /math.k64 /x.c -lunicode')
    add('/main.c /math.def -o /app')
    add('!/app', b'KTCC shared OK')
    add('!/cc /main.c /math.def -o /client')
    add('!/client', b'KTCC shared OK')
    add('/x.c -shared -lunicode -o /other.k64')
    add('!/cc -L/ -lother -run /main.c child')
    add('!/cc -shared /data.c')
    add('!/cc -L/ /use.c -ltest -o /read')
    add('!/read')
    add('!/cc -c /x.c -o /x.o')
    add('!/cc -shared -soname /alias.k64 /x.o -lunicode -o /named.k64')
    add('!/cc @'+SDK.lower()+'build/tinycc.rsp -o /cc2')
    add('!/cc2 -shared -o /counter.k64 '+SDK.lower()+'module/counter.c -lunicode')
    add('!/cc2 -run '+SDK.lower()+'module/dynamic.c', b'Dynamic counter reloaded OK')
    add('!/cc2 -shared -DLARGE_MODULE /x.c -lunicode -o /large.k64')
    add('!/cc /main.c /large.def -o /big')
    add('!/big', b'KTCC shared OK')
    add('!/cc -nostdlib -shared /data.c -o /data.so')
    add('!/cc -static -shared /x.c -o /math.k64', b'cannot combine', 1)
    add('!/cc -shared /empty.c -o /math.k64', b'no public module exports', 1)
    add('!/cc -shared /bad.c -o /math.k64', b'missing', 1)
    add('!/cc -shared -soname sub/file /data.c -o /math.k64', b'invalid module name', 1)
    add('!/cc -shared /data.c -o /math.def', b'would replace', 1)
    add('!/cc -shared /data.c -o /DATA.C', b'would replace input', 1)
    add('!/cc -shared /data.c /math.def -o /math.k64', b'would replace input', 1)
    add('!/cc -shared /data.c -o /math.k64 -MD -MF /MATH.def', b'would replace', 1)
    add('!/cc -shared /data.c -o /math.k64 -MD -MF /DATA.c', b'would replace input', 1)
    add('!/cc -shared /data.c -o /block.k64', b'/block.k64', 1)
    add('!/cc -shared -MD -o /math.k64 /x.c -lunicode')
    add('!/cc -shared /data.c -o /math.k64 -MD -MF /absent/side.d', b'/absent/side.d', 1)
    add('!/cc -shared /data.c -o /keep.k64 -MD -MF /absent/file.d', status=1)
    add('!/app', b'KTCC shared OK')
    add('!/cc2 -run /registry.c', status=17)
    add('!/cc2 /trace.o /auto.c -o /auto')
    add('!/auto', b'ABMRLC', 42)
    add('!/auto E', b'ABMLC', 37)
    add('!/auto X', b'ABM', 39)
    add('!/cc2 /trace.o -run /mix.c', b'AMBRLC', 42)
    add('!/cc2 /cb.o -run /arrays.c', status=42)
    add('!/cc2 /late.o /early.o -run /auto.c', b'abABMRL21', 42)
    add('!/cc2 -run /huge.c', status=42)
    add('!/cc2 /badarray.c /auto.c -o /auto', b'invalid callback array', 1)
    add('!/auto', b'ABMRLC', 42)
    add('!/cc -run /plain.c', status=42)
    add('!/cc -c /proto.c -o /proto.o')
    add('!/cc -Wunsupported -Werror -c /left.c -o /left.o')
    add('!/cc2 -c /right.c -o /right.o')
    add('!/cc2 -c /tail.c -o /tail.o')
    add('!/cc2 /tail.o -run /auto.c', b'R312ZTMRL', 42)
    add('!/cc /left.c /right.c -run /auto.c', b'ABFCGMRLEHDC', 42)
    add('!/cc2 -r /left.o /other.o -o /mid.o')
    add('!/cc -r /mid.o /right.o -o /all.o')
    add('!/cc2 /all.o /auto.c -o /attrs')
    add('!/attrs', b'AXBFCGMRLEHZDC', 42)
    add('!/attrs E', b'AXBFCGMLEHZDC', 37)
    add('!/attrs X', b'AXBFCGM', 39)
    add('!/cc /all.o -run /mix.c', b'MAXBFCGRLEHZDC', 42)
    for i in range(len(invalid)):
        add(f'!/cc2 -c /attr{i}.c -o /all.o', b'callback', 1)
    add('/all.o /auto.c -o /cross')
    add('!/cross', b'AXBFCGMRLEHZDC', 42)
    add('!/cc2 -shared /hooks.c -o /hooks.k64')
    add('!/cc /caller.c /hooks.def -o /callhooks')
    add('!/callhooks', status=42)
    results = suite['run_batch'](work, bin_dir, extra, [c[0] for c in cases], memory=256)
    for (cmd, marker, expected), (status, log) in zip(cases, results, strict=True):
        assert status == expected and marker in log, (cmd, status, log)
        if expected in (37, 39, 42):
            assert log == marker, (cmd, log)  # no duplicate callbacks or cleanup after _Exit
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    inspect = attrs['inspect']
    inspect(fs.read('/proto.o'), {})
    inspect(fs.read('/left.o'), {
        '.init_array.0':['first'], '.init_array.120':['reg'], '.init_array.500':['both'],
        '.fini_array.30':['both'], '.fini_array.120':['closeleft'], '.fini_array':['after'],
    })
    inspect(fs.read('/right.o'), {'.init_array.120':['another'], '.init_array':['unnumbered'],
                                  '.fini_array.120':['both']})
    inspect(fs.read('/tail.o'), {'.init_array.101':['renamed'], '.init_array.120':['c','a','b'],
                                 '.init_array.65535':['z'],
                                 '.init_array':['last']})
    shared['check_library'](fs.read('/math.k64'), fs.read('/math.def'))
    deps = fs.read('/math.d').lower()
    assert b'/x.c' in deps and b'unicode.def' in deps, deps
    assert fs.read('/data.k64')[:8] == b'K64LIB03'
    assert fs.read('/named.def').lower().startswith(b'library /alias.k64')
    elf = fs.read('/data.so')
    assert elf[:5] == b'\x7fELF\x02' and struct.unpack_from('<H', elf, 16)[0] == 3
    assert fs.read('/data.c') == (work/'data.c').read_bytes()
    assert fs.read('/block.k64/leaf') == b'directory marker'
    assert fs.read('/keep.def') == (work/'keep.def').read_bytes()
    assert not any(f.name.upper() in ('BLOCK.DEF', 'KEEP.K64') for f in fs.readdir('/'))
    print('PASS native shared output, imports, .def lookup, exported data, pointers and isolated BSS')
    print('PASS section boundaries, ordered ELF64 callback arrays, explicit iteration, exit and _Exit')
    print('PASS TinyCC constructors and destructors, priority inheritance, Clang and KTCC links,',
          len(invalid),'rejected declarations')
    print('PASS freestanding ELF64 shared output, dependency paths, input protection and rollback')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tinycc-shared.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
