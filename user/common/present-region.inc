; EDX = width, R8D = height of the top-left subrectangle of a fixed-stride
; canvas. The native blit service takes packed rows in the caller's buffer.
present_region:
        lea     rsi, [frame]
        lea     rdi, [packed]
        mov     ebp, CLIENT_W
        sub     ebp, edx
        mov     r9d, r8d
.row:
        mov     ecx, edx
        rep movsd
        lea     rsi, [rsi+rbp*4]
        dec     r9d
        jnz     .row
        mov     r10d, edx
        lea     rdi, [packed]
        mov     esi, CLIENT_X
        mov     edx, CLIENT_Y
        mov     eax, SYS_BLIT
        syscall
        ret
