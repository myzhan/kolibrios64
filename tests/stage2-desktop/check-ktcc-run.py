#!/usr/bin/env python3
"""Exercise KTCC -run, foreground input, child status and temporary image cleanup."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest, seed_dock

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in apps}
    seed_dock(manifest, work)
    sources = {
        '/main.c': r'''
            #include <stdio.h>
            #include <stdlib.h>
            #include <string.h>
            #include <errno.h>
            extern int __errno;
            static void finish(void) { puts("atexit OK"); }
            int main(int argc, char **argv) {
                if (argc!=5 || argv[argc] || strcmp(argv[0],"/main.c") ||
                    strcmp(argv[1],"two words") || *argv[2] ||
                    strcmp(argv[3],"@absent") || strcmp(argv[4],"-o")) return 2;
                __errno=EINVAL;
                if (errno!=EINVAL || &__errno!=&errno) return 3;
                if (atexit(finish)) return 4;
                puts("argv and errno OK");
                if (getchar()!='k') return 5;
                puts("keyboard OK");
                return 37;
            }
        ''',
        '/main.bin': 'keep the previous binary',
        '/flags.txt': '-Werror\n-Wno-implicit-function-declaration\n-bench\n/extra.c\n'
                      '-run\n-I\n/my inc\nspace name.c\nleft "right"\n@literal\n' +
                      'x' * 190 + '\n',
        '/my inc/value.h': '#define COUNT 42\n',
        '/extra.c': 'int count(void) { return 42; }\n',
        '/space name.c': r'''
            #include <stdio.h>
            #include <string.h>
            #include <value.h>
            int main(int argc, char **argv) {
                if (count()!=COUNT || argc!=5 || argv[argc] ||
                    strcmp(argv[0],"space name.c") || strcmp(argv[1],"left \"right\"") ||
                    strcmp(argv[2],"@literal") || strlen(argv[3])!=190 ||
                    strcmp(argv[4],"end")) return 6;
                puts("list args OK");
                return 0;
            }
        ''',
        '/gone.c': 'int missing(void); int main(void) { return missing(); }\n',
        '/gone.def': 'LIBRARY ABSENT.K64\nEXPORTS\nmissing\n',
        '/neg.c': '#include <stdlib.h>\n'
                  'int main(int n, char **v) { if(n>1) exit(-9); return -7; }\n',
        '/bad.c': '#error expected failure\n',
        '/long.txt': '-run\n/main.c\n' + 'y' * 4096,
    }
    # Occupy low PID names to exercise create-only retries on a fresh boot.
    for pid in range(1, 17):
        sources[f'/KT{pid:06X}.TMP'] = f'existing user file {pid}'
    for i, (name, source) in enumerate(sources.items()):
        path = work / f'source-{i}'
        path.write_bytes(source.encode())
        manifest[name.upper()] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])

    def volume():
        return ktcc['Fat32'](disk.read_bytes(), long_names=True)

    def names(fs):
        return {e.name.upper() for e in fs.root()}

    def fat(fs):
        return fs.data[fs.fat_start:fs.fat_start + (fs.clusters + 2) * 4]

    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        # OVMF may create NvVars on the data volume before the desktop boots.
        initial = volume()
        original = names(initial)
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)
        key = ui.key
        ui.key = lambda k: key('shift-apostrophe' if k == '"' else k)

        def done(status):
            line(f'[Program exited] Status {status}')
            ui.key('esc')
            fs = volume()
            assert names(fs) == original, names(fs) ^ original
            assert fat(fs) == fat(initial), 'leaked clusters'
            for path, source in sources.items():
                assert fs.read(path) == source.encode(), path

        run('tcc -run /main.c "two words" "" @absent -o')
        line('argv and errno OK')
        active = volume()
        scratch, = names(active) - original
        assert scratch.endswith('.TMP') and active.read('/' + scratch).startswith(b'K64APP01')
        ui.key('k')
        line('keyboard OK')
        line('atexit OK')
        done(37)
        print('PASS KTCC -run argv, errno alias, terminal handoff, atexit and child status')

        run('tcc @/flags.txt end')
        line('list args OK')
        glyphs = ktcc['session']['runtime']['glyph_line'](
            ' idents, ', bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))
        width = 9 * 24
        ui.wait('KTCC -bench statistics', lambda frame: any(
            all(frame[i:i+width] == glyphs[r*width:(r+1)*width] for r in range(16)
                for i in [(1024*(y+16*row+r)+x+8*digits)*3])
            for x, y in ((204, 234), (332, 354), (332, 350))
            for row in range(17) for digits in range(1, 10)))
        done(0)
        print('PASS KTCC list arguments, -Wno-, -bench, multiple units and long arguments')

        # K64APP01 zero-extends a 32-bit main result. Only a negative
        # 64-bit wait status represents a loader error or task fault.
        run('tcc -run /neg.c')
        done((-7) & 0xffffffff)
        run('tcc -run /neg.c exit')
        done((-9) & 0xffffffff)
        print('PASS KTCC -run preserves all 32 bits of negative main and exit results')

        for command, expected in (
            ('-run', 'tcc: error: -run requires'),
            ('-o /main.bin -run /main.c', 'tcc: error: -run conflicts'),
            ('@/long.txt', 'tcc: error: -run arguments too long'),
            ('-run /bad.c', '/bad.c:'),
            ('-run /gone.c', 'tcc: error: undefined symbol'),
            ('/gone.def -run /gone.c', 'tcc: error: -run program failed'),
        ):
            run('tcc ' + command)
            line(expected)
            done(1)
        print('PASS KTCC -run option, compiler, linker and loader failures leave no files or clusters')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-run.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
