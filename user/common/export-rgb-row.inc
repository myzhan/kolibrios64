; RSI=BGRX, RDI=RGB destination, ECX=nonzero pixel count.
export_rgb_row:
        mov     r8d, ecx
.pixel:
        lodsd
        bswap   eax
        shr     eax, 8
        stosw
        shr     eax, 16
        stosb
        dec     r8d
        jnz     .pixel
        ret
