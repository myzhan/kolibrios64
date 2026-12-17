; SysV long acquire_screen(void). Return packed logical dimensions or
; a negative status. A caller must release the screen if setup fails.
acquire_screen:
        mov     esi, FULLSCREEN_ACQUIRE_NATIVE
        mov     edi, SYSTEM_FULLSCREEN
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jz      .size
        cmp     eax, -2
        jne     .out
        mov     esi, FULLSCREEN_ACQUIRE
        mov     edi, SYSTEM_FULLSCREEN
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jnz     .out
        mov     edx, 1024 or (768 shl 16)
.size:
        mov     eax, edx
.out:
        ret
