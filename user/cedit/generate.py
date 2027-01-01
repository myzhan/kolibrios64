#!/usr/bin/env python3
"""Compile CEdit's relocatable document operations in OB07 and verify fasm2 output."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import sys
import tempfile

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
TESTS=ROOT/'tests/stage2-desktop'
SDK='/KOLIBRIOS/DEVELOP/OBERON07/'
leaf=runpy.run_path(str(HERE/'generate-blocks.py'))


def prepare(path,reference):
    for source in ('Utils.ob07','Text.ob07'):
        local=HERE/'upstream'/source
        if reference and local.read_bytes()!=(reference/'programs/develop/cedit/SRC'/source).read_bytes():
            raise ValueError(f'Source differs from KolibriOS: {source}')
    def proc(module,name):
        text=(HERE/'upstream'/(module+'.ob07')).read_text()
        begin=text.index('PROCEDURE '+name)
        end='END '+name+';'
        return text[begin:text.index(end,begin)+len(end)]
    utils='\n\n'.join(proc('Utils',name).replace(name+'*',name,1)
                      for name in ('isDigit','isLetter','upper','lower','isWordChar'))
    # The K64 line uses byte offsets. Stop at LF and advance by whole
    # scalars when an original line operation requests the next WCHAR.
    word=proc('Text','getWordPos').replace('line: tLine','VAR line: tLine')
    word=word.replace('Lines.','').replace('U.isWordChar','isWordChar')
    word=word.replace('INC(pos)','pos := Advance(line,pos)')
    word=word.replace('(pos < line.length) &','(pos < line.length) & (Byte(line.data+pos) # 10) &')
    spaces=proc('Text','leadingSpaces').replace('line: tLine','VAR line: tLine').replace('Lines.','')
    text=(HERE/'Document.ob07.in').read_text().replace('(* Text.leadingSpaces *)',spaces)
    path.write_text(text.replace('(* Utils.ob07 *)',utils).replace('(* Text.getWordPos *)',word))


def guest(work,source,bin_dir):
    sys.path.insert(0,str(TESTS))
    batch=runpy.run_path(str(TESTS/'check-ktcc-upstream.py'))
    files=batch['fixture_manifest'](batch['builder'],ROOT/'user/desktop-manifest.json')
    compiler=SDK+'COMPILER.KEX'
    inputs={p:f for p,f in files.items()
            if p in (compiler,SDK+'LIB') or p.upper().startswith(SDK+'LIB/LINUX/')}
    inputs['/DOCUMENT.OB07']=source
    cmd=f'!{compiler} /Document.ob07 linux64so -out /Document.so -upper -nochk a'
    result,=batch['run_batch'](work,bin_dir.resolve(),inputs,[cmd])
    print(result[1].decode(errors='replace'))
    if result[0]:
        raise SystemExit(f'OB07 exited with {result[0]}')
    fs=batch['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    return fs.read('/DOCUMENT.SO')


def generate(work,args):
    source=work/'Document.ob07'
    prepare(source,args.source)
    if args.compiler:
        output=work/'Document.so'
        runner=[args.runner.resolve()] if args.runner else []
        subprocess.run([*runner,args.compiler.resolve(),source,'linux64so','-out',output,
                        '-upper','-nochk','a'],check=True)
        data=output.read_bytes()
    else:
        data=guest(work,source,args.bin_dir)
    entries={b'EditDocument':None}
    code=leaf['extract'](data,b'SelectSpan',b'EndDocument',entries)
    # CI can verify a checked-in include by assembling it directly. The
    # two trailing dwords are private to this check, outside the app.
    text=(HERE/'document-core.inc').read_text() if args.verify else leaf['render'](code,entries[b'EditDocument'])
    asm=work/'core.asm'
    binary=work/'core.bin'
    asm.write_text('use64\norg 0\n'+text+'\ndd cedit_span,cedit_document\n')
    fork=Path(os.environ.get('FASM2_DIR',ROOT.parent/'fasm2')).resolve()
    fasm=os.environ.get('FASMG',fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    subprocess.run([fasm,"-iInclude 'fasm2.inc'",asm,binary],
                   env=dict(os.environ,INCLUDE=str(fork/'include')),check=True)
    assembled=binary.read_bytes()
    if assembled[:-8]!=code:
        raise ValueError('fasm2 did not reproduce the complete OB07 document core')
    offsets=struct.unpack_from('<II',assembled,-8)
    if offsets!=(0,entries[b'EditDocument']):
        raise ValueError('fasm2 and OB07 disagree on the document entry offsets')
    if args.image:
        image=args.image.read_bytes()
        if image[:8]!=b'K64APP01' or image.count(code)!=1:
            raise ValueError('The assembled CEdit image does not contain this document core')
        start=image.index(code)
        for entry in (start,start+entries[b'EditDocument']):
            if not any(image[pos]==0xe8 and pos+5+struct.unpack_from('<i',image,pos+1)[0]==entry
                       for pos in range(start+len(code),len(image)-4)):
                raise ValueError(f'No desktop call to OB07 entry {entry:#x}')
    print('PASS CEdit OB07 document core:',len(code),'bytes, entry offsets',offsets)
    return text


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    parser.add_argument('--compiler',type=Path,help='use a host Linux OB07 cross compiler')
    parser.add_argument('--runner',type=Path)
    parser.add_argument('--source',type=Path,help='KolibriOS checkout to compare original sources')
    mode=parser.add_mutually_exclusive_group()
    mode.add_argument('--check',action='store_true',help='regenerate and compare the assembly text with ndisasm')
    mode.add_argument('--verify',action='store_true',help='compare code and entry offsets without ndisasm')
    parser.add_argument('--image',type=Path,help='verify the generated entry points in cedit.bin')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='cedit-ob07-') as tmp:
        text=generate(Path(tmp),args)
    target=HERE/'document-core.inc'
    if args.check:
        if target.read_text()!=text:
            sys.exit('stale document-core.inc')
    elif not args.verify:
        target.write_text(text)
