#!/usr/bin/env python3
"""Build KolibriOS Lua 5.2.0 and luac with its original C interpreter."""
import argparse
import os
from pathlib import Path
import re
import sys
import tempfile

app = Path(__file__).resolve().parent
root = app.parents[1]
sys.path.insert(0,str(root/'tools'))
from native_fasm import compile_c, fasm_source


def without_headers(path):
    return re.sub(r'^[ \t]*#[ \t]*include[ \t]*<[^>]+>', '', path.read_text(encoding='latin1'), flags=re.M)


def prepare(d, kolibri):
    lua = kolibri/'contrib/other/lua-5.2.0'
    ktcc = app.parent/'ktcc'
    tinypy = app.parent/'tinypy'
    libc = kolibri/'programs/develop/ktcc/libc.obj/source'
    def piece(name, start, end):
        text=(ktcc/name).read_text()
        return text[text.index(start):text.index(end,text.index(start))]

    # Use the guest libc and its generation-checked streams. File names
    # are resolved against the child's working directory.
    rt = [piece('runtime.c','void *memset','/* K64_STREAMS */'),
          (tinypy/'heap.c').read_text(),piece('platform.c','void *realloc','void *memmove'),
          without_headers(libc/'ctype/is.c'),(ktcc/'libc.c').read_text()]
    for name in ('ctype/tolower','ctype/toupper','stdlib/rand','stdlib/abs',
                 'stdlib/labs','stdlib/llabs','time/localtime'):
        rt.append(without_headers(libc/(name+'.c')))
    printf=without_headers(libc/'stdio/format_print.c')
    (d/'format_print.h').write_text(without_headers(libc/'stdio/format_print.h'))
    (d/'printf.inc').write_text(printf)
    (d/'strftime.inc').write_text(without_headers(libc/'time/strftime.c'))
    streams=(ktcc/'streams.c').read_text()
    streams=streams.replace('long n=k64_call(14,writing,(long)p,want,0);','long n=console_io(writing,p,want);')
    rt[0]=rt[0].replace('k64_call(14,1,(long)p,n>512?512:n,0)','console_io(1,(char *)p,n)')
    streams=streams.replace("    char m=*mode++;", "    while(name[0]=='.' && name[1]=='/') name+=2;\n    char m=*mode++;")
    streams=streams.replace('console_in','lua_in').replace('console_out','lua_out')
    streams=streams.replace('int fgetc(FILE *f)', 'static int raw_getc(FILE *f)')
    streams=streams.replace('int getc(FILE *f)', '#include "input.c"\nint getc(FILE *f)')
    streams=streams.replace('int eof, error;', 'int eof, error,temporary,pushed;')
    streams=streams.replace('f->error=f->eof=0;', 'f->temporary=f->pushed=f->error=f->eof=0;')
    streams=streams.replace('    free(f);\n    return 0;','    if(f->temporary) remove(f->path);\n    free(f);\n    return 0;')
    streams=streams.replace('    f->eof=0;', '    f->pushed=f->eof=0;')
    rt.extend([streams,piece('platform.c','static long double scaled','time_t time('),
               (tinypy/'math.c').read_text()])
    (d/'runtime.inc').write_text('\n'.join(rt))
    # Reuse the native x87 functions with the same SysV calling convention.
    for f in lua.glob('l*.[ch]'):
        text=without_headers(f)
        if f.name=='lbaselib.c':
            # Original bindings execute i386 COFF console calls, and their
            # argument vectors write element n into n-element arrays.
            text=text[:text.index('#include "kolibri.h"')]+'#include "kolibri64.c"\n'+text[text.index('static int luaB_print'):]
        if f.name=='luaconf.h':
            text=text.replace('"/usr/local/"','"/KOLIBRIOS/DEVELOP/LUA/"').replace('LUA_ROOT "share/lua/" LUA_VDIR','LUA_ROOT')
        (d/f.name).write_text(text, encoding='latin1')
    modules=re.findall(r'"(l\w+\.c)"',(lua/'Tupfile.lua').read_text())
    modules.remove('lua.c')
    (d/'modules.inc').write_text('\n'.join(f'#include "{m}"' for m in modules))
    (d/'main.c').write_text((app/'main.c').read_text())


def build(d,clang):
    flags=('-I.', '-I',str(app),'-I',str(app.parent/'ktcc/include'),'-fno-strict-aliasing','-fwrapv',
           '-fno-omit-frame-pointer','-Wno-unused-value','-Wno-parentheses-equality','-ferror-limit=80')
    asm=compile_c(d/'main.c',clang,extra_flags=flags)
    return fasm_source(asm,'lua64','tool_bss',initialized_data=True)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,default=root.parent/'kolibrios')
    parser.add_argument('--clang',default=os.environ.get('CLANG','clang'))
    parser.add_argument('--check',action='store_true')
    opts=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='lua64-') as tmp:
        d=Path(tmp)
        prepare(d,opts.source)
        content=build(d,opts.clang)
    target=app/'core.inc'
    if opts.check:
        if target.read_text()!=content: raise SystemExit('Regenerate user/lua/core.inc')
    else:
        target.write_text(content)
