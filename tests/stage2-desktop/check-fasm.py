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
long_header = '/' + 'headers' * 22 + '/' + 'macros' * 20 + '/native.inc'
source=f"""use64
include '{long_header}'
include '/Native header file.inc'
mov rax,1122334455667788h
pclmulqdq xmm0,xmm1,1
jmp done
db 0CCh
done: ret
"""
expected=bytes.fromhex('55 48 b8 88 77 66 55 44 33 22 11 66 0f 3a 44 c1 01 eb 01 cc c3')
trace_source="""use64
org 100400000h
constant64 = 90h
begin64:
    db constant64
.step:
    cld
finish64:
    ret
"""


def prepare(disk):
    b=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest=fixture_manifest(b,root/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        for name,contents in [('NATIVE~1.INC','db 1'),('Native header file.inc','db 55h'),
                              ('CUSTOM.ASM',source),('BAD.ASM','use64\nnot_an_instruction 1\n')]:
            p=Path(tmp)/name;p.write_text(contents+'\n');manifest['/'+name]=str(p)
        nested=Path(tmp)/'native.inc'
        nested.write_text('use64\n')
        manifest[long_header]=str(nested)
        trace=Path(tmp)/'trace.asm'
        trace.write_text(trace_source)
        manifest['/SRC/TRACE.ASM']=str(trace)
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
        d.click(275,187+i*25);d.key('ctrl-a')
        for c in name: d.key({'.':'dot','/':'slash'}.get(c,c))
    def read(name): return model['Fat32'](disk.read_bytes(),long_names=True).read('/'+name)
    debug=runpy.run_path(str(Path(__file__).with_name('check-koldbg.py')))
    def keys(*names):
        for name in names: d.key(name)
    def classic_command(args):
        d.click(32,754)
        d.click(100,699)
        d.wait('Run',lambda f:any(debug['matches'](f,x,y,'Open a program',
                bytes.fromhex('ade8f4'),bytes.fromhex('182532'))
                for x,y in ((214,252),(342,372))))
        mapping={'/':'slash','.':'dot',',':'comma',' ':'spc','-':'minus'}
        for c in '/sys/develop/fasm '+args:
            d.key(mapping.get(c,c))
        d.key('ret')
    def debugger(path):
        def stopped(frame,offset,ink):
            return (debug['status'](frame,'Suspended') and
                    debug['matches'](frame,424,86,path,debug['SILVER'],debug['BACK']) and
                    debug['matches'](frame,128,111,f'{0x100400000+offset:016X}',ink,debug['BACK']))
        d.wait('KolDbg suspended at '+path,lambda f:stopped(f,24,debug['SILVER']),timeout=60)
        if path=='/EXAMPLE.BIN':
            keys('shift-slash','spc',*'start','ret')
            d.wait('KolDbg resolves start from compiler-generated DBG',lambda f:
                   debug['log'](f,'= 0000000100400018h'))
        d.key('f7')  # the sample starts with CLD
        d.wait('step first instruction',lambda f:stopped(f,25,debug['YELLOW']))
        keys(*'terminate','ret')
        d.wait('debuggee stopped',lambda f:debug['status'](f,'No program loaded'))
        keys(*'quit','ret')
        msg('Debugger started')
    d.click(921,93);d.click(921,93);d.move(708,550)
    msg('flat assembler  version g.',104)
    d.click(162,259)
    d.move(708,550)
    d.wait('Generate debug information selected',lambda f:h['pixels'](f,[(162,259)])==((0,0,0),))
    d.click(555,187);msg('Assembly successful')
    example_map=read('EXAMPLE.DBG')
    assert b'0x100400018 start\r\n' in example_map,example_map[:512]
    assert b'0x100600000 pixels\r\n' in example_map,example_map[:512]
    native=read('EXAMPLE.BIN')
    assert native==read('PROGRAMS/EXAMPLE.BIN') and native.startswith(b'K64APP01')
    d.click(555,212);d.move(708,550)
    sample='It looks like you have just compiled'
    d.wait('run guest-assembled executable',lambda f:text(f,sample,120,135,0x224466))
    d.key('esc')
    d.click(555,237)
    d.move(942,670)
    debugger('/EXAMPLE.BIN')
    # Change just the stems, keeping both default extensions. The first
    # text cell is at client x=77, and each character occupies six pixels.
    d.drag((227,187),(269,187))
    d.move(708,550)
    d.wait('InFile stem selected, .ASM untouched',lambda f:
           h['pixels'](f,[(228,192),(267,192),(270,192)])==
           ((164,196,228),(164,196,228),(255,255,255)))
    keys(*'trxxe')
    d.click(239,187)
    keys('delete','a','insert','c','insert','right','shift-home','ctrl-c')
    d.drag((269,212),(227,212))
    d.move(708,550)
    keys('ctrl-v','tab','end',*'src','shift-left','shift-left','shift-left','ctrl-x','home')
    d.wait('cut only the directory name',lambda f:text(f,'/   ',227,233))
    keys('end','ctrl-v','slash','f5')
    msg('Assembly successful')
    assert read('SRC/TRACE.BIN')==bytes.fromhex('90 fc c3')
    assert b'0x100400001 begin64.step\r\n' in read('SRC/TRACE.DBG')
    # Scroll a long directory in both directions, then restore the root.
    keys('ctrl-a','ctrl-c','end',*(['ctrl-v']*9),'home')
    d.wait('Path scrolled to the first cell',lambda f:text(f,'/src//src/',227,233))
    keys('end')
    d.wait('Path scrolled to the last cell',lambda f:text(f,'//src//src/',227,233))
    field(2,'/')
    print('PASS: FASM drag selection, insert/overwrite, clipboard, long Path and subdirectory build')
    field(0,'custom.asm');field(1,'result.bin');d.key('f5');msg('Assembly successful')
    assert read('RESULT.BIN')==expected
    custom_map=read('RESULT.DBG')
    assert b'0x14 done\r\n' in custom_map,custom_map[:512]
    d.key('f7')
    msg('Run and Debug require a native K64APP01 executable')
    field(0,'bad.asm');d.key('f5');msg('Assembly failed')
    assert read('RESULT.BIN')==expected
    assert read('RESULT.DBG')==custom_map
    field(0,'example.asm');d.key('f5');msg('Assembly successful')
    assert read('RESULT.BIN')==native
    d.key('esc')
    classic_command('-d trace.asm,probe.bin,/src/')
    msg('Assembly successful')
    assert read('SRC/PROBE.BIN')==bytes.fromhex('90 fc c3')
    symbols=read('SRC/PROBE.DBG')
    # Only labels belong here, including qualified local labels. Check the
    # 64-bit addresses and CRLF framing independently of traversal order.
    assert sorted(symbols.split(b'\r\n'))==[
        b'', b'0x100400000 begin64', b'0x100400001 begin64.step', b'0x100400002 finish64'
    ], symbols[:512]
    assert symbols.endswith(b'\r\n')
    d.key('esc')
    classic_command('example.asm,launch.bin,/,run')
    d.wait('classic FASM ,run launches output',lambda f:text(f,sample,120,135,0x224466),timeout=60)
    assert read('LAUNCH.BIN')==native
    d.key('esc')
    msg('Program started')
    print('PASS: FASM comma arguments, directory, 64-bit DBG labels and ,run')
    # Start with an unnamed copy to exercise the deferred Save As path.
    d.key('esc')
    d.click(34,92);d.click(34,92)
    keys('alt-1','f3','slash',*'example','dot',*'asm','ret')
    def default_tab(index,active):
        def marked(frame):
            # The upper edge of the 11x11 check and the active/inactive tab fill.
            pos=3*((224+4+8)*1024 + 210 + index*152)
            bg=bytes.fromhex('365672' if active else '263b4c')
            return frame[pos-3:pos+33]==bg+bytes.fromhex('ade8f4')*11
        d.wait(f'Default tab {index}, active={active}',marked)
    keys('ctrl-a','ctrl-c','ctrl-n','ctrl-v','shift-f9')
    default_tab(1,True)
    keys('ctrl-n',*'invalid','ctrl-f9','esc')
    default_tab(1,False)
    # Discard the first tab. The target moves to slot zero, and Save As
    # must write its full source instead of the invalid scratch document.
    keys('ctrl-tab','ctrl-f4')
    default_tab(0,True)
    keys('ctrl-tab','ctrl-f9')
    keys('slash',*'build','spc',*'test','dot',*'asm','ret')
    msg('Assembly successful')
    assert read('build test.BIN')==native
    keys('esc')
    default_tab(0,False)
    keys('f9')
    d.wait('Tinypad F9 runs fresh output',lambda f:text(f,sample,120,135,0x224466),timeout=60)
    keys('esc','esc')
    default_tab(0,False)
    keys('f10')
    debugger('/build test.BIN')
    keys('esc')
    default_tab(0,False)
    keys('ctrl-tab','shift-f9','ctrl-tab','f9')
    # With no default, the unnamed scratch document gets its own Save As.
    keys('slash',*'scratch','dot',*'asm','ret')
    msg('Assembly failed')
    assert read('SCRATCH.ASM')==b'invalid'
    keys('esc','ctrl-tab','shift-f9','ctrl-home',*'invalid','ret','ctrl-tab','f9')
    msg('Assembly failed')
    assert read('build test.asm').startswith(b'invalid\n')
    assert read('build test.BIN')==native
    d.wait('failed build keeps the diagnostic window',lambda f:
           text(f,'Assembly failed',158,293) and not text(f,sample,120,135,0x224466))
    keys('esc','f10')
    msg('Assembly failed')
    assert read('build test.BIN')==native
    keys('esc','ctrl-tab','ctrl-f4','ctrl-a','ctrl-v','ctrl-f9')
    msg('Assembly successful')
    assert read('SCRATCH.BIN')==native
    print('PASS: FASM DEBUG, non-native rejection, Tinypad F10, spaced target path and KolDbg single-step')
    print('PASS: Tinypad Shift+F9, default target Save As/cancel, tab removal and active fallback')
    print('PASS: Tinypad Save As, Ctrl+F9 build, F9 launch and failed rebuild')
    print('PASS: FASM desktop, identical host/guest native image, Run, actual x64 and SIMD macros, '
          'multi-slot VFAT include, relative jump, diagnostics, preserved output and successful recompilation')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('path',type=Path)
    p.add_argument('disk',type=Path,nargs='?');p.add_argument('--prepare',action='store_true')
    args=p.parse_args()
    if args.prepare: prepare(args.path)
    else: check(args.path,args.disk)
