#!/usr/bin/env python3
"""Assemble inside Ring 3, compare with the host fork, and run the guest output."""
import argparse
from pathlib import Path
import runpy
import tempfile
from fixture_manifest import fixture_manifest

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
root=h['ROOT']
model=runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))
font=(root/'user/charsets/fonts/cp866-6x9.raw').read_bytes()
source="""use64
include '/Native header file.inc'
mov rax,1122334455667788h
pclmulqdq xmm0,xmm1,1
jmp done
db 0CCh
done: ret
"""
expected=bytes.fromhex('55 48 b8 88 77 66 55 44 33 22 11 66 0f 3a 44 c1 01 eb 01 cc c3')


def prepare(disk):
    b=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest=fixture_manifest(b,root/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        for name,contents in [('NATIVE~1.INC','db 1'),('Native header file.inc','db 55h'),
                              ('CUSTOM.ASM',source),('BAD.ASM','use64\nnot_an_instruction 1\n')]:
            p=Path(tmp)/name;p.write_text(contents+'\n');manifest['/'+name]=str(p)
        disk.write_bytes(b['build_image'](manifest=manifest)[0])


def check(art,disk):
    d=h['Desktop'](art)
    def text(frame,s,x,y,ink=0):
        fg=ink.to_bytes(3,'big');bg=b'\xff'*3
        for row in range(9):
            start=3*((y+row)*1024+x)
            line=b''.join(fg if font[ord(c)*9+row]&(1<<i) else bg for c in s for i in range(6))
            if frame[start:start+len(line)]!=line: return False
        return True
    def msg(s,y=119): d.wait(s,lambda f:text(f,s,158,174+y),timeout=60)
    def field(i,name):
        d.click(275,187+i*25);d.key('delete')
        for c in name: d.key('dot' if c=='.' else c)
    def read(name): return model['Fat32'](disk.read_bytes()).read('/'+name)
    d.click(921,93);d.click(921,93);d.move(708,550)
    msg('flat assembler  version g.',104)
    d.click(555,187);msg('Assembly successful')
    native=read('EXAMPLE.BIN')
    assert native==read('PROGRAMS/EXAMPLE.BIN') and native.startswith(b'K64APP01')
    d.click(555,212);d.move(708,550)
    sample='It looks like you have just compiled'
    d.wait('run guest-assembled executable',lambda f:text(f,sample,120,135,0x224466))
    d.key('esc')
    field(0,'custom.asm');field(1,'result.bin');d.key('f5');msg('Assembly successful')
    assert read('RESULT.BIN')==expected
    field(0,'bad.asm');d.key('f5');msg('Assembly failed')
    assert read('RESULT.BIN')==expected
    field(0,'example.asm');d.key('f5');msg('Assembly successful')
    assert read('RESULT.BIN')==native
    print('PASS: FASM desktop, identical host/guest native image, Run, actual x64 and SIMD macros, '
          'multi-slot VFAT include, relative jump, diagnostics, preserved output and successful recompilation')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('path',type=Path)
    p.add_argument('disk',type=Path,nargs='?');p.add_argument('--prepare',action='store_true')
    args=p.parse_args()
    if args.prepare: prepare(args.path)
    else: check(args.path,args.disk)
