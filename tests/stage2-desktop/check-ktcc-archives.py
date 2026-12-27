#!/usr/bin/env python3
"""Link real x86-64 Clang objects and indexed GNU/BSD archives in the guest."""
import argparse
import os
from pathlib import Path
import runpy
import shutil
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
MAGIC = b'!<arch>\n'
SOURCES = {
    'base': 'int extra=1; int base(int n) { return n+extra; }',
    'external': '''
        extern int anchor;
        int callback(const char *,int);
        int base(int);
        int external(void) { return callback("clang",base(anchor)); }
    ''',
    'unused': 'int unused(void) {return 9;}',
}
MAIN = '''
#include <string.h>
int anchor=41;
int external(void);
int callback(const char *s,int n) { return strcmp(s,"clang") ? 1 : n; }
int main(void) { return external(); }
'''


def member(label, content):
    h = f'{label:<16}{0:<12}{0:<6}{0:<6}{"100644":<8}{len(content):<10}'.encode()+b'`\n'
    assert len(h)==60
    return h+content+b'\n'*(len(content)%2)


def indexed(objects, label, order="<", repeated=1):
    # Put base before external, forcing a second symbol directory scan.
    bsd = label.startswith('__')
    word = struct.Struct(order+('Q' if '_64' in label else 'I') if bsd else '>Q').pack
    def entry(name, body):
        if not bsd:
            return member(name, body)
        name = name.encode()
        return member('#1/'+str(len(name)),name+body)
    def directory(offsets):
        names = b'base\0external\0extra\0unused\0'
        targets = [offsets[0], offsets[1], offsets[0], offsets[2]]
        if bsd:
            records = b''.join(word(i)+word(t) for i,t in zip((0,5,14,20),targets))
            records *= repeated
            body = word(len(records))+records+word(len(names))+names
        else:
            body = word(4)+b''.join(map(word,targets))+names
        return entry(label,body)
    start = 8+len(directory([0]*3))
    offsets,body = [],b''
    for name,path in objects.items():
        offsets.append(start+len(body))
        body+=entry('long member name '+name+'.o' if bsd else name+'.o/',path.read_bytes())
    return MAGIC+directory(offsets)+body


def sections(obj):
    start,=struct.unpack_from('<Q',obj,40)
    count,names=struct.unpack_from('<HH',obj,60)
    headers=[struct.unpack_from('<IIQQQQIIQQ',obj,start+64*i) for i in range(count)]
    base=headers[names][4]
    return {obj[base+h[0]:obj.index(b'\0',base+h[0])].decode():(start+64*i,h)
            for i,h in enumerate(headers)}


def check(work,bin_dir):
    files,objects={},{}
    def add(name,data):
        path=work/name
        path.write_bytes(data)
        files['/'+name]=path
        return path
    add('main.c',MAIN.encode())
    for name,text in SOURCES.items():
        src=add(name+'.c',text.encode())
        path=work/('a long object name for '+name+'.o')
        subprocess.run([os.environ.get('CLANG','clang'),'-target','x86_64-unknown-linux-gnu',
                        '-O2','-g','-fPIC','-ffreestanding','-fasynchronous-unwind-tables',
                        '-c',src,'-o',path],check=True)
        objects[name]=path
        files['/'+name+'.o']=path
    wide=indexed(objects,'__.SYMDEF_64 SORTED')
    gnu=indexed(objects,'/SYM64/')
    add('bsd64.a',wide)
    add('gnu64.a',gnu)
    archives=['bsd64','gnu64']
    for name,label in [('be32','__.SYMDEF'), ('be64','__.SYMDEF_64'),
                       ('sort32','__.SYMDEF SORTED'), ('sort64','__.SYMDEF_64 SORTED')]:
        add(name+'.a',indexed(objects,label,'>'))
        archives.append(name)
    # A 65536-byte table reads as 256 when byte-swapped. Both lengths
    # fit, so a decoder that only checks the first word fails this case.
    add('ambig.a',indexed(objects,'__.SYMDEF','>',2048))
    archives.append('ambig')
    tool=os.environ.get('LLVM_AR') or shutil.which('llvm-ar')
    if not tool:
        tool=next(Path('/opt/homebrew/opt').glob('llvm*/bin/llvm-ar'),None)
    if tool:
        for kind in ('bsd','darwin','gnu'):
            dest=work/(kind+'.a')
            subprocess.run([tool,'--format='+kind,'rcs',dest,*objects.values()],check=True)
            files['/'+dest.name]=dest
            archives.append(kind)
    commands=['main.c external.o base.o -o /keep.bin','!/keep.bin']
    expected=[0,42]
    for lib in archives:
        commands+=['-r -u external '+lib+'.a -o /'+lib+'.o',
                   'main.c /'+lib+'.o -o /app.bin','!/app.bin']
        expected += [0,0,42]
    commands+=['-r --whole-archive bsd64.a -o /whole.o','main.c /whole.o -o /app.bin','!/app.bin']
    expected += [0,0,42]
    # Reject malformed offsets even for symbols that would never be used.
    off=68+len('__.SYMDEF_64 SORTED')
    bad=[wide[:11]+b'9999999999999'+wide[24:],wide[:-1]]
    for content,pos,value,fmt in ((wide,off,63,'<Q'),(wide,off+8,1,'<Q'),
                                  (wide,off+64,8,'<Q'),(wide,off+72,2**63,'<Q'),
                                  (gnu,68,2**32+4,'>Q'),(gnu,100,2**32+8,'>Q')):
        bad.append(content[:pos]+struct.pack(fmt,value)+content[pos+8:])
    big=indexed(objects,'__.SYMDEF_64 SORTED','>')
    for pos,value in [(off,65),(off+8,1),(off+64,8),(off+72,2**63)]:
        bad.append(big[:pos]+struct.pack('>Q',value)+big[pos+8:])
    # One otherwise valid record in the opposite order is not a new index.
    bad.append(big[:off+64]+wide[off+64:off+72]+big[off+72:])
    for i,content in enumerate(bad):
        name=f'bad{i}.a'
        add(name,content)
        commands.append('main.c '+name+' -o /keep.bin')
        expected.append(1)
    # Keep non-runtime metadata out of the image without silently dropping
    # executable stack requests, allocated debug bytes or live references.
    original=objects['external'].read_bytes()
    hdr=sections(original)
    assert '.eh_frame' in hdr and '.debug_info' in hdr
    def invalid_object(data):
        name=f'bad{len(commands)}.o'
        add(name,data)
        commands.append('main.c base.o '+name+' -o /keep.bin')
        expected.append(1)
    def patch(at,kind,n):
        obj=bytearray(original)
        struct.pack_into('<'+kind,obj,at,n)
        invalid_object(obj)
    patch(hdr['.note.GNU-stack'][0]+8,'Q',4)
    patch(hdr['.debug_info'][0]+8,'Q',2|0x400)
    strings=next(key for key in hdr if key.startswith('.rodata.str'))
    patch(hdr[strings][0]+56,'Q',0)
    # Turn a referenced local string into discarded metadata.
    data=bytearray(original)
    struct.pack_into('<I',data,hdr[strings][0],hdr['.debug_info'][1][0])
    struct.pack_into('<Q',data,hdr[strings][0]+8,0)
    invalid_object(data)
    commands.append('!/keep.bin')
    expected.append(42)
    results=suite['run_batch'](work,bin_dir,files,commands)
    for cmd,(code,log),want in zip(commands,results,expected):
        assert code==want,(cmd,code,log[:450])
        if want==1:
            message=b'invalid static archive' if '.a ' in cmd else b'invalid ELF64 object'
            assert message in log,(cmd,log)
    disk=suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    symbols=runpy.run_path(str(HERE/'check-ktcc-options.py'))['symbols']
    for lib in archives:
        output=disk.read('/'+lib+'.o')
        table=symbols(output)
        kept=sections(output)
        assert '.eh_frame' in kept and '.rela.eh_frame' in kept
        assert not any(key.startswith('.debug_') or key in ('.llvm_addrsig','.comment')
                       for key in kept)
        assert 'unused' not in table and all(table[k][1] for k in ('external','extra','base')),table
    assert symbols(disk.read('/whole.o'))['unused'][1]
    print('PASS Clang PIC, string, debug and unwind sections, partial link and execution')
    print('PASS recursive archive extraction, whole archive and directory formats',*archives)
    print('PASS',len(bad),'bad archives and four invalid objects rejected, saved executable returns 42')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-archives.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
