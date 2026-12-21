; KolibriOS Documentation. Original English layout and scancode mnemonics.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
GAP = 12
BTN_W = 17*8+GAP*2                 ; Network functions
BTN_H = 24
ROW_H = BTN_H+GAP
GROUP_W = BTN_W+GAP*2+4
GROUP_H = 6+GAP+5*ROW_H+2
GROUP_Y = GAP+4
ONLINE_Y = GROUP_Y+GROUP_H+GAP+4
ONLINE_H = 6+GAP+ROW_H+2
COL1 = GAP+2+GAP
COL2 = COL1+GROUP_W+GAP
FIRST_Y = GROUP_Y+6+GAP
LINK_Y = ONLINE_Y+6+GAP
WINDOW_CLIENT_WIDTH = 2*GROUP_W+3*GAP
WINDOW_CLIENT_HEIGHT = ONLINE_Y+ONLINE_H+GAP
include '../common/window.inc'
include '../common/events.inc'
include '../common/process.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/clipboard.inc'
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
notice rq 1
reader rq 1
doc_arg rb 128
char_text rb 2
end virtual
start:
        cld
        lea     rax,[editor]
        mov     [reader],rax
        cmp     word [rdi],'-q'
        jne     .key_arg
        add     rdi,2
        lea     rax,[quark]
        mov     [reader],rax
        lea     rax,[quark_notice]
        mov     [notice],rax
        cmp     byte [rdi],' '
        jne     .key_arg
        inc     rdi
.key_arg:
        mov     al, [rdi]
        or      al, 32
        lea     r12, [items]
        mov     ecx, ITEM_COUNT
.argument:
        cmp     al, [r12+8]
        je      .direct
        add     r12, ITEM_BYTES
        loop    .argument
        jmp     .place
.direct:
        call    launch
        test    rax, rax
        jns     quit
.place:
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, ((1024-CLIENT_W)/2) or (((768-CLIENT_H-24)/2) shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
.draw:
        call    paint
.wait:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        syscall
        test    eax, EVENT_KEY
        jz      .pointer
        mov     eax, SYS_READ_KEY
        syscall
        test    dl, 0x80
        jnz     .wait
        cmp     dl, 1
        je      quit
        lea     r12, [items]
        mov     ecx, ITEM_COUNT
.key:
        cmp     dl, [r12+9]
        je      .open
        add     r12, ITEM_BYTES
        loop    .key
        jmp     .wait
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        lea     r12, [items]
        mov     ecx, ITEM_COUNT
.hit:
        mov     edx, ebx
        sub     edx, [r12]
        cmp     edx, BTN_W
        jae     .next
        mov     edx, eax
        sub     edx, [r12+4]
        cmp     edx, BTN_H
        jb      .open
.next:
        add     r12, ITEM_BYTES
        loop    .hit
        jmp     .wait
.open:
        call    launch
        jmp     .draw
quit:
        xor     eax, eax
        syscall

launch:
        mov     qword [notice], 0
        mov     rdx, [r12+24]
        cmp     byte [rdx], '/'
        jne     .web
        call    send_document
        jmp     .check
.web:
        lea     rsi, [browser]
        xor     edi, edi
        mov     eax, 10
        syscall
.check:
        test    rax, rax
        jns     .out
        lea     rcx, [unavailable]
        mov     [notice], rcx
        mov     rsi, [r12+24]
        cmp     byte [rsi], '/'
        je      .out
        mov     rdi, rsi
        xor     eax, eax
        mov     ecx, 128
        repne scasb
        lea     rdx, [rdi-1]
        sub     rdx, rsi
        xor     r10d, r10d
        mov     edi, SYSTEM_CLIP_PUSH
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      .failed
        lea     rax, [link_copied]
        mov     [notice], rax
.failed:
        mov     rax, -1
.out:
        ret

; Keep DocPack's source snapshot alive through the final queued copy.
; All but the last packet fill the queue, so one record is outstanding.
send_document:
        mov     rsi,rdx
        mov     edi,PROCESS_LOAD_FILE
        mov     eax,10
        syscall
        test    rax,rax
        js      .out
        mov     r13,rax
        mov     r15,rax
        mov     r14,rdx
        test    rdx,rdx
        jz      .failed
        cmp     rdx,524288
        ja      .failed
        lea     rdi,[doc_arg]
        mov     al,'*'
        stosb
        mov     rax,r14
        call    format_decimal
        mov     byte [rdi-1],':'
        push    rdi
        mov     eax,10
        mov     edi,PROCESS_THREAD_SELF
        syscall
        pop     rdi
        call    format_decimal
        mov     byte [rdi-1],':'
        mov     rsi,[r12+24]
        add     rsi,10                    ; /SYS/DOCS/
        mov     ecx,64
        call    copy_bounded_text
        mov     edi,PROCESS_SPAWN_IDENTIFIED
        mov     rsi,[reader]
        lea     rdx,[doc_arg]
        mov     eax,10
        syscall
        test    rax,rax
        js      .failed
        mov     rbx,rdx
.chunk:
        mov     ebp,200
.send:
        mov     edi,PROCESS_IPC_SEND
        mov     rsi,rbx
        mov     rdx,r15
        mov     r10d,IPC_MAX_BYTES-IPC_HEADER-IPC_DATA
        cmp     r14,r10
        cmovb   r10,r14
        push    r10
        mov     eax,10
        syscall
        pop     r10
        test    rax,rax
        jz      .sent
        cmp     rax,-7                    ; receiver starting
        je      .delay
        cmp     rax,-10                   ; previous chunk queued
        je      .delay
        cmp     rax,-12                   ; receiver copying
        jne     .failed
.delay:
        mov     eax,SYS_WAIT_EVENT
        xor     edi,edi                  ; timed sleep, sender has no IPC queue
        mov     esi,1
        syscall
        dec     ebp
        jnz     .send
.failed:
        mov     r14,-1
        jmp     .release
.sent:
        add     r15,r10
        sub     r14,r10
        jnz     .chunk
.release:
        mov     eax,10
        mov     edi,PROCESS_BLOCK_FREE
        mov     rsi,r13
        syscall
        mov     rax,r14
.out:
        ret
include '../common/fileio.inc'

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xeaeaea
        lea     r12, [groups]
        mov     r13d, 3
.group:
        mov     r14d, 2
.edge:
        mov     edi, [r12]
        mov     esi, [r12+4]
        mov     edx, [r12+8]
        mov     r8d, 1
        mov     ecx, 0xa0a0a0
        cmp     r14d, 2
        je      .top
        inc     edi
        inc     esi
        sub     edx, 2
        mov     ecx, 0xffffff
.top:
        push    rdi
        push    rsi
        push    rdx
        push    rcx
        call    fill_box
        pop     rcx
        pop     rdx
        pop     rsi
        pop     rdi
        push    rdi
        push    rsi
        push    rdx
        mov     r8d, [r12+12]
        sub     r8d, 2
        mov     edx, 1
        call    fill_box
        pop     rdx
        pop     rsi
        pop     rdi
        add     esi, [r12+12]
        sub     esi, 3
        add     esi, r14d
        push    rdx
        push    rdi
        mov     r8d, 1
        mov     ecx, 0xffffff
        cmp     r14d, 2
        je      .bottom
        mov     ecx, 0xa0a0a0
.bottom:
        push    rcx
        call    fill_box
        pop     rcx
        pop     rdi
        pop     rdx
        add     edi, edx
        dec     edi
        mov     esi, [r12+4]
        inc     esi
        mov     edx, 1
        mov     r8d, [r12+12]
        sub     r8d, 2
        call    fill_box
        dec     r14d
        jnz     .edge
        mov     edi, [r12]
        add     edi, 6
        mov     esi, [r12+4]
        sub     esi, 6
        mov     edx, [r12+16]
        imul    edx, 9
        add     edx, 13
        mov     r8d, 14
        mov     ecx, 0xeaeaea
        call    fill_box
        mov     r14, [r12+24]
        mov     r15d, [r12]
        add     r15d, GAP
.bold:
        mov     al, [r14]
        test    al, al
        jz      .next_group
        mov     [char_text], al
        mov     edi, r15d
        mov     esi, [r12+4]
        sub     esi, 6
        xor     edx, edx
        lea     rcx, [char_text]
        call    draw_text
        lea     edi, [r15+1]
        mov     esi, [r12+4]
        sub     esi, 6
        xor     edx, edx
        lea     rcx, [char_text]
        call    draw_text
        add     r15d, 9
        inc     r14
        jmp     .bold
.next_group:
        add     r12, 32
        dec     r13d
        jnz     .group
        lea     r12, [items]
        mov     r13d, ITEM_COUNT
.item:
        mov     edi, [r12]
        mov     esi, [r12+4]
        mov     edx, BTN_W
        mov     r8d, BTN_H
        mov     ecx, 0xfafafa
        call    fill_box
        mov     edi, [r12]
        add     edi, GAP
        mov     esi, [r12+4]
        add     esi, 4
        mov     rcx, [r12+16]
        xor     edx, edx
        call    draw_text
        movzx   edi, byte [r12+10]
        shl     edi, 3
        add     edi, [r12]
        add     edi, GAP
        mov     esi, [r12+4]
        add     esi, 17
        mov     edx, 8
        mov     r8d, 1
        xor     ecx, ecx
        call    fill_box
        add     r12, ITEM_BYTES
        dec     r13d
        jnz     .item
        mov     rcx, [notice]
        test    rcx, rcx
        jz      .show
        mov     edi, COL1
        mov     esi, FIRST_Y+4*ROW_H+4
        xor     edx, edx
        call    draw_text
.show:
        jmp     present_canvas
include '../common/canvas.inc'
caption db 'KolibriOS Documentation'
.end:
quark db '/PROGRAMS/QUARK.BIN',0
quark_notice db 'Viewer: Quark',0
editor db '/PROGRAMS/CEDIT.BIN',0
browser db '/PROGRAMS/WEBVIEW.BIN',0
unavailable db 'Could not open.',0
link_copied db 'Web link copied.',0
label_l db 'License',0
arg_l db '/SYS/DOCS/COPYING.TXT',0
label_h db 'Hotkeys',0
arg_h db '/SYS/DOCS/HOT_KEYS.TXT',0
label_k db 'KFar keys',0
arg_k db '/SYS/DOCS/KFARKEYS.TXT',0
label_c db 'Credits',0
arg_c db '/SYS/DOCS/CREDITS.TXT',0
label_d db 'Debugger',0
arg_d db '/SYS/DOCS/MTDBG.TXT',0
label_s db 'System functions',0
arg_s db '/SYS/DOCS/SYSFUNCS.TXT',0
label_n db 'Network functions',0
arg_n db '/SYS/DOCS/STACK.TXT',0
label_i db 'INI files',0
arg_i db '/SYS/DOCS/INI.TXT',0
label_o db 'Open dialog',0
arg_o db '/SYS/DOCS/OPENDIAL.TXT',0
label_w db 'KolibriOS Wiki',0
arg_w db 'https://wiki.kolibrios.org/wiki/For_developers/en',0
label_f db 'FASM manual',0
arg_f db 'https://flatassembler.net/docs.php?article=manual',0
group_0 db 'General',0
group_1 db 'Development',0
group_2 db 'Online documentation',0
align 8
groups:
        dd GAP,GROUP_Y,GROUP_W,GROUP_H,7,0
        dq group_0
        dd GAP*2+GROUP_W,GROUP_Y,GROUP_W,GROUP_H,11,0
        dq group_1
        dd GAP,ONLINE_Y,GROUP_W*2+GAP,ONLINE_H,20,0
        dq group_2
ITEM_BYTES = 32
items:
        dd COL1,FIRST_Y+0*ROW_H
        db 'l',38,0,0
        dd 0
        dq label_l,arg_l
        dd COL1,FIRST_Y+1*ROW_H
        db 'h',35,0,0
        dd 0
        dq label_h,arg_h
        dd COL1,FIRST_Y+2*ROW_H
        db 'k',37,0,0
        dd 0
        dq label_k,arg_k
        dd COL1,FIRST_Y+3*ROW_H
        db 'c',46,0,0
        dd 0
        dq label_c,arg_c
        dd COL2,FIRST_Y+0*ROW_H
        db 'd',32,0,0
        dd 0
        dq label_d,arg_d
        dd COL2,FIRST_Y+1*ROW_H
        db 's',31,0,0
        dd 0
        dq label_s,arg_s
        dd COL2,FIRST_Y+2*ROW_H
        db 'n',49,0,0
        dd 0
        dq label_n,arg_n
        dd COL2,FIRST_Y+3*ROW_H
        db 'i',23,0,0
        dd 0
        dq label_i,arg_i
        dd COL2,FIRST_Y+4*ROW_H
        db 'o',24,0,0
        dd 0
        dq label_o,arg_o
        dd COL1,LINK_Y
        db 'w',17,10,0
        dd 0
        dq label_w,arg_w
        dd COL2,LINK_Y
        db 'f',33,0,0
        dd 0
        dq label_f,arg_f
ITEM_COUNT = ($-items)/ITEM_BYTES
