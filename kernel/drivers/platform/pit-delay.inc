; ECX = PIT ticks. Used only during boot, before the desktop speaker service.
pit_poll_delay:
        in      al,0x61
        mov     r8b,al
        and     al,0xfc
        out     0x61,al
        mov     al,0xb0
        out     0x43,al
        mov     eax,ecx
        out     0x42,al
        mov     al,ah
        out     0x42,al
        mov     al,r8b
        and     al,0xfc
        or      al,1
        out     0x61,al
        mov     ecx,0x100000
.poll:
        in      al,0x61
        test    al,0x20
        jnz     .done
        pause
        loop    .poll
        stc
        jmp     .restore
.done:
        clc
.restore:
        mov     al,r8b
        out     0x61,al
        ret
