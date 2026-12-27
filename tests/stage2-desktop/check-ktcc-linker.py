#!/usr/bin/env python3
"""Exercise native KTCC linker options with guest-built ELF64 archives and programs."""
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
symbols = runpy.run_path(str(HERE / 'check-ktcc-options.py'))['symbols']
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))

SOURCES = {
    '/base.c': 'int baseval(void) { return 41; }\n',
    '/one.c': 'int baseval(void); int one(void) { return baseval()+1; }\n',
    '/extra.c': 'int extra(void) { return 7; }\n',
    '/dyn/pack.def': 'LIBRARY /lib/absent.k64\nEXPORTS\none\n',
    '/dyn/only.def': 'LIBRARY /lib/absent.k64\nEXPORTS\none\n',
    '/boot.c': '''
        int one(void);
        extern char marker[];
        int value=40, cleared;
        int boot(char *raw) {
            if (!raw || raw[0]!='a' || raw[1]!='b' || raw[2]) return 1;
            if ((unsigned long)marker!=0x10000002aUL) return 2;
            if (cleared || value!=40) return 3;
            cleared=one();
            return cleared;
        }
        int _start(char *p) { return 12; }
    ''',
    '/plain.c': '''
        #include <stdio.h>
        #include <string.h>
        int start_here(char *raw) {
            if (strcmp(raw,"two words")) return 1;
            puts("entry and libc OK");
            return 35;
        }
    ''',
    '/client.c': 'int one(void); int main(void) { return one(); }\n',
    '/ref.c': '''
        int one(void);
        extern char marker[];
        int main(void) { return (unsigned long)marker==0x10000002aUL?one():2; }
    ''',
}

JOBS = {
    'objs': '-c /base.c /one.c /extra.c',
    'pick': '-r /libpack.a -u one -Wl,--defsym=marker=4294967338 -o /pick.o',
    'force': '-r -Wl,--undefined,extra -L/ -lpack -o /force.o',
    'all': '-r -Wl,--whole-archive /libpack.a -Wl,--no-whole-archive /libpack.a -o /all.o',
    'part': '/ref.c /pick.o -o /part.bin',
    'dynlink': '/client.c -L/dyn -L/ -lpack -o /dyn.bin',
    'static': '-g -static -e boot -Wl,-nostdlib,-Ttext=100402000,--section-alignment,1000 '
              '-Wl,--defsym,marker=0x10000002a /boot.c -L/dyn -L/ -lpack -o /test.bin',
    'custom': '-Wl,--entry -Wl,start_here /plain.c -o /custom.bin',
    'module': '-shared -Wl,-soname=/lib/place.k64 /base.o -o /plugin.k64',
    'need': '-r --undefined missing /extra.o -o /need.o',
}
ERRORS = {
    'unknown': ('-Wl,--unknown /client.c', 'tcc: error: unsupported linker option'),
    'amb': ('-e boot -Wl,-e,_start /boot.c', 'tcc: error: multiple entry'),
    'badentry': ('-nostdlib -e value /boot.c', 'tcc: error: invalid native entry'),
    'nosym': ('-Wl,-u /client.c', 'tcc: error: missing linker'),
    'overflow': ('-Wl,--defsym,v=0x10000000000000000 /client.c', 'tcc: error: invalid linker number'),
    'name': ('-Wl,--defsym,bad-name=1 /client.c', 'tcc: error: invalid linker symbol'),
    'align': ('-Wl,--section-alignment=30 /client.c', 'tcc: error: invalid section alignment'),
    'addr': ('-Wl,-Ttext=100400010 /client.c /libpack.a', 'tcc: error: invalid K64APP01'),
    'shared': ('-static -shared /base.o', 'tcc: error: -static conflicts'),
    'only': ('-static -L/dyn -lonly /client.c', 'tcc: error: cannot find library'),
    'def': ('-static /client.c /dyn/pack.def', 'tcc: error: -static does not accept'),
    'need': ('/need.o /client.c /libpack.a', 'tcc: error: undefined symbol'),
}


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in apps}
    manifest['/AR.C'] = files['/KOLIBRIOS/DEVELOP/TCC/TINY_LIBMAKER.C']
    sources = dict(SOURCES)
    sources.update({'/' + name: '\n'.join(cmd.split()) for name, cmd in JOBS.items()})
    sources.update({'/x' + name: '-o\n/test.bin\n' + '\n'.join(cmd.split())
                    for name, (cmd, _) in ERRORS.items()})
    for i, (name, source) in enumerate(sources.items()):
        path = work / f'source-{i}'
        path.write_text(source)
        manifest[name.upper()] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])

    def volume():
        return ktcc['Fat32'](disk.read_bytes(), long_names=True)

    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, binary = ktcc['compiler_session'](work / 'vm', disk)

        def execute(cmd, expected=None, status=0):
            run(cmd if ' ' in cmd else 'tcc @/' + cmd)
            if expected:
                line(expected)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        execute('objs', 'TCC: /extra.o')
        execute('tcc /ar.c', 'TCC: /ar.bin')
        execute('term --exec /ar.bin rcs /libpack.a /base.o /one.o /extra.o')
        execute('pick', 'TCC: /pick.o')
        execute('force', 'TCC: /force.o')
        execute('all', 'TCC: /all.o')
        execute('need', 'TCC: /need.o')
        fs = volume()
        pick = symbols(fs.read('/pick.o'))
        assert pick['marker'] == (1, 0xfff1, 0x10000002a, 0), pick
        assert pick['one'][1] and pick['baseval'][1] and 'extra' not in pick
        force = symbols(fs.read('/force.o'))
        assert force['extra'][1] and 'one' not in force and 'baseval' not in force
        all_syms = symbols(fs.read('/all.o'))
        assert all(all_syms[key][1] for key in ('baseval', 'one', 'extra'))
        assert symbols(fs.read('/need.o'))['missing'][1] == 0
        execute('part', 'TCC: /part.bin')
        execute('term --exec /part.bin', status=42)
        print('PASS KTCC whole archive scope, forced and recursive extraction and ELF64 absolute symbols')

        execute('dynlink', 'TCC: /dyn.bin')
        execute('static', 'TCC: /test.bin')
        fs = volume()
        dynamic = fs.read('/dyn.bin')
        assert struct.unpack_from('<I', dynamic, 8)[0] == 40 and b'/lib/absent.k64\0' in dynamic
        image = binary()
        assert struct.unpack_from('<I', image, 8)[0] == 24
        assert struct.unpack_from('<Q', image, 24)[0] == 0x100402000
        labels = {name: int(addr, 16) for addr, name in
                  (row.split() for row in fs.read('/test.dbg').decode().splitlines())}
        assert labels['boot'] == 0x100402000
        assert labels['value'] == 0x100600000 and labels['cleared'] % 4096 == 0
        execute('term --exec /test.bin ab', status=42)
        execute('custom', 'TCC: /custom.bin')
        execute('term --exec /custom.bin two words', 'entry and libc OK', 35)
        execute('module', 'TCC: /plugin.k64')
        assert volume().read('/plugin.def').startswith(b'LIBRARY /lib/place.k64\n')
        print('PASS KTCC static lookup, raw entry, CRT selection, section placement and module name')

        for name, (_, message) in ERRORS.items():
            execute('x' + name, message, 1)
        assert binary() == image
        print('PASS KTCC malformed linker options, layout conflicts and failed link output protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ld.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
