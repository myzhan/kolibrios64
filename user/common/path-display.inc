; RCX = NUL-terminated UTF-8 path, EAX = visible cells. Return the suffix
; in RCX without changing the path used for file operations. Clobber R8/R9.
path_display_tail:
        mov     r8, rcx
.end:
        cmp     byte [r8], 0
        je      .previous
        inc     r8
        jmp     .end
.previous:
        cmp     r8, rcx
        jbe     .done
        test    eax, eax
        jz      .done
        dec     r8
        movzx   r9d, byte [r8]
        and     r9d, 0xc0
        cmp     r9d, 0x80
        je      .previous
        dec     eax
        jmp     .previous
.done:
        mov     rcx, r8
        ret
