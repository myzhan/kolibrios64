#!/usr/bin/env python3
"""Exercise Clink's demand-driven COFF library search using SDK libsound."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE=Path(__file__).resolve().parent
sound=runpy.run_path(str(HERE/'check-objcopy-sound.py'))
base=runpy.run_path(str(HERE/'check-clink-i386.py'))
win=runpy.run_path(str(HERE/'check-objcopy-imports.py'))['windows']
suite,ROOT,AR,LINK,link,ar,decode=(base[k] for k in ('suite','ROOT','AR','LINK','link','ar','decode'))
member=ar['member']
MAGIC=ar['MAGIC']
STRICT=LINK+'--no-undefined '
LONG='earlier_dependency_for_the_linker.obj'

CLIENT="""format MS COFF
section '.text' code readable executable align 16
public _start
extrn _PlayBuffer@8
_start:
        call _PlayBuffer@8
        ret
"""


def obj(symbol,ref=None,unused=None,body=b'data'):
    symbols=[link['SYM'].pack(symbol,0,1,0,2,0)]
    for name in (ref,unused):
        if name:
            symbols.append(link['SYM'].pack(name,0,0,0,2,0))
    return link['standard'](body,symbols,[(0,1,2)] if ref else [])


def amd64_data(data):
    cpu,sections,_,table,count,_,_=link['HEADER'].unpack_from(data)
    assert (cpu,sections)==(0x8664,1)
    s=link['SECTION'].unpack_from(data,20)
    assert s[0].rstrip(b'\0')==b'.data'
    names=[link['SYM'].unpack_from(data,table+i*18)[0].rstrip(b'\0').decode() for i in range(count)]
    records=struct.iter_unpack('<IIH',data[s[5]:s[5]+10*s[7]])
    return data[s[4]:s[4]+s[3]],[(at,kind,names[i]) for at,i,kind in records]


def indexed(name,data,wide=False):
    width=8 if wide else 4
    label='/SYM64/' if wide else '/'
    owner=8+len(member(label,bytes(2*width)+name+b'\0'))
    table=struct.pack('>QQ' if wide else '>II',1,owner)+name+b'\0'
    return MAGIC+member(label,table)+member('raw.obj/',data)


def damaged():
    good=indexed(b'need',obj(b'need'))
    yield good[:72]+struct.pack('>I',8)+good[76:]  # claims the directory itself
    yield good[:68]+struct.pack('>I',0xffffffff)+good[72:]
    yield good[:80]+b'!'+good[81:]  # missing terminator
    yield good[:-1]
    yield good[:66]+b'!!'+good[68:]
    yield good[:56]+b'9999999999'+good[66:]
    yield indexed(b'need',obj(b'other'))  # stale key
    yield indexed(b'need',b'invalid selected object')
    yield indexed(b'need',ar['i386'](ar['coff']['bigobj']()))
    yield MAGIC+member('noindex.obj/',obj(b'need'))
    yield b'!<thin>\n'+good[8:]
    long=win([(LONG,obj(b'need'),('need',))])
    yield long.replace(b'/0              ',b'/1              ')
    yield long.replace(LONG.encode()+b'\0',LONG.encode()+b'!')
    yield long.replace(b'need\0',b'nope\0',1)
    start=68+int(long[56:66])
    ordinal=start+start%2+60+12
    yield long[:ordinal]+b'\0\0'+long[ordinal+2:]


def check(work,kernel,tools,require):
    manifest=suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    extra={k:manifest[k] for k in ('/PROGRAMS/CLINK.BIN','/PROGRAMS/AR.BIN')}
    _,sources=sound['sound'](work,require)
    bad={f'bad{i}.a':value for i,value in enumerate(damaged())}
    # "need" refers to "leaf", which was archived first. "leaf" in turn
    # refers back to "need". An unused declaration could pull a conflicting
    # second definition of main, so unwanted extraction is observable.
    spare=link['standard'](b'skip',[link['SYM'].pack(k,0,1,0,2,0) for k in (b'main',b'spare')])
    root=obj(b'main',b'need',b'spare',body=bytes(4))
    leaf=obj(b'leaf',b'need',body=b'leaf')
    need=obj(b'need',b'leaf',body=b'need')
    fixture={
        **sources,**bad, 'client.obj':sound['assemble'](work,'client.obj',CLIENT),
        'libs/keep':b'lib','root.obj':root,LONG:leaf,'need.obj':need,'spare.obj':spare,
        'wide.a':indexed(b'need',obj(b'need',body=b'wide'),True),
        'bigref.obj':obj(b'main',b'bigentry'),
        'skip.lib':win([('skip.obj',b'not a COFF object',('skip',)),('answer.obj',obj(b'need'),('need',))]),
        'fallback.a':indexed(b'need',obj(b'need',body=b'late')),
        'libs/libdep.a':indexed(b'need',obj(b'need',body=b'path')),
        'libdep.a':indexed(b'need',obj(b'need',body=b'here')),
    }
    # Give the BigObj definition a matching short external in this fixture.
    fixture['big.a']=indexed(b'bigentry',ar['coff']['bigobj']().replace(b'big_entry\0',b'bigentry\0\0'))
    for name,data in fixture.items():
        path=work/name
        path.parent.mkdir(exist_ok=True)
        path.write_bytes(data)
        extra['/'+name]=path
    sound_args=' '.join(sources)
    cases=[
        (LINK+'--help',0),
        (AR+'cvrs /libs/libsound.a '+sound_args,0),
        (AR+'--target=pe-i386 rcs /libs/sound.lib '+sound_args,0),
        (STRICT+'-v /client.obj -L/missing -L /libs -lsound -o /sound.obj',0),
        (STRICT+'/client.obj -l:sound.lib -L/libs -o /win.obj',0),
        (STRICT+'/client.obj /libs/libsound.a /libs/libsound.a -o /twice.obj',0),
        (STRICT+'/client.obj /setbuf.o /init.o -o /direct.obj',0),
        (STRICT+'/libs/libsound.a /client.obj -o /sound.obj',1),
        (STRICT+'/client.obj -L/libs -lmissing -o /sound.obj',1),
        (STRICT+'/client.obj -L/libs -lsound -o /LIBS/./LibSound.a',1),
        (AR+'rcs /cycle.a /'+LONG+' /need.obj /spare.obj',0),
        (AR+'--target=pe-x86-64 rcs /cycle.lib /'+LONG+' /need.obj /spare.obj',0),
        (STRICT+'-v /root.obj /cycle.a -o /cycle.obj',0),
        (STRICT+'/root.obj /cycle.lib -o /long.obj',0),
        (STRICT+'/root.obj /wide.a -o /wide.obj',0),
        (STRICT+'/root.obj /skip.lib -o /skip.obj',0),
        (STRICT+'/root.obj -L /libs -l dep -o /path.obj',0),
        (STRICT+'/root.obj -ldep -o /local.obj',0),
        (STRICT+'/root.obj /fallback.a /wide.a -o /first.obj',0),
        (STRICT+'/bigref.obj /big.a -o /big.obj',0),
        (STRICT+'/root.obj /client.obj -o /cycle.obj',1),
        (STRICT+'/root.obj -l:root.obj -o /cycle.obj',1),
        (STRICT+'/root.obj -l: -o /cycle.obj',1),
        (STRICT+'-o /cycle.obj /root.obj -L',1),
        (STRICT+'/cycle.a -o /cycle.obj',1),
        *((STRICT+'/root.obj /'+name+' -o /cycle.obj',1) for name in bad),
    ]
    results=suite['run_batch'](work,kernel,extra,[cmd for cmd,_ in cases],memory=256)
    for (cmd,expected),(status,log) in zip(cases,results,strict=True):
        assert status==expected,(cmd,status,log[-600:])
    assert b'-lname' in results[0][1]
    trace=results[3][1]
    assert trace.count(b'Extract ')==2 and b'(setbuf.o)' in trace and b'(init.o)' in trace,trace
    assert b'_PlayBuffer@8' in results[7][1]
    assert LONG.encode() in results[12][1] and b'spare.obj' not in results[12][1]
    read=suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True).read
    assert sound['inspect'](read('/libs/libsound.a'))[0]==list(sources.items())
    assert all(read('/'+name)==data for name,data in fixture.items())
    expected=set(ar['coff']['definitions'](fixture['client.obj']))
    for name in ('setbuf.o','init.o'):
        expected.update(ar['coff']['definitions'](sources[name]))
    assert '_test_wav@4' not in expected
    direct=decode(read('/direct.obj'))
    for name in ('sound.obj','win.obj','twice.obj'):
        data=read('/'+name)
        assert set(ar['coff']['definitions'](data))==expected
        sections,_,rels,_=decode(data)
        assert sections==direct[0]
        assert rels['.text'][0]==(1,20,'_PlayBuffer@8')
        assert [(i,k,n.split('@/',1)[0]) for i,k,n in rels['.text']]==[
            (i,k,n.split('@/',1)[0]) for i,k,n in direct[2]['.text']]
    for name in ('cycle.obj','long.obj'):
        data=read('/'+name)
        assert set(ar['coff']['definitions'](data))=={'main','need','leaf'}
        payload,rels=amd64_data(data)
        assert payload==bytes(4)+b'needleaf'
        assert rels==[(0,2,'need'),(4,2,'leaf'),(8,2,'need')]
    for name,body in [('wide',b'wide'),('skip',b'data'),('path',b'path'),('local',b'here'),('first',b'late')]:
        assert amd64_data(read('/'+name+'.obj'))[0]==bytes(4)+body
    assert read('/big.obj')[:8]==b'\0\0\xff\xff\x02\0d\x86'
    print('PASS',len(cases),'guest commands, GNU, Windows and 64-bit maps, cycles, search order, BigObj and errors')
    print('PASS linked two of',len(sources),'SDK sound members and matched explicit object inputs')
    if tools:
        code=[]
        for name in ('sound.obj','win.obj','direct.obj'):
            (work/name).write_bytes(read('/'+name))
            report=subprocess.check_output([tools/'llvm-readobj','--symbols','--relocations',name],cwd=work)
            assert b'COFF-i386' in report and b'_PlayBuffer@8' in report
            symbols=subprocess.check_output([tools/'llvm-nm','-g',name],cwd=work)
            assert b' U ' not in symbols and b'_test_wav@4' not in symbols
            subprocess.run([tools/'lld-link','/machine:x86','/nodefaultlib','/safeseh:no','/entry:start',
                            '/subsystem:console','/out:test.exe',name],cwd=work,check=True)
            code.append(base['executable_text'](work/'test.exe'))
        assert code[0]==code[1]==code[2] and code[0][0]==0xe8
        print('PASS LLVM symbols, relocations and byte-exact LLD-linked code')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    parser.add_argument('--require-llvm',action='store_true')
    parser.add_argument('--require-upstream',action='store_true')
    args=parser.parse_args()
    tools=base['bsd']['llvm_tools']()
    if tools and not all((tools/name).is_file() for name in ('llvm-nm','llvm-readobj','lld-link')):
        tools=None
    if args.require_llvm and not tools:
        parser.error('set LLVM_BIN to a directory containing llvm-nm, llvm-readobj and lld-link')
    with tempfile.TemporaryDirectory(prefix='k64-clink-archive.',dir='/tmp') as temp:
        check(Path(temp),args.bin_dir.resolve(),tools,args.require_upstream)
