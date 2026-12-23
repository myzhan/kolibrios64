use64
include '../common/library.inc'
base = 0x100400000
org base
include 'exports.inc'
include '../inputbox/native.inc'
read_song:
        mov rsi,rdi
        mov edi,51
        xor edx,edx
        mov eax,10
        syscall
        ret
; AC97snd freestanding runtime
memmove:
        mov     rax, rdi
        cmp     rdi, rsi
        jbe     memcpy
        test    rdx, rdx
        jz      .out
.backward:
        dec     rdx
        mov     cl, [rsi + rdx]
        mov     [rdi + rdx], cl
        jnz     .backward
.out:
        ret

memcpy:
        mov     rax, rdi
        mov     rcx, rdx
        rep     movsb
        ret

memset:
        mov     r8, rdi
        mov     eax, esi
        mov     rcx, rdx
        rep     stosb
        mov     rax, r8
        ret

memcmp:
        xor     eax, eax
        mov     rcx, rdx
        repe    cmpsb
        je      .equal
        movzx   eax, byte [rdi - 1]
        movzx   ecx, byte [rsi - 1]
        sub     eax, ecx
.equal:
        ret

; Split x into integer and fractional parts for the x87 base-two operation.
exp2f:
        sub     rsp, 8
        movss   [rsp], xmm0
        fld     dword [rsp]
        fld     st0
        frndint
        fxch    st1
        fsub    st0, st1
        f2xm1
        fld1
        faddp   st1, st0
        fscale
        fstp    st1
        fstp    dword [rsp]
        movss   xmm0, [rsp]
        add     rsp, 8
        ret

log2f:
        sub     rsp, 8
        movss   [rsp], xmm0
        fld1
        fld     dword [rsp]
        fyl2x
        fstp    dword [rsp]
        movss   xmm0, [rsp]
        add     rsp, 8
        ret

include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base+16384 <= LIBRARY_MAX_BYTES
