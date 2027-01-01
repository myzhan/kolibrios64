#!/usr/bin/env python3
"""Link references to original KTCC exports and check addresses and selected calls in a guest."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE=Path(__file__).resolve().parent
suite=runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT,SDK=suite['ROOT'],suite['SDK']
ORIGINAL=suite['REFERENCE']/'bin/lib'
# These checks cover address resolution. Separate API tests exercise calls.
LIBRARIES={'box_lib':95,'console':20,'dialog':8,'http':10,'img':18,'ini':10,
           'libc':175,'mbedtls':748,'msgbox':3,'network':4,'rasterworks':4}


def names(path):
    result=[]
    for line in path.read_text().splitlines():
        value=line.partition(';')[0].strip()
        if not value or value.startswith(('LIBRARY ','EXPORTS')):
            continue
        if value not in result:
            result.append(value)
    return result


def probe(exports):
    # Avoid inventing calling conventions for data and function exports.
    # Taking addresses exercises static relocations and loader patches.
    ids=[name.replace('-','_') for name in exports]
    assert all(n.isidentifier() for n in ids) and len(set(ids))==len(exports)
    declarations=''.join('extern unsigned char '+n+'[];\n' for n in ids)
    return declarations+'static void *volatile refs[]={'+','.join(ids)+'''};
int main(void) {
    for(int i=0;i<sizeof(refs)/sizeof(refs[0]);i++) if(!refs[i]) return i+1;
    return 0;
}
'''


def check(work,bin_dir):
    files=suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    sources={p:f for p,f in files.items() if p.startswith((SDK+'LIB/','/LIB/'))}
    # Network CI runs without the upstream checkout. Its HTTP call audit
    # uses this exact copy, distinct from the K64 transport module's DEF.
    assert (HERE/'ktcc-http.def').read_bytes() == (ORIGINAL/'http.def').read_bytes()
    commands=[]
    for i,(name,count) in enumerate(LIBRARIES.items()):
        exports=names(ORIGINAL/(name+'.def'))
        assert len(exports)==count,(name,len(exports))
        source=work/f'p{i}.c'
        source.write_text(probe(exports))
        sources['/'+source.name]=source
        options='-lc' if name=='libc' else '-l'+name
        commands.extend([f'/p{i}.c {options} -o /p{i}.bin',f'!/p{i}.bin'])
    runtime = ('network', 'ini', 'rasterworks', 'img')
    sources['/calls.c'] = HERE/'ktcc-sdk-calls.c'
    (work/'locked.ini').write_text('[test]\n')
    sources['/locked.ini'] = work/'locked.ini'
    commands.extend(['/calls.c '+' '.join('-l'+lib for lib in runtime)+' -o /calls', '!/calls'])
    results=suite['run_batch'](work,bin_dir,sources,commands)
    failures=[]
    for i,(name,count) in enumerate(LIBRARIES.items()):
        link,run=results[i*2:i*2+2]
        if link[0] or run!=(0,b''):
            print('FAIL',name,link[0],link[1][:1024],run[0],run[1][:140])
            failures.append(name)
        else:
            print('PASS',name,count,'resolved addresses')
    link, run = results[-2:]
    assert not link[0] and not run[0], (link, run)
    called = {line[5:] for line in run[1].decode().splitlines() if line.startswith('CALL ')}
    for lib in runtime:
        expected = {n.replace('-', '_') for n in names(ORIGINAL/(lib+'.def'))}
        assert expected <= called, (lib, expected-called)
        print('PASS', lib, len(expected), 'exports called and client results checked')
    remaining={p.stem:len(names(p)) for p in ORIGINAL.glob('*.def') if p.stem not in LIBRARIES}
    print('Not exercised:',remaining)
    assert not failures,failures
    print('PASS',sum(LIBRARIES.values()),'library-specific references from original KTCC definitions')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-exports.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
