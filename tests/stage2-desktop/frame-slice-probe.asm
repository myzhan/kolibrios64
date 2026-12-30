; A single-core desktop must submit already due frames while this process
; stays in ring 3. Exercise integer, stack, XMM and x87 across each resume.
use64
org 0x100400000
image:
        db 'K64APP01'
        dd 24,start-image
        dq 0
start:
        mov     r12,rsp
        mov     r13,0x123456789abcdef
        xor     r14d,r14d
        push    r13
        movq    xmm0,r13
        movq    xmm7,r13
        fld1
        mov     r15,'SLICECPU'
.spin:
        inc     r14
        movq    rax,xmm0
        cmp     rax,r13
        jne     .bad
        movq    rax,xmm7
        cmp     rax,r13
        jne     .bad
        lea     rax,[rsp+8]
        cmp     rax,r12
        jne     .bad
        cmp     [rsp],r13
        jne     .bad
        fld1
        fucomip st1
        jp      .bad
        je      .spin
.bad:
        mov     r15,'SLICEBAD'
        jmp     $
