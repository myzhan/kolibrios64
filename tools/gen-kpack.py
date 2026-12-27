#!/usr/bin/env python3
"""Regenerate the native KPack encoder (KolibriOS) and bounds-checked LZMA decoder."""
from pathlib import Path
import argparse
import re
import tempfile
from native_fasm import compile_c, fasm_source

ROOT=Path(__file__).resolve().parents[1]
APP=ROOT/'user/kpack'


def emit(tmp, name, source, base, clang, app=APP):
    path=tmp/(name+'.c'); path.write_text(source)
    code=fasm_source(compile_c(path,clang,extra_flags=("-I"+str(app),)),'kp_'+name,base,initialized_data=True)
    code=code.replace('\nend virtual\n',f'\nkp_{name}_end = $\nend virtual\n')
    (app/(name+'.inc')).write_text(code)


def generate(src,clang,tmp):
    encoder=src/'programs/other/kpack/kerpack_linux/lzma_c'
    decoder=src/'contrib/other/kpm/7z'
    for path in encoder.glob('*.h'):
        text=path.read_text(encoding='latin1').replace('__attribute__((stdcall))','')
        (tmp/path.name).write_text('#pragma once\n'+text)
    declarations='''#include <stddef.h>
extern void *memcpy(void *, const void *, size_t);
extern void *memset(void *, int, size_t);
extern long native_call(long,long,long,long,long);
'''
    pieces=[]
    for name in ('RangeCoder','MatchFinder','LZMAEncoder'):
        s=(encoder/(name+'.c')).read_text(encoding='latin1').replace('#include <memory.h>', '')
        # MatchFinder redefines its sliding-window implementation variables.
        # End the translation unit's private macros before appending the encoder.
        if name=='MatchFinder':
            s+='\n'+'\n'.join('#undef '+m for m in re.findall(r'^#define\s+(\w+)',s,re.M))
        # CodeOneBlock reports progress every ~4 KiB. Yield every sixteen
        # reports so the scheduler delay is paid once per ~64 KiB.
        s=s.replace('(unsigned)workpos & 3','(size_t)workpos & 3').replace('while (CodeOneBlock()) ;',
                     'unsigned blocks=0; while (CodeOneBlock()) if(!(++blocks&15)) native_call(15,0,1,0,0);')
        pieces.append(s)
    emit(tmp,'encode',declarations+'\n'.join(pieces),'kp_bss',clang)
    for name in ('LzmaDec.h','7zTypes.h'):
        (tmp/name).write_bytes((decoder/name).read_bytes())
    s=(decoder/'LzmaDec.c').read_text().replace('#include "Precomp.h"','')
    s=s.replace('#include <string.h>','').replace('#include <stdio.h>', '#define printf(...) ((void)0)')
    emit(tmp,'decode',declarations+s+'\n'+(APP/'decoder.c').read_text(),'kp_decode_bss',clang)
    emit(tmp,'client',(APP/'kpack.c').read_text(),'kp_decode_end',clang)
    cli=APP.parent/'kpackl'
    emit(tmp,'cli',(cli/'kpackl.c').read_text(),'kp_encode_end',clang,cli)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,default=ROOT.parent/'kolibrios')
    parser.add_argument('--clang',default='clang')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp: generate(args.source,args.clang,Path(tmp))
