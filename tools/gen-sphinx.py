#!/usr/bin/env python3
"""Build the original SPHINX C++ compiler with Clang 18 and the K64 KTCC linker."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import tempfile

from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT/'user/cmm_compiler'
# The snapshot uses ILP32 long for target words. Leave comments, quoted
# tokens, floating-point types and 64-bit integer types alone.
TOKENS = re.compile(r"""//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*'|"""
                    r"""\blong\s+(?:long|double)\b|\blong\b""")


def adapt(path):
    text = path.read_bytes().replace(b'\r\r\n', b'\n').replace(b'\r\n', b'\n').replace(b'\r', b'\n').decode('latin1')
    text = TOKENS.sub(lambda m: 'int' if m[0] == 'long' else m[0], text)

    def edit(old, new, count=1):
        nonlocal text
        if text.count(old) != count:
            raise ValueError(f'Unexpected {path.name} source near {old}')
        text = text.replace(old, new)

    if path.name == 'port.h':
        edit(text[text.index('#ifdef _PORT_CPP_'):text.index('#endif //_PORT_CPP_')+len('#endif //_PORT_CPP_')], '')
    if path.name == 'struct.h':
        edit('unsigned int loc;\n\tunsigned int num;', 'unsigned int loc;\n\t__UINTPTR_TYPE__ num;')
    # Forward references can hold an idrec pointer until the second pass.
    for file, record, count in [('toka.cpp', 'itok.rec', 1), ('tokb.cpp', 'stok->rec', 2),
                                ('tokc.cpp', 'outtok->rec', 2)]:
        if path.name == file:
            edit('num=(int)'+record, 'num=(__UINTPTR_TYPE__)'+record, count)
    if path.name == 'coff.h':
        # Unused pointer alias in a union would otherwise double its size.
        edit('char *LongName[2];', 'unsigned int LongName[2];')
        text += """
typedef char check_header_size[sizeof(COFF_HEADER)==20 ? 1 : -1];
typedef char check_symbol_size[sizeof(IMAGE_SYMBOL)==18 ? 1 : -1];
typedef char check_reloc_size[sizeof(IMAGE_RELOCATION)==10 ? 1 : -1];
"""
    if path.name == 'tokc.cpp':
        edit('printf("%08lX %s %lu\\n",input,inpfile,size);',
             'printf("%s %u\\n",inpfile,size);')
    if path.name == 'optreg.cpp':
        edit('sprintf(buf,"%ld",num);', 'sprintf(buf,"%d",(int)num);')
    if path.name == 'outpe.cpp':
        edit('runfilesize=lastoffset+sizelistName;',
             'runfilesize=lastoffset+numsymbol*sizeof(IMAGE_SYMBOL)+sizelistName;')
        edit('if(fwrite(&sizelistName,4,1,hout)!=1)goto errwrite;\n\n\t\t\tsizelistName+=4;',
             'sizelistName=4;\n            if(fwrite(&sizelistName,4,1,hout)!=1)goto errwrite;')
    if path.name == 'main.cpp':
        edit('if(writeoutput()==0)printf("Run File Saved (%ld bytes).\\n",runfilesize);',
             'if(writeoutput()!=0) exit(e_notcreateoutput);\n'
             '        printf("Run File Saved (%d bytes).\\n",runfilesize);')
        edit('int main(int argc,char *argv[])', 'extern "C" int main(int argc,char *argv[])')
        edit('if(argc>1){', '''for(int k=0;k<argc;k++)
        if(strlen(argv[k])>240) { puts("Argument too long"); return e_badinputfilename; }
    if(argc>1){''')
        edit("if(argv[count][0]=='/'||argv[count][0]=='-')", 'if(is_switch(argv[count]))')
        edit('if(buf[len-1]==DIV_FOLD)', 'if(len && buf[len-1]==DIV_FOLD)')
        edit('char outext[4]', 'char outext[16]')
        edit('strcpy(outext,BackString(ptr));', '''if(!ptr || strlen(ptr)>=sizeof outext) return c_end;
                    strcpy(outext,ptr);''')
        edit('strcpy(opath,BackString(ptr));', '''if(!ptr || !*ptr || strlen(ptr)>=sizeof opath) return c_end;
                    strcpy(opath,ptr);''')
        edit('char buf[256];\nFILE *diskout;', 'char buf[4096];\nFILE *diskout;')
        edit('linenumber=0;\n\tinitregstat();', '''struct stat source_info;
    if(stat((char *)string,&source_info)) {
        ErrOpenFile((char *)string);
        exit(e_badinputfilename);
    }
    linenumber=0;
    initregstat();''')
        edit('if((diskout=fopen(buf,mode))==NULL)', '''struct stat dst, src;
    if(!stat(buf,&dst)) {
        for(unsigned j=0; j<totalmodule; ++j) {
            if(!stat(startfileinfo[j].filename,&src) &&
               src.st_dev==dst.st_dev && src.st_ino==dst.st_ino) {
                puts("Output aliases input");
                exit(e_notcreateoutput);
            }
        }
    }
    if((diskout=fopen(buf,mode))==NULL)''')
    return text.encode('latin1')


def generate(work, args):
    # C++ has a built-in wchar_t. Use Clang's native SysV va_list for calls
    # to the KTCC runtime instead of the TinyCC-specific va_start macro.
    (work/'stddef.h').write_text('''#pragma once
typedef __SIZE_TYPE__ size_t;
typedef __PTRDIFF_TYPE__ ptrdiff_t;
#define NULL __null
#define offsetof(t,m) __builtin_offsetof(t,m)
''')
    (work/'stdarg.h').write_text('''#pragma once
typedef __builtin_va_list va_list;
#define va_start __builtin_va_start
#define va_end __builtin_va_end
''')
    shutil.copyfile(APP/'abi.h', work/'abi.h')
    for path in (APP/'upstream').iterdir():
        if path.suffix in ('.cpp', '.h'):
            (work/path.name).write_bytes(adapt(path))
    units = sorted(work.glob('*.cpp'))
    if len(units) != 20:
        raise ValueError('Expected 20 upstream translation units')
    # Timestamp of upstream 4aeaee3386dac12fc4ef57ad531b632890df5425.
    env = dict(os.environ, SOURCE_DATE_EPOCH='1790135161', TZ='UTC')

    def compile_unit(path):
        subprocess.run([args.clang, '-target', 'x86_64-linux-gnu', '-c', '-Oz', '-fpie',
                        '-fvisibility=hidden', '-mno-red-zone', '-fno-builtin', '-fno-stack-protector',
                        '-fno-unwind-tables', '-fno-asynchronous-unwind-tables', '-fno-strict-aliasing',
                        '-fwrapv', '-fno-addrsig', '-fshort-wchar', '-ffreestanding', '-fno-rtti',
                        '-fno-exceptions', '-std=c++03', '-fpack-struct=2', '-Wno-everything',
                        '-Werror=pointer-to-int-cast', '-Werror=int-to-pointer-cast',
                        '-nostdinc', '-I.', '-I'+str(ROOT/'user/ktcc/include'), '-include', 'abi.h',
                        '-D_UNIX_', '-Dstrnicmp=strncasecmp', path.name], cwd=work, env=env, check=True)

    with ThreadPoolExecutor(max_workers=5) as pool:
        list(pool.map(compile_unit, units))
    subprocess.run([args.lld, '-r', *(p.with_suffix('.o').name for p in units), '-o', 'sphinx.o'],
                   cwd=work, check=True)
    host = args.host
    if not host:
        host = work/'host'
        subprocess.run([sys.executable, '-B', ROOT/'tools/gen-ktcc.py', '--host-only', host], check=True)
    for name in ('libc.a', 'libm.a', 'libtcc1.a'):
        shutil.copyfile(ROOT/'build/user-ktcc'/name, work/name)
    subprocess.run([host.resolve(), '-L. sphinx.o -o sphinx.bin'], cwd=work, check=True)
    blob = (work/'sphinx.bin').read_bytes()
    entry, data, count = struct.unpack_from('<QII', blob, 24)
    if (blob[:8] != b'K64APP01' or data + count != len(blob) or
            not 0x100400000+224 <= entry < 0x100400000+data):
        raise ValueError('Invalid compiler layout')
    lines = ['; Generated by tools/gen-sphinx.py from SPHINX C++ (4aeaee33)',
             f'kt_entry = {entry:#x}', f'kt_source = {data}', f'kt_count = {count}']
    for offset in range(224, len(blob), 32):
        lines.append('db '+','.join(map(str, blob[offset:offset+32])))
    shutil.copyfile(APP/'target.cpp', work/'target.cpp')
    adapter = compile_c(work/'target.cpp', args.clang, extra_flags=('-Werror',))
    return {'sphinx.inc': '\n'.join(lines)+'\n',
            'target.inc': '; Generated from target.cpp\n'+fasm_source(adapter, 'cmm_format', 'tool_bss')}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang-18')
    parser.add_argument('--lld', default='ld.lld-18')
    parser.add_argument('--host', type=Path, help='reuse a gen-ktcc.py --host-only compiler')
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as directory:
        outputs = generate(Path(directory), args)
    for name, text in outputs.items():
        if args.check:
            if (APP/name).read_text() != text:
                raise SystemExit(f'Regenerate {name} with tools/gen-sphinx.py and LLVM 18')
        else:
            (APP/name).write_text(text)
