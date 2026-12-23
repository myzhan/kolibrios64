#!/usr/bin/env python3
"""Build and run the original SCC example and a K&R console program."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
tools = runpy.run_path(str(HERE/'check-cmm-tools.py'))
setup = tools['setup']
ROOT = tools['ROOT']
compiler = runpy.run_path(str(HERE/'check-ktcc.py'))
SCC = '/KOLIBRIOS/DEVELOP/SCC/'
SOURCE = b'''#include <stdio.h>
/* Keep #asm and int inside comments and literals. */
sum(a,n)
int *a,n;
{
    int result;
    result = 0;
    while (n) result += a[--n];
    return result;
}
int values[3] = {1,2,LIMIT};
main(argc,argv)
int argc,*argv;
{
    int address;
    address = &values[0];
    puts("small int #asm");
    puts(argv[1]);
    return sum(address,3) != 42;
}
'''


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest.setdefault('/PROGRAMS/SCC.BIN', str(ROOT/'build/user-scc/scc.bin'))
    for name in ('EXAMPLE.C','klib.h'):
        manifest.setdefault(SCC+'EXAMPLE/'+name.upper(),str(ROOT/'user/scc/example'/name))
    for name, data in [('WORDS.C',SOURCE),('BROKEN.C',b'int main( {\n'),
                       ('INLINE.C',b'#asm\nint 0x40\n#endasm\nmain(){return 0;}')]:
        (work/name).write_bytes(data)
        manifest['/'+name] = str(work/name)
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    art = work/'vm'

    def fs():
        return compiler['Fat32'](disk.read_bytes(), long_names=True)

    with setup['machine'](art,bin_dir,disk) as ui:
        console, run, line, binary = compiler['compiler_session'](art,disk)
        console.cursor = ui.cursor
        run('scc -dLIMIT=39 -o /test.bin /words')
        line('SCC: /test.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        image = binary()
        assert image[:8] == b'K64APP01'
        run('term --exec /test.bin guest')
        line('small int #asm')
        line('guest')
        line('[Program exited] Status 0')
        ui.key('esc')
        for path, message in [('inline','unsupported #asm block'), ('broken','compilation failed')]:
            run(f'scc -o /test.bin /{path}.c')
            line('SCC: '+message)
            line('[Program exited] Status 1')
            ui.key('esc')
            assert binary() == image
        assert not any(e.name.upper().startswith('SC') and e.name.upper().endswith('.C')
                       for e in fs().root())
        print('PASS SCC K&R, pointer words, define, argv, unsupported asm and failed build isolation')
        run('scc')
        tools['label'](ui,'Small C for KolibriOS64',208,280,'ffffff','303030')
        ui.key('f5')
        tools['label'](ui,'SCC: '+SCC+'EXAMPLE/EXAMPLE.BIN',208,312,'ffffff','303030')
        assert fs().read(SCC+'EXAMPLE/EXAMPLE.BIN')[:8]==b'K64APP01'
        ui.key('f6')
        tools['label'](ui,'Example application',108,132,'ddeeff','5080d0')
        ui.click(112,167)
        ui.move(910,650)
        # The original checkbox uses a 6x9 X on a 12x10 background.
        def checked(rgb):
            return any(rgb[(1024*y+x)*3:(1024*y+x)*3+3]==b'\xff'*3
                       for y in range(166,174) for x in range(114,120))
        ui.wait('first checkbox enabled', checked)
        ui.click(112,167)
        ui.move(910,650)
        ui.wait('first checkbox cleared', lambda rgb:not checked(rgb))
        ui.click(170,165)
        ui.move(910,650)
        tools['label'](ui,'SCC: '+SCC+'EXAMPLE/EXAMPLE.BIN',208,312,'ffffff','303030')
        print('PASS SCC workbench, original EXAMPLE.C, native window, checkbox and Click Me button')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,required=True)
    args=parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        check(Path(tmp),args.bin_dir.resolve())
