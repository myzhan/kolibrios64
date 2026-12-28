#!/usr/bin/env python3
"""Compile a multi-language project across the former 64-input boundary."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
CLIENT = r'''
#include <libtcc.h>
int main(void) {
    for (int pass=0;pass<2;pass++) {
        TCCState *s=tcc_new();
        if (!s || tcc_set_options(s,"-L /")) return 1;
        for (int i=0;i<97;i++)
            if (tcc_set_options(s,"-lpad")) return 2;
        if (tcc_set_options(s,"--start-group -ltail --end-group") ||
            tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
            tcc_compile_string(s,"int last(void); int entry(void){return last();}") ||
            tcc_relocate(s,TCC_RELOCATE_AUTO)) return 3;
        int (*entry)(void)=tcc_get_symbol(s,"entry");
        if (!entry || entry()!=42 || tcc_get_symbol(s,"pad")) return 4;
        tcc_delete(s);
    }
    return 42;
}
'''


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p:files[p] for p in ('/PROGRAMS/AR.BIN', SDK+'LIB/LIBTCC.A')}
    names = [f'/src/u{i:03}' for i in range(96)]
    src = {name+'.c': f'int f{i+1}(void); int f{i}(void) {{return f{i+1}();}}\n'
           for i, name in enumerate(names)}
    # The extension alone cannot select either of these input languages.
    src['/end.txt'] = '.text\n.globl f96\nf96:\n mov $ANSWER, %eax\n ret\n'
    src['/start.txt'] = 'int f0(void); int main(void){return f0();}\n'
    source_list = '\n'.join(src)
    objects = [name+'.o' for name in names]+['/end.o','/start.o']
    units = '\n'.join(list(src)[:96])
    src.update({
        '/batch.lst': '-c\n-MD\n-MF\n/all.mk\n-D\nANSWER=42\n@/units.lst\n'
                      '-x\nassembler-with-cpp\n/end.txt\n-xc\n/start.txt\n',
        '/units.lst': units,
        '/link.lst': '-r\n-o\n/all.o\n'+'\n'.join(objects),
        '/cli.lst': '-L/\n'+'-lpad\n'*97+'--start-group\n-ltail\n--end-group\n',
        '/tail.c': 'int last(void){return 42;}\n',
        '/pad.c': 'int pad(void){return 1;}\n',
        '/caller.c': 'int last(void); int main(void){return last();}\n',
        '/embed.c': CLIENT,
        '/saved.c': 'int keep;\n', '/saved.o': 'original object', '/saved.d': 'original rule',
        '/limit.lst': '-c\n/saved.c\n'+''.join(f'/x{i}.c\n' for i in range(4093))+'/./SAVED.C',
        '/dep.lst': '-c\n-MD\n/saved.c\n@/units.lst\n/./saved.d',
    })
    for i, (name, data) in enumerate(src.items()):
        path = work/f'f{i}'
        path.write_text(data)
        extra[name] = path
    cases = [
        ('@/batch.lst', 0, b'TCC: /start.o'),
        ('@/link.lst', 0, b'TCC: /all.o'),
        ('/all.o -o /app.bin', 0, b'TCC: /app.bin'),
        ('!/app.bin', 42, b''),
        ('-c /pad.c /tail.c', 0, b'TCC: /tail.o'),
        ('!/programs/ar.bin rcs /libpad.a /pad.o', 0, b''),
        ('!/programs/ar.bin rcs /libtail.a /tail.o', 0, b''),
        ('/caller.c @/cli.lst -o /caller.bin', 0, b'TCC: /caller.bin'),
        ('!/caller.bin', 42, b''),
        ('-Wl,--whole-archive -ltcc -run /embed.c', 42, b''),
        ('@/limit.lst', 1, b'duplicate output'),
        ('@/limit.lst -v', 1, b'too many arguments'),
        ('@/dep.lst', 1, b'output would replace the input'),
        ('-c -MD -MF /SRC/U095.O /saved.c @/units.lst', 1, b'dependency file would replace'),
    ]
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _, _ in cases], memory=256)
    for (cmd, code, message), (rc, output) in zip(cases, results):
        assert rc == code and message in output, (cmd, rc, output[-400:])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    rules = disk.read('/all.mk')
    assert rules.count(b'.o:') == len(objects)
    for obj, source in zip(objects, source_list.splitlines()):
        assert disk.read(obj).startswith(b'\x7fELF\x02'), obj
        assert obj.encode()+b':' in rules and source.encode() in rules, source
    assert disk.read('/saved.o') == b'original object'
    assert disk.read('/saved.d') == b'original rule'
    print('PASS 98 C and assembly inputs, independent objects, shared dependencies and ELF64 partial link')
    print('PASS 98 queued libraries in CLI and two libtcc contexts, all executables return 42')
    print('PASS 4096 arguments, overflow and late output collisions without overwriting files')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-batch.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
