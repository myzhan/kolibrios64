#!/usr/bin/env python3
"""Build the original jbig2dec CLI with both guest C compilers and compare decoded pages."""
import argparse
import hashlib
from io import BytesIO
from pathlib import Path
import runpy
import tempfile
from PIL import Image

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
samples = runpy.run_path(str(HERE/'check-ktcc-libjbig2dec.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
PROJECT = SDK+'LIBJBIG2DEC/'
RECIPE = SDK+'BUILD/JBIG2DEC.RSP'


def check(work,bin_dir):
    manifest = suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    files = {name.upper():path for name,path in manifest.items()}
    extra = {p:f for p,f in files.items() if p.startswith((PROJECT,SDK+'TINYCC/')) or
             p in (RECIPE,SDK+'BUILD/TINYCC.RSP',SDK+'LIB/LIBC.A',SDK+'LIB/LIBJBIG2DEC.A',
                   SDK+'LIB/LIBPNG16.A',SDK+'LIB/LIBZ.A',SDK+'LIB/LIBM.A')}
    single,pbm = samples['fixture']()
    random,multiple = samples['fixture'](3,True)
    global_data,page = samples['embedded']()
    inputs = {'one.jb2':single, 'three.jb2':random, 'global.bin':global_data,
              'page.bin':page, 'bad.bin':b'Not a JBIG2 header'}
    for name,data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    digest = hashlib.sha1(pbm.split(b'\n',2)[2]).hexdigest().encode()
    tasks = [('@'+SDK.lower()+'build/tinycc.rsp -o /cc',0,b'TCC: /cc')]
    for tag,prefix in [('k',''),('t','!/cc ')]:
        base = '/'+tag+'jb'
        exe = '!'+base
        tasks += [
            (prefix+'@'+RECIPE.lower()+' -MD -o '+base,0,b''),
            (exe+' --version',0,b'jbig2dec 0.11'),
            (exe+' --help',0,b'Usage: jbig2dec'),
            (exe+' -q -o - /one.jb2',0,pbm),
            (exe+' /one.jb2 --hash --output='+base+'.pbm',0,digest),
            (exe+' --output '+base+'.png /one.jb2',0,b''),
            (exe+' -qtpbm -o'+base+'.raw /global.bin /page.bin',0,b''),
            (exe+' --format=pbm -o '+base+'.all -- /three.jb2',0,b''),
            (exe+' -o '+base+'.pbm /three.jb2',1,b'Cannot create'),
            (exe+' -o '+base+'x.png /three.jb2',1,b'Use PBM'),
            (exe+' -o '+base+'x.pbm /bad.bin',1,b'Not a JBIG2 file header'),
            (exe+' /missing.jb2',1,b'error opening'),
            (exe+' --output',2,b'invalid or incomplete option'),
            (exe,1,b'Usage: jbig2dec')]
    results = suite['run_batch'](work,bin_dir,extra,[cmd for cmd,_,_ in tasks],memory=384)
    for (cmd,status,marker),(rc,log) in zip(tasks,results,strict=True):
        assert rc==status and marker in log, (cmd,rc,len(log),log[-350:])
        if marker==pbm:
            assert log==pbm
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    root = {'/'+entry.name.upper() for entry in fs.readdir('/')}
    for base in ('/KJB','/TJB'):
        assert fs.read(base).startswith(b'K64APP01')
        deps = set(fs.read(base+'.D').upper().split())
        for key in (PROJECT+'JBIG2DEC.C',PROJECT+'SHA1.C',PROJECT+'CLI/MAIN.C',
                    SDK+'INCLUDE/JBIG2.H',SDK+'INCLUDE/PNG.H'):
            assert key.encode() in deps, (base,key)
        assert fs.read(base+'.PBM')==pbm and fs.read(base+'.RAW')==pbm
        assert fs.read(base+'.ALL')==multiple
        with Image.open(BytesIO(fs.read(base+'.PNG'))) as img, Image.open(BytesIO(pbm)) as ref:
            assert img.format=='PNG' and img.mode=='1' and img.size==ref.size
            assert img.convert('L').tobytes()==ref.convert('L').tobytes()
        assert base+'X.PNG' not in root and base+'X.PBM' not in root
    for name,data in inputs.items():
        assert fs.read('/'+name.upper())==data
    print('PASS KTCC and TinyCC jbig2dec 0.11,',len(tasks),'commands, PBM stdout and files, PNG,')
    print('     page hash, globals, three random-access pages, argument errors and cleanup')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-jbig2dec.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
