; SysV AMD64 wrappers for native freestanding clients. The application
; supplies frame (packed BGRX pixels) and font (its selected glyphs).
native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
key_event:
        mov     eax,SYS_READ_KEY
        syscall
        movzx   eax,al
        shl     edx,8
        or      eax,edx
        ret
click_event:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jnz     .out
        mov     eax,-1
.out:   ret
clock_ticks:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     rax,rdx
        ret
present:
        mov     r10d,edi
        mov     r8d,esi
if defined FRAME_POINTER
        mov     rdi,[frame]
else
        lea     rdi,[frame]
end if
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     eax,SYS_BLIT
        syscall
        ret
glyphs:
        lea     rax,[font]
        ret
