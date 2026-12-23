; SysV call returning RAX and RDX. K64 uses R10 for syscall argument 4.
sdl_sys:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        mov     r8,r9
        syscall
        ret
sdl_keyboard:
        mov     eax,13
        mov     edi,204                 ; SYSTEM_READ_KEY_EVENT
        syscall
        and     edx,0x1ff
        shl     r9,16                   ; enqueue-time modifiers
        or      rdx,r9
        ret
