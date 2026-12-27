; Same B32 transition as kernel/trunk/kernel.asm. Dump every recovered
; byte, including relative branch operands and trailing zeros, through
; the QEMU debug port after the relocated decompressor returns.
use32
org 0x10000
        mov     ax,0x10
        mov     ds,ax
        mov     es,ax
        mov     fs,ax
        mov     gs,ax
        mov     ss,ax
        mov     esp,0x90000
if BRANCHES
        call    ready
        xor     eax,eax
        jz      near dump
        ud2
ready:  ret
end if
dump:
        mov     esi,0x10000
        mov     ecx,finish-0x10000
        mov     dx,0xe9
        rep outsb
        mov     al,42
        out     0xf4,al
        hlt
if BRANCHES
        ; Invalid E8 target reserves tag zero. The next valid branch
        ; must still round trip through the nonzero-tag decoder.
        db 0xe8,0,0,0,0x7f
        times 256 call dump
end if
        db 76000 dup(0x31)
        db 512 dup(0)
finish:
