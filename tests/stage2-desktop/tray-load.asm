use64
include '../../user/common/console.inc'
include '../../user/common/events.inc'

APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

start:
        lea     rsi,[worker]
        xor     edx,edx
        mov     edi,2                  ; start a second native thread
        mov     eax,SYS_PROCESS
        syscall
        call    busy
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2

worker:
        call    busy
        mov     edi,3                  ; exit the current native thread
        mov     eax,SYS_PROCESS
        syscall
        ud2

busy:
        call    ticks
        add     rdx,1000
        mov     r12,rdx
.batch:
        mov     ecx,50000000
.spin:
        dec     ecx
        jnz     .spin
        call    ticks
        cmp     rdx,r12
        jb      .batch
        ret

ticks:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        ret
