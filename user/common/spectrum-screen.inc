SPECTRUM_WIDTH = 256
SPECTRUM_HEIGHT = 192
SPECTRUM_BITMAP_BYTES = SPECTRUM_WIDTH*SPECTRUM_HEIGHT/8
SPECTRUM_BYTES = SPECTRUM_BITMAP_BYTES + SPECTRUM_BITMAP_BYTES/8

; The bitmap address encodes thirds, then the row within a character
; cell, then the character row. Attributes use linear character rows.
; EAX = output row, RSI = screen dump, RDI = BGRX output, CL = FLASH phase.
spectrum_decode_row:
        push    rbx
        push    r12
        mov     r12b,cl
        mov     ecx,eax
        and     ecx,0xf8
        lea     r8,[rsi+SPECTRUM_BITMAP_BYTES]
        lea     r8,[r8+rcx*4]
        mov     ecx,eax
        and     ecx,0x38
        shl     ecx,2
        mov     edx,eax
        and     edx,7
        shl     edx,8
        or      ecx,edx
        and     eax,0xc0
        shl     eax,5
        or      ecx,eax
        add     rsi,rcx
        lea     rdx,[spectrum_palette]
        mov     r11d,SPECTRUM_WIDTH/8
.cell:
        movzx   eax,byte [r8]
        inc     r8
        mov     ecx,eax
        shr     ecx,3
        and     ecx,15                  ; paper and BRIGHT
        mov     r9d,eax
        and     r9d,7                    ; ink
        test    cl,8
        jz      .colors
        or      r9d,8
.colors:
        mov     r9d,[rdx+r9*4]
        mov     ecx,[rdx+rcx*4]
        test    al,0x80
        jz      .bitmap
        test    r12b,r12b
        je      .bitmap
        xchg    r9d,ecx
.bitmap:
        mov     r10b,[rsi]
        inc     rsi
        mov     ebx,8
.pixel:
        shl     r10b,1
        mov     eax,ecx
        cmovc   eax,r9d
        stosd
        dec     ebx
        jnz     .pixel
        dec     r11d
        jnz     .cell
        pop     r12
        pop     rbx
        ret

spectrum_palette:
        dd 0x000000,0x0000b0,0xb00000,0xb000b0,0x00b000,0x00b0b0,0xb0b000,0xb0b0b0
        dd 0x000000,0x0000ff,0xff0000,0xff00ff,0x00ff00,0x00ffff,0xffff00,0xffffff
