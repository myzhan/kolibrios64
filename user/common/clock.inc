; The app supplies paint_clock (EAX = packed binary HH:MM:SS).
clock_start:
        cld
        mov     ebx, -1
.sample:
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_TIME
        syscall
        test    eax, eax
        js      .wait
        cmp     eax, ebx
        je      .wait
        mov     ebx, eax
        push    rbx
        call    paint_clock
        pop     rbx
.wait:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_KEY
        mov     esi, EVENT_TICKS_PER_SECOND / 4
        syscall
        test    eax, EVENT_KEY
        jz      .sample
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .sample
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2
