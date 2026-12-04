; Read one complete item at a known revision. RSI = index, RDX = buffer,
; R10 = capacity, R8 = expected revision. Return the READ result/type.
clipboard_read_snapshot:
        push    rdx
        mov     edi, SYSTEM_CLIP_COUNT
        mov     eax, SYS_SYSTEM
        syscall
        cmp     rdx, r8
        pop     rdx
        jne     .changed
        mov     edi, SYSTEM_CLIP_READ
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      .done
        push    rax
        push    rdx
        mov     edi, SYSTEM_CLIP_COUNT
        mov     eax, SYS_SYSTEM
        syscall
        cmp     rdx, r8
        pop     rdx
        pop     rax
        jne     .changed
.done:
        ret
.changed:
        mov     rax, -12
        ret
