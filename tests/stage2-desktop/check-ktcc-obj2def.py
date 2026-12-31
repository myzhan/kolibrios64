#!/usr/bin/env python3
"""Compile stock obj2def with guest KTCC, then compare actual COFF conversions."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
objects = runpy.run_path(str(HERE/'check-obj2def-objects.py'))
suite = objects['suite']
ROOT = suite['ROOT']
UPSTREAM = suite['REFERENCE'].resolve().parents[2]
SDK = '/KOLIBRIOS/DEVELOP/TCC/OBJ2DEF/'
INSTALLED = '/SYS/DEVELOP/OBJ2DEF'
FASM = '/SYS/DEVELOP/FASM'
UNICODE = 'programs/develop/libraries/libunicode/libunicode.asm'
API = ['utf8.count_codepoints','utf8.validate']
# Read each original result before the installed converter updates the
# same path. The batch runner records these bytes separately from statuses.
READ = br'''
#include <stdio.h>
int main(int argc,char **argv) {
    if(argc!=2) return 1;
    FILE *f=fopen(argv[1],"rb");
    if(!f) return 2;
    unsigned char buf[512];
    size_t n;
    while((n=fread(buf,1,sizeof buf,f)))
        if(fwrite(buf,1,n,stdout)!=n) return 3;
    return ferror(f) || fclose(f);
}
'''


def assemble(work,name,symbol,zero):
    # Three independent sections. Zero is a valid inline DIR32 addend
    # because the linker supplies the address of the target section.
    asm = work/(name+'.asm')
    asm.write_text(f"""format MS COFF
public {symbol}
section '.text' code readable executable
        nop
entry_point:
        ret
section '.rdata' data readable
        {'db 0' if not zero else ''}
first_name db '{API[0]}',0
next_name db '{API[1]}',0
section '.data' data readable writeable
        dd 0
{symbol}:
        dd first_name,entry_point
        dd next_name,1
        dd 0,0
""")
    path = work/(name+'.obj')
    fork = Path(os.environ.get('FASM2_DIR',ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG',fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    subprocess.run([assembler,"-iInclude 'fasm2.inc'",asm,path],
                   env=dict(os.environ,INCLUDE=str(fork/'include')),check=True)
    raw = path.read_bytes()
    assert struct.unpack_from('<HH',raw)==(0x14c,3)
    table,relocs,_,nrelocs = struct.unpack_from('<IIIH',raw,20+2*40+20)
    assert struct.unpack_from('<II',raw,table+4)==(0 if zero else 1,1)
    assert nrelocs==3
    assert [(offset,kind) for offset,_,kind in
            struct.iter_unpack('<IIH',raw[relocs:relocs+30])]==[(4,6),(8,6),(12,6)]
    return path


def compact_fixtures(normal,put):
    # Also exercise the one-DWORD convention without external fixtures.
    # Keep the separate .rdata and end .data immediately after the zero.
    size = 20+2*40+16
    length,raw,rel = struct.unpack_from('<III',normal,size)
    assert length==28
    def patch(at,value,source=normal):
        out=bytearray(source)
        struct.pack_into('<I',out,at,value)
        return out
    put('end.obj',patch(size,length-4))
    compact = runpy.run_path(str(HERE/'check-cobj-coff.py'))['ordinary']()
    put('inline.obj',compact)
    # Keep just "X" after the sentinel. No full second word exists.
    short=patch(36,30,compact)
    short[88:90]=b'X\0'
    struct.pack_into('<II',short,60,28,42)
    struct.pack_into('<I',short,68,28)
    put('short.obj',short)
    broken = (
        patch(size,length-5),                 # incomplete sentinel
        patch(raw+24,1),                      # nonzero unreferenced tail
        patch(rel+10,20),                     # DIR32 on the sentinel itself
        patch(84,1,compact),                  # missing zero before names
        patch(36,31,compact),                 # truncated first name
    )
    for i,data in enumerate(broken):
        put(f'bad{i}.o',normal)
        put(f'bad{i}.obj',data)
    return len(broken)


def check(work,bin_dir,require):
    files = fixture_manifest(suite['builder'],ROOT/'user/desktop-manifest.json')
    extra = {p:files[p] for p in (INSTALLED,'/LIB/UNICODE.K64')}
    for name in ('main.c','epep/epep.h','epep/LICENSE'):
        path = SDK+name.upper()
        mounted = Path(files[path])
        assert mounted.read_bytes()==(ROOT/'user/obj2def/upstream'/name).read_bytes(),path
        source = UPSTREAM/'programs/develop/obj2def'/name
        if require or source.exists():
            assert source.read_bytes()==mounted.read_bytes(),source
        extra[path] = mounted

    def put(name,data):
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path

    put('read.c',READ)
    put('client.c',objects['CLIENT'])
    extra['/normal.obj'] = assemble(work,'normal','_EXPORTS',False)
    extra['/zero.obj'] = assemble(work,'zero','EXPORTS',True)
    tables = {'normal':(API,API),'zero':([],API)}
    cases = [
        (SDK+'MAIN.C -o /original.bin',0),
        ('!/original.bin --help',0),
        ('!/original.bin',0),
        ('/read.c -o /read.bin',0),
    ]

    def available(path):
        if require and not path.is_file():
            raise FileNotFoundError(path)
        return path.is_file()

    if available(UPSTREAM/UNICODE):
        # Feed the unchanged .asm and its real relative includes to the
        # guest's cross-assembler. Its last function begins at offset zero.
        keep = {FASM,'/FASM','/PROGRAMS/macros.inc','/PROGRAMS/kglobals.inc','/PROGRAMS/proc32.inc'}
        extra.update({k:v for k,v in files.items() if k in keep or k.startswith('/FASM/')})
        path = '/PROGRAMS/'+UNICODE.split('/',1)[1]
        extra[path] = UPSTREAM/UNICODE
        cases.append(('!'+FASM+' '+path+' /unicode.obj',0))
        names = ['utf8.count_codepoints','utf8.count_graphemes','utf8.is_valid_char']
        tables['unicode'] = names[:-1],names
    dither = UPSTREAM/'data/common/media/ImgF/dither.obj'
    if available(dither):
        extra['/dither.obj'] = dither
        tables['dither'] = ['run'],['run']
    unpack = runpy.run_path(str(ROOT/'tools/gen-ktcc-defs.py'))['unpack_kpck']
    for name,symbols in objects['LEGACY'].items():
        path = UPSTREAM/'data/common/lib'/(name+'.obj')
        if available(path):
            # The original uses fopen, not the K64 KPCK system loader.
            # Both converters see the same decompressed COFF bytes.
            raw = unpack(path.read_bytes())
            assert raw.startswith(b'L\x01')
            put(path.name,raw)
            tables[name] = [],symbols.split()

    broken = compact_fixtures(extra['/normal.obj'].read_bytes(),put)
    cases.append(('!'+INSTALLED+' /end.obj /inline.obj /short.obj',0))
    for i in range(broken):
        cases.append(('!'+INSTALLED+f' /bad{i}.o /bad{i}.obj',1))

    inputs = ' '.join('/'+name+'.obj' for name in tables)
    cases.append(('!/original.bin '+inputs,0))
    first = len(cases)
    cases.extend(('!/read.bin /'+name+'.def',0) for name in tables)
    cases.extend([
        ('!'+INSTALLED+' --verbose '+inputs,0),
        ('!'+INSTALLED+' --library /lib/unicode.k64 /link.obj',0),
        ('/client.c /link.def -o /proof.bin',0),
        ('!/proof.bin',42),
    ])
    extra['/link.obj'] = extra['/normal.obj']
    assert '/PROGRAMS/OBJ2DEF.BIN' not in extra
    results = suite['run_batch'](work,bin_dir,extra,[cmd for cmd,_ in cases],memory=256)
    for (cmd,expected),(status,log) in zip(cases,results,strict=True):
        assert status==expected,(cmd,status,expected,log[:500])
    assert b'Generate DEF files from COFF objects' in results[1][1]
    assert b'No input file names supplied' in results[2][1]
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True).read
    assert read('/original.bin').startswith(b'K64APP01')
    assert read('/original.bin')!=Path(files[INSTALLED]).read_bytes()
    if 'unicode' in tables:
        runpy.run_path(str(HERE/'check-fasm-imports.py'))['exports'](read('/unicode.obj'))
    for index,(name,(original,installed)) in enumerate(tables.items()):
        def expected(exports):
            return ('LIBRARY /'+name+'.obj\n\nEXPORTS\n'+''.join(s+'\n' for s in exports)).encode()
        stock = results[first+index][1]
        native = read('/'+name+'.def')
        assert stock==expected(original),(name,stock,original)
        assert native==expected(installed),(name,native,installed)
        assert ('Wrote /'+name+'.def').encode() in results[-4][1]
        print(f'PASS {name}.obj: stock {len(original)}, installed {len(installed)} exports')
    assert read('/end.def')==objects['definition']('/end.obj',API)
    assert read('/inline.def')==objects['definition']('/inline.obj',['START','version','START'])
    assert read('/short.def')==objects['definition']('/short.obj',['X','X','X'])
    for i in range(broken):
        assert read(f'/bad{i}.def')==objects['definition'](f'/bad{i}.o',API)
    print(f'PASS compact i386 terminators, {broken} invalid inputs preserve writable outputs')
    assert read('/link.def')==objects['definition']('/lib/unicode.k64',API)
    print('PASS guest-built OBJ2DEF, installed original path and native Unicode client')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    parser.add_argument('--require-upstream',action='store_true',help='require original sources and libraries')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-obj2def.',dir='/tmp') as folder:
        check(Path(folder),args.bin_dir.resolve(),args.require_upstream)
