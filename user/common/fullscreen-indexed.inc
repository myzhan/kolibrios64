; In @ss mode even motion between two frames dismisses the saver. Reading
; the sequence leaves input queued for its owner.
saver_arm:
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_INPUT_ACTIVITY
        syscall
        mov     [saver_sequence], rax
        ret
saver_check:
        cmp     byte [saver], 0
        je      .done
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_INPUT_ACTIVITY
        syscall
        cmp     rax, [saver_sequence]
        jne     quit
.done:
        ret

; Expand indexed scanlines and present a complete logical desktop.
present_lines:
        lea     r14, [bitmap]
        xor     ebp, ebp
.batch:
        mov     rsi, r14
        lea     rdi, [upload]
        mov     ecx, WIDTH * ROWS
.expand:
if defined HUE_INDICES
        movzx   eax, word [rsi]
        lea     rdx, [palette]
        mov     eax, [rdx + rax*4]
        add     rsi, 2
else
        movzx   eax, byte [rsi]
if defined GRAY_INDICES
        imul    eax, 0x010101
else
        neg     eax
end if
        inc     rsi
end if
        stosd
        dec     ecx
        jnz     .expand
        mov     r14, rsi
        mov     esi, FULLSCREEN_UPLOAD
        lea     rdx, [upload]
        mov     r10d, ebp
        mov     r8d, ROWS
        call    fullscreen
        test    eax, eax
        jnz     quit
        add     ebp, ROWS
        cmp     ebp, HEIGHT
        jb      .batch
        xor     edx, edx
        mov     esi, FULLSCREEN_PRESENT
        call    fullscreen
        test    eax, eax
        jnz     quit
        ret
quit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall

fullscreen:
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_FULLSCREEN
        syscall
        ret
