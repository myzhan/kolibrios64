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
extended=base['bsd']['extended']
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


def bsd_archive(entries,label='__.SYMDEF',order='<',classic=False):
    """Offsets address the header, including any inline member name."""
    def directory(positions):
        if not label:
            return b''
        word=struct.Struct(order+('Q' if '_64' in label else 'I')).pack
        exports=[(s,i) for i,(_,data) in enumerate(entries) for s in ar['coff']['definitions'](data)]
        if 'SORTED' in label:
            exports.sort()
        strings,records=b'',b''
        for name,i in exports:
            records+=word(len(strings))+word(positions[i])
            strings+=name.encode()+b'\0'
        payload=word(len(records))+records+word(len(strings))+strings+bytes(-len(strings)%8)
        return member(label,payload) if classic else extended(label,payload,8)

    start=8+len(directory([0]*len(entries)))
    body,positions=bytearray(),[]
    for name,data in entries:
        positions.append(start+len(body))
        body.extend(extended(name,data,positions[-1],aligned=not classic))
    return MAGIC+directory(positions)+body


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
    # Corrupt candidate tables must fail even when unresolved symbols
    # are allowed. A complete definition follows each broken member.
    raw=obj(b'unused')
    for offset,patch in [(8,b'\xff'*4),(12,b'\xff'*4),(64,bytes(8)),(76,b'\2'),(81,b'\1'),(82,b'\3')]:
        bad=raw[:offset]+patch+raw[offset+len(patch):]
        yield MAGIC+member('bad.obj/',bad)+member('raw.obj/',obj(b'need'))
    for label,payload in [('#1/0',b'bad'),('#1/9',b'bad'),('#1/5',b'ab\0cd'),('#1/4',b'../a')]:
        yield MAGIC+member(label,payload)+member('raw.obj/',obj(b'need'))
    yield MAGIC+member('odd',b'abc')[:-1]+b'x'+member('raw.obj/',obj(b'need'))
    yield MAGIC+member('__.SYMDEF',bytes(8))*2
    yield MAGIC+member('__.SYMDEF',bytes(8))+member('//',b'long/\n')
    for label,order in [('__.SYMDEF','<'),('__.SYMDEF_64 SORTED','>')]:
        data=bsd_archive([('test.obj',obj(b'need'))],label,order)
        pos=68+int(data[11:24])
        width=8 if '_64' in label else 4
        word=struct.Struct(order+('Q' if width==8 else 'I')).pack
        for i,n in [(0,9),(1,1),(2,8),(3,100)]+([(i,1<<32) for i in range(4)] if width==8 else []):
            at=pos+i*width
            yield data[:at]+word(n)+data[at+width:]
        yield data.replace(b'need\0\0\0\0',b'need\0\0\0!',1)  # nonzero directory padding
        yield data.replace(b'need\0\0\0\0',b'need!\0\0\0',1)  # unterminated string
        prefix,_,suffix=data.rpartition(b'need')
        yield prefix+b'miss'+suffix  # stale directory, selected owner lacks the advertised symbol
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
    cycle=[(LONG,leaf),('need.obj',need),('spare.obj',spare),('later.obj',obj(b'need',body=b'late'))]
    variants={
        'plain':bsd_archive(cycle,None),
        'le32':bsd_archive(cycle,'__.SYMDEF/',classic=True),
        'be32':bsd_archive(cycle,'__.SYMDEF SORTED','>'),
        'le64':bsd_archive(cycle,'__.SYMDEF_64 SORTED'),
        'be64':bsd_archive(cycle,'__.SYMDEF_64','>'),
    }
    big=ar['coff']['bigobj']().replace(b'big_entry\0',b'bigentry\0\0')
    # Unselected BigObj files, metadata and foreign objects cannot alter
    # the output format or consume the 256 selected module slots.
    many=(MAGIC+member('memo',b'note')+member('foreign.obj/',b'L\1'+need[2:])+
          member('big.obj/',big)+member('unused.obj/',spare)*260+
          member('first.obj/',obj(b'need',body=b'pick'))+member('last.obj/',obj(b'need')))
    conflict=link['standard'](b'both',[link['SYM'].pack(k,0,1,0,2,0) for k in (b'need',b'main')])
    fixture={
        **sources,**bad, 'client.obj':sound['assemble'](work,'client.obj',CLIENT),
        **{k+'.a':value for k,value in variants.items()},
        'many.a':many,'conflict.a':MAGIC+member('conflict.obj/',conflict),
        'clash.a':bsd_archive([('two providers.obj',conflict)]),
        'libs/keep':b'lib','root.obj':root,LONG:leaf,'need.obj':need,'spare.obj':spare,
        'wide.a':indexed(b'need',obj(b'need',body=b'wide'),True),
        'bigref.obj':obj(b'main',b'bigentry'),
        'skip.lib':win([('skip.obj',b'not a COFF object',('skip',)),('answer.obj',obj(b'need'),('need',))]),
        'fallback.a':indexed(b'need',obj(b'need',body=b'late')),
        'libs/libdep.a':indexed(b'need',obj(b'need',body=b'path')),
        'libdep.a':indexed(b'need',obj(b'need',body=b'here')),
    }
    # Give the BigObj definition a matching short external in this fixture.
    fixture['big.a']=indexed(b'bigentry',big)
    sdk=['sound.obj','win.obj','twice.obj','raw.obj','bsd.obj','darwin.obj']
    for kind in ('bsd','darwin'):
        path=work/(kind+'.a')
        if tools:
            subprocess.run([tools/'llvm-ar','--format='+kind,'rcs',path,*sources],cwd=work,check=True)
            data=path.read_bytes()
            assert b'__.SYMDEF' in data[:96]
        else:
            data=bsd_archive(list(sources.items()),'__.SYMDEF' if kind=='bsd' else None)
        fixture[path.name]=data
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
        (AR+'rcS /libs/libraw.a '+sound_args,0),
        (STRICT+'-v /client.obj -L/libs -lraw -o /raw.obj',0),
        (STRICT+'/client.obj /bsd.a -o /bsd.obj',0),
        (STRICT+'/client.obj /darwin.a -o /darwin.obj',0),
        (AR+'rcS /nomap.a /'+LONG+' /need.obj /spare.obj',0),
        *((STRICT+'-v /root.obj /'+name+'.a -o /'+name+'.obj',0) for name in ('nomap',*variants)),
        (STRICT+'/root.obj /many.a -o /pick.obj',0),
        (STRICT+'/bigref.obj /many.a -o /bigscan.obj',0),
        (STRICT+'/root.obj /plain.a -o /PLAIN.A',1),
        (STRICT+'/root.obj /le64.a -o /LE64.A',1),
        (STRICT+'/root.obj /conflict.a -o /cycle.obj',1),
        (STRICT+'/root.obj /clash.a -o /cycle.obj',1),
        *((LINK+'/root.obj /'+name+' -o /cycle.obj',1) for name in bad),
    ]
    results=suite['run_batch'](work,kernel,extra,[cmd for cmd,_ in cases],memory=256)
    for (cmd,expected),(status,log) in zip(cases,results,strict=True):
        assert status==expected,(cmd,status,log[-600:])
        if any('/'+name+'.a ' in cmd for name in ('conflict','clash')):
            assert b'duplicate external definition: main' in log
        if '-v /root.obj' in cmd:
            assert log.count(b'Extract ')==2 and LONG.encode() in log and b'(need.obj)' in log,log
        if '-v /client.obj' in cmd:
            assert log.count(b'Extract ')==2 and b'(setbuf.o)' in log and b'(init.o)' in log,log
    assert b'-lname' in results[0][1]
    assert b'_PlayBuffer@8' in results[7][1]
    read=suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True).read
    assert sound['inspect'](read('/libs/libsound.a'))[0]==list(sources.items())
    assert sound['inspect'](read('/libs/libraw.a'))==(list(sources.items()),None)
    assert sound['inspect'](read('/nomap.a'))==(cycle[:3],None)
    assert all(read('/'+name)==data for name,data in fixture.items())
    expected=set(ar['coff']['definitions'](fixture['client.obj']))
    for name in ('setbuf.o','init.o'):
        expected.update(ar['coff']['definitions'](sources[name]))
    assert '_test_wav@4' not in expected
    direct=decode(read('/direct.obj'))
    for name in sdk:
        data=read('/'+name)
        assert set(ar['coff']['definitions'](data))==expected
        sections,_,rels,_=decode(data)
        assert sections==direct[0]
        assert rels['.text'][0]==(1,20,'_PlayBuffer@8')
        assert [(i,k,n.split('@/',1)[0]) for i,k,n in rels['.text']]==[
            (i,k,n.split('@/',1)[0]) for i,k,n in direct[2]['.text']]
    for name in ('cycle','long','nomap',*variants):
        data=read('/'+name+'.obj')
        assert set(ar['coff']['definitions'](data))=={'main','need','leaf'}
        payload,rels=amd64_data(data)
        assert payload==bytes(4)+b'needleaf'
        assert rels==[(0,2,'need'),(4,2,'leaf'),(8,2,'need')]
    for name,body in [('wide',b'wide'),('skip',b'data'),('path',b'path'),('local',b'here'),('first',b'late')]:
        assert amd64_data(read('/'+name+'.obj'))[0]==bytes(4)+body
    assert read('/big.obj')[:8]==b'\0\0\xff\xff\x02\0d\x86'
    assert read('/bigscan.obj')==read('/big.obj')
    assert amd64_data(read('/pick.obj'))[0]==bytes(4)+b'pick'
    print('PASS',len(cases),'guest commands, unindexed, GNU, Windows, BSD/Darwin maps, cycles, BigObj and errors')
    print('PASS linked two of',len(sources),'SDK sound members and matched explicit object inputs')
    if tools:
        code=[]
        for name in (*sdk,'direct.obj'):
            (work/name).write_bytes(read('/'+name))
            report=subprocess.check_output([tools/'llvm-readobj','--symbols','--relocations',name],cwd=work)
            assert b'COFF-i386' in report and b'_PlayBuffer@8' in report
            symbols=subprocess.check_output([tools/'llvm-nm','-g',name],cwd=work)
            assert b' U ' not in symbols and b'_test_wav@4' not in symbols
            subprocess.run([tools/'lld-link','/machine:x86','/nodefaultlib','/safeseh:no','/entry:start',
                            '/subsystem:console','/out:test.exe',name],cwd=work,check=True)
            code.append(base['executable_text'](work/'test.exe'))
        assert all(output==code[0] for output in code) and code[0][0]==0xe8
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
