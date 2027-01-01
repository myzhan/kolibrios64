#!/usr/bin/env python3
"""Exercise standalone x86-64 AS and LD, including rebuilding both in K64."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
symbols = runpy.run_path(str(HERE/'check-ktcc-options.py'))['symbols']
ROOT, SDK = suite['ROOT'], suite['SDK']


def check_sections(obj):
    shoff, = struct.unpack_from('<Q', obj, 40)
    count, names = struct.unpack_from('<HH', obj, 60)
    rows = [struct.unpack_from('<IIQQQQIIQQ', obj, shoff+64*i) for i in range(count)]
    table = {}
    for row in rows:
        offset = rows[names][4]+row[0]
        name = obj[offset:obj.index(b'\0', offset)].decode()
        table[name] = row
    def data(name):
        row = table[name]
        return obj[row[4]:row[4]+row[5]]
    # The original object retains merge flags and a non-allocated stack note.
    assert table['.entry64'][1:3] == (1, 6)
    assert table['.mutable'][1:3] == (1, 3) and table['.mutable'][8] == 32
    assert data('.mutable') == struct.pack('<QQ', 7, 11)
    assert table['.store'][1:3] == (8, 3) and table['.store'][8] == 64
    assert table['.store'][5] == 1048576 and len(obj) < 4096
    assert table['.init_array.42'][1:3] == (14, 3) and table['.init_array.42'][9] == 8
    assert table['.rodata.str1.1'][1:3] == (1, 0x32) and table['.rodata.str1.1'][9] == 1
    assert data('.rodata.str1.1') == b'native\0' and table['.note.GNU-stack'][2] == 0
    assert data('.text') == b'\x90'
    assert data('.constants') == (bytes.fromhex('01020000 007f8001 e58e26') +
        b'\xff'*9 + b'\x01' + bytes.fromhex('9bf159 40 bf7f c000') + b'\x80'*9 + b'\x7f' +
        bytes.fromhex('4433221100000000')*3)


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    # The checkout maps the whole SOURCE directory plus driver files.
    # A captured FAT manifest instead lists individual files under SOURCE/.
    source = SDK+'SOURCE'
    extra = {p: f for p, f in files.items() if p.upper()==source or p.upper().startswith(source+'/') or p in (
        SDK+'BOOT.TXT', SDK+'LIB/LIBC.A', '/PROGRAMS/AR.BIN', '/PROGRAMS/AS.BIN',
        '/PROGRAMS/LD.BIN', '/SYS/DEVELOP/AS', '/SYS/DEVELOP/LD', '/SYS/DEVELOP/LD-NEW')}
    inputs = {
        'sect.s': '''.section .entry64,"ax",@progbits
.globl load64
.type load64, @function
load64:
   movq cell(%rip),%rax
   .pushsection .mutable,"aw",%progbits
   .balign 32
   .globl cell
cell: .quad 7
   .pushsection .store,"aw",@nobits
   .balign 64
   .globl buf
buf: .zero 1048576
   .size buf, .-buf
   .popsection
tail: .quad 11
   .previous
   addq tail(%rip),%rax
   .previous
   .popsection
   addq buf(%rip),%rax
   ret
.size load64,.-load64
initial:
    movq $24,buf(%rip)
    ret
.pushsection .init_array.42,"aw",@init_array
.quad initial
.popsection
.previous
.byte 0x90
.section .constants,"a",@progbits
.byte 1
.balign 8,0xef,2
.byte 2
.p2align 2,,3
.uleb128 0,127,128,624485,0xffffffffffffffff
.sleb128 -624485,-64,-65,64,0x8000000000000000
.fill 3,8,0x11223344
.section .rodata.str1.1,"aMS",@progbits,1
.string "native"
.section .note.GNU-stack,"",@progbits
''',
        'sect.c': r'''__asm__(".pushsection .data.local,\"aw\",@progbits\n"
        ".globl marker\nmarker: .quad 0x10000002a\n.popsection\n");
extern long load64(void), cell, buf[], marker;
int main(void) {
    if (marker != 0x10000002aUL || load64() != 42 || buf[131071] ||
        ((unsigned long)buf & 63) || ((unsigned long)&cell & 31)) return 1;
    cell += 8;
    buf[0] -= 8;
    return load64();
}
''',
        'layout.s': '''.text
.globl read_data
.type read_data, @function
read_data:
    movq cache(%rip),%rax
    addq local_scratch(%rip),%rax
    addq private(%rip),%rax
    addq value(%rip),%rax
    ret
.size read_data,.-read_data
.comm cache,16,32
.comm cache,24,8
.local local_scratch
.comm local_scratch,8,16
.lcomm private,16,32
.data
.globl value
.type value, %object
value: .quad 42
.size value,.-value
.bss
.lcomm first,3
.lcomm second,4
last:
.size last,0
''',
        'layout.c': '''extern long read_data(void);
long cache[5];
int main(void) {
    if (((unsigned long)cache&31) || read_data()!=42 || cache[4]!=0) return 1;
    cache[0]=12;
    cache[4]=30;
    if (read_data()!=54) return 2;
    return cache[0]+cache[4];
}
''',
        'badsize.s': '.text\nf: ret\n.size f,-1\n',
        'badcomm.s': '.comm data,12,3\n',
        'badbss.s': '.lcomm a,16\n.lcomm a,16\n',
        'badrel.s': 'f: ret\n.data\n.size f,.-f\n',
        'macros.s': r'''.include "macros.inc"
.text
.globl total
total:
    pushq %r12
    movl $0,%eax
    leaq array(%rip),%r12
    movl $1,%r13d
    accumulate (%r12)
    accumulate 0(%r12,%r13,4), times=2
    .irp n,3,4
        .rept 2
            .rept 2
                addl $\n,%eax
            .endr
        .endr
    .endr
    skip
    optional
    optional 42,word
    bundle
    inside
    .purgem inside
    popq %r12
    ret
.data
array: .long 4,5
.globl bytes
bytes:
.irpc digit,"123"
    .byte \digit
.endr
extras 4,5,6
named test,hello
named test,bye
.purgem extras
.macro extras a
.byte \a
.endm
extras 9
.if 0
.macro omitted x
    .error "not expanded: \x"
.endm
.endif
''',
        'macros.inc': r'''.macro accumulate source:req, times=1
.Lstart\@:
.rept \times
    addl \source,%eax
.endr
.endm
.macro extras args:vararg
.byte \args
.endm
.macro named prefix, text
\prefix\()_\@:
.byte \+
.asciz "\text"
.endm
.macro optional value,kind
.ifb \value
    .exitm
.endif
.ifnb \kind
    .ifnc "\kind","word"
        .error "unexpected operand"
    .endif
    .ifc \kind,word
        cmpl $\value,%eax
        je 1f
        movl $0,%eax
1:
    .else
        .error "comparison failed"
    .endif
.endif
.endm
.macro bundle
    .macro inside
        .include "noop.inc"
    .endm
.endm
.macro skip
    .rept 2
        .if 1
            .exitm
        .endif
    .endr
    .error "exitm did not leave the macro"
.endm
''',
        'macmain.c': r'''extern int total(void);
extern unsigned char bytes[];
static const unsigned char expected[]={1,2,3,4,5,6,0,'h','e','l','l','o',0,1,'b','y','e',0,9};
__asm__(".macro inline_add n:req\n addl $\\n,%eax\n.endm\n");
int main(void) {
    int n=total();
    if(n!=42) return 1;
    for(unsigned i=0;i<sizeof(expected);i++) if(bytes[i]!=expected[i]) return 2;
    __asm__("inline_add 3":"+a"(n));
    return n==45 ? 42 : 3;
}
''',
        'macro.S': r'''#define INC(v) addl $v,%eax
.macro add_value amt:req
 INC(\amt)
.endm
.globl answer
answer:
 movl $0,%eax
 add_value AMOUNT
 ret
''',
        'arity.s': '.macro need x:req\n.byte \\x\n.endm\nneed\n',
        'recurse.s': '.macro recursive\nrecursive\n.endm\nrecursive\n',
        'purged.s': '.macro item\n.endm\n.purgem item\nitem\n',
        'double.s': '.macro item\n.endm\n.macro item\n.endm\n',
        'unused.s': '.macro bad\n.byte 1\n',
        'exiting.s': '.exitm\n',
        'nested.s': '.rept 2\n.rept 3\n.byte 1\n.endr\n',
        'noop.inc': 'addl $0,%eax\n',
        'badkey.s': '.macro m x\n.endm\nm typo=42\n',
        'again.s': '.macro m x\n.endm\nm x=1,x=2\n',
        'arg.s': '.macro m x\n.endm\nm (1,2\n',
        'outer.s': '.macro m x\n.endm\nm 1,2\n',
        'entry': '.text\n.globl entry\nentry:\n call answer\n ret\n',
        'answer.s': '.text\n.globl answer\nanswer:\n mov $42,%eax\n ret\n',
        'main.c': 'extern int answer(void); int main(void){return answer();}\n',
        'add.S': '#include "amount.h"\n.text\n.globl sum\nsum:\n mov $SUM,%eax\n ret\n',
        'amount.h': '#define SUM (BASE+2)\n',
        'obj.ld': 'INPUT(/main.o /libanswer.a)\n',
        'link.rsp': '-m\nelf_x86_64\n--entry=entry\n-nostdlib\n/entry.o\n-L/\n-lanswer\n',
        'expr.s': '''.text
.include "defs.inc"
.globl answer,alias
answer:
.ifndef low
.error "missing low"
.elseif low == 42
 mov $low,%eax
.else
.error "unexpected value"
.endif
 ret
.set alias,answer
.globl wide_calc
wide_calc:
 movq $wide,%r8
 movq %r8,%rax
 addq $-1,%rax
 addq $-256,%rax
 leaq refs(%rip),%r9
 movl $4,%r10d
 movq (%r9,%r10,8),%r11
 subq %r8,%r11
 addq %r11,%rax
 ret
.data
.globl refs,wide
refs:
.quad answer,alias,.,refs+24,wide, -1
.quad target+8, target+0x100000000
.quad .-refs
''',
        'defs.inc': '''.include "high.inc"
.set low, 40
.rept 2
.set low,low+1
.endr
.if 0
.include "must-not-open.inc"
.if 1/0
.invalid
.endif
.elseif wide == 0x10000002a
.iflt -1
.byte 0x90
.endif
.else
.error "wrong width"
.endif
''',
        'high.inc': '.equiv base,(1<<32)\n.equ wide,base+42',
        'ptr.c': '''extern int answer(void),alias(void);
extern unsigned long refs[], wide_calc(void);
static unsigned long anchor;
unsigned long target[2]={9,12};
int main(void) {
    if ((unsigned long)refs<=0xffffffffUL || answer()!=42 || alias()!=42) return 1;
    if (refs[0]!=(unsigned long)answer || refs[1]!=(unsigned long)alias) return 2;
    if (refs[2]!=(unsigned long)(refs+2) || refs[3]!=(unsigned long)(refs+3)) return 3;
    if (refs[4]!=0x10000002aUL || refs[5]!=~0UL) return 4;
    if (refs[6]!=(unsigned long)(target+1) || refs[7]!=(unsigned long)target+0x100000000UL) return 5;
    if (refs[8]!=64) return 6;
    if (wide_calc()!=0xffffff29UL) return 7;
    unsigned long volatile base=(unsigned long)&anchor;
    if ((unsigned long)&anchor-0x100000001UL != base-0x100000001UL) return 8;
    if ((unsigned long)&anchor+0x80000000UL != base+0x80000000UL) return 9;
    return 42;
}
''',
        'raw.s': '.include "/raw.inc"\n.globl raw\nraw:\n.quad limit-1\n',
        'raw.inc': '.ifdef limit\n.data\n.else\n.error "limit is missing"\n.endif',
        'cycle.s': '.include "/cycle.s"\n',
        'twice.s': '.equiv same,4\n.equiv same,9\n',
        'cond.s': '.if 1\n.byte 1\n',
        'extra.s': '.if 0\n.else\n.else\n.endif\n',
        'stop.s': '.error "this branch failed"\n',
        'bad.s': 'this_is_not_an_instruction\n',
        'asset.c': '''
extern unsigned char _binary__font_dat_start[], _binary__font_dat_end[], slice[];
int main(void) {
    unsigned char *p = _binary__font_dat_start;
    if (_binary__font_dat_end - p != 8192) return 1;
    for (int i = 0; i < 8192; ++i) if (p[i] != (i & 255)) return 2;
    if (slice[0] != 99 || slice[7] != 42) return 3;
    for (int i = 0; i < 6; ++i) if (slice[1+i] != p[4093+i]) return 4;
    return 42;
}
''',
        'number.s': r'''.text 4
.globl number
number:
    jmp body
.size number,.-number
.text
    nop
.subsection 2
body:
    movl $42,%eax
    ret
.data 7
.balign 8
.globl pointers
pointers:
    .quad number
    .quad .
.data 3
.byte 3
.pushsection .slot,5,"aw",@progbits
.byte 5
.pushsection .slot,5
.balign 4,9
.byte 6
.popsection
.byte 7
.subsection 0
.globl slot
slot: .byte 1
.previous
.byte 8
.popsection
.byte 4
.data 1
.byte 2
.previous
.byte 5
.data
.globl ordered
ordered: .byte 1
.data 3
.balign 16,0,1
.byte 6
.bss 8
.balign 8
.globl later
later: .zero 8
.bss
.globl earlier
earlier: .zero 3
.subsection 1
.zero 4
''',
        'nmain.c': r'''__asm__(".pushsection .inline,3,\"aw\",@progbits\n.byte 3\n.popsection");
__asm__(".pushsection .inline,1\n.globl seq\nseq: .byte 1\n.popsection");
__asm__(".pushsection .inline,2\n.byte 2\n.popsection");
extern unsigned char ordered[], earlier[], later[], seq[], slot[];
extern int number(void);
extern void *pointers[];
int main(void) {
    int i;
    for (i=0;i<6;++i) if (ordered[i]!=i+1) return 1;
    for (i=0;i<3;++i) if (seq[i]!=i+1) return 2;
    if (slot[0]!=1 || slot[1]!=5 || slot[2]!=9 || slot[3]!=9 ||
        slot[4]!=6 || slot[5]!=7 || slot[6]!=8) return 3;
    if (later-earlier!=8 || later[7]) return 4;
    if (pointers[0]!=(void *)number || pointers[1]!=&pointers[1]) return 5;
    return number();
}
''',
        'slice.s': '.data\n.globl slice\nslice:\n.byte 99\n.incbin "piece.dat",4096-3,6\n.byte 42\n',
        'tail.s': '.data\n.incbin "/font.dat",8188\n',
        'badbin.s': '.data\n.incbin "/font.dat",8191,2\n',
        'none.s': '.data\n.incbin "/absent.dat"\n',
        'embed.c': '__asm__(".data\\n.incbin \\"/font.dat\\"\\n.text");\n',
    }
    invalid_sections = [
        ('negative', '.text -1', 'invalid subsection number'),
        ('bigsub', '.data 0x100000001', 'invalid subsection number'),
        ('subsize', '.bss 1\n.zero 67108864\n.bss\n.zero 1', 'combined assembly section too large'),
        ('suborg', '.text 2\n.org 5', '.org in numbered subsection'),
        ('nopop', '.pushsection .data', 'missing .popsection'),
        ('pop', '.popsection', 'empty assembly section stack'),
        ('prev', '.previous', 'no previous section'),
        ('conflict', '.section .data,"ax",@progbits', 'conflicting ELF section attributes'),
        ('flag', '.section .foo,"aT",@progbits', 'unsupported ELF section flag'),
        ('kind', '.section .foo,"a",@bad', 'unsupported ELF section type'),
        ('merge', '.section .str,"aMS",@progbits,0', 'invalid ELF merge entry size'),
        ('huge', '.zero 0x100000001', 'assembly padding too large'),
        ('overfill', '.fill 0x100000001,4,0', 'assembly fill too large'),
        ('initbss', '.bss\n.quad 1', 'nonzero initializer'),
        ('nobss', '.bss\n.zero 8,2', 'nonzero fill'),
        ('pad', '.balign 8,,-1', 'negative alignment limit'),
        ('leb', '.uleb128 external', 'absolute expression'),
    ]
    for name, code, _ in invalid_sections:
        inputs[name+'.s'] = code+'\n'
    def location(name):
        return ('/inc/' if name in ('defs.inc','high.inc','macros.inc','noop.inc') else '/')+name
    for name, src in inputs.items():
        (work/name).write_text(src)
        extra[location(name)] = work/name
    asset = bytes(range(256))*32
    (work/'font.dat').write_bytes(asset)
    extra['/FONT.DAT'] = extra['/BLOB/PIECE.DAT'] = work/'font.dat'
    commands = []

    def add(cmd, rc=0, marker=b'', stdin=b''):
        commands.append((cmd, rc, marker, stdin))

    asm = '!/sys/develop/as '
    ld = '!/sys/develop/ld '
    add(asm+'--version', marker=b'as (KolibriOS64 KTCC')
    add(ld+'--version', marker=b'ld (KolibriOS64 KTCC')
    add(asm+'--64 /entry -o /entry.o')
    add(asm+'/answer.s --output=/answer.obj')
    add('!/programs/ar.bin rcs /libanswer.a /answer.obj')
    add(ld+'@/link.rsp --output /exe')
    add('!/exe', 42)
    add('-c /main.c -o /main.o')
    add(ld+'--relocatable /main.o --start-group /libanswer.a --end-group -o /all')
    add('!/sys/develop/ld-new /all -o /run')
    add('!/run', 42)
    add(ld+'-T /obj.ld -o /script')
    add('!/script', 42)
    add(asm+'--MD /add.d -I/ -DBASE=43 /add.S -o /add.o')
    add(ld+'-e sum -nostdlib /add.o -o /sum')
    add('!/sum', 45)
    add(asm+'-o /both.o /entry /answer.s')
    add(ld+'-e entry -nostdlib /both.o -o /both')
    add('!/both', 42)
    add(asm+'--defsym high=0x10000002a -o /stdin.o -', stdin=inputs['answer.s'].encode()+b'\x04')
    add(asm+'-o /implicit.o', stdin=inputs['answer.s'].encode()+b'\x04')
    add(ld+'--shared /implicit.o -o /answer.k64')
    add(asm+'--32 /answer.s -o /answer.obj', 1, b'unsupported as option')
    add(asm+'/bad.s -o /answer.obj', 1)
    add(asm+'/entry -o /ENTRY', 1, b'would replace')
    add(ld+'-m elf_i386 /main.o -o /exe', 1, b'elf_x86_64')
    add(ld+'-nostdlib -e entry /entry.o -o /exe', 1, b'answer')
    add(ld+'-r /main.o -o /main.o', 1, b'would replace')
    add(ld+'-run /main.c', 1, b'unsupported ld option')
    add(ld+'--start-group /main.o', 1, b'missing --end-group')
    add('!/exe', 42)
    add(ld+'-r -b binary -z noexecstack -o /font.o /font.dat')
    add(asm+'-I/blob --MD /slice.d /slice.s -o /slice.o')
    add(asm+'/tail.s -o /tail.o')
    add('-c /embed.c -o /embed.o')
    add('-c /asset.c -o /asset.o')
    add(ld+'/asset.o /slice.o /font.o -o /asset')
    add('!/asset', 42)
    add(ld+'--format=binary /font.dat -b elf64-x86-64 /asset.o /slice.o -o /mixed')
    add('!/mixed', 42)
    add(ld+'-r -b binary /font.dat -o /FONT.DAT', 1, b'would replace')
    add(ld+'--format coff /font.dat -o /font.o', 1, b'unsupported ld input format')
    add(asm+'/slice.s -I/blob -o /BLOB/PIECE.DAT', 1, b'would replace')
    add(asm+'/badbin.s -o /slice.o', 1, b'invalid binary range')
    add(asm+'/none.s -o /slice.o', 1, b'cannot open')
    add(asm+'-I/inc --MD /expr.d /expr.s -o /expr.o')
    add('-c /ptr.c -o /ptr.o')
    add(ld+'-r /expr.o /ptr.o -o /ptrall.o')
    add(ld+'/ptrall.o -o /ptr')
    add('!/ptr', 42)
    add(asm+'--defsym limit=0x123456789 /raw.s -o /raw.o')
    add(asm+'-I/inc /expr.s -o /inc/DEFS.INC', 1, b'would replace')
    add(asm+'/cycle.s -o /expr.o', 1, b'recursive assembly include')
    add(asm+'/twice.s -o /expr.o', 1, b'already defined')
    add(asm+'/cond.s -o /expr.o', 1, b'missing .endif')
    add(asm+'/extra.s -o /expr.o', 1, b'branch after .else')
    add(asm+'/stop.s -o /expr.o', 1, b'this branch failed')
    add(asm+'/sect.s -o /sect.o')
    add('-c /sect.c -o /sectc.o')
    add(ld+'-r /sect.o /sectc.o -o /joined.o')
    add(ld+'/joined.o -o /sect')
    add('!/sect', 42)
    for name, _, error in invalid_sections:
        add(asm+f'/{name}.s -o /sect.o', 1, error.encode())
    add(asm+'/number.s -o /number.o')
    add('-c /nmain.c -o /nmain.o')
    add(ld+'-r /number.o /nmain.o -o /nlink.o')
    add(ld+'/nlink.o -o /nr')
    add('!/nr', 42)
    add(asm+'/layout.s -o /layout.o')
    add('-fcommon -c /layout.c -o /common.o')
    add(ld+'-r /layout.o /common.o -o /merged.o')
    add(ld+'/merged.o -o /layout')
    add('!/layout', 42)
    for src, error in [('badsize', 'invalid assembly symbol size'),
                       ('badcomm', 'invalid assembly common alignment'),
                       ('badbss', 'common symbol already defined'),
                       ('badrel', 'invalid operation with label')]:
        add(asm+f'/{src}.s -o /layout.o', 1, error.encode())
    add(asm+'-I/inc --MD /macros.d /macros.s -o /macros.o')
    add('-Werror -c /macmain.c -o /macmain.o')
    add(ld+'/macmain.o /macros.o -o /macrun')
    add('!/macrun', 42)
    add(asm+'-DAMOUNT=42 /macro.S -o /ppm.o')
    add(ld+'/main.o /ppm.o -o /ppm')
    add('!/ppm', 42)
    for src, error in [('arity', 'missing required macro argument'),
                       ('recurse', 'expansion nesting too deep'), ('purged', 'unknown opcode'),
                       ('double', 'duplicate assembler macro'), ('unused', 'missing .endm'),
                       ('exiting', '.exitm outside'), ('nested', 'missing .endr'),
                       ('badkey', 'unknown macro parameter'), ('again', 'repeated macro arguments'),
                       ('arg', 'unbalanced assembler argument'), ('outer', 'too many')]:
        add(asm+f'/{src}.s -o /macros.o', 1, error.encode())
    add(ld+'/macmain.o /macros.o -o /intact')
    add('!/intact', 42)
    for tool in ('as', 'ld'):
        add(f'-D{tool.upper()}_FRONTEND @{SDK.lower()}boot.txt -o /{tool}')
    add('!/as /answer.s -o /guest.o')
    add('!/ld /main.o /guest.o -o /guest')
    add('!/guest', 42)
    add('!/as -I/blob /slice.s -o /part.o')
    add('!/ld /asset.o /part.o --format binary /font.dat -o /packed')
    add('!/packed', 42)
    add('!/as -I/inc /expr.s -o /again.o')
    add('!/ld /ptr.o /again.o -o /again')
    add('!/again', 42)
    add('!/as /sect.s -o /sect2.o')
    add('!/ld /sectc.o /sect2.o -o /sect2')
    add('!/sect2', 42)
    add('!/as /number.s -o /number2.o')
    add('!/ld /number2.o /nmain.o -o /nr2')
    add('!/nr2', 42)
    add('!/as /layout.s -o /layout2.o')
    add('!/ld /common.o /layout2.o -o /layout2')
    add('!/layout2', 42)
    add('!/as -I/inc /macros.s -o /replay.o')
    add('!/ld /macmain.o /replay.o -o /replay')
    add('!/replay', 42)
    results = suite['run_batch'](work, bin_dir, extra, [c[0] for c in commands],
                                 stdin=[c[-1] for c in commands], memory=384)
    for (cmd, expected, marker, _), (rc, log) in zip(commands, results, strict=True):
        assert rc == expected and marker in log, (cmd, rc, log[-480:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    for name, source in inputs.items():
        assert fs.read(location(name).upper()) == source.encode()
    for name in ('/GUEST.O', '/ANSWER.OBJ', '/STDIN.O', '/BOTH.O', '/ALL'):
        assert symbols(fs.read(name))['answer'][1] != 0
    assert symbols(fs.read('/IMPLICIT.O'))['answer'] == symbols(fs.read('/ANSWER.OBJ'))['answer']
    assert fs.read('/ANSWER.K64').startswith(b'K64LIB03')
    assert b'answer' in fs.read('/ANSWER.DEF')
    assert symbols(fs.read('/STDIN.O'))['high'][2] == 0x10000002a
    assert b'/amount.h' in fs.read('/ADD.D').lower()
    assert fs.read('/FONT.DAT') == asset
    assert fs.read('/BLOB/PIECE.DAT') == asset
    assert b'/blob/piece.dat' in fs.read('/SLICE.D').lower()
    obj = fs.read('/FONT.O')
    table = symbols(obj)
    bind, section, value, _ = table['_binary__font_dat_start']
    assert bind == 1 and 0 < section < 0xff00 and value == 0
    assert table['_binary__font_dat_end'] == (1, section, len(asset), 0)
    assert table['_binary__font_dat_size'] == (1, 0xfff1, len(asset), 0)
    assert b'.note.GNU-stack\0' in obj and asset in obj
    assert asset in fs.read('/EMBED.O')
    assert asset[-4:] in fs.read('/TAIL.O')
    assert b'\x63'+asset[4093:4099]+b'\x2a' in fs.read('/SLICE.O')
    for name in ('/EXPR.O', '/AGAIN.O'):
        table = symbols(fs.read(name))
        assert table['wide'][:3] == (1, 0xfff1, 0x10000002a)
        assert table['answer'] == table['alias']
    assert (0x123456788).to_bytes(8, 'little') in fs.read('/RAW.O')
    deps = fs.read('/EXPR.D').lower()
    assert b'/inc/defs.inc' in deps and b'/inc/high.inc' in deps and b'must-not-open' not in deps
    assert fs.read('/SECT.O') == fs.read('/SECT2.O')
    check_sections(fs.read('/SECT.O'))
    print('PASS ELF64 section attributes, stack, callbacks, aligned storage and 64-bit LEB128')
    obj = fs.read('/NUMBER.O')
    assert obj == fs.read('/NUMBER2.O')
    # One .text, .data, .bss, .slot, two RELA sections and ELF metadata.
    assert struct.unpack_from('<H', obj, 60)[0] == 10
    info = symbols(obj)
    assert info['number'][1:] == (info['body'][1], 7, 5)
    assert info['pointers'][1:3] == (info['ordered'][1], 8)
    assert info['later'][1:3] == (info['earlier'][1], 8)
    print('PASS numbered subsections, deferred alignment, ELF64 fixups and inline assembly')
    assert fs.read('/LAYOUT.O') == fs.read('/LAYOUT2.O')
    for obj, common_size in (('/LAYOUT.O', 24), ('/MERGED.O', 40)):
        info = symbols(fs.read(obj), types=True)
        # Full st_info checks distinguish STT_FUNC, STT_OBJECT and STT_NOTYPE.
        assert info['cache'] == (0x11, 0xfff2, 32, common_size), info['cache']
        assert info['read_data'][::3] == (0x12, 29), info['read_data']
        assert info['value'][::3] == (0x11, 8), info['value']
        section = info['private'][1]
        assert info['local_scratch'] == (1,section,0,8)
        assert info['private'] == (1,section,32,16)
        assert info['last'] == (0,section,56,0)
    print('PASS ELF64 types, sizes, aligned local BSS and merged assembly/C common symbols')
    deps = fs.read('/MACROS.D').lower()
    assert b'/inc/macros.inc' in deps and b'/inc/noop.inc' in deps
    assert fs.read('/MACROS.O') == fs.read('/REPLAY.O')
    print('PASS .macro arguments, scoped labels, inline asm, CPP, nested iteration and diagnostics')
    print('PASS nested .include, assembler conditionals, aliases and ELF64 .quad relocations')
    print('PASS LD binary assets, AS .incbin with include paths and dependencies, C inline assembly')
    print('PASS standalone and guest-built AS/LD, ELF64, archive groups, scripts, stdin,')
    print('     source and output protection,', len(commands), 'commands')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-as-ld-') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
