; Example application for native 64-bit KolibriOS.
; Assemble with fasm2: fasm2 example.asm example.bin
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

; The kernel gives every native process a private writable data region.
WIDTH = 291
HEIGHT = 93
virtual at 0x100600000
pixels rd WIDTH * HEIGHT
end virtual

start:
        cld
        mov     eax, 13                 ; SYS_SYSTEM
        mov     edi, 31                 ; SYSTEM_WINDOW_PLACE
        mov     esi, WIDTH or (HEIGHT shl 16)
        mov     edx, 100 or (100 shl 16)
        xor     r10d, r10d
        syscall
        test    rax, rax
        jnz     exit

        mov     eax, 13
        mov     edi, 35                 ; SYSTEM_WINDOW_TITLE
        lea     rsi, [title]
        mov     edx, title_end - title
        syscall
        lea     rdi, [pixels]
        mov     eax, 0xffffff
        mov     ecx, WIDTH * HEIGHT
        rep stosd

        lea     rsi, [message]
        lea     rbx, [pixels + (WIDTH * 11 + 20) * 4]
        mov     rdi, rbx
.next:
        lodsb
        test    al, al
        jz      .present
        cmp     al, 10
        jne     .glyph
        add     rbx, WIDTH * 10 * 4
        mov     rdi, rbx
        jmp     .next
.glyph:
        movzx   eax, al
        sub     eax, 32
        imul    eax, 9
        lea     rdx, [font]
        add     rdx, rax
        mov     r8, rdi
        mov     ecx, 9
.row:
        mov     al, [rdx]
        inc     rdx
        xor     r9d, r9d
.bit:
        bt      eax, r9d
        jnc     .skip
        mov     dword [r8 + r9*4], 0x224466
.skip:
        inc     r9d
        cmp     r9d, 6
        jb      .bit
        add     r8, WIDTH * 4
        dec     ecx
        jnz     .row
        add     rdi, 6 * 4
        jmp     .next
.present:
        mov     eax, 1                  ; SYS_BLIT into this window
        lea     rdi, [pixels]
        mov     esi, 192
        mov     edx, 224
        mov     r10d, WIDTH
        mov     r8d, HEIGHT
        syscall
.wait:
        mov     eax, 15                 ; wait for keyboard input
        mov     edi, 1
        mov     rsi, -1
        syscall
        mov     eax, 2                  ; consume the key
        syscall
        cmp     edx, 1                  ; Esc or the title bar close button
        jne     .wait
exit:
        mov     eax, 0
        xor     edi, edi
        syscall

title db 'Example application'
title_end:
message db 'It looks like you have just compiled',10
        db 'your first program for KolibriOS.',10,10
        db 'Congratulations!',0

; Printable ASCII, original KolibriOS 6x9 font (one scanline per byte).
font:
        db 0,0,0,0,0,0,0,0,0
        db 4,4,4,4,4,0,4,0,0
        db 10,10,0,0,0,0,0,0,0
        db 10,10,31,10,31,10,10,0,0
        db 4,4,30,5,14,20,15,4,4
        db 0,3,19,8,4,2,25,24,0
        db 6,9,5,2,21,9,22,0,0
        db 4,4,0,0,0,0,0,0,0
        db 8,4,4,4,4,4,8,0,0
        db 2,4,4,4,4,4,2,0,0
        db 0,4,21,14,21,4,0,0,0
        db 0,4,4,31,4,4,0,0,0
        db 0,0,0,0,0,6,4,2,0
        db 0,0,0,31,0,0,0,0,0
        db 0,0,0,0,0,6,6,0,0
        db 16,16,8,8,4,4,2,2,0
        db 14,17,25,21,19,17,14,0,0
        db 4,6,4,4,4,4,4,0,0
        db 14,17,16,14,1,1,31,0,0
        db 14,17,16,12,16,17,14,0,0
        db 16,24,20,18,30,16,16,0,0
        db 31,1,1,15,16,17,14,0,0
        db 14,17,1,15,17,17,14,0,0
        db 31,16,8,4,2,2,2,0,0
        db 14,17,17,14,17,17,14,0,0
        db 14,17,17,30,16,17,14,0,0
        db 0,6,6,0,0,6,6,0,0
        db 0,6,6,0,0,6,4,2,0
        db 16,8,4,2,4,8,16,0,0
        db 0,0,31,0,31,0,0,0,0
        db 1,2,4,8,4,2,1,0,0
        db 14,17,8,4,4,0,4,0,0
        db 14,17,25,21,25,1,14,0,0
        db 4,10,17,17,31,17,17,0,0
        db 15,17,17,15,17,17,15,0,0
        db 14,17,1,1,1,17,14,0,0
        db 7,9,17,17,17,9,7,0,0
        db 31,1,1,15,1,1,31,0,0
        db 31,1,1,15,1,1,1,0,0
        db 14,17,1,25,17,25,22,0,0
        db 17,17,17,31,17,17,17,0,0
        db 14,4,4,4,4,4,14,0,0
        db 24,16,16,16,17,17,14,0,0
        db 17,9,5,3,5,9,17,0,0
        db 1,1,1,1,1,1,31,0,0
        db 17,27,21,21,17,17,17,0,0
        db 17,19,19,21,25,25,17,0,0
        db 14,17,17,17,17,17,14,0,0
        db 15,17,17,15,1,1,1,0,0
        db 14,17,17,17,17,17,14,16,0
        db 15,17,17,15,5,9,17,0,0
        db 14,17,1,14,16,17,14,0,0
        db 31,4,4,4,4,4,4,0,0
        db 17,17,17,17,17,17,14,0,0
        db 17,17,17,10,10,4,4,0,0
        db 17,17,17,21,21,27,17,0,0
        db 17,17,10,4,10,17,17,0,0
        db 17,17,10,4,4,4,4,0,0
        db 31,16,8,4,2,1,31,0,0
        db 14,2,2,2,2,2,14,0,0
        db 2,2,4,4,8,8,16,16,0
        db 14,8,8,8,8,8,14,0,0
        db 4,10,17,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,31,0
        db 4,8,0,0,0,0,0,0,0
        db 0,0,14,16,30,17,30,0,0
        db 1,1,15,17,17,17,15,0,0
        db 0,0,30,1,1,1,30,0,0
        db 16,16,30,17,17,17,30,0,0
        db 0,0,14,17,31,1,14,0,0
        db 24,4,4,14,4,4,4,0,0
        db 0,0,30,17,17,17,30,16,14
        db 2,2,14,18,18,18,18,0,0
        db 4,0,6,4,4,4,14,0,0
        db 8,0,12,8,8,8,8,8,6
        db 2,2,18,10,6,10,18,0,0
        db 6,4,4,4,4,4,14,0,0
        db 0,0,11,21,21,21,17,0,0
        db 0,0,13,19,17,17,17,0,0
        db 0,0,14,17,17,17,14,0,0
        db 0,0,15,17,17,17,15,1,1
        db 0,0,30,17,17,17,30,16,16
        db 0,0,26,6,2,2,2,0,0
        db 0,0,30,1,14,16,15,0,0
        db 4,4,14,4,4,4,24,0,0
        db 0,0,17,17,17,25,22,0,0
        db 0,0,17,17,10,10,4,0,0
        db 0,0,17,21,21,21,10,0,0
        db 0,0,17,10,4,10,17,0,0
        db 0,0,17,17,17,30,16,8,6
        db 0,0,31,8,4,2,31,0,0
        db 8,4,4,2,4,4,8,0,0
        db 4,4,4,4,4,4,4,0,0
        db 2,4,4,8,4,4,2,0,0
        db 0,0,2,21,8,0,0,0,0
