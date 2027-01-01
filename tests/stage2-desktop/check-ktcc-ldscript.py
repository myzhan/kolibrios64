#!/usr/bin/env python3
"""Exercise native layouts, script inputs and archive groups in LD, KTCC and libtcc."""
import argparse
import os
from pathlib import Path
import runpy
import tempfile

HERE=Path(__file__).resolve().parent
suite=runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT,SDK=suite['ROOT'],suite['SDK']
# Run the upstream E80 script verbatim when the reference tree is available.
PROGRAMS=suite['REFERENCE'].resolve().parents[1]
E80=PROGRAMS/'emulator/e80/kolibri.ld'
UXN=PROGRAMS/'emulator/uxn/src/linker.ld'
MENUET=PROGRAMS/'develop/libraries/menuetlibc/include/scripts'
MENU_C=r'''
extern char code[],ecode[],edata[],end[],__EH_FRAME_END__[];
long payload=37;
long scratch[3];
int start(void) {
    if ((void*)code!=(void*)start || code>=ecode) return 7;
    if ((void*)edata!=(void*)(&payload+1) || (void*)end!=(void*)(scratch+3)) return 8;
    if (*(unsigned int*)__EH_FRAME_END__!=0 || __EH_FRAME_END__+4>(char*)&payload) return 9;
    scratch[2]=payload+5;
    return scratch[2];
}
'''
LAYOUT=r'''
extern unsigned char hEnd[], Memory[];
long init=41;
long bss[524288];
int Start(char *args) {
    if((void*)hEnd!=(void*)(&init+1)) return 2;
    if((void*)Memory!=(void*)(bss+524288)) return 3;
    if((unsigned long)bss<0x408000000UL) return 4;
    if(bss[524287]) return 5;
    bss[524287]=init+1;
    return bss[524287];
}
int alternate(void){return 35;}
'''
# Exercise forward references in both K64 address spaces. In particular,
# no compact address from the first placement pass may survive relayout.
EXPR_C=r'''
typedef unsigned long word;
extern word table[], alias[], ram_size[], same[], mask[];
word value=35;
char area[PAD];
int start(void) {
    if (table[0]!=(word)start || table[1]!=(word)&value) return 1;
    if (table[2]!=(word)area || table[3]!=PAD+4096 || table[4]!=(word)ram_size) return 2;
    if ((word)alias!=(word)table+8 || table[5]!=(word)(table+5)) return 3;
    if (table[6]!=(word)(area+PAD+4096) || table[7]!=(word)table) return 4;
    if ((word)mask!=0x10000002aUL || table[8]!=0x10000002aUL || (word)same!=(word)area) return 5;
    if (table[9]!=4096 || table[10]!=(word)table+96 || table[11]!=10) return 6;
    if ((word)table < (PAD>2097152 ? 0x400000000UL : 0x100400000UL)) return 7;
    if ((word)area < (PAD>2097152 ? 0x408000000UL : 0x100600000UL)) return 8;
    if (area[PAD-1] || *(char *)(table[6]-1)) return 9;
    return value+7;
}
'''
EXPR_LD=r'''
ENTRY(start)
SECTIONS {
    . = 0;
    ram_size = top - ADDR(.bss);
    .text 0 : {
        table = .;
        QUAD(start); QUAD(value); QUAD(ADDR(.bss)); QUAD(SIZEOF(.bss));
        QUAD(ram_size); QUAD(.); QUAD(top); QUAD(ADDR(.text));
        QUAD(mask); QUAD(ALIGN(4095, 4K)); QUAD(ALIGN(.+1, 16));
        QUAD((~0 & 3) * 6 / 2 + (11 % 5) ^ 0);
        *(.text .text.*)
    }
    .data : ALIGN(1 << 6) { *(.data) }
    .bss : { *(.bss COMMON) . = . + room; top = .; }
    room = 1M >> 8;
    same = top - SIZEOF(.bss);
}
'''
EXPR_OPTIONS='--defsym=alias=table+8 --defsym=mask=(1<<32)|2+5*8'
UXN_C=r'''
extern unsigned long header[], _stack_top[], _memory_end[], _image_end[];
long value=40;
char _cmdline[128];
int _start(void) {
    if (header[0]!=(unsigned long)_start || header[1]!=(unsigned long)_image_end) return 1;
    if (header[2]!=(unsigned long)_memory_end || header[3]!=(unsigned long)_stack_top) return 2;
    if (header[4]!=(unsigned long)_cmdline || _cmdline[127]) return 3;
    if ((char *)_stack_top-_cmdline!=128+4096 || (void*)_image_end!=(void*)(&value+1)) return 4;
    return value+2;
}
'''


def native_uxn():
    # K64 supplies the program header. Retain the upstream output blocks,
    # widen its five pointers and expose the table as data to the probe.
    source=UXN.read_text()
    start=source.index('/* MENUET01 header */')
    end=source.index('*(.text)',start)
    words=[line.strip() for line in source[start:end].splitlines() if 'LONG(' in line]
    assert len(words)==9 and words[3]=='LONG(_start);' and words[-2]=='LONG(_cmdline);'
    return source[:start]+'header = .;\n'+'\n'.join(w.replace('LONG(', 'QUAD(') for w in words[3:8])+'\n'+source[end:]


ORDER=r'''
.section .text.late,"ax"
.globl later
later:
 mov $2,%eax
 ret
.section .text.early,"ax"
.globl earlier
earlier:
 mov $40,%eax
 ret
'''
CLIENT=r'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if(!s || tcc_set_options(s,"-L /libs") || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"int a(void); int result(void){return a();}") ||
       tcc_add_file(s,"/libs/combo.ld",0) || tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*fn)(void)=tcc_get_symbol(s,"result");
    int rc=fn?fn():2;
    if(tcc_get_symbol(s,"unused")) rc=3;
    tcc_delete(s);
    if(rc!=42) return rc;
    s=tcc_new();
    if(!s || tcc_set_options(s,"-L/libs -Wl,--start-group -la -lb -Wl,--end-group") ||
       tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"int a(void); int result(void){return a();}") ||
       tcc_relocate(s,TCC_RELOCATE_AUTO)) return 4;
    fn=tcc_get_symbol(s,"result");
    rc=fn?fn():5;
    tcc_delete(s);
    if(rc!=42) return rc;
    s=tcc_new();
    if(!s || tcc_set_options(s,"-nostdlib") || tcc_set_output_type(s,TCC_OUTPUT_EXE) ||
       tcc_add_file(s,"/e80.ld",0) || tcc_add_file(s,"/layout.o",0) ||
       tcc_output_file(s,"/embed.bin")) return 6;
    tcc_delete(s);
    s=tcc_new();
    if(!s || tcc_set_options(s,"-nostdlib --defsym=alias=table+8 --defsym=mask=(1<<32)|2+5*8") ||
       tcc_set_output_type(s,TCC_OUTPUT_EXE) ||
       tcc_add_file(s,"/expr.ld",0) || tcc_add_file(s,"/large.o",0) ||
       tcc_output_file(s,"/via.bin")) return 7;
    tcc_delete(s);
    return 42;
}
'''


def check(work,bin_dir):
    files=suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    extra={p:files[p] for p in ('/PROGRAMS/AR.BIN','/SYS/DEVELOP/LD',SDK+'LIB/LIBTCC.A')}
    inputs={
        '/layout.c':LAYOUT,
        '/expr.ld':EXPR_LD,
        '/expr.c':EXPR_C,
        '/uxn.c':UXN_C,
        '/menu.c':MENU_C,
        '/literal.c':'extern unsigned char buf[],last[]; int start(void){'
                     'return last-buf==15 && !((long)buf&511) && buf[0]==3 && buf[1]==5 && buf[2]==4 && '
                     '*(unsigned int*)(buf+3)==0x12345678 && *(unsigned long*)(buf+7)==0x1122334455667788UL ? 42 : 1;}',
        '/literal.ld':'ENTRY(start) SECTIONS { .data : ALIGN(512) { buf=.; BYTE(3); SHORT(0x405); '
                      'LONG(0x12345678); QUAD(0x1122334455667788); last=.; } }',
        '/overflow.ld':'SECTIONS { .data : { BYTE(256); } }',
        '/nobits.ld':'SECTIONS { .bss : { LONG(1); } }',
        '/order.s':ORDER,
        '/check.c':'int earlier(void),later(void); extern char first[],value[];\n'
                   'int start(void){if((long)earlier>=(long)later || (long)first!=(long)earlier || '
                   '((long)first&255) || (long)value!=0x10000002aL)return 6;return earlier()+later();}\n',
        '/scripts/plan':'ENTRY(start); INCLUDE "order rules.ld";',
        '/scripts/order rules.ld':'SECTIONS{.text 0:{. = ALIGN(256); first = .; KEEP(*(.text.early)) '
                                  '*(.text.* .text)} value=0x10000002a; .bss:{*(.bss COMMON)}}',
        '/scripts/libs.ld':'SEARCH_DIR("../libs"); EXTERN(unused,tail)',
        '/scripts/cycle.ld':'INCLUDE cycle.ld',
        '/discard.ld':'ENTRY(Start) SECTIONS { /DISCARD/ : { *(.text) } }',
        '/rw.ld':'ENTRY(Start) SECTIONS { .text : { *(.data) } }',
        '/back.ld':'SECTIONS { .bss : {} .data : {} }',
        '/align.ld':'SECTIONS { . = ALIGN(3); }',
        '/entry.ld':'ENTRY(init)',
        '/twice.ld':'ENTRY(Start) ENTRY(alternate)',
        '/e80.ld':'ENTRY(Start) SECTIONS { .text 0: { *(.text) } .data : { *(.data) hEnd = . ; } '
                  '.bss : { *(.bss) } Memory = . ; /DISCARD/ : { *(.comment) *(.drectve) } }',
        '/main.c':'int a(void); int main(void){return a();}\n',
        '/a.c':'int b(void); int a(void){return b()+1;}\n',
        '/b.c':'int tail(void); int b(void){return tail()+1;}\n',
        '/tail.c':'int tail(void){return 40;}\n',
        '/unused.c':'int unused(void){return 7;}\n',
        '/client.c':CLIENT,
        '/libs/combo.ld':'/* list */ TARGET(elf64-x86-64); OUTPUT_FORMAT(elf64, elf64, elf64)\n'
                         'GROUP /* x */ ( "sub lib.lds", -lb AS_NEEDED (missing.so) );',
        '/libs/sub lib.lds':"INPUT('liba.a')",
        '/libs/libalias.so':'INPUT(combo.ld)',
        '/libs/libscript.a':'GROUP(liba.a libb.a)',
        '/once.ld':'INPUT(-la,-lb)',
        '/thin.ld':'GROUP(thin.a, libb.a)',
        '/loop.ld':'INPUT(/next.ld)',
        '/next.ld':'GROUP(/./LOOP.ld)',
        '/bad.ld':'GROUP(liba.a, libb.a',
        '/comment.ld':'INPUT(/*',
        '/nul.ld':'INPUT(liba.a)\0GROUP(libb.a)',
        '/unknown.ld':'SECTIONS(.data)',
        '/mod.ld':'INPUT(/module.def)',
        '/module.def':'LIBRARY /lib/absent.k64\nEXPORTS\nunused\n',
    }
    errors=[
        ('a=b+1; b=a+1;', 'cyclic linker expression'),
        ('a=unknown+8;', 'undefined linker symbol'),
        ('a=SIZEOF(.missing);', 'unknown output section'),
        ('a=17/(1-1);', 'division by zero'),
        ('a=99<<64;', 'invalid linker shift'),
        ('a=0x40000000000000K;', 'number overflow'),
        ('a=(1+2;', 'expected'),
        ('.text:{. = . - 1;}', 'moves backwards'),
        ('.bss:{. = . + 257M;}', 'image too large'),
        ('.text:{. = . + future;} future=.;', 'not yet known'),
        ('.data:{LONG(Start);}', 'literal overflow'),
        ('.bss:{. = . + SIZEOF(.bss);}', 'incomplete output section'),
    ]
    for i,(body,_) in enumerate(errors):
        inputs[f'/err{i}.ld']='ENTRY(Start) SECTIONS {'+body+'}'
    if UXN.is_file():
        inputs['/uxn.ld']=native_uxn()
        extra['/orig.ld']=UXN
    elif os.environ.get('GITHUB_ACTIONS'):
        raise AssertionError('missing UXN linker script')
    for i,(name,text) in enumerate(inputs.items()):
        path=work/f'input{i}'
        path.write_text(text)
        extra[name]=path
    originals=[]
    if E80.is_file():
        extra['/e80.ld']=E80
        for folder in ('develop/libraries/gblib/example','develop/libraries/qs/example',
                       'games/console15','games/donkey','games/foxhunt','games/heliothryx',
                       'games/marblematch3','games/mcities','games/nsider','games/piton',
                       'system/kobra','system/shell'):
            path=PROGRAMS/folder/'kolibri.ld'
            if path.is_file():
                originals.append('/orig%d.ld'%len(originals))
                extra[originals[-1]]=path
    menu_scripts={'/app.ld':MENUET/'menuetos_app_v01.ld','/dll.ld':MENUET/'menuetos_dll.ld'}
    for name,path in menu_scripts.items():
        if path.is_file():
            extra[name]=path
    if os.environ.get('GITHUB_ACTIONS'):
        assert len(originals)==12 and menu_scripts.keys()<=extra.keys(), 'incomplete upstream script fixtures'
    cases=[]
    def run(cmd,rc=0,msg=b''):
        cases.append((cmd,rc,msg))
    run('-c /a.c /b.c /tail.c /unused.c /main.c')
    run('!/programs/ar.bin rcs /libs/liba.a /a.o /tail.o /unused.o')
    run('!/programs/ar.bin rcs /libs/libb.a /b.o')
    run('!/programs/ar.bin rcsT /thin.a /a.o /tail.o /unused.o')
    common='-L/libs /main.o '
    run(common+'-MD -MF /app.mk /libs/combo.ld -o /app.bin')
    run('!/app.bin',42)
    for arg in ['-lalias','-static -lscript','/thin.ld','--whole-archive /libs/combo.ld']:
        run(common+arg+' -o /out.bin')
        run('!/out.bin',42)
    for arg in ['--start-group -la -lb --end-group',
                '-Wl,--start-group /thin.a -lb -Wl,--end-group',
                '--start-group /once.ld --end-group',
                '--start-group -la --whole-archive -lb --no-whole-archive --end-group']:
        run(common+arg+' -o /group.bin')
        run('!/group.bin',42)
    run('-L/libs --start-group -lb -la /main.c --end-group -o /group.bin')
    run('!/group.bin',42)
    run('-r '+common+'/libs/combo.ld -o /linked.o')
    run('/linked.o -o /out.bin')
    run('!/out.bin',42)
    run('-c /layout.c /order.s /check.c')
    ld='!/sys/develop/ld -nostdlib '
    run(ld+'-T /e80.ld /layout.o -o /e80.bin')
    run('!/e80.bin',42)
    for name in originals:
        run(ld+'-T '+name+' /layout.o -o /alt.bin')
        run('!/alt.bin',42)
    run('-c /menu.c /literal.c')
    for name in menu_scripts:
        if name in extra:
            # Exercise the DLL script's placement rules on a native executable.
            opts='-e start ' if name=='/dll.ld' else ''
            run(ld+opts+'-T '+name+' /menu.o -o /menu.bin')
            run('!/menu.bin',42)
    for size,stem in [(32,'small'),(4194304,'large')]:
        run(f'-DPAD={size} -c /expr.c -o /{stem}.o')
        run(f'{ld}{EXPR_OPTIONS} -T /expr.ld /{stem}.o -o /{stem}.bin')
        run(f'!/{stem}.bin',42)
    run('-nostdlib -Wl,--defsym=alias=table+8,--defsym=mask=(1<<32)|2+5*8 /large.o -T /expr.ld -o /cc.bin')
    run('!/cc.bin',42)
    if UXN.is_file():
        run('-c /uxn.c')
        run(ld+'-e _start -T /uxn.ld /uxn.o -o /uxn.bin')
        run(ld+'-e _start -T /orig.ld /uxn.o -o /uxn.bin',1,b'literal overflow')
        run('!/uxn.bin',42)
    for i,(_,message) in enumerate(errors):
        run(ld+f'-T /err{i}.ld /layout.o -o /e80.bin',1,message.encode())
    run(ld+'-T /literal.ld /literal.o -o /literal.bin')
    run('!/literal.bin',42)
    run(ld+'-Ttext 100401000 -T /e80.ld /layout.o -o /e80.bin',1,b'conflicts with SECTIONS')
    run(ld+'--script=/e80.ld -e alternate /layout.o -o /other.bin')
    run('!/other.bin',35)
    run('-nostdlib /layout.o -T/e80.ld -o /direct.bin')
    run('!/direct.bin',42)
    run('-nostdlib -MD -MF /order.mk --script /scripts/plan /check.o /order.o -o /check.bin')
    run('!/check.bin',42)
    run('-r /scripts/libs.ld -l:liba.a -o /members.o')
    run('-Wl,--whole-archive -ltcc -run /client.c',42)
    run('!/embed.bin',42)
    run('!/via.bin',42)
    for script,msg in [('overflow','literal overflow'),('nobits','requires file data'),
                       ('discard','incompatible placement'),('rw','incompatible placement'),
                       ('back','section order'),('align','invalid script alignment'),
                       ('entry','invalid native entry'),('twice','multiple entry points'),
                       ('scripts/cycle','recursive linker script')]:
        run(ld+'-T /'+script+'.ld /layout.o -o /e80.bin',1,msg.encode())
    run('-r /e80.ld /layout.o -o /e80.bin',1,b'executable output')
    run('-nostdlib -T /scripts/plan /check.o /order.o -o "/scripts/order rules.ld"',1,b'replace the input')
    run('!/e80.bin',42)
    for arg,msg in [('/once.ld','undefined symbol'),
                    ('--start-group -la --end-group -lb','undefined symbol'),
                    ('--start-group -la --end-group --start-group -lb --end-group','undefined symbol'),
                    ('--start-group -la -lb','missing --end-group'),
                    ('-la --end-group','unmatched --end-group'),
                    ('--start-group --start-group','nested --start-group'),('/loop.ld','recursive linker script'),
                    ('/bad.ld','invalid linker script'),('/comment.ld','unterminated'),
                    ('/nul.ld','invalid linker script'),('/unknown.ld','unsupported linker script'),
                    ('-r /mod.ld','module definitions'),('-static /mod.ld','module definitions')]:
        run(common+arg+' -o /app.bin',1,msg.encode())
    run('!/app.bin',42)
    run(common+'/libs/combo.ld -o /libs/combo.ld',1,b'replace the input')
    run(common+'/thin.ld -MD -MF /unused.o -o /other.bin',1,b'replace the input')
    run(common+'/thin.ld -o /libs/libb.a',1,b'replace the input')
    run(common+'--whole-archive /thin.ld -o /final.bin')
    run('!/final.bin',42)
    result=suite['run_batch'](work,bin_dir,extra,[case[0] for case in cases],memory=256)
    for (cmd,expected,msg),(rc,out) in zip(cases,result):
        assert rc==expected and msg in out,(cmd,rc,out,expected,msg)
    fs=suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    app=fs.read('/e80.bin')
    assert app[:8]==b'K64APP01' and int.from_bytes(app[8:12],'little')==48 and app==fs.read('/direct.bin')==fs.read('/embed.bin')
    assert int.from_bytes(fs.read('/small.bin')[8:12],'little')==24
    large=fs.read('/large.bin')
    assert int.from_bytes(large[8:12],'little')==48
    assert large==fs.read('/cc.bin')==fs.read('/via.bin')
    print('PASS 64-bit script expressions, compact and segmented layout, LD, KTCC and libtcc')
    if UXN.is_file():
        print('PASS UXN section layout with native pointer table and original 4K reservation')
    members=fs.read('/members.o')
    assert b'unused\0' in members and b'tail\0' in members and b'\0a\0' not in members
    assert b'rules.ld' in fs.read('/order.mk').lower()
    deps=fs.read('/app.mk').lower()
    for name in (b'combo.ld',b'lib.lds',b'liba.a',b'libb.a'):
        assert name in deps,deps
    assert fs.read('/libs/combo.ld')==inputs['/libs/combo.ld'].encode()
    print('PASS native script layout, 64-bit boundaries and literals, upstream scripts',
          len(originals)+int(E80.is_file())+sum(name in extra for name in menu_scripts))
    print('PASS KTCC scripts, archive group closure, thin members, partial links, libtcc and output safety',len(cases))


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ldscript.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
