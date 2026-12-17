; Native port of programs/other/luhna. Preserve the original left-to-right
; weighting, including for odd-length arguments.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0
include '../common/notify.inc'
include '../common/system.inc'

start:
        cld
        mov     rsi, rdi
        cmp     byte [rsi], 0
        je      exit
        lea     r8, [doubled]
        xor     ecx, ecx
        xor     edx, edx
.next:
        lodsb
        test    al, al
        jz      .check
        sub     al, '0'
        cmp     al, 9
        ja      .invalid
        movzx   eax, al
        test    dl, 1
        jnz     .sum
        movzx   eax, byte [r8+rax]
.sum:
        add     ecx, eax
        inc     edx
        cmp     edx, 256
        jb      .next
.invalid:
        lea     rsi, [invalid]
        jmp     .post
.check:
        mov     eax, ecx
        xor     edx, edx
        mov     ecx, 10
        div     ecx
        test    edx, edx
        jnz     .invalid
        lea     rsi, [valid]
.post:
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_NOTICE_POST
        syscall
exit:
        xor     eax, eax
        syscall

doubled db 0,2,4,6,8,1,3,5,7,9
align 4
valid   dd 5,0,0,0,100
        db 'VALID'
align 4
invalid dd 9,0,0,0,100
        db 'NOT VALID'
