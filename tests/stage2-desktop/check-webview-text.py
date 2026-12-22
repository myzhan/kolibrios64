#!/usr/bin/env python3
"""Run WebView's native layout record selection and search without QEMU."""
import argparse
import os
from pathlib import Path
import platform
import subprocess
import sys
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[2]
WRAPPER = """use64
org 0x100400000
RECORD_SIZE = 20
RECORD_MAX = 50000
IMAGE_LIMIT = 32
include 'user/webview/image-state.inc'
include 'user/webview/vertical-style.inc'
include 'user/webview/space-state.inc'
FIND_LIMIT = 500
HTML_RULE_GLYPH = 0xf100
STYLE_MEDIUM = 32
STYLE_BIG = 16
STYLE_SMALL = 128
TOP_Y = 65
virtual at rbp
font_compact db 1
reflow db 1
right_margin rd 1
layout_align rd 1
margin rd 1
line_start rd 1
word_start rd 1
inline_image_storage
img_count rd 1
layout_x rd 1
layout_y rd 1
line_height rd 1
style rd 1
link_id rd 1
foreground rd 1
background rd 1
need_space db 1
overflowed db 1
records rq 1
total_glyphs rd 1
scroll_y rd 1
find_count rd 1
find_at rd 1
find_current rq 1
find_end rq 1
find_hits rq FIND_LIMIT
find_query rw 128
find_size rd 1
html_cursor rq 1
html_end rq 1
find_text rb 128
find_len rd 1
assert $-rbp <= 8192
end virtual
virtual at rbp+8192
images rb IMAGE_LIMIT*IMG_BYTES
end virtual
        push rbp
        push rbx
        mov rbp,rdi
        cmp edx,-102
        jne .check_tabs
        mov eax,IMG_BYTES
        pop rbx
        pop rbp
        ret
.check_tabs:
        cmp edx,-101
        je tab_test
        cmp edx,-100
        je field_test
        test edx,edx
        jns .records
        mov ebx,edx
        neg ebx
        mov rdi,r8
        call webview_wide_bitmap
        pop rbx
        pop rbp
        ret
.records:
        mov [records],rsi
        mov [total_glyphs],edx
        push r8
        push r9
        cmp byte [reflow],0
        je .query
        push rcx
        push r12
        push r13
        push r15
        mov r12,rsi
        mov r13d,edx
        mov dword [total_glyphs],0
        call reset_line_height
.emit:
        cmp word [r12+2],10
        jne .clear
        call newline
        jmp .next
.clear:
        cmp word [r12+2],0xfffd
        jne .image
        movzx eax,byte [r12+16]
        call clear_floats
        jmp .next
.image:
        cmp word [r12+2],0xfffc
        jne .letter
        imul eax,[img_count],IMG_BYTES
        lea r15,[images]
        add r15,rax
        inc dword [img_count]
        movzx eax,word [r12+18]
        mov [link_id],eax
        mov al,[r12+8]
        mov [image_box_float],al
        mov eax,[r12+12]
        mov [float_margin+4],eax
        mov al,[r12+16]
        mov [image_box_block],al
        mov al,[r12+17]
        mov [image_box_align],al
        movzx ecx,word [r12]
        mov [r15+img_view_w],ecx
        mov eax,[r12+4]
        mov [r15+img_view_h],eax
        call place_image_box
        mov dword [link_id],0
        jmp .next
.letter:
        movzx eax,word [r12+16]
        mov [style],eax
        mov al,[r12+11]
        mov byte [style+3],al
        movzx eax,word [r12+2]
        call emit_character
.next:
        add r12,RECORD_SIZE
        dec r13d
        jnz .emit
        call newline
        pop r15
        pop r13
        pop r12
        pop rcx
.query:
        mov rsi,rcx
        lea rdi,[find_text]
.copy:
        lodsb
        stosb
        test al,al
        jnz .copy
        lea rax,[find_text+1]
        sub rdi,rax
        mov [find_len],edi
        call find_update
        pop rax
        movzx edi,ax
        shr eax,16
        mov esi,eax
        cmp byte [reflow],3
        jne .linked
        call find_image_link
        test rbx,rbx
        setnz al
        movzx eax,al
        jmp .hit
.linked:
        cmp byte [reflow],4
        jne .ordinary
        ; Overlap two images, clipping the top image to the first five rows.
        mov eax,dword [images+img_x]
        mov dword [images+IMG_BYTES+img_x],eax
        mov word [images+IMG_BYTES+img_clip_h],5
        jmp .image_link
.ordinary:
        cmp byte [reflow],2
        jne .selection
.image_link:
        call find_image_link
.hit:
        pop rdi
        pop rbx
        pop rbp
        ret
.selection:
        call selection_locate
        mov rsi,[records]
        mov rcx,rax
        pop rdi
        call selection_encode
        mov byte [rdi],0
        mov eax,[find_count]
        pop rbx
        pop rbp
        ret
find_scroll:
        ret
include 'user/webview/text-records.inc'
include 'user/webview/line-layout.inc'
include 'user/webview/wide-bitmap.inc'

virtual at rbp
input_len rd 1
cursor rd 1
first_col rd 1
select_all rd 1
field_key rd 1
field_scan rd 1
field_limit rd 1
field_cells rd 1
field_mask rd 1
field_pixel rd 1
field_column rd 1
field_hit rd 1
field_value rb 64
address_view rb 64
paste_buffer rb 4
end virtual
field_test:
        lea rdi,[field_value]
        mov eax,[field_key]
        mov edx,[field_scan]
        mov r9d,[field_limit]
        call webview_edit_key
        lea rdi,[field_value]
        mov ecx,[cursor]
        mov edx,[field_cells]
        mov r8d,[field_mask]
        call field_window
        mov [first_col],ecx
        mov [field_column],edx
        mov edx,[field_pixel]
        call field_seek
        mov [field_hit],ecx
        mov ecx,[first_col]
        lea rsi,[rdi+rcx]
        mov ecx,[field_cells]
        call copy_field_cells
        pop rbx
        pop rbp
        ret
LINE_EDIT_UTF8 = 1
include 'user/common/line-edit.inc'
include 'user/common/line-insert.inc'
include 'user/webview/field-text.inc'
include 'tests/stage2-desktop/webview-tabs.inc'
"""
DRIVER = r"""
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct glyph {
    unsigned short x, c;
    unsigned y, fg, bg;
    unsigned char style, match;
    unsigned short link;
};
extern int verify(void *, struct glyph *, int, const char *, char *, unsigned);
static unsigned image_stride;
static char state[8192+32*64], out[200001];
static unsigned image_field(unsigned index, unsigned field) {
    unsigned value;
    memcpy(&value,state+8192+image_stride*index+field,sizeof(value));
    return value;
}
static void line(int right, int align) {
    memset(state,0,sizeof state);
    state[1]=1;
    memcpy(state+2,&right,4);
    memcpy(state+6,&align,4);
}
static struct glyph g[50000];
struct field {
    unsigned len, cursor, first, selected, key, scan, limit, cells, mask, pixel, column, hit;
    char value[64], view[64], scratch[4];
};
static void key(struct field *f,unsigned ch,unsigned scan) {
    f->key=ch; f->scan=scan;
    verify(f,0,-100,0,0,0);
}
int main(void) {
    image_stride=verify(state,0,-102,0,0,0);
    assert(image_stride && 8192+32*image_stride<=sizeof state);
    assert(verify(state,0,-101,0,0,0)==1);
    memset(state,0,sizeof state);
    puts("PASS five independent tab buffers, source snapshot, activation and slot reuse");
    struct field f={.limit=63,.cells=5,.pixel=15};
    key(&f,'A',0);
    key(&f,0x4e2d,0);
    key(&f,0x6587,0);
    assert(f.cursor==7 && f.column==5 && f.first==0 && f.hit==1);
    assert(!strcmp(f.view,"A中文"));
    f.pixel=16;
    key(&f,0,0x14b);
    assert(f.cursor==4 && f.hit==4 && f.column==3);
    key(&f,0x42f,0);
    assert(!strcmp(f.value,"A中Я文") && !strcmp(f.view,"A中Я"));
    key(&f,0,0x14f);
    assert(f.first==1 && f.column==5 && !strcmp(f.view,"中Я文"));
    f.mask=1;
    key(&f,0,0);
    assert(f.first==0 && f.column==4 && f.hit==4 && !strcmp(f.view,"****"));
    f.mask=0; f.limit=11;
    key(&f,0x1f600,0);
    assert(f.len==9 && !strcmp(f.value,"A中Я文"));
    f.selected=1; f.limit=2;
    key(&f,0x4e2d,0);
    assert(f.selected && !strcmp(f.value,"A中Я文"));
    f.limit=63;
    key(&f,0x1f600,0);
    assert(!f.selected && f.column==1 && f.len==4 && !strcmp(f.value,"😀"));
    key(&f,0xd800,0);
    key(&f,0x110000,0);
    assert(f.len==4);
    key(&f,8,14);
    assert(!f.len && !f.cursor && !*f.view);
    puts("PASS UTF-8 field keys, capacity, scrolling, password masks and click bounds");

    // Compare every source bit in both page font modes, including merged strokes.
    for (int bit=0;bit<256;bit++) {
        struct glyph input[2]={0};
        ((unsigned char *)input)[bit/8]=128>>(bit%8);
        unsigned short pixels[16];
        verify(state,input,-16,0,(char *)pixels,0);
        for(int i=0;i<16;i++) assert(pixels[i]==(i==bit/16?1u<<(bit%16):0));
        verify(state,input,-9,0,(char *)pixels,0);
        int col=bit%16,dx=3*(col/4)+(col%4+1)/2;
        for(int i=0;i<9;i++) {
            int dy=bit/16-i*15/8;
            assert(pixels[i]==(dy==0 || dy==1?1u<<dx:0));
        }
    }
    struct glyph wide[]={{.c='A'},{.c=0x4e2d},{.c=0x6587},{.c='Z'}};
    line(40,0);
    assert(verify(state,wide,4,"中文",out,70*65536+15)==1);
    assert(wide[1].x==8 && wide[2].x==24 && wide[3].x==0 && wide[3].y==19);
    assert(!strcmp(out,"A"));
    state[1]=0;
    assert(verify(state,wide,4,"中文",out,70*65536+16)==1 && !strcmp(out,"A中"));
    struct glyph sizes[]={{.c=0x4e2d,.style=128},{.c=0x6587,.style=32},
                          {.c=0x4e2d,.style=16},{.c='x'}};
    line(120,0);
    verify(state,sizes,4,"x",out,0);
    assert(sizes[1].x==12 && sizes[2].x==36 && sizes[3].x==68);
    line(120,0);
    state[0]=1;
    // Output match bytes hold Y offsets and search hits. A new layout
    // consumes this byte as flags (including STYLE_INDENT_HIDDEN).
    for(unsigned i=0;i<4;i++) sizes[i].match=0;
    verify(state,sizes,4,"x",out,0);
    assert(sizes[1].x==12 && sizes[2].x==28 && sizes[3].x==52);
    memset(state,0,sizeof state);
    puts("PASS CJK bitmap orientation, compact strokes, mixed widths and selection");
    // In reflow mode feed style words and characters through emit_character.
    // The finished offset byte shares bit zero with the search mark.
    struct glyph mixed[] = {{.c='H'}, {.c='2',.style=128,.match=4}, {.c='O'},
                            {.c='x'}, {.c='3',.style=128,.match=2}};
    state[1]=1; state[2]=100;
    assert(verify(state,mixed,5,"H2Ox3",out,76*65536+60)==1);
    assert(!strcmp(out,"H2Ox3") && mixed[1].match==145 && mixed[4].match==3);
    state[1]=0;
    assert(verify(state,mixed,5,"O",out,76*65536+12)==1);
    assert(!strcmp(out,"H2") && mixed[1].match==144 && mixed[4].match==2);
    struct glyph adjacent[] = {{.c='2',.style=128,.match=144}, {.c='A',.y=19}};
    assert(verify(state,adjacent,2,"A",out,85*65536+5)==1);
    assert(!strcmp(out,"2\nA"));
    struct glyph raised[] = {{.c='a'}, {.c='b',.match=2}, {.c='c',.match=4}};
    memset(state,0,sizeof state);
    state[1]=1; state[2]=100;
    assert(verify(state,raised,3,"abc",out,79*65536+25)==1);
    assert(raised[0].match==15 && raised[1].match==1 && raised[2].match==151);
    struct glyph wrapped[] = {{.c='a'}, {.c=' '}, {.c='W',.style=16}, {.c='x'}};
    memset(state,0,sizeof state);
    state[1]=1; state[2]=32;
    assert(verify(state,wrapped,4,"Wx",out,100*65536+25)==1);
    assert(wrapped[2].x==0 && wrapped[2].y==19 && wrapped[3].match==27);
    assert(!strcmp(out,"a \nWx"));
    memset(state,0,sizeof state);
    puts("PASS line baselines, scripts, word wrap, selection and search offsets");
    struct glyph spaced[] = {{.c='A',.fg=40u<<24},{.c=0xfffc,.x=25,.y=30},
                             {.c='B',.fg=40u<<24},{.c=10},{.c='C'}};
    line(100,0);
    assert(verify(state,spaced,5,"AB",out,150*65536+80)==1);
    assert(spaced[0].y==5 && spaced[1].y==5 && spaced[2].y==40);
    assert(spaced[0].fg==0 && image_field(0,12)==5 && !strcmp(out,"AB\nC"));
    struct glyph flow[] = {{.c='A'}, {.c=0xfffc,.x=30,.y=1000},
                           {.c=0xfffc,.x=20,.y=10,.match=2,.link=7}, {.c='B'}};
    line(100,1);
    assert(verify(state,flow,4,"AB",out,1050*65536+96)==1);
    assert(flow[0].x==17 && flow[1].x==75 && !strcmp(out,"AB"));
    assert(flow[1].y+(flow[1].match>>1)==981);
    assert(image_field(0,8)==25 && image_field(0,12)==0);
    assert(image_field(1,8)==55 && image_field(1,12)==495);
    struct glyph wrap_image[] = {{.c=0xfffc,.x=20,.y=61}, {.c='A'}, {.c='B'}};
    line(32,2);
    assert(verify(state,wrap_image,3,"AB",out,140*65536+33)==1);
    assert(image_field(0,8)==12 && wrap_image[0].x==16 && wrap_image[0].y==61);
    struct glyph block[] = {{.c='a'}, {.c=0xfffc,.x=40,.y=9,.style=1}, {.c='b'}};
    line(100,1);
    verify(state,block,3,"ab",out,110*65536+99);
    assert(image_field(0,8)==30 && image_field(0,12)==19 && block[1].y==28);
    struct glyph multi[] = {{.c=0xfffc,.x=20,.y=50}, {.c=0xfffc,.x=20,.y=10,.match=1},
                            {.c=0xfffc,.x=20,.y=10,.match=3}, {.c=0xfffc,.x=20,.y=10}};
    line(80,0);
    verify(state,multi,4,"",out,0);
    assert(image_field(1,12)==0 && image_field(2,12)==40 && image_field(3,12)==37);
    for (int x=39;x<=60;x++) {
        struct glyph anchor[] = {{.c=0xfffc,.x=20,.y=15,.link=42}};
        line(100,1); state[1]=2;
        assert(verify(state,anchor,1,"",out,14*65536+x)==(x>=40 && x<60 ? 42:0));
        anchor[0].link=0;
        line(100,1); state[1]=3;
        assert(verify(state,anchor,1,"",out,14*65536+x)==(x>=40 && x<60));
    }
    memset(state,0,sizeof state);
    for (unsigned top=0;top<=1;top++) {
        struct glyph overlap[]={{.c=0xfffc,.x=20,.y=15,.link=42},
                                {.c=0xfffc,.x=20,.y=15,.link=top}};
        line(100,0); state[1]=4;
        assert(verify(state,overlap,2,"",out,4*65536+10)==top);
        line(100,0); state[1]=4;
        assert(verify(state,overlap,2,"",out,5*65536+10)==42);
    }
    memset(state,0,sizeof state);
    puts("PASS inline images, tall lines, wrapping, block sizing and link bounds");
    struct glyph sides[] = {{.c='A'}, {.c=0xfffc,.x=12,.y=10},
        {.c=0xfffc,.x=20,.y=48,.fg=1,.bg=4}, {.c=0xfffc,.x=24,.y=76,.fg=2},
        {.c='B'}, {.c=10}, {.c='C'}, {.c=0xfffd,.style=1}, {.c='D'},
        {.c=0xfffd,.style=3}, {.c='E'}};
    line(100,0);
    verify(state,sides,11,"A",out,180*65536+99);
    assert(image_field(0,8)==32 && image_field(1,8)==0 && image_field(2,8)==76);
    assert(sides[0].x==24 && sides[1].x==44 && sides[2].x==24 && sides[2].y==19);
    assert(sides[3].x==0 && sides[3].y==48 && sides[4].y==76);
    struct glyph tight[] = {{.c=0xfffc,.x=40,.y=25,.fg=1},
                            {.c=0xfffc,.x=40,.y=70,.fg=2}, {.c='A'}};
    line(80,2);
    verify(state,tight,3,"A",out,160*65536+79);
    assert(tight[0].x==32 && tight[0].y==25);
    struct glyph expire[] = {{.c=0xfffc,.x=16,.y=19,.fg=1},
                             {.c='a'}, {.c=' '}, {.c='B'}, {.c='C'}, {.c='d'}};
    line(48,0);
    verify(state,expire,6,"BCd",out,120*65536+47);
    assert(expire[0].x==16 && expire[2].x==0 && expire[2].y==19 && expire[4].x==16);
    struct glyph under[] = {{.c=0xfffc,.x=24,.y=49,.fg=1},
                            {.c='A'}, {.c='B'}, {.c='C'}, {.c='D'}};
    line(48,0);
    assert(verify(state,under,5,"ABCD",out,150*65536+47)==1);
    assert(under[0].x==0 && under[0].y==49 && under[3].x==24 && !strcmp(out,"ABCD"));
    struct glyph prefix[] = {{.c=0xfffc,.x=24,.y=42,.fg=2},
                             {.c='a'}, {.c=' '}, {.c='B'}, {.c='C'}, {.c='D'}, {.c='E'}};
    line(48,0);
    verify(state,prefix,7,"BCDE",out,150*65536+47);
    assert(prefix[0].y==0 && prefix[2].x==0 && prefix[2].y==42 && prefix[5].x==24);
    for (int x=71;x<=92;x++) {
        struct glyph link[] = {{.c=0xfffc,.x=20,.y=15,.fg=2,.bg=8,.link=42}};
        line(100,0); state[1]=2;
        assert(verify(state,link,1,"",out,14*65536+x)==(x>=72 && x<92 ? 42:0));
    }
    memset(state,0,sizeof state);
    puts("PASS image floats, partial clear, word movement, margins and hit bounds");
    unsigned short text[] = u"Pick\u00a0mepick againПривет ПРИВЕТ中文";
    int n = sizeof text / sizeof text[0] - 1;
    for (int i = 0; i < n; i++) {
        int j = i < 7 ? 0 : i < 17 ? 1 : 2;
        g[i].x = 8 + 8 * (i - (j == 0 ? 0 : j == 1 ? 7 : 17));
        g[i].y = 8 + 19 * j;
        g[i].c = text[i];
    }
    assert(verify(state, g, n, "pick", out, 78 * 65536 + 64) == 2);
    assert(!strcmp(out, "Pick me"));
    assert(g[0].match && g[10].match && !g[11].match);
    assert(verify(state, g, n, "привет", out, 116 * 65536 + 256) == 2);
    assert(!strcmp(out, "Pick me\npick again\nПривет ПРИВЕТ中文"));
    assert(verify(state, g, n, "mePick", out, 80 * 65536 + 8) == 0 && !*out);
    assert(verify(state, g, n, "pick me", out, 97 * 65536 + 40) == 1);
    assert(!strcmp(out, "Pick me\npick"));
    g[0].style = 128;
    assert(verify(state, g, n, "pick", out, 78 * 65536 + 11) == 2 && !strcmp(out, "P"));
    g[0].style = 0;
    state[0] = 1;
    assert(verify(state, g, n, "pick", out, 78 * 65536 + 11) == 2 && !strcmp(out, "P"));
    g[0].style = 32;
    assert(verify(state, g, n, "pick", out, 78 * 65536 + 11) == 2 && !*out);
    g[0].style = 16;
    assert(verify(state, g, n, "pick", out, 78 * 65536 + 14) == 2 && !strcmp(out, "P"));
    state[0] = 0;
    assert(verify(state, g, n, "PICK", out, 78 * 65536 + 15) == 2 && !*out);
    g[0].style = 0;
    g[0].c = 0xf000;
    g[1].c = 0xf100;
    assert(verify(state, g, n, "pick", out, 78 * 65536 + 64) == 1 && !strcmp(out, "ck me"));
    assert(verify(state, g, 0, "abc", out, 78 * 65536 + 64) == 0 && !*out);
    struct glyph spans[]={{.c='A'},{.c=0xf000},{.c='a'},{.c='A'},{.c=0xf100},{.c='a'}};
    assert(verify(state,spans,6,"aa",out,0)==2);
    assert(spans[0].match && !spans[1].match && spans[2].match && spans[3].match);
    assert(!spans[4].match && !spans[5].match);
    spans[2].x=0xffff;
    assert(verify(state,spans,6,"aa",out,0)==0 && !spans[0].match && !spans[2].match);
    struct glyph yo[]={{.c=0x401},{.c=160},{.c=0x451}};
    assert(verify(state,yo,3,"ё Ё",out,0)==1);
    char long_query[127];
    memset(long_query,'a',126);
    long_query[126]=0;
    for(int i=0;i<128;i++) g[i]=(struct glyph){.c='A'};
    assert(verify(state,g,128,long_query,out,0)==3 && g[127].match);
    assert(verify(state,g,128,"",out,0)==0 && !g[127].match);
    for (int i = 0; i < 50000; i++) {
        g[i].x = 8;
        g[i].y = i;
        g[i].c = 0x4e2d;
    }
    assert(verify(state, g, 50000, "中", out, 60000u * 65536 + 8) == 500);
    assert(strlen(out) == 199999);
    puts("PASS selection positions, UTF-8, mixed lines, NBSP, Cyrillic, 500 hits and 50000 "
         "glyphs");
}
"""

def check(assembler):
    with TemporaryDirectory() as tmp:
        folder = Path(tmp)
        sys.path.insert(0,str(ROOT/'tools'))
        from cmm64 import translate
        history = ROOT/'user/webview'
        (folder/'history-translated.h').write_text(
            translate((history/'history-storage.cmm').read_text())+'\n'
            + translate((history/'history.cmm').read_text()))
        subprocess.run(['c++','-std=c++17','-I',folder,'-I',ROOT/'user/webview',
                        Path(__file__).with_name('webview-history.cpp'),'-o',folder/'history'],check=True)
        subprocess.run([folder/'history'],check=True)
        src, blob = folder/'text.asm', folder/'text.bin'
        import cmm64
        tabs = folder/'tabs.c'
        tabs.write_text('typedef unsigned char byte; typedef unsigned dword; typedef unsigned long addr;\n'
                        + cmm64.translate(cmm64.read_source(ROOT/'user/webview/tabs.cmm')))
        asm = cmm64.compile_c(tabs, os.getenv('CLANG','clang'), extra_flags=('-mno-sse','-mno-sse2'))
        src.write_text(WRAPPER+'\n'+cmm64.fasm_source(asm,'tabs','0'))
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", src, blob], cwd=ROOT, check=True)
        mac = platform.system() == 'Darwin'
        symbol = '_verify' if mac else 'verify'
        stub, driver, exe = folder/'text.S', folder/'main.c', folder/'text'
        stub.write_text(f'.text\n.globl {symbol}\n{symbol}:\n.incbin "{blob}"\n')
        driver.write_text(DRIVER)
        arch = ['-arch', 'x86_64'] if mac else []
        subprocess.run(['cc', *arch, stub, driver, '-o', exe], check=True)
        subprocess.run([exe], check=True, timeout=10)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler', type=Path)
    check(parser.parse_args().assembler.resolve())
