; Fill a rectangle within the client. EDI/ESI are x/y,
; EDX/R8D are width/height, and ECX is a BGRX color.
fill_box:
        imul    esi, STRIDE
        lea     r9, [frame]
        add     r9, rsi
        lea     r9, [r9 + rdi * 4]
        mov     eax, ecx
.row:
        mov     rdi, r9
        mov     ecx, edx
        rep     stosd
        add     r9, STRIDE
        dec     r8d
        jnz     .row
        ret

clear_canvas:
        lea     rdi, [frame]
        mov     ecx, CLIENT_W * CLIENT_H
        mov     eax, COLOR_BACK
        rep     stosd
        ret

present_canvas:
        lea     rdi, [frame]
        mov     esi, CLIENT_X
        mov     edx, CLIENT_Y
        mov     r10d, CLIENT_W
        mov     r8d, CLIENT_H
        mov     eax, SYS_BLIT
        syscall
        ret

include 'decimal.inc'
include 'text.inc'
