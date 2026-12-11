; ZX Spectrum screen dump. The original viewer also accepts a 17-byte
; file header before the bitmap and attribute planes.
SPECTRUM_FLASH_TICKS = 16*EVENT_TICKS_PER_SECOND/50

parse_spectrum:
        xor     esi,esi
        cmp     qword [rbp+image_size],SPECTRUM_BYTES
        je      .seek
        mov     esi,17
        cmp     qword [rbp+image_size],SPECTRUM_BYTES+17
        jne     image_invalid
.seek:
        call    seek_image
        test    rax,rax
        js      image_invalid
        mov     edi,[rbp+image_fd]
        lea     rsi,[spectrum_pending]
        mov     edx,SPECTRUM_BYTES
        mov     eax,SYS_READ
        syscall
        cmp     rax,SPECTRUM_BYTES
        jne     image_invalid
        mov     dword [rbp+image_width],SPECTRUM_WIDTH
        mov     dword [rbp+image_height],SPECTRUM_HEIGHT
        mov     dword [rbp+image_bits],8
        mov     byte [rbp+image_spectrum],1
        mov     byte [spectrum_phase],0
        lea     rsi,[spectrum_pending]
        lea     rdi,[spectrum_raw]
        mov     ecx,SPECTRUM_BYTES/8
        rep movsq
        lea     rsi,[spectrum_raw+SPECTRUM_BITMAP_BYTES]
        mov     ecx,SPECTRUM_BITMAP_BYTES/8
.flash:
        lodsb
        test    al,0x80
        jnz     .animate
        loop    .flash
        jmp     image_valid
.animate:
        mov     dword [rbp+image_gif_delay],SPECTRUM_FLASH_TICKS
        jmp     image_valid

spectrum_scanline:
        mov     [cache_y],eax
        lea     rsi,[spectrum_raw]
        lea     rdi,[scanline]
        mov     cl,[spectrum_phase]
        call    spectrum_decode_row
        jmp     image_valid

include '../common/spectrum-screen.inc'
