#!/usr/bin/env python3
"""Link real Clang groups in KTCC, through ar, objcopy, strip and partial links."""
import argparse
import os
from pathlib import Path
import runpy
import shutil
import struct
import subprocess
import tempfile

HERE=Path(__file__).resolve().parent
suite=runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT=suite['ROOT']
# An out-of-line inline function and its static variable have separate
# signatures. Use different sentinels to detect which copy survived.
UNIT='''
extern "C" int HELPER(int);
inline __attribute__((noinline)) int pick(int x) {
    static volatile int value=VALUE;
    return HELPER(x+value);
}
extern "C" int ENTRY(void) { return pick(2); }
'''
CLIENT=b'''int left(void); int right(void);
int external(int n) {return n+2;}
int main(void) {return left()+right();}
'''


def headers(obj):
    start,=struct.unpack_from('<Q',obj,40)
    n,=struct.unpack_from('<H',obj,60)
    table=[struct.unpack_from('<IIQQQQIIQQ',obj,start+i*64) for i in range(n)]
    return start,table


def verify(obj):
    _,table=headers(obj)
    names=set()
    members=set()
    for i,h in enumerate(table):
        if h[1]!=17:
            continue
        assert h[9]==4 and h[5] in (8,12)
        sym=table[h[6]]
        assert sym[1]==2 and 0<h[7]<sym[5]//24
        offset=sym[4]+h[7]*24
        name,=struct.unpack_from('<I',obj,offset)
        base=table[sym[6]][4]+name
        names.add(obj[base:obj.index(b'\0',base)])
        words=struct.unpack_from('<'+'I'*(h[5]//4),obj,h[4])
        assert words[0]==1
        for k in words[1:]:
            assert i<k<len(table) and k not in members and table[k][2]&512
            if table[k][1]==4:
                assert table[k][7] in words[1:]
            members.add(k)
    assert names=={b'_Z4picki',b'_ZZ4pickiE5value'},names
    assert len(members)==3 and members=={i for i,h in enumerate(table) if h[2]&512}
    # Two callers and one selected grouped callee must remain unwindable.
    sec=runpy.run_path(str(HERE/'check-ktcc-archives.py'))['sections'](obj)
    assert sec['.rela.eh_frame'][1][5]==3*24


def check(work,bin_dir):
    paths=suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    files={p:paths[p] for p in ('/PROGRAMS/AR.BIN','/PROGRAMS/OBJCOPY.BIN','/PROGRAMS/STRIP.BIN')}
    def add(name,data):
        file=work/name
        file.parent.mkdir(parents=True,exist_ok=True)
        file.write_bytes(data)
        files['/'+name]=file
    add('client.c',CLIENT)
    for name,entry,value,helper in [('a','left',17,'external'),('b','right',21,'external'),
                                    ('c','right',99,'discarded_only')]:
        cpp=UNIT.replace('ENTRY',entry).replace('VALUE',str(value)).replace('HELPER',helper)
        obj=subprocess.check_output([os.environ.get('CLANG','clang'),'-target','x86_64-unknown-linux-gnu',
                  '-O1','-fPIC','-g','-fasynchronous-unwind-tables','-x','c++','-c','-','-o','-'],
                  input=cpp.encode())
        add(name+'.o',obj)
    commands=[]
    expected=[]
    def run(cmd,rc=0):
        commands.append(cmd)
        expected.append(rc)
    def link(objects,rc=42):
        run('client.c '+objects+' -o /out.bin')
        run('!/out.bin',rc)
    link('a.o b.o')
    link('b.o a.o',50)
    link('a.o c.o')
    run('-r a.o b.o -o /joined.o')
    link('/joined.o')
    run('!/programs/objcopy.bin --strip-debug /a.o /edited.o')
    run('!/programs/strip.bin --strip-debug -o /lean.o /b.o')
    run('!/programs/ar.bin rcsT /thin.a /edited.o /lean.o')
    run('!/programs/ar.bin s /thin.a')
    link('thin.a')
    run('!/programs/ar.bin rcs /normal.a /edited.o /lean.o')
    run('!/programs/ar.bin rcsT /nested.a /normal.a')
    link('nested.a')
    run('-r -u left -u right /nested.a -o /again.o')
    link('/again.o')
    # A link must never overwrite a thin archive's external input.
    run('client.c thin.a -o /edited.o',1)
    link('thin.a')
    ar=os.environ.get('LLVM_AR') or shutil.which('llvm-ar')
    if not ar:
        ar=next(Path('/opt/homebrew/opt').glob('llvm*/bin/llvm-ar'),None)
    if ar:
        (work/'lib').mkdir()
        (work/'unused.o').write_bytes((work/'c.o').read_bytes())
        subprocess.run([ar,'rcsT','lib/link.a','a.o','b.o','unused.o'],cwd=work,check=True)
        # The unused external member is absent in the guest.
        data=(work/'lib/link.a').read_bytes()
        assert data.startswith(b'!<thin>\n') and b'../a.o/\n' in data
        add('lib/link.a',data)
        link('/lib/link.a')
        run('client.c --whole-archive /lib/link.a -o /out.bin',1)
        pos=data.rindex(b'`\n')-58
        for i,label in enumerate((b'/999999',b'/1',b'/0:9',b'/0:10',b'/0:')):
            add(f'bad{i}.a',data[:pos]+label.ljust(16)+data[pos+16:])
            run(f'client.c --whole-archive /bad{i}.a -o /out.bin',1)
    original=(work/'a.o').read_bytes()
    start,table=headers(original)
    group=next(i for i,h in enumerate(table) if h[1]==17 and h[5]==12)
    base=start+group*64
    pos=table[group][4]
    first,=struct.unpack_from('<I',original,pos+4)
    for i,(offset,fmt,value) in enumerate(((base+44,'I',0),(base+40,'I',0),(base+56,'Q',8),
                                         (pos,'I',2),(pos+4,'I',group),(pos+4,'I',len(table)),
                                         (pos+8,'I',first),(start+first*64+8,'Q',6))):
        broken=bytearray(original)
        struct.pack_into('<'+fmt,broken,offset,value)
        add(f'bad{i}.o',broken)
        run(f'client.c bad{i}.o b.o -o /out.bin',1)
    run('!/out.bin',42)
    # Exercise a complete instrumented C object. Its counters and profile
    # data use R_X86_64_PC64 and the non-allocated maps use GNU_RETAIN.
    clang=[os.environ.get('CLANG','clang'),'-target','x86_64-unknown-linux-gnu']
    source=b'''int data=3;
__attribute__((weak,noinline)) int triple(int n) {return data*n;}
int total(int n) {return triple(n)+3;}
'''
    add('profile.o',subprocess.check_output(clang+['-O2','-g','-ffreestanding','-fPIC',
        '-ffunction-sections','-fdata-sections','-fprofile-instr-generate','-fcoverage-mapping',
        '-x','c','-c','-','-o','-'],input=source))
    # Check the value of a PC64 fixup with a nonzero addend, independently
    # of whether the program reads Clang's instrumentation metadata.
    add('delta.o',subprocess.check_output(clang+['-x','assembler','-c','-','-o','-'],
        input=b'.section .rodata\n.globl delta\n.p2align 3\ndelta: .quad data - . + 13\n'))
    add('measure.c',b'''int total(int); extern int data; extern const long delta;
int main(void) {return delta+(long)&delta==(long)&data+13 ? total(13) : 99;}
''')
    run('measure.c profile.o delta.o -o /profile.bin')
    run('!/profile.bin',42)
    run('-r profile.o delta.o -o /profiled.o')
    run('measure.c profiled.o -o /profile.bin')
    run('!/profile.bin',42)
    results=suite['run_batch'](work,bin_dir,files,commands)
    for cmd,(rc,msg),want in zip(commands,results,expected):
        if rc!=want:
            print('FAIL',cmd,rc,msg[:310],want)
    assert [r[0] for r in results]==expected
    disk=suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    for path in ('/joined.o','/again.o'):
        obj=disk.read(path)
        verify(obj)
        if ar:
            reader=Path(ar).with_name('llvm-readelf')
            if reader.is_file():
                (work/'check.o').write_bytes(obj)
                report=subprocess.check_output([reader,'--section-groups',work/'check.o'])
                assert report.count(b'COMDAT group section')==2
    profile=disk.read('/profiled.o')
    _,sh=headers(profile)
    assert sum(h[1]==17 for h in sh)>=4 and b'__llvm_covmap' in profile
    pc64=sum(1 for h in sh if h[1]==4 for k in range(h[4],h[4]+h[5],24)
             if struct.unpack_from('<I',profile,k+8)[0]==24)
    assert pc64>=3,pc64
    print('PASS retained Clang coverage maps and',pc64,'PC64 fixups')
    assert disk.read('/thin.a').startswith(b'!<thin>\n')
    assert b'/0:' in disk.read('/nested.a')
    print('PASS',len(commands),'KTCC commands, COMDAT selection, FDEs, partial links, ar and nested thin files')
    if ar:
        print('PASS LLVM thin archive, relative references, lazy extraction, invalid proxy rejection')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktgroup.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
