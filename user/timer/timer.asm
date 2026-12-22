; programs/other/Timer/Timer.asm. A paused interval retains fractional ticks.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 142
WINDOW_CLIENT_HEIGHT = 53
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

virtual at 0x100600000
frame           rd CLIENT_W*CLIENT_H
origin          rq 1
elapsed         rq 1
shown           rq 1
running         rb 1
digits          rb 3
end virtual

start:
        cld
        set_native_caption caption
        mov     edi,SYSTEM_SCREEN_INFO
        mov     eax,SYS_SYSTEM
        syscall
        movzx   edx,ax
        sub     edx,CLIENT_W
        shr     edx,1
        shr     eax,16
        sub     eax,CLIENT_H+24
        shr     eax,1
        shl     eax,16
        or      edx,eax
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .exit
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
.reset:
        mov     byte [running],0
        mov     qword [elapsed],0
        mov     qword [shown],-1
.sample:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
.update:
        mov     rax,[elapsed]
        cmp     byte [running],0
        je      .seconds
        mov     rax,rdx
        sub     rax,[origin]
.seconds:
        xor     edx,edx
        mov     ecx,EVENT_TICKS_PER_SECOND
        div     rcx
        sub     ecx,edx
        mov     ebx,ecx
        cmp     rax,[shown]
        je      .wait
        mov     [shown],rax
        call    paint
        jmp     .sample
.wait:
        mov     esi,ebx
        cmp     byte [running],0
        jne     .timed
        mov     rsi,EVENT_FOREVER
.timed:
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_WINDOW_CLOSE
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        jz      .update
        test    eax,EVENT_WINDOW_CLOSE
        jnz     .exit
        mov     r12,rdx
        test    eax,EVENT_KEY
        jz      .pointer
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        jne     .sample
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2
.pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .sample
        movzx   ecx,ax
        shr     eax,16
        sub     eax,25
        cmp     eax,20
        jae     .sample
        sub     ecx,8
        cmp     ecx,40
        jb      .start
        sub     ecx,43
        cmp     ecx,40
        jb      .pause
        sub     ecx,43
        cmp     ecx,40
        jb      .reset
        jmp     .sample
.start:
        cmp     byte [running],0
        jne     .sample
        sub     r12,[elapsed]
        mov     [origin],r12
        mov     byte [running],1
        jmp     .sample
.pause:
        cmp     byte [running],0
        je      .sample
        sub     r12,[origin]
        mov     [elapsed],r12
        mov     byte [running],0
        jmp     .sample

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xeaeaea
        mov     rax,[shown]
        xor     edx,edx
        mov     ecx,60
        div     rcx
        mov     r13d,edx
        xor     edx,edx
        div     rcx
        mov     r14d,edx
        xor     edx,edx
        mov     ecx,100
        div     rcx
        mov     eax,edx
        mov     r15d,39
        call    pair
        mov     eax,r14d
        call    pair
        mov     eax,r13d
        call    pair
        canvas_box 8,25,40,20,0x880000
        canvas_box 51,25,40,20,0x008800
        canvas_box 94,25,40,20,0x000088
        lea     rsi,[labels]
        mov     edi,13
        call    button_text
        mov     edi,56
        call    button_text
        mov     edi,99
        call    button_text
        jmp     present_canvas

pair:
        xor     edx,edx
        mov     ecx,10
        div     ecx
        mov     ah,dl
        add     ax,'00'
        mov     word [digits],ax
        canvas_text r15d,9,0,digits
        inc     r15d
        canvas_text r15d,9,0,digits
        add     r15d,23
        ret

; Original 6x9 button captions.
button_text:
        lea     r8,[frame+31*STRIDE]
        lea     r8,[r8+rdi*4]
        mov     ecx,5
.next:
        lodsb
        movzx   eax,al
        imul    eax,9
        lea     r9,[font]
        add     r9,rax
        mov     r10,r8
        mov     edx,9
.row:
        movzx   eax,byte [r9]
        xor     edi,edi
.pixel:
        bt      eax,edi
        jnc     .skip
        mov     dword [r10+rdi*4],0xffffff
.skip:
        inc     edi
        cmp     edi,5
        jb      .pixel
        inc     r9
        add     r10,STRIDE
        dec     edx
        jnz     .row
        add     r8,24
        loop    .next
        ret

caption db 'Timer',0
.end:
labels db 'startpausereset'
font file '../../kernel/desktop/assets/classic-font.raw'
include '../common/canvas.inc'
