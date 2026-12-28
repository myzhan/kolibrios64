#!/usr/bin/env python3
"""Launch the installed TinyCC C scripts directly through the native Shell."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
SHELL = '!/PROGRAMS/SHELL.BIN '
PROGRAM = b'''#!/usr/bin/env tcc -run
#include <string.h>
#include <stdio.h>
int main(int n, char **v) {
    if(n!=5 || !strstr(v[0],"my file.c") || strcmp(v[1],"a b") || *v[2] ||
       strcmp(v[3],"@literal") || strcmp(v[4],"-o")) return 21;
    if(getchar()!='Q') return 22;
    puts("C script argument and input OK");
    return 42;
}
'''


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {k: files[k] for k in ('/PROGRAMS/SHELL.BIN', '/PROGRAMS/AR.BIN', SDK+'EXAMPLES/EX1.C',
                                   SDK+'EXAMPLES/EX4.C')}
    args = b'"my file.c" "a b" "" @literal -o'
    inputs = {
        '/src/my file.c': PROGRAM,
        '/src/options.c': b"""#!/usr/local/bin/tcc -run -I"/inc dir" -D OFFSET=2 -L/lib -lfoo -Werror
#include <value.h>
#include <string.h>
int main(int n,char **v) {
    if(n!=3 || strcmp(v[1],"@missing") || strcmp(v[2],"one two")) return 5;
    return answer()+OFFSET;
}
""",
        '/value.c': b'int answer(void){return 46;}',
        '/lib/keep': b'keep',
        '/inc dir/value.h': b'int answer(void);',
        '/src/output.c': b'#!tcc -run -o /unsafe.bin\nint main(void){return 7;}',
        '/src/list.c': b'#!tcc -run @/args\nint main(void){return 8;}',
        '/src/missing.c': b'#!tcc -run -I\nint main(void){return 9;}',
        '/src/wrong.c': b'#!tcc -run /value.c\nint main(void){return 10;}',
        '/src/quote.c': b'#!tcc -run -I"/inc dir\nint main(void){return 11;}',
        '/src/bad.c': b'#!/usr/local/bin/tcc -o /unsafe.bin\nint main(){return 0;}',
        '/src/err.c': b'#!/programs/tcc.bin -run\r\n#error bad_script\r\n',
        '/all.shs': b'#SHS\n'+(SDK+'examples/ex1.c\n').encode()+
                    b'run -c '+(SDK+'examples/ex4.c\n').encode()+
                    b'cd /src\n'+args+b'\nrun '+args+b'\nrun -c '+args+
                    b'\noptions.c @missing "one two"\noutput.c\nlist.c\nmissing.c\nwrong.c\nquote.c'
                    b'\nbad.c\nerr.c\necho end-of-script\nexit 7\n',
    }
    for i, (path, data) in enumerate(inputs.items()):
        file = work/f'src{i}'
        file.write_bytes(data)
        extra[path] = file
    commands = ['-c /value.c -o /value.o', '!/programs/ar.bin rcs /lib/libfoo.a /value.o',
                SHELL+'/all.shs']
    results = suite['run_batch'](work, bin_dir, extra, commands, stdin=[b'', b'', b'QQQ'])
    assert results[0][0] == results[1][0] == 0, results
    status, out = results[2]
    assert status == 7 and b'end-of-script' in out, results
    assert b'Hello World' in out and b'KolibriOS64 display opened.' in out, out
    assert out.count(b'C script argument and input OK') == 3 and out.count(b'Exit status: 42') == 3, out
    assert b'Exit status: 48' in out, out
    assert out.count(b'Expected tcc -run') == 6 and b'bad_script' in out and b'Exit status: 1' in out, out
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert all(fs.read(path) == data for path, data in inputs.items())
    assert not any(f.name.upper() == 'UNSAFE.BIN' or f.name.upper().endswith('.TMP')
                   for f in fs.readdir('/'))
    print('PASS direct TinyCC ex1 and ex4 from #SHS, foreground console, nested arguments and status')
    print('PASS include path with spaces, macro, linked archive, rejected output and malformed headers')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-script.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
