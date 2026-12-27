; K64APP01 header fields at +24 and +28 identify the initial values.
; Keep the payload RX, with globals and literals in the kernel's RW/NX area.
use64
org 32
        cld
        push rdi
        lea rsi,[rip+image-$-7]
        mov eax,[rsi+24]
        mov ecx,[rsi+28]
        lea rdi,[rsi+200000h]
        add rsi,rax
        rep movsb
        pop rdi
        db 64-$ dup 90h
image = 0
