; SPDX-License-Identifier: NOASSERTION
; Native port of programs/emulator/e80/utils/keyZXtst/keyZXtst.asm.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 560
WINDOW_CLIENT_HEIGHT = 240
include '../common/window.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/keyboard-layout.inc'

virtual at 0x100600000
frame   rd CLIENT_W*CLIENT_H
colors  rd SC_BASE_SIZE/4
zx_held rb 384
zx_keys rq 1
bits    rb 9
end virtual

start:
        cld
        set_native_caption title
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,40 or (40 shl 16)
        xor     r10d,r10d
        syscall
        call    reset_keys
.redraw:
        call    draw_window
.wait:
        mov     eax,SYS_WAIT_EVENT
        mov     edi,EVENT_KEY or EVENT_REDRAW or EVENT_FOCUS_LOST
        mov     rsi,EVENT_FOREVER
        syscall
        test    rax,rax
        js      quit
        test    eax,EVENT_FOCUS_LOST
        jnz     .lost
        test    eax,EVENT_KEY
        jz      .redraw
        call    load_keys
        jmp     .redraw
.lost:
        call    reset_keys
        jmp     .redraw
quit:
        mov     eax,SYS_EXIT
        xor     edi,edi
        syscall

include 'key_read.inc'

reset_keys:
        lea     rdi,[zx_held]
        mov     ecx,384/8
        xor     eax,eax
        rep stosq
        mov     qword [zx_keys],-1
        ret

load_keys:
.next:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_READ_KEY_EVENT
        syscall
        test    edx,edx
        jz      .refresh
        ; Preserve E0 in index bit 8. A physical keypad key must not
        ; release its extended counterpart (Enter, Ctrl, arrows, ...).
        mov     eax,edx
        and     eax,0x7f
        mov     ecx,eax
        test    edx,0x100
        jz      .index
        or      ecx,0x100
.index:
        lea     rdi,[zx_held]
        add     rdi,rcx
        test    dl,0x80
        jnz     .release
        ; Latch the mapping on make, including the queued Num Lock bit.
        ; Auto-repeat and lock changes cannot alter an existing chord.
        cmp     byte [rdi],0
        jne     .next
        and     r9d,INPUT_ACTIVITY_NUM
        or      r9d,1
        mov     [rdi],r9b
        jmp     .next
.release:
        mov     byte [rdi],0
        jmp     .next
.refresh:
        lea     rdi,[zx_held]
        call    zx_matrix_latched
        mov     [zx_keys],rax
        ret

; Original load_port_FE contract. AX = port, AL = selected rows ANDed.
; The tester reports keyboard switches only (no ULA tape input).
load_port_FE:
        cmp     al,0xfe
        jne     .done
        lea     rsi,[zx_keys]
        mov     al,0xff
        repeat 8
                test    ah,1 shl (%-1)
                jnz     @f
                and     al,[rsi+%-1]
              @@:
        end repeat
.done:
        ret

draw_window:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_GET_COLORS
        lea     rsi,[colors]
        mov     edx,SC_BASE_SIZE
        syscall
        canvas_box 0,0,CLIENT_W,CLIENT_H,[colors+SC_WORK]
        canvas_text 10,10,[colors+SC_WORK_TEXT],intro
        xor     ebx,ebx
.port:
        lea     rsi,[ports]
        mov     ah,[rsi+rbx]
        mov     al,0xfe
        call    load_port_FE
        lea     rdi,[bits]
        mov     ecx,8
.digit:
        shl     al,1
        mov     dl,'0'
        adc     dl,0
        mov     [rdi],dl
        inc     rdi
        loop    .digit
        mov     byte [rdi],0
        mov     r12d,ebx
        and     r12d,3
        shl     r12d,7
        add     r12d,10
        mov     r13d,ebx
        shr     r13d,2
        imul    r13d,20
        add     r13d,40
        lea     rcx,[port_labels]
        lea     rcx,[rcx+rbx*8]
        mov     edi,r12d
        mov     esi,r13d
        mov     edx,[colors+SC_WORK_TEXT]
        call    draw_text
        add     r12d,40
        canvas_text r12d,r13d,[colors+SC_WORK_TEXT],bits
        inc     ebx
        cmp     ebx,9
        jb      .port
        canvas_text 138,80,[colors+SC_WORK_TEXT],legend

        ; The same 40 contacts in physical Spectrum keyboard order.
        xor     ebx,ebx
        mov     r12d,10
        mov     r13d,114
.key:
        lea     rsi,[contacts]
        movzx   eax,byte [rsi+rbx]
        lea     rsi,[zx_keys]
        mov     ecx,[colors+SC_WORK_BUTTON]
        mov     r14d,[colors+SC_WORK_BUTTON_TEXT]
        bt      [rsi],eax
        jc      .tile
        mov     ecx,0x156097
        mov     r14d,0xffffff
.tile:
        canvas_box r12d,r13d,50,25,ecx
        lea     rcx,[legends]
        lea     rcx,[rcx+rbx*8]
        lea     edi,[r12+21]
        cmp     byte [rcx+1],0
        je      .single
        lea     edi,[r12+5]
.single:
        lea     esi,[r13+4]
        mov     edx,r14d
        call    draw_text
        add     r12d,54
        cmp     r12d,550
        jb      .next
        mov     r12d,10
        add     r13d,29
.next:
        inc     ebx
        cmp     ebx,40
        jb      .key
        jmp     present_canvas

title db 'Key ZX-Spectrum TEST',0
.end:
intro db 'ZX Spectrum keyboard     Port FE     0 = pressed, 1 = released',0
legend db 'CS = Caps Shift    SS = Symbol Shift',0
ports db 0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f,0
port_labels dq '#FE:','#FD:','#FB:','#F7:','#EF:','#DF:','#BF:','#7F:','#00:'
contacts:
        db 24,25,26,27,28,36,35,34,33,32
        db 16,17,18,19,20,44,43,42,41,40
        db  8, 9,10,11,12,52,51,50,49,48
        db  0, 1, 2, 3, 4,60,59,58,57,56
legends:
        dq '1','2','3','4','5','6','7','8','9','0'
        dq 'Q','W','E','R','T','Y','U','I','O','P'
        dq 'A','S','D','F','G','H','J','K','L','Enter'
        dq ' CS','Z','X','C','V','B','N','M',' SS','Space'
include '../common/native-calls.inc'
font = video_font
include '../common/canvas.inc'
