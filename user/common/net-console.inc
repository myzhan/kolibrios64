; Shared native console, clock and ICMP result wrappers.
native_call:
        mov     rax, rdi
        mov     rdi, rsi
        mov     rsi, rdx
        mov     rdx, rcx
        mov     r10, r8
        syscall
        ret

clock_ticks:
        xor     edi, edi
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     rax, rdx
        ret

trace_result:
        mov     rsi, rdi
        mov     edi, SYSTEM_NET_RESULT
        mov     eax, SYS_SYSTEM
        syscall
        mov     [rsi], rdx
        mov     [rsi + 8], r8
        mov     [rsi + 16], r9
        ret
