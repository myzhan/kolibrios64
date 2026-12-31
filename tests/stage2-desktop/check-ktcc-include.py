#!/usr/bin/env python3
"""Force platform headers without modifying the original C translation units."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
SDK = suite['SDK']

SOURCES = {
    '/inc/config.h': '#ifndef CONFIG_H\n#define CONFIG_H\n#include "nested.h"\n#endif\n',
    '/inc/nested.h': '#define BASE 40\n',
    '/extra config.h': '#if BASE != 40\n#error order\n#endif\n#define VALUE 42\n',
    '/flags.rsp': '-I/inc\n-include\nconfig.h\n-includeconfig.h\n-include\n/extra config.h\n',
    '/first.c': 'int first(void) {return BASE;}\n',
    '/main.c': '''int line = __LINE__;
#include <string.h>
int first(void);
int main(void) {
    if (line != 1 || strcmp(__FILE__, "/main.c")) return 1;
    return first() + VALUE - BASE;
}
''',
    '/depth.c': '#include "/inc/d0.h"\nint main(void) {return DEPTH;}\n',
    '/probe.c': 'int answer = VALUE;\n',
    '/fn.S': '.text\n.globl fn\nfn:\n mov $VALUE,%eax\n ret\n',
    '/raw.s': '.text\n.globl raw\nraw:\n mov $2,%eax\n ret\n',
    '/call.c': 'int fn(void),raw(void); int main(void){return fn()+raw();}\n',
    '/client.c': r'''
#include <libtcc.h>
int main(int argc, char **argv) {
    for (int i=0; i<2; ++i) {
        TCCState *s=tcc_new();
        if (!s) return 1;
        if (!i && tcc_set_options(s,"-I/inc -include config.h")) return 2;
        if (tcc_set_output_type(s,TCC_OUTPUT_MEMORY)) return 3;
        if (tcc_compile_string(s,"#include \"/inc/d0.h\"\n#if DEPTH != 32\n#error depth\n#endif\n"
                              "#ifndef BASE\n#define BASE 0\n#endif\n"
                               "int main(void){return BASE;}\n")) return 4;
        int rc=tcc_run(s,argc,argv);
        tcc_delete(s);
        if (rc!=(i?0:40)) return 5;
    }
    return 42;
}
''',
}


# The last header is larger than two lexer refills. Walk back through
# every suspended parent and consume a definition after the include.
for level in reversed(range(32)):
    SOURCES[f'/inc/d{level}.h'] = (
        '/*'+'x'*18000+'*/\n#define D31 1\n' if level == 31 else
        f'#include "d{level+1}.h"\n#define D{level} (D{level+1}+1)\n')
SOURCES['/inc/d0.h'] += '#define DEPTH D0\n'


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    lib = SDK+'LIB/LIBTCC.A'
    extra = {lib: files[lib]}
    for path, text in SOURCES.items():
        src = work/Path(path).name
        src.write_text(text)
        extra[path] = src
    commands = [
        '@/flags.rsp -MD /first.c /main.c -o /prog.bin', '!/prog.bin',
        '@/flags.rsp -c /first.c /main.c', '/first.o /main.o -o /obj.bin', '!/obj.bin',
        '@/flags.rsp -E -P /probe.c', '@/flags.rsp -c /fn.S -o /fn.o',
        '-include missing.h -c /raw.s -o /raw.o', '/fn.o /raw.o -run /call.c',
        '-Wl,--whole-archive -ltcc -run /client.c',
        '-include', '-include absent.h -c /probe.c',
        '@/flags.rsp -E /probe.c -o /inc/config.h',
        '@/flags.rsp -MD -MF /inc/nested.h -c /probe.c',
        '-MD /depth.c -o /depth.bin', '!/depth.bin',
        '-E -P /depth.c -o /inc/d31.h',

    ]
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for i, (code, log) in enumerate(results):
        if i < 10 or i in (14, 15):
            assert code == {1:42, 4:42, 8:44, 9:42, 15:32}.get(i, 0), (commands[i], code, log)
        else:
            assert code, (commands[i], log)
    assert results[5][1].strip() == b'int answer = 42;', results[5]
    assert b'missing argument' in results[10][1] and b'absent.h' in results[11][1]
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    deps = fs.read('/DEPTH.D').lower()
    for level in range(32):
        assert f'/inc/d{level}.h'.encode() in deps, deps
    assert fs.read('/INC/D31.H') == SOURCES['/inc/d31.h'].encode()
    print('PASS 32 nested headers in KTCC and libtcc, large leaf, parent resumption and -MD')
    deps = fs.read('/PROG.D').lower()
    for path in ('/inc/config.h', '/inc/nested.h', '/extra config.h', '/first.c', '/main.c'):
        assert fs.read(path.upper()) == SOURCES[path].encode(), path
        assert path.replace(' ', '\\ ').encode() in deps, deps
    print('PASS ordered -include, source locations, nested dependencies and input protection')
    print('PASS multiple C units, -c, -E, preprocessed assembly, raw assembly and libtcc states')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-include.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
