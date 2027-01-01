#!/usr/bin/env python3
"""Exercise MenuetLibC and Mesa command APIs in native and embedded KTCC."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, LIB = suite['ROOT'], suite['SDK']+'LIB/'
inspect = runpy.run_path(str(HERE/'check-ar.py'))['inspect']


def check(work,bin_dir):
    files = suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    archive = LIB+'LIBC.A'
    _,index = inspect(Path(files[archive]).read_bytes())
    for member,names in (('ftw','ftw'), ('fnmatch','fnmatch'), ('glob','glob globfree'),
                         ('regcomp','regcomp'), ('regexec','regexec'),
                         ('regerror','regerror'), ('regfree','regfree'),
                         ('getopt','getopt getopt_long getopt_long_only getsubopt optarg optind '
                                   'optopt opterr optreset suboptarg')):
        for name in names.split():
            assert dict(index)[name]==member+'.o',name
    (work/'outer').write_bytes(b'first')
    (work/'inner').write_bytes(b'abc')
    (work/'emit.c').write_text('''#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if(!s || tcc_set_options(s,"-Werror") || tcc_set_output_type(s,TCC_OUTPUT_EXE) ||
       tcc_add_file(s,"/args.c",TCC_FILETYPE_C) || tcc_output_file(s,"/embed.bin")) return 1;
    tcc_delete(s);
    return 0;
}
''')
    extra = {archive:files[archive], '/CRT.O':files[LIB+'CRT0.O'],
             LIB+'LIBTCC.A':files[LIB+'LIBTCC.A'],'/EMIT.C':work/'emit.c',
             '/TREE/ROOT.TXT':work/'outer', '/TREE/SUB/Long 文件 name.txt':work/'inner',
             '/FTW.C':HERE/'ktcc-ftw.c','/ARGS.C':HERE/'ktcc-commands.c'}
    sdk = suite['SDK']
    extra.update({p:f for p,f in files.items() if p.upper().startswith(sdk+'SOURCE') or p==sdk+'BOOT.TXT'})
    boot = '@'+sdk.lower()+'boot.txt'
    commands = ['-Werror -c /ftw.c -o /ftw.o', '/ftw.o -o /walk.bin','!/walk.bin',
                '-nostdlib /crt.o /ftw.o -lc -o /archive.bin','!/archive.bin',
                boot+' -o /tc1.bin','!/tc1.bin '+boot+' -o /tc2.bin',
                '!/tc2.bin -Werror -c /ftw.c -o /again.o','!/tc2.bin /again.o -o /again.bin',
                '!/again.bin',
                '-Werror -c /args.c -o /args.o','/args.o -o /cmd.bin','!/cmd.bin',
                '-nostdlib /crt.o /args.o -lc -o /lib.bin','!/lib.bin',
                '!/tc2.bin -Werror /args.c -o /new.bin','!/new.bin',
                '/emit.c -ltcc -o /emit.bin','!/emit.bin','!/embed.bin']
    results = suite['run_batch'](work,bin_dir,extra,commands,memory=256)
    for cmd,(status,out) in zip(commands,results,strict=True):
        print(cmd,status,out[:300],flush=True)
        assert status==0
        if cmd in ('!/walk.bin','!/archive.bin','!/again.bin'):
            assert out.strip()==b'MenuetLibC ftw OK'
        if cmd in ('!/cmd.bin','!/lib.bin','!/new.bin','!/embed.bin'):
            assert out.strip()==b'KTCC command SDK OK'
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    assert fs.read('/TC1.BIN')==fs.read('/TC2.BIN')
    assert fs.read('/FTW.O')==fs.read('/AGAIN.O')
    assert fs.read('/WALK.BIN')==fs.read('/AGAIN.BIN')
    assert fs.read('/NEW.BIN')==fs.read('/EMBED.BIN')
    print('PASS MenuetLibC regex captures, bounded input, backreferences and 32/64-bit boundaries')
    print('PASS Mesa getopt, long options, suboptions and MenuetLibC glob/fnmatch in all four builds')
    print('PASS guest-built KTCC reproduces the compiler, client ELF and native ftw program')
    print('PASS MenuetLibC ftw callbacks, depth, exit propagation and cleanup in both C runtimes')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ftw.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
