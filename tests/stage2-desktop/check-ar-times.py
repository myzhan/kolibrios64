#!/usr/bin/env python3
"""Check native GNU ar timestamps and incremental replacements using real FAT dates."""
import argparse
import datetime
from pathlib import Path
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
paths = runpy.run_path(str(HERE/'check-ar-paths.py'))
suite, bsd, AR, ROOT, MAGIC, member, inspect = (
    paths[k] for k in ('suite', 'bsd', 'AR', 'ROOT', 'MAGIC', 'member', 'inspect'))


def seconds(*date):
    return int(datetime.datetime(*date,tzinfo=datetime.timezone.utc).timestamp())


def packed(value):
    tm = datetime.datetime.fromtimestamp(value,datetime.timezone.utc)
    return ((tm.year-1980)<<25 | tm.month<<21 | tm.day<<16 |
            tm.hour<<11 | tm.minute<<5 | tm.second//2)


def dated(name, data, when, uid=0):
    h = member(name+'/',data)
    return h[:16]+f'{when:<12}{uid:<6}'.encode()+h[34:]


def metadata(data):
    pos = 8
    thin = data.startswith(b'!<thin>\n')
    while pos<len(data):
        h = data[pos:pos+60]
        size = int(h[48:58])
        if h[:16].rstrip() not in (b'/', b'//', b'/SYM64/'):
            yield int(h[16:28]),int(h[28:34])
            if thin:
                size = 0
        pos += 60+size+(size&1)
    assert pos == len(data)


def check(work, kernel, private, llvm):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {'/PROGRAMS/AR.BIN': private or files['/PROGRAMS/AR.BIN']}
    old = seconds(1980,1,1)
    leap = seconds(2000,2,29,1,2,4)
    recent = seconds(2100,3,1,23,58,58)
    last = seconds(2107,12,31,23,59,58)
    # Supply the dates independently of ar's conversion. Use the same
    # member name across directories to exercise basename matching.
    stamps = {'a':leap, 'b':last, 'c':old, 'e':leap}
    setter = '#include <kolibri.h>\nint main(void){\n'+''.join(
        f'if(k64_call(11,16,(long)"/{d}/item.o",{packed(stamp)}UL,0)) return 1;\n'
        for d, stamp in stamps.items())+'return 0;}\n'
    orig = MAGIC+dated('key',b'old',leap,501)+dated('aux',b'other',recent,42)
    bad = MAGIC+dated('guard',b'new',leap)+dated('bad',b'bad',last+2)
    seed = MAGIC+member('foreign.a/',orig)+member('guard/',b'unchanged')
    stable = MAGIC+dated('item.o',b'unchanged',last,55)
    inputs = {'main.c':b'extern int answer(void); int main(void){return answer();}',
              'set.c':setter.encode(), 'seed.a':seed, 'bad.a':bad, 'stable.a':stable,
              'dups.a':MAGIC+dated('copy',b'first',leap)+dated('copy',b'last',recent+1),
              'dates.a':MAGIC+dated('first',b'A',old)+dated('last',b'B',last)+dated('zero',b'Z',0),
              'wrong.a':MAGIC+dated('missing',b'keep',leap),
              'badnum.a':MAGIC+dated('key',b'old',1)[:16]+b'5??         '+dated('key',b'old',1)[28:]}
    cases = []
    for d,n in zip(stamps,[11,42,20,30]):
        inputs[f'{d}/item.c']=f'int answer(void){{return {n};}}'.encode()
        cases.append((f'-c /{d}/item.c -o /{d}/item.o',0))
    for i, (name, data) in enumerate(inputs.items()):
        path = work/f'in{i}'
        path.write_bytes(data)
        extra['/'+name]=path
    cases += [
        ('/set.c -o /set.bin',0), ('!/set.bin',0),
        (AR+'x /seed.a',0), (AR+'xo /dates.a',0), (AR+'xoN 2 /dups.a copy',0),
        (AR+'rUc /lib.a /a/item.o',0), (AR+'ru /lib.a /c/item.o',0),
        (AR+'ruU /lib.a /e/item.o',0), ('/main.c /lib.a -o /old.bin',0), ('!/old.bin',11),
        (AR+'ru /lib.a /b/item.o',0), (AR+'sU /lib.a',0),
        ('/main.c /lib.a -o /new.bin',0), ('!/new.bin',42),
        (AR+'rU /lib.a /missing',1), (AR+'rDu /lib.a /a/item.o',1),
        (AR+'qcu /lib.a /a/item.o',1), (AR+'ro /lib.a /c/item.o',1),
        (AR+'ru /stable.a /a/item.o',0), (AR+'ru /wrong.a /missing',0),
        (AR+'ru /wrong.a /absent',1),
        (AR+'qUc /plain.a /b/item.o /a/item.o',0), (AR+'sD /plain.a',0),
        (AR+'qUc /with.a /b/item.o /a/item.o',0),
        (AR+'mU /foreign.a key',0), (AR+'xo /bad.a',1), (AR+'xo /badnum.a',1),
        (AR+'rUTc /thin.a a/item.o b/item.o',0), (AR+'sU /thin.a',0),
        (AR+'rUPc /paths.a a/item.o b/item.o',0), (AR+'mUP /paths.a a/item.o',0),
    ]
    results = suite['run_batch'](work,kernel,extra,[c for c,_ in cases],memory=128,disk_mib=64)
    for (cmd,expected),(actual,log) in zip(cases,results,strict=True):
        assert actual==expected,(cmd,expected,actual,log[:350])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    for name,stamp in [('first',old),('last',last),('copy',recent)]:
        entry=fs.resolve('/'+name)
        assert entry.modified==packed(stamp) and entry.accessed==packed(stamp)>>16, (name,entry.modified)
    assert fs.resolve('/zero').modified==0
    assert fs.read('/guard')==b'unchanged' and fs.read('/copy')==b'last'
    assert fs.read('/stable.a')==stable and fs.read('/wrong.a')==inputs['wrong.a']
    for name,expected in {'lib':[(last,0)],'plain':[(0,0),(0,0)],'with':[(last,0),(leap,0)],
                          'foreign':[(recent,42),(leap,501)],'thin':[(leap,0),(last,0)],
                          'paths':[(last,0),(leap,0)]}.items():
        actual=list(metadata(fs.read('/'+name+'.a')))
        assert actual==expected,(name,actual,expected)
    library=fs.read('/lib.a')
    assert inspect(library)==([('item.o',fs.read('/b/item.o'))],[('answer','item.o')])
    if llvm:
        (work/'lib.a').write_bytes(library)
        listing=subprocess.check_output([llvm/'llvm-ar','t',work/'lib.a'])
        assert listing.splitlines()==[b'item.o']
        table=subprocess.check_output([llvm/'llvm-nm','--print-armap',work/'lib.a'])
        assert b'answer in item.o' in table
        print('PASS LLVM recognized the updated archive and its symbol directory')
    print(f'PASS {len(cases)} ar date cases, KTCC links, leap year, century, post-2106, duplicates and guards')


if __name__ == '__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    parser.add_argument('--ar-bin',type=Path,help='override the native ar binary')
    parser.add_argument('--require-llvm',action='store_true')
    args=parser.parse_args()
    tools=bsd['llvm_tools']()
    if args.require_llvm and not tools:
        parser.error('Set LLVM_BIN to a directory with llvm-ar and llvm-nm')
    with tempfile.TemporaryDirectory(prefix='k64-ar-times.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve(),args.ar_bin.resolve() if args.ar_bin else None,tools)
