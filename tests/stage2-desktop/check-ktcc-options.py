#!/usr/bin/env python3
"""Check KTCC language modes, ELF64 tentative definitions and freestanding startup."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))


def symbols(data, *, types=False):
    assert data[:7] == b'\x7fELF\x02\x01\x01'
    offset, = struct.unpack_from('<Q', data, 40)
    sections = list(struct.iter_unpack('<IIQQQQIIQQ', data[offset:]))
    sym, = [sh for sh in sections if sh[1] == 2]
    strings = sections[sym[6]][4]
    result = {}
    for pos in range(sym[4], sym[4]+sym[5], sym[9]):
        idx, info, _, part, value, size = struct.unpack_from('<IBBHQQ', data, pos)
        if idx:
            start = strings+idx
            name = data[start:data.index(b'\0', start)].decode()
            result[name] = (info if types else info >> 4), part, value, size
    return result


SOURCES = {
    '/first/pick.h': '''
        #ifdef REPEATED
        #error duplicate include directory
        #endif
        #define REPEATED
        #include_next <pick.h>
    ''',
    '/second/pick.h': '#define RESULT 42\n',
    '/flags.o': '''
        #include <limits.h>
        #include <pick.h>
        #include <stdio.h>
        #if !defined(__CHAR_UNSIGNED__) || CHAR_MIN != 0 || CHAR_MAX != 255
        #error inconsistent unsigned char
        #endif
        #ifdef __STRICT_ANSI__
        #error wrong dialect
        #endif
        struct A { int v; };
        struct B { struct A; };
        struct A original=((struct A){42});
        int main(void) {
            struct B x;
            char a=255;
            signed char b=255;
            int $answer=RESULT;
            x.v=0 ?: $answer;
            if (x.v!=42 || original.v!=42 || a!=255 || b!=-1) return 1;
            puts("unsigned and extensions OK");
            return 0;
        }
    ''',
    '/signed.c': '''
        #include <limits.h>
        #include <stdio.h>
        #if defined(__CHAR_UNSIGNED__) || CHAR_MIN != -128 || CHAR_MAX != 127
        #error inconsistent signed char
        #endif
        #if !defined(__STRICT_ANSI__) || defined(__ASSEMBLER__) || __STDC_VERSION__ != 199901L
        #error language state mismatch
        #endif
        int answer(void);
        int main(void) {
            char c=255;
            if (c!=-1 || answer()!=42) return 1;
            puts("signed and assembly OK");
            return 0;
        }
    ''',
    '/asm.txt': '''
        #ifndef __ASSEMBLER__
        #error missing assembly mode
        #endif
        .text
        .globl answer
        answer:
            mov $ANSWER, %eax
            ret
    ''',
    '/gnu.c': 'int g(void) { return 0 ?: 42; }\n',
    '/wide.c': '''
        long pool[4] __attribute__((aligned(16)));
        long head, tail=20;
        static long private;
        long wide(void) { pool[3]=++private; return pool[3]; }
    ''',
    '/small.c': '''
        long pool[1], head=21;
        long tail;
        static long private;
        long small(void) { return ++private + head + tail; }
    ''',
    '/check.c': '''
        #include <stdio.h>
        extern long pool[4];
        long wide(void), small(void);
        int main(void) {
            if (((unsigned long)pool & 15) || pool[3] || wide()!=1 || small()!=42 ||
                pool[3]!=1 || wide()!=2 || small()!=43) return 1;
            puts("common OK");
            return 0;
        }
    ''',
    '/bare.c': r'''
        long k64_call(long,long,long,long,long);
        int code=31;
        int _start(char *p) {
            if(!p || p[0]!='r' || p[3]!=' ' || p[4]!='a' || p[7]) return 1;
            k64_call(14,1,(long)"raw args OK\r\n",13,0);
            return code;
        }
    ''',
    '/crt.c': 'int __k64_start(char *args) { return 57; }\n',
    '/data.c': 'int _start=1;\n',
    '/none.c': 'int main(void) { return 0; }\n',
    '/lib.c': 'int puts(const char *); int _start(char *p) { return puts("oops"); }\n',
}

# One argument per line keeps the guest keyboard path short.
JOBS = {
    'uf': '-fno-signed-char -fms-extensions -fold-struct-init-code -fdollars-in-identifiers -fnormalize-inc-dirs '
          '-I/first -I/first/. -I/second -std=c99 -std=gnu99 -x c -run /flags.o',
    'sf': '-funsigned-char -fsigned-char -std=c99 -DANSWER=42 -xassembler-with-cpp '
          '/asm.txt -x none -run /signed.c',
    'sym': '-fleading-underscore -c /gnu.c',
    'wide': '-fcommon -c /wide.c /small.c',
    'rel': '-r -o /pair.o /wide.o /small.o',
    'obj': '/pair.o -run /check.c',
    'src': '-fcommon /small.c /wide.c -run /check.c',
    'bare': '-nostdlib -o /bare.bin /bare.c',
    'crt': '-nostdlib /crt.c',
}
FAILURES = {
    'dupe': ('-fcommon -fno-common /wide.c /small.c', '/small.c:'),
    'iso': ('-std=c99 -c /gnu.c', '/gnu.c:'),
    'lang': ('-x unknown /gnu.c', 'tcc: error: unsupported language'),
    'std': ('-std=c11 /none.c', 'tcc: error: unsupported C standard'),
    'flag': ('-fnot-a-flag /none.c', 'tcc: error: unsupported option'),
    'data': ('-nostdlib /data.c', 'tcc: error: invalid native entry'),
    'none': ('-nostdlib /none.c', 'tcc: error: -nostdlib requires'),
    'amb': ('-nostdlib /bare.c /crt.c', 'tcc: error: ambiguous -nostdlib'),
    'lib': ('-nostdlib /lib.c', 'tcc: error: undefined symbol'),
    'run': ('-nostdlib -run /crt.c', 'tcc: error: -run requires'),
}


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in apps}
    commands = dict(JOBS)
    commands.update({name: '-o /bare.bin ' + cmd for name, (cmd, _) in FAILURES.items()})
    sources = dict(SOURCES)
    for name, cmd in commands.items():
        sources['/' + name] = '\n'.join(cmd.split())
    for i, (name, source) in enumerate(sources.items()):
        path = work / f'source-{i}'
        path.write_text(source)
        manifest[name.upper()] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])

    def volume():
        return ktcc['Fat32'](disk.read_bytes(), long_names=True)

    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)

        def execute(job, expected=None, status=0):
            run('tcc @/' + job if job in commands else job)
            if expected:
                line(expected)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        execute('uf', 'unsigned and extensions OK')
        execute('sf', 'signed and assembly OK')
        execute('sym', 'TCC: /gnu.o')
        syms = symbols(volume().read('/gnu.o'))
        assert '_g' in syms and 'g' not in syms, syms
        print('PASS KTCC signedness, C99 and GNU modes, MS fields, dollar names, paths, -x and ELF decoration')

        execute('wide', 'TCC: /small.o')
        execute('rel', 'TCC: /pair.o')
        fs = volume()
        for path in ('/wide.o', '/pair.o'):
            syms = symbols(fs.read(path))
            assert syms['pool'] == (1, 0xfff2, 16, 32), syms
            assert syms['private'][0] == 0 and syms['private'][1] != 0xfff2, syms
        assert syms['tail'][1] != 0xfff2 and syms['head'][1] != 0xfff2, syms
        execute('obj', 'common OK')
        execute('src', 'common OK')
        print('PASS KTCC COMMON size and alignment, strong definitions, static BSS and partial links')

        execute('bare', 'TCC: /bare.bin')
        bare = volume().read('/bare.bin')
        assert bare[:8] == b'K64APP01' and len(bare) < 4096
        execute('term --exec /bare.bin raw arg', 'raw args OK', 31)
        execute('crt', 'TCC: /crt.bin')
        execute('term --exec /crt.bin', status=57)
        print('PASS KTCC -nostdlib direct syscall, raw parameters, data startup and both entry names')
        for job, (_, expected) in FAILURES.items():
            execute(job, expected, 1)
            assert volume().read('/bare.bin') == bare, job
        print('PASS KTCC option, duplicate, missing CRT, unresolved and invalid entry diagnostics')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-opts.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
