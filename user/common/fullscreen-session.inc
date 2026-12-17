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

quit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall

fullscreen:
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_FULLSCREEN
        syscall
        ret
