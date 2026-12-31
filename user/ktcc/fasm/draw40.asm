; Input-only int 40h draw calls from the original GCC/KTCC SDK.
; The compiler resolves EAX at compile time and supplies the immediate.
; Save every register changed by the native syscall, including RCX/R11.
use64
include '../../common/system.inc'
        push    rax
        push    rcx
        push    rdx
        push    rsi
        push    rdi
        push    r8
        push    r9
        push    r10
        push    r11
        mov     r9,rdi                 ; background or full-width buffer
        mov     r8d,esi                ; count
        mov     r10,rdx                ; text pointer or colour
        mov     edx,ecx
        mov     esi,ebx
        mov     edi,0x12345678
        mov     eax,SYS_SYSTEM
        syscall
        pop     r11
        pop     r10
        pop     r9
        pop     r8
        pop     rdi
        pop     rsi
        pop     rdx
        pop     rcx
        pop     rax
