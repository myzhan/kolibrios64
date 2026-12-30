#!/usr/bin/env python3
"""Reproduce the SDK libsound MS COFF to ELF32 archive build inside K64."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
elf = runpy.run_path(str(HERE/'check-objcopy-elf32.py'))
coff = runpy.run_path(str(HERE/'check-objcopy-i386.py'))
suite, bsd, ROOT, COPY, STRIP, AR, RANLIB, inspect, Object = (
    elf[k] for k in ('suite','bsd','ROOT','COPY','STRIP','AR','RANLIB','inspect','Object'))
ar = coff['ar']
SOURCE = ar['REFERENCE'].resolve().parents[2]/'contrib/sdk/sources/sound'
CONVERT = COPY+'-O elf32-i386 --redefine-syms=symbols '


def assemble(work, name, body):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG',fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    (work/'input.asm').write_text(body)
    subprocess.run([asm,"-iInclude 'fasm2.inc'",'input.asm',name],cwd=work,
                   env=dict(os.environ,INCLUDE=str(fork/'include')),check=True,
                   stdout=subprocess.DEVNULL)
    return (work/name).read_bytes()


def sound(work, require):
    if not (SOURCE/'symbols').exists():
        if require:
            raise FileNotFoundError(SOURCE)
        names = b'_InitSound@4 InitSound\n_PlayBuffer@8 PlayBuffer\n_test_wav@4 test_wav\n'
        src = {'init': """public _InitSound@4
_InitSound@4: mov eax,[hSound]
ret 4
section '.data' data readable writeable align 16
public hSound
hSound dd 0
""", 'setbuf': """extrn hSound
public _PlayBuffer@8
_PlayBuffer@8: mov eax,[hSound]
ret 8
""", 'wavhdr': """public _test_wav@4
_test_wav@4: ret 4
"""}
        return names, {k+'.o':assemble(work,k+'.o',"format MS COFF\nsection '.text' code readable executable align 16\n"+s)
                       for k,s in src.items()}
    # Keep all 18 source bodies. Replace the old proc32 macro library
    # with fasm2's implementation and omit the unused CTRL_INFO struc.
    inc=(SOURCE/'src/snd.inc').read_text()
    (work/'snd.inc').write_text(inc[inc.index('CTRL_INFO_SIZE'):])
    (work/'proc32.inc').write_text("include 'macro/proc32.inc'\n")
    sound_objects = {}
    for source in sorted((SOURCE/'src').glob('*.asm')):
        name=source.stem+'.o'
        # fasm2 expects the alignment last and spells the flag writeable.
        body=source.read_text().replace('align 16 code readable executable','code readable executable align 16')
        body=body.replace('align 16 data readable writable','data readable writeable align 16')
        # proc32 takes the first argument directly after the convention.
        sound_objects[name]=assemble(work,name,body.replace(' stdcall, ', ' stdcall '))
    assert len(sound_objects)==18
    print('Using original SDK libsound assembly sources and stdcall symbol map')
    return (SOURCE/'symbols').read_bytes(), sound_objects


PROBE = """format MS COFF
section '.text' code readable executable align 16
extrn _InitSound@4
extrn _PlayBuffer@8
extrn _test_wav@4
extrn hSound
public entry
entry:
    call _InitSound@4
    call _PlayBuffer@8
    call _test_wav@4
    dd hSound+3
    dd scratch+4
    ret
section '.bss' data readable writeable align 8
public scratch
scratch rb 16
"""


def converted(source,output,mapping):
    # Decode COFF without LLVM. Compare raw bytes including implicit
    # addends, and resolve anonymous ELF section symbols independently.
    data, _, rels, _ = coff['decode'](source)
    obj=Object(output)
    for i,(name,raw) in enumerate(data.items(),1):
        assert obj.names[i]==name
        orig=coff['SECTION'].unpack_from(source,20+40*(i-1))
        flags=orig[-1]
        expected=2 | (1 if flags&0x80000000 else 0) | (4 if flags&0x20000000 else 0)
        assert obj.table[i][2]==expected and obj.table[i][5]==orig[3]
        assert obj.table[i][8]==1<<(((flags>>20)&15)-1)
        if flags&128:
            assert obj.table[i][1]==8 and not raw
            continue
        adjusted=bytearray(raw)
        if name in rels:
            rel='.rel'+name
            wanted=[]
            for pos,typ,target in rels[name]:
                if typ==20:
                    old=struct.unpack_from('<I',adjusted,pos)[0]
                    struct.pack_into('<I',adjusted,pos,(old-4)&0xffffffff)
                wanted.append((pos,{6:1,20:2}[typ],mapping.get(target,target)))
            got=[]
            for pos,info in struct.iter_unpack('<II',obj.section(rel)):
                s=obj.symbols[info>>8]
                label=obj.names[s[5]] if s[3]==3 else s[0]
                got.append((pos,info&255,label))
            assert got==wanted,(got,wanted)
        assert obj.section(name)==adjusted
    return obj


def bad_objects():
    for kind,width,index in ((6,3,0),(20,3,0),(7,4,0),(11,4,0),(20,4,1),(20,4,0xffffffff)):
        yield ar['relocation'](kind,width,index)
    valid=ar['relocation'](6,4)
    for at,fmt,value in ((0,'H',0x8664),(56,'I',0xc0301040),(56,'I',0xc0300840),
                         (32,'I',16),(90,'H',3),(94,'B',105),(95,'B',1),(86,'I',100)):
        blob=bytearray(valid)
        struct.pack_into('<'+fmt,blob,at,value)
        yield blob
    double=bytearray(valid[:78]+struct.pack('<IIH',3,0,20)+valid[78:])
    struct.pack_into('<I',double,8,88)
    struct.pack_into('<H',double,52,2)
    yield double
    yield ar['i386'](ar['coff']['bigobj'](4))


def check(work,kernel,llvm,require):
    files=suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    extra={k:files[k] for k in ('/PROGRAMS/OBJCOPY.BIN','/PROGRAMS/STRIP.BIN',
                                '/PROGRAMS/AR.BIN','/PROGRAMS/RANLIB.BIN')}
    names,sources=sound(work,require)
    mapping=dict(line.split() for line in names.decode().splitlines() if line.strip())
    exports=[(mapping.get(sym,sym),name) for name,obj in sources.items() for sym in ar['coff']['definitions'](obj)]
    assert set(mapping.values())<={sym for sym,_ in exports}
    if len(sources)==18:
        assert len(mapping)==24 and len(exports)==28
    broken={f'bad{i}':b for i,b in enumerate(bad_objects())}
    files={**sources,'symbols':names,'client.obj':assemble(work,'client.obj',PROBE),
           'big.obj':ar['i386'](ar['coff']['bigobj']()),'seed':b'unchanged',
           'zero.obj':ar['relocation'](6,4), 'unsupported.obj':ar['relocation'](7,4),**broken}
    for name,data in files.items():
        extra['/'+name]=work/name
        (work/name).write_bytes(data)
    cases=[
        (COPY+'--info',0),(COPY+'-F binary /seed /guard',0),
        (AR+'-cvrs libsound.a '+' '.join(sources),0),
        (CONVERT+'libsound.a',0),
        (COPY+'-F binary /libsound.a /reindexed.a',0),
        (RANLIB+'reindexed.a',0),
        (STRIP+'-g -o /slim.a /libsound.a',0),
        (CONVERT+'-I pe-i386 /client.obj /probe.o',0),
        (CONVERT+'/init.o /init.elf',0),
        (COPY+'-O elf32-i386 /big.obj /big.o',0),
        (COPY+'-O elf32-i386 /zero.obj /zero.o',0),
        (AR+'rcs /mixed.a /probe.o /init.o',0),
        (CONVERT+'/mixed.a /mixout.a',0),
        (AR+'rcs /broken.a /init.o /unsupported.obj',0),
        (CONVERT+'/broken.a',1),
        (COPY+'-O elf32-i386 -N hSound /setbuf.o /guard',1),
        (COPY+'-O elf32-i386 --redefine-sym hSound=_InitSound@4 /init.o /guard',1),
        (COPY+'-O elf32-i386 --reverse-bytes 4 /zero.obj /guard',1),
        *((COPY+'-O elf32-i386 /'+name+' /guard',1) for name in broken),
    ]
    results=suite['run_batch'](work,kernel,extra,[cmd for cmd,_ in cases])
    for (cmd,code),(status,log) in zip(cases,results,strict=True):
        assert code==status and (not status or log),(cmd,status,log[:350])
    assert b'pe-i386 to elf32-i386' in results[0][1]
    read=suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True).read
    assert read('/guard')==files['seed']
    assert inspect(read('/broken.a'))[0]==[(k,files[k]) for k in ('init.o','unsupported.obj')]
    members,table=inspect(read('/libsound.a'))
    assert inspect(read('/reindexed.a'))==(members,table)
    assert [name for name,_ in members]==list(sources)
    assert sorted(table)==sorted(exports),(table,exports)
    for name,data in members:
        converted(sources[name],data,mapping)
    assert sorted(inspect(read('/slim.a'))[1])==sorted(exports)
    assert dict(members)['init.o']==read('/init.elf')
    assert all(b[:5]==b'\x7fELF\1' for _,b in inspect(read('/mixout.a'))[0])
    assert any(sym[0]=='big_entry' for sym in Object(read('/big.o')).symbols)
    assert Object(read('/zero.o')).relocs('.rel.data')==[(4,1,'_word')]
    probe=converted(files['client.obj'],read('/probe.o'),mapping)
    assert len(probe.relocs('.rel.text'))==5
    print('PASS',len(cases),'guest commands,',len(members),'MS COFF members,',len(exports),
          'ELF32 exports, REL32, DIR32, BSS, index rebuilding and error protection')
    if llvm:
        def invoke(tool,*args):
            return subprocess.check_output([llvm/tool,*args],cwd=work)
        for name in ('probe.o','libsound.a','slim.a','mixout.a','big.o'):
            (work/name).write_bytes(read('/'+name))
            invoke('llvm-readobj','--symbols','--sections','--relocations',name)
        assert invoke('llvm-ar','t','libsound.a').decode().splitlines()==list(sources)
        symbols=invoke('llvm-nm','--print-armap','libsound.a')
        assert all(f'{sym} in {member}'.encode() in symbols for sym,member in exports)
        for library in ('libsound.a','slim.a'):
            invoke('ld.lld','-m','elf_i386','-e','entry','-o','probe.elf','probe.o',library)
            linked=(work/'probe.elf').read_bytes()
            h=elf['HEADER'].unpack_from(linked)
            assert h[1:4]==(2,3,1)
            names={name:int(addr,16) for name,_,addr,*_ in
                   (line.split() for line in invoke('llvm-nm','-P','probe.elf').decode().splitlines())}
            assert h[4]==names['entry']
            text=next(s for s in elf['SECTION'].iter_unpack(linked[h[6]:h[6]+40*h[-2]])
                      if s[2]&4 and s[3]<=h[4]<s[3]+s[5])
            off=text[4]+h[4]-text[3]
            for i,name in enumerate(('InitSound','PlayBuffer','test_wav')):
                assert linked[off+5*i]==0xe8
                disp=struct.unpack_from('<i',linked,off+5*i+1)[0]
                assert h[4]+5*i+5+disp==names[name]
            assert struct.unpack_from('<II',linked,off+15)==(names['hSound']+3,names['scratch']+4)
        print('PASS LLVM archive, symbols and relocations, LLD resolves all three calls and both absolute pointers')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    parser.add_argument('--require-llvm',action='store_true')
    parser.add_argument('--require-upstream',action='store_true')
    args=parser.parse_args()
    tools=bsd['llvm_tools']()
    if tools and not all((tools/n).exists() for n in ('llvm-nm','llvm-readobj','llvm-ar','ld.lld')):
        tools=None
    if not tools and args.require_llvm:
        parser.error('set LLVM_BIN to a directory with llvm-nm, llvm-readobj, llvm-ar and ld.lld')
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-sound.',dir='/tmp') as temp:
        check(Path(temp),args.bin_dir.resolve(),tools,args.require_upstream)
