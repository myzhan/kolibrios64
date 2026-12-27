#!/usr/bin/env python3
"""Compare TinyCC's original combined C test with a native x86-64 Clang run."""
import argparse
import difflib
import os
from pathlib import Path
import re
import runpy
import shutil
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']

# Keep the source byte-for-byte intact, including CR and spliced lines.
# Darwin printf uses ll instead of the GNU L alias for integer conversions.
HEADER = r'''#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <alloca.h>
#include <stdarg.h>
static int reference_printf(const char *fmt,...) {
    char buf[4096],*p=buf;
    for(const char *s=fmt;*s;s++) {
        if(p>=buf+sizeof(buf)-2) abort();
        if(*s=='L' && s>fmt && s[-1]=='%' && strchr("dux",s[1])) {
            *p++='l';
            *p++='l';
        } else *p++=*s;
    }
    *p=0;
    va_list ap;
    va_start(ap,fmt);
    int rc=vprintf(buf,ap);
    va_end(ap);
    return rc;
}
#define printf reference_printf
'''


def reference(work, flags):
    target = ['-arch','x86_64'] if sys.platform=='darwin' else ['-m64']
    subprocess.run([os.environ.get('CLANG','clang'),*target,'-std=gnu99','-O0',
                    '-fno-omit-frame-pointer','-Wno-implicit-int','-Wno-int-conversion',
                    '-w','-I.',*flags,'tests/tcctest.c','-o','reference'],cwd=work,check=True)
    data = subprocess.check_output([work/'reference'],cwd=work)
    # The five %p lines use libc's implementation-defined pointer spelling.
    # Compare every address, including NULL, using the K64 spelling.
    def pointers(match):
        return re.sub(rb'0x[0-9a-fA-F]+|\(nil\)',lambda p:
                      b'%016X' % (0 if p[0]==b'(nil)' else int(p[0],16)),match[0])
    data,count = re.subn(rb'^(?:(?:0x[0-9a-fA-F]+|\(nil\)) ){2}(?:-?\d+|'
                         rb'(?:0x[0-9a-fA-F]+|\(nil\)) (?:0x[0-9a-fA-F]+|\(nil\)))$',
                         pointers,data,flags=re.M)
    assert count==5,count
    return data


def check(work,bin_dir):
    (work/'tests').mkdir()
    source = work/'tests/tcctest.c'
    shutil.copyfile(suite['UPSTREAM']/'tcctest.c',source)
    config = work/'config.h'
    shutil.copyfile(ROOT/'user/ktcc/source/config.h',config)
    (work/'tcclib.h').write_text(HEADER)
    standard = reference(work,[])
    extended = reference(work,['-DGCC_MAJOR=4'])
    assert len(extended)>len(standard)>10000
    sources = {'/tests/tcctest.c':source,'/config.h':config}
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    sources.update((p,f) for p,f in files.items()
                   if p.upper().startswith(sdk+'SOURCE') or p==sdk+'BOOT.TXT')
    boot = '@'+sdk+'BOOT.TXT'
    commands = ['-w -run tests/tcctest.c','-w -DGCC_MAJOR=4 -run tests/tcctest.c',
                '-w -c tests/tcctest.c -o /all.o','/all.o -o /all.bin','!/all.bin',
                boot+' -o /tc1.bin','!/tc1.bin -w -run tests/tcctest.c',
                '!/tc1.bin '+boot+' -o /tc2.bin','!/tc2.bin -w -run tests/tcctest.c',
                '-static -w tests/tcctest.c -o /static.bin','!/static.bin']
    results = suite['run_batch'](work,bin_dir,sources,commands)
    for command,(status,output) in zip(commands,results):
        assert status==0,(command,status,output[-400:])
    volume = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    first = volume.read('/TC1.BIN')
    assert first.startswith(b'K64APP01') and first==volume.read('/TC2.BIN')
    for index in (0,1,4,6,8,10):
        expected = extended if index==1 else standard
        actual=results[index][1]
        if actual!=expected:
            diff=difflib.diff_bytes(difflib.unified_diff,expected.splitlines(True),actual.splitlines(True))
            raise AssertionError((commands[index],b''.join(diff)[:2048]))
        print('PASS',commands[index],len(actual.splitlines()),'lines match x86-64 Clang')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tcctest.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
