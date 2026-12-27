#!/usr/bin/env python3
"""Check original-style KTCC CRT0 and TINY objects on K64APP01."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-options.py'))
ROOT, ktcc, setup, builder, symbols = (
    suite[key] for key in ('ROOT', 'ktcc', 'setup', 'builder', 'symbols'))
LIB = '/KOLIBRIOS/DEVELOP/TCC/LIB/'
COMMON = '''
extern char __path[], __argv[];
static int same(const char *a, const char *b) {
    while (*a && *a==*b) { ++a; ++b; }
    return *a==*b;
}
'''
SOURCES = {
    '/args.c': COMMON+'''
        extern int __argc;
        int main(int argc, char **argv) {
            if (__argc!=argc || argv[argc] || argv[0]!=__path) return 1;
            if (!same(__path,"/probe.bin") && !same(__path,"/args.c")) return 2;
            if (argc==1 && !__argv[0]) return 39;
            if (argc!=5 || argv[1]!=__argv || !same(argv[1],"alpha")) return 3;
            if (!same(argv[2],"two words") || *argv[3] || !same(argv[4],"tail")) return 4;
            __argv[0]='A';
            return argv[1][0]=='A'?42:5;
        }
    ''',
    '/raw.c': COMMON+r'''
        #ifndef ENTRY
        #define ENTRY start
        #endif
        #ifdef USE_LIBC
        unsigned long strlen(const char *);
        #endif
        int ENTRY(char *raw) {
            #ifdef USE_LIBC
            if (strlen(raw)!=25) return 4;
            #endif
            if (!same(__path,"/probe.bin")) return 1;
            if (!same(__argv,"alpha \"two words\" \"\" tail") || !same(raw,__argv)) return 2;
            __argv[0]='X';
            return raw[0]=='a'?43:3;
        }
    ''',
    '/hooks.c': COMMON+'''
        extern int __argc;
        int atexit(void (*fn)(void));
        void _Exit(int);
        static void done(void) {
            if (__argc==2 && same(__path,"/probe.bin") && same(__argv,"hook")) _Exit(73);
        }
        int main(void) { return atexit(done); }
    ''',
    '/lib.c': 'unsigned long strlen(const char *); int main(void){return strlen("linked");}\n',
    '/empty.c': 'int data;\n',
}


def verify_objects(crt, tiny):
    normal, minimal = symbols(crt), symbols(tiny)
    assert normal['start'] == normal['_start'] and normal['start'][1]
    assert normal['__argc'][1] and '__argc' not in minimal
    for sym in (normal, minimal):
        assert sym['__argv'][1] == sym['__path'][1] != 0
        assert abs(sym['__argv'][2]-sym['__path'][2]) == 4096
    assert 'start' not in minimal and '_start' not in minimal


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    names = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             LIB+'LIBC.A', LIB+'CRT0.O', LIB+'TINY.O')
    manifest = {p: files[p] for p in names}
    verify_objects(*(Path(manifest[LIB+name]).read_bytes() for name in ('CRT0.O', 'TINY.O')))
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    runner = work / 'crt.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'ktcc-crt.asm', runner],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/CRT.BIN'] = runner
    for name, source in SOURCES.items():
        path = work / name[1:]
        path.write_text(source)
        manifest[name.upper()] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        _, run, line, _ = ktcc['compiler_session'](art, disk, timeout=100)
        run('term --exec /crt.bin')
        line('[Program exited] Status 0')
    read = ktcc['Fat32'](disk.read_bytes(), long_names=True).read
    assert read('/probe.bin').startswith(b'K64APP01')
    merged = symbols(read('/merged.o'))
    assert all(merged[s][1] for s in ('start', '_start', 'main', '__argc', '__argv', '__path'))
    print('PASS embedded runtime, CRT0, partial link, -nostdlib with and without libc, atexit')
    print('PASS TINY start, _start and -e, raw arguments, -run and failed link output protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-crt.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
