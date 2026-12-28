#!/usr/bin/env python3
"""Link guest-built mutually dependent archives through CLI and embedded KTCC scripts."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE=Path(__file__).resolve().parent
suite=runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT,SDK=suite['ROOT'],suite['SDK']
CLIENT=r'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if(!s || tcc_set_options(s,"-L /libs") || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"int a(void); int result(void){return a();}") ||
       tcc_add_file(s,"/libs/combo.ld",0) || tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*fn)(void)=tcc_get_symbol(s,"result");
    int rc=fn?fn():2;
    if(tcc_get_symbol(s,"unused")) rc=3;
    tcc_delete(s);
    if(rc!=42) return rc;
    s=tcc_new();
    if(!s || tcc_set_options(s,"-L/libs -Wl,--start-group -la -lb -Wl,--end-group") ||
       tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"int a(void); int result(void){return a();}") ||
       tcc_relocate(s,TCC_RELOCATE_AUTO)) return 4;
    fn=tcc_get_symbol(s,"result");
    rc=fn?fn():5;
    tcc_delete(s);
    return rc;
}
'''


def check(work,bin_dir):
    files=suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    extra={p:files[p] for p in ('/PROGRAMS/AR.BIN',SDK+'LIB/LIBTCC.A')}
    inputs={
        '/main.c':'int a(void); int main(void){return a();}\n',
        '/a.c':'int b(void); int a(void){return b()+1;}\n',
        '/b.c':'int tail(void); int b(void){return tail()+1;}\n',
        '/tail.c':'int tail(void){return 40;}\n',
        '/unused.c':'int unused(void){return 7;}\n',
        '/client.c':CLIENT,
        '/libs/combo.ld':'/* list */ TARGET(elf64-x86-64); OUTPUT_FORMAT(elf64, elf64, elf64)\n'
                         'GROUP /* x */ ( "sub lib.lds", -lb AS_NEEDED (missing.so) );',
        '/libs/sub lib.lds':"INPUT('liba.a')",
        '/libs/libalias.so':'INPUT(combo.ld)',
        '/libs/libscript.a':'GROUP(liba.a libb.a)',
        '/once.ld':'INPUT(-la,-lb)',
        '/thin.ld':'GROUP(thin.a, libb.a)',
        '/loop.ld':'INPUT(/next.ld)',
        '/next.ld':'GROUP(/./LOOP.ld)',
        '/bad.ld':'GROUP(liba.a, libb.a',
        '/comment.ld':'INPUT(/*',
        '/nul.ld':'INPUT(liba.a)\0GROUP(libb.a)',
        '/unknown.ld':'SECTIONS(.data)',
        '/mod.ld':'INPUT(/module.def)',
        '/module.def':'LIBRARY /lib/absent.k64\nEXPORTS\nunused\n',
    }
    for i,(name,text) in enumerate(inputs.items()):
        path=work/f'input{i}'
        path.write_text(text)
        extra[name]=path
    cases=[]
    def run(cmd,rc=0,msg=b''):
        cases.append((cmd,rc,msg))
    run('-c /a.c /b.c /tail.c /unused.c /main.c')
    run('!/programs/ar.bin rcs /libs/liba.a /a.o /tail.o /unused.o')
    run('!/programs/ar.bin rcs /libs/libb.a /b.o')
    run('!/programs/ar.bin rcsT /thin.a /a.o /tail.o /unused.o')
    common='-L/libs /main.o '
    run(common+'-MD -MF /app.mk /libs/combo.ld -o /app.bin')
    run('!/app.bin',42)
    for arg in ['-lalias','-static -lscript','/thin.ld','--whole-archive /libs/combo.ld']:
        run(common+arg+' -o /out.bin')
        run('!/out.bin',42)
    for arg in ['--start-group -la -lb --end-group',
                '-Wl,--start-group /thin.a -lb -Wl,--end-group',
                '--start-group /once.ld --end-group',
                '--start-group -la --whole-archive -lb --no-whole-archive --end-group']:
        run(common+arg+' -o /group.bin')
        run('!/group.bin',42)
    run('-L/libs --start-group -lb -la /main.c --end-group -o /group.bin')
    run('!/group.bin',42)
    run('-r '+common+'/libs/combo.ld -o /linked.o')
    run('/linked.o -o /out.bin')
    run('!/out.bin',42)
    run('-Wl,--whole-archive -ltcc -run /client.c',42)
    for arg,msg in [('/once.ld','undefined symbol'),
                    ('--start-group -la --end-group -lb','undefined symbol'),
                    ('--start-group -la --end-group --start-group -lb --end-group','undefined symbol'),
                    ('--start-group -la -lb','missing --end-group'),
                    ('-la --end-group','unmatched --end-group'),
                    ('--start-group --start-group','nested --start-group'),('/loop.ld','recursive linker script'),
                    ('/bad.ld','invalid linker script'),('/comment.ld','unterminated'),
                    ('/nul.ld','invalid linker script'),('/unknown.ld','unsupported linker script'),
                    ('-r /mod.ld','module definitions'),('-static /mod.ld','module definitions')]:
        run(common+arg+' -o /app.bin',1,msg.encode())
    run('!/app.bin',42)
    run(common+'/libs/combo.ld -o /libs/combo.ld',1,b'replace the input')
    run(common+'/thin.ld -MD -MF /unused.o -o /other.bin',1,b'replace the input')
    run(common+'/thin.ld -o /libs/libb.a',1,b'replace the input')
    run(common+'--whole-archive /thin.ld -o /final.bin')
    run('!/final.bin',42)
    result=suite['run_batch'](work,bin_dir,extra,[case[0] for case in cases],memory=256)
    for (cmd,expected,msg),(rc,out) in zip(cases,result):
        assert rc==expected and msg in out,(cmd,rc,out,expected,msg)
    fs=suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    deps=fs.read('/app.mk').lower()
    for name in (b'combo.ld',b'lib.lds',b'liba.a',b'libb.a'):
        assert name in deps,deps
    assert fs.read('/libs/combo.ld')==inputs['/libs/combo.ld'].encode()
    print('PASS KTCC scripts, archive group closure, thin members, partial links, libtcc and output safety',len(cases))


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ldscript.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
