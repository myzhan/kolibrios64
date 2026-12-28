#!/usr/bin/env python3
"""Exercise the optional K64APP01 demand-zero main stack, including guard and NX faults."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE=Path(__file__).resolve().parent
suite=runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT=suite['ROOT']
pack=runpy.run_path(str(HERE/'check-kpck-exec.py'))['pack']

PROBE='''
format binary
use64
include 'process.inc'
db 'K64APP01'
dd PROCESS_IMAGE_IMPORT_HEADER,40
dq PROCESS_IMAGE_STACK or PROCESS_IMAGE_LONG_ARGUMENTS
if MODE > 3
        reserve_bytes = 4096
else
        reserve_bytes = PROCESS_IMAGE_STACK_MAX
end if
dd 0,0,0,reserve_bytes
mov rax,PROCESS_IMAGE_STACK_TOP
cmp rsp,rax
jne bad
mov rbx,rsp
sub rbx,reserve_bytes
if MODE = 1 | MODE = 4
        mov byte [rbx-1],1
else if MODE = 2 | MODE = 5
        mov byte [rsp],1
else if MODE = 3
        mov byte [rbx],0c3h
        call rbx
else
        push 42
        ; First, last, and nonadjacent bits in the 512-word bitmap.
        repeat 7,i:0
                offset_in_stack = (1 shl (i+5))*4096
                cmp qword [rbx+offset_in_stack],0
                jne bad
                mov qword [rbx+offset_in_stack],i+1
        end repeat
        cmp qword [rbx],0
        jne bad
        mov qword [rbx],17
        pop rdi
        cmp qword [rbx],17
        jne bad
        xor eax,eax
        syscall
end if
bad:
mov edi,3
xor eax,eax
syscall
'''


def check(work,bin_dir):
    fork=Path(os.environ.get('FASM2_DIR',ROOT.parent/'fasm2')).resolve()
    assembler=os.environ.get('FASMG',fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    files={}
    src=work/'probe.asm'
    src.write_text(PROBE)
    for mode in range(6):
        dest=work/f's{mode}.bin'
        subprocess.run([assembler,"-iInclude 'fasm2.inc'",f'-iMODE = {mode}',src,dest],
                       cwd=work,env=dict(os.environ,INCLUDE=f"{fork}/include;{ROOT}/user/common"),check=True)
        files['/'+dest.name]=dest
    good=files['/s0.bin'].read_bytes()
    def put(name,data):
        path=work/name
        path.write_bytes(data)
        files['/'+name]=path
    put('pack.bin',pack(good))
    checks=[]
    for i,(offset,value) in enumerate(((8,24),(12,39),(16,1),(24,1),(28,1),(32,1),
                                       (36,0),(36,4097),(36,128*1024*1024+4096),(36,0xfffff000))):
        data=bytearray(good)
        struct.pack_into('<I',data,offset,value)
        put(f'bad{i}.bin',data)
        checks.append(f'if(k64_call(10,26,(long)"/bad{i}.bin",0,0)!=-1)return {i+1};')
    put('reject.c',('#include <kolibri.h>\nint main(void){'+''.join(checks)+'return 0;}').encode())
    cases=[('-run /reject.c',0),('!/s0.bin',42),('!/pack.bin',42)]
    cases+=[('!/'+name+'.bin',-9) for name in ('s1','s2','s3','s4','s5')]
    cases+=[('!/s0.bin',42)]*12
    # A fully committed 128 MiB stack cannot fit in this guest.
    results=suite['run_batch'](work,bin_dir,files,[cmd for cmd,_ in cases],memory=128)
    for (cmd,expected),(rc,out) in zip(cases,results,strict=True):
        assert rc==expected,(cmd,expected,rc,out,results)
    print('PASS sparse main stacks, KPCK, ten invalid headers, guards, NX and repeated release')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-stack.',dir='/tmp') as tmp:
        check(Path(tmp),parser.parse_args().bin_dir.resolve())
